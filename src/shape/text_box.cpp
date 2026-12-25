#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Constructor */
TextBox::TextBox()
{
}

/** Destructor */
TextBox::~TextBox()
{
}

/** Set whether rich-text tags are treated as plain text */
void TextBox::ignore_tags(bool ignore)
{
	m_ignore_tags = ignore;
}

/** Check whether rich-text tags are treated as plain text */
bool TextBox::ignore_tags() const
{
	return m_ignore_tags;
}

/** Check whether the text contains flexible spacers */
bool TextBox::has_spacers() const
{
	bool result = false;
	const String & clean = m_rich_text.clean_text();
	for (uint32_t i = 0; i < clean.count(); i++)
	{
		if (clean.get(i) == L'\v')
		{
			result = true;
			break;
		}
	}
	return result;
}

void TextBox::parse(const Area & text_area, Font & font, String & text, 
	uint32_t cursor_pos, uint32_t sel_start, uint32_t sel_end, Align text_align,
	bool text_changed, const Size * path_size_override)
{
	// If the text has changed
	if (text_changed)
	{
		// Parse rich text
		m_rich_text.parse(text, font, 0, !m_ignore_tags, path_size_override);
	}

	const String & clean = m_rich_text.clean_text();
	uint32_t count = clean.count();

	wchar_t character;
	Dim default_line_height = 0;
	Dim line_width = 0;
	Size space_size;
	uint32_t i;
	LineInfo info;

	// Default line height and space size from default font
	default_line_height = font.real_size().height_q6();
	space_size = font.char_size(' ');

	// Resolve natural character advances before distributing flexible spacers
	m_character_widths.resize(count + 1);
	for (i = 0; i < count; i++)
	{
		const TextSpan & span = m_rich_text.span_at(i);
		character = clean.get(i);
		if (character == L'\v')
		{
			m_character_widths[i] = span.font->char_size(' ').width_q6();
		}
		else if (span.image != 0)
		{
			m_character_widths[i] = span.image->image_size().width_q6();
		}
		else
		{
			m_character_widths[i] = span.font->char_size(character).width_q6();
		}
	}
	m_character_widths[count] = space_size.width_q6();

	// Distribute the remaining line width equally between vertical-tab spacers when a maximum width is known
	if (text_area.width_q6() > 0)
	{
		uint32_t line_start = 0;
		while (line_start < count)
		{
			uint32_t line_end = line_start;
			uint32_t spacer_count = 0;
			uint64_t fixed_width = 0;
			Dim min_spacer_width = 0;
			while (line_end < count && clean.get(line_end) != L'\n')
			{
				if (clean.get(line_end) == L'\v')
				{
					spacer_count++;
					if (m_character_widths[line_end] > min_spacer_width)
					{
						min_spacer_width = m_character_widths[line_end];
					}
				}
				else
				{
					fixed_width += m_character_widths[line_end];
				}
				line_end++;
			}

			if (spacer_count > 0 && fixed_width < text_area.width_q6())
			{
				Dim spacer_width = (Dim)((text_area.width_q6() - fixed_width) / spacer_count);
				if (spacer_width >= min_spacer_width)
				{
					for (uint32_t j = line_start; j < line_end; j++)
					{
						if (clean.get(j) == L'\v')
						{
							m_character_widths[j] = spacer_width;
						}
					}
				}
			}
			line_start = line_end + (line_end < count ? 1 : 0);
		}
	}

	m_lines.clear();
	m_lines_size.set(0,0);
	m_cursor_size.set(0,0);
	m_cursor_pos.set(0,0);
	m_cursor_line = 0;

	// Track max line height for current line (may vary with rich text)
	Dim max_line_height = 0;
	Coord max_baseline = 0;

	// Parse all character to search new lines
	for (i=0; i < count; i++)
	{
		character = clean.get(i);

		// Resolve the span once per character (font, color, line height, baseline in a single lookup)
		const TextSpan & span = m_rich_text.span_at(i);

		// Update line height using the metrics computed by RichText
		if (span.line_height > max_line_height)
		{
			max_line_height = span.line_height;
		}
		
		// Update max baseline with the font at this character position
		if (span.baseline > max_baseline)
		{
			max_baseline = span.baseline;
		}

		// Save the start position in string of line
		if (info.line_start == UINT32_MAX)
		{
			info.line_start = i;
		}

		if (sel_start != UINT32_MAX)
		{
			// If the current character is selected
			if (i >= sel_start && i <= sel_end && sel_start != sel_end)
			{
				// If selection start not yet detected
				if (info.selection_start == UINT32_MAX)
				{
					// Set selection start
					info.selection_start = line_width;
				}
				// Set selection end
				info.selection_end = line_width;
			}
		}

		// If new line detected
		if (character == '\n')
		{
			finalize_line_at_newline(i, cursor_pos, info, line_width, max_line_height, max_baseline);
		}
		else
		{
			// Process a normal (non-newline) character, reusing the already resolved span's font
			Size char_size = span.image != 0 ? span.image->image_size() : span.font->char_size(character);
			char_size.width_q6(m_character_widths[i]);
			process_character(i, cursor_pos, info, line_width, char_size);
		}
	}

	i = i;
	if (info.line_start == UINT32_MAX && info.line_end == UINT32_MAX)
	{
		max_line_height = default_line_height;
		max_baseline = font.baseline_q6();
	}
	finalize_trailing_line(i, cursor_pos, sel_start, sel_end, space_size, info, line_width, max_line_height, max_baseline);

	apply_alignment(text_area, text_align, cursor_pos);
}

// Wrap plain text to a maximum line width using the specified font metrics.
String TextBox::wrap(Font & font, const String & text, Dim max_width_q6)
{
	String result;
	uint32_t index = 0;
	uint32_t count = text.count();
	Dim line_width = 0;
	String pending_space;
	Dim pending_space_width = 0;

	if (max_width_q6 > 0)
	{
		while (index < count)
		{
			wchar_t character = text.get((int32_t)index);
			if (character == L'\n')
			{
				result += pending_space;
				pending_space.clear();
				pending_space_width = 0;
				result += character;
				line_width = 0;
				index++;
			}
			else if (character == L' ' || character == L'\t')
			{
				pending_space += character;
				pending_space_width += font.char_size(character).width_q6();
				index++;
			}
			else
			{
				uint32_t word_end = index;
				Dim word_width = 0;
				while (word_end < count)
				{
					wchar_t word_character = text.get((int32_t)word_end);
					if (word_character == L'\n' || word_character == L' ' || word_character == L'\t')
					{
						break;
					}
					word_width += font.char_size(word_character).width_q6();
					word_end++;
				}

				uint64_t required_width = (uint64_t)line_width + pending_space_width + word_width;
				if (line_width > 0 && required_width > max_width_q6)
				{
					result += L'\n';
					line_width = 0;
				}
				else
				{
					result += pending_space;
					line_width += pending_space_width;
				}
				pending_space.clear();
				pending_space_width = 0;

				while (index < word_end)
				{
					wchar_t word_character = text.get((int32_t)index);
					Dim character_width = font.char_size(word_character).width_q6();
					if (line_width > 0 && (uint64_t)line_width + character_width > max_width_q6)
					{
						result += L'\n';
						line_width = 0;
					}
					result += word_character;
					line_width += character_width;
					index++;
				}
			}
		}
		result += pending_space;
	}
	else
	{
		result = text;
	}
	return result;
}

/** Process a normal (non-newline) character: track cursor position and advance the line width */
void TextBox::process_character(uint32_t i, uint32_t cursor_pos, LineInfo & info, Dim & line_width, const Size & char_size)
{
	// Save the end of current line
	info.line_end = i;
	
	if (cursor_pos != UINT32_MAX)
	{
		// If the cursor in on the current character
		if (i == cursor_pos)
		{
			// Save cursor position, adapt cursor size to font at cursor position
			m_cursor_pos.set_q6(line_width, m_lines_size.height_q6());
			m_cursor_size = char_size;
			m_cursor_line = m_lines.size();
		}
	}
	
	// Increase the line width with character width
	line_width += char_size.width_q6();
}

/** Finalize the current line when a newline character is found, and reset the running state for the next line */
void TextBox::finalize_line_at_newline(uint32_t i, uint32_t cursor_pos,
	LineInfo & info, Dim & line_width, Dim & max_line_height, Coord & max_baseline)
{
	// Set the size of line (use max line height for this line)
	info.size.set_q6(line_width, max_line_height);
	info.baseline_ref = max_baseline;

	if (cursor_pos != UINT32_MAX)
	{
		// If the cursor is at the end of line
		if (i == cursor_pos)
		{
			// Set cursor position, adapt cursor size to font at cursor position
			Size cursor_space = m_rich_text.font_at(i).char_size(' ');
			m_cursor_pos.set_q6(line_width, m_lines_size.height_q6());
			m_cursor_size = cursor_space;
			m_cursor_line = m_lines.size();
		}
	}

	// Save the end of current line
	info.line_end = i;

	// If the line width is greater than previously width found
	if (m_lines_size.width_q6() < line_width)
	{
		// Keep this width
		m_lines_size.width_q6(line_width);
	}

	// Save the y position of line
	info.position.y_q6(m_lines_size.height_q6());

	// Add the height of line in the line size (use max height for this line)
	m_lines_size.height_q6(m_lines_size.height_q6() + max_line_height);

	// Add this line sizes to the lines list
	m_lines.push_back(info);

	line_width = 0;
	max_line_height = 0;
	max_baseline = 0;

	// Clear line informations
	info.selection_end   = UINT32_MAX;
	info.selection_start = UINT32_MAX;
	info.line_start      = UINT32_MAX;
	info.line_end        = UINT32_MAX;
	info.size.set(0,0);
}

/** Finalize the trailing line(s) after the main character loop: a line ending exactly on a trailing
carriage return, and/or the last line when it has no terminating newline */
void TextBox::finalize_trailing_line(uint32_t i, uint32_t cursor_pos, uint32_t sel_start, uint32_t sel_end,
	const Size & space_size, LineInfo info, Dim line_width, Dim max_line_height, Coord max_baseline)
{
	// Handles the special case when the cursor is on the last line and the preceding character is a carriage return
	if (i == cursor_pos && info.line_start == UINT32_MAX && info.line_end == UINT32_MAX)
	{
		Size cursor_space = (i > 0) ? m_rich_text.font_at(i - 1).char_size(' ') : space_size;
		m_cursor_pos.set_q6(line_width, m_lines_size.height_q6());
		m_cursor_size = cursor_space;
		m_cursor_line = m_lines.size();
		info.line_end = i;
		info.line_start = i;
		info.position.y_q6(m_lines_size.height_q6());
		info.size.set_q6(line_width, max_line_height);
		info.baseline_ref = max_baseline;
		m_lines.push_back(info);
	}

	// If line width measured
	if (line_width > 0)
	{
		// Save the end of current line
		info.line_end = i;

		// If the line width is greater than previously width found
		if (m_lines_size.width_q6() < line_width)
		{
			// Keep this width
			m_lines_size.width_q6(line_width);
		}

		// Save the y position of line
		info.position.y_q6(m_lines_size.height_q6());

		// Add the height of line in the line size (use max height for this line)
		m_lines_size.height_q6(m_lines_size.height_q6() + max_line_height);

		if (sel_start != UINT32_MAX)
		{
			// If the current character is the end of selection
			if (i == sel_end && info.selection_start != UINT32_MAX)
			{
				info.selection_end = line_width;
			}
		}

		if (cursor_pos != UINT32_MAX)
		{
			// If the cursor is on the current character
			if (i == cursor_pos)
			{
				// Save cursor position, adapt cursor size to font at cursor position
				Size cursor_space = (i > 0) ? m_rich_text.font_at(i - 1).char_size(' ') : space_size;
				m_cursor_pos.set_q6(line_width, m_lines_size.height_q6() - cursor_space.height_q6());
				m_cursor_size = cursor_space;
				m_cursor_line = m_lines.size();
			}
		}

		// Set line size (use max height for this line)
		info.size.set_q6(line_width, max_line_height);
		info.baseline_ref = max_baseline;

		// Add the current line into the lines list
		m_lines.push_back(info);
	}
	else
	{
		// Save cursor position
		m_cursor_size = space_size;

		// Add the height of line in the line size
		m_lines_size.height_q6(m_lines_size.height_q6() + max_line_height);
	}
}

/** Move each line's x position and the cursor/selection according to the horizontal text alignment */
void TextBox::apply_alignment(const Area & text_area, Align text_align, uint32_t cursor_pos)
{
	Coord movex = 0;

	// If edit field is defined
	if (text_area.width_q6())
	{
		// If text align is center in edit field
		if ((text_align & Align::ALIGN_HORIZONTAL) == Align::CENTER)
		{
			movex = 0-(((Coord)m_lines_size.width_q6() - (Coord)text_area.width_q6())/2);
		}
		// If text align is right in edit field
		else if ((text_align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_RIGHT)
		{
			movex = 0-((Coord)m_lines_size.width_q6() - (Coord)text_area.width_q6());
		}
	}
	Coord deltax = 0;

	// Move lines according to alignement
	for (uint32_t i = 0; i < m_lines.size(); i++)
	{
		deltax = 0;

		// If text align is center
		if ((text_align & Align::ALIGN_HORIZONTAL) == Align::CENTER)
		{
			deltax = movex+(m_lines_size.width_q6() - m_lines[i].size.width_q6())/2;
		}
		// If text align is right
		else if ((text_align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_RIGHT)
		{
			deltax = movex+m_lines_size.width_q6() - m_lines[i].size.width_q6();
		}

		m_lines[i].position.x_q6(deltax);
		m_lines[i].selection_start += deltax;
		m_lines[i].selection_end   += deltax;

		if (cursor_pos != UINT32_MAX)
		{
			// If the line contains a cursor
			if (cursor_pos >= m_lines[i].line_start && cursor_pos <= m_lines[i].line_end)
			{
				m_cursor_pos.move_q6(deltax,0);
			}
		}
	}
}

/** Get the cursor position according to the click location */
uint32_t TextBox::cursor_position(const Point & click_location, const Area & text_area, const Point & text_shift, Font & font, const String & text, Align text_align)
{
	Point text_origin(text_area.position());
	text_origin.move(text_shift);
	Point current_line(text_origin);
	uint32_t line_detected = UINT32_MAX;
	uint32_t result = UINT32_MAX;
	Coord last_line = 0;

	// Search the line clicked
	for (uint32_t i = 0; i < m_lines.size(); i++)
	{
		if (click_location.y_q6() >= current_line.y_q6() && 
			click_location.y_q6() <= current_line.y_q6() + (Coord)m_lines[i].size.height_q6())
		{
			line_detected = i;
			break;
		}
		last_line = current_line.y_q6() + (Coord)m_lines[i].size.height_q6();
		current_line.move_q6(0, m_lines[i].size.height_q6());
	}

	if (line_detected == UINT32_MAX && m_lines.size() > 0)
	{
		if (click_location.y_q6() < current_line.y_q6())
		{
			line_detected = 0;
		}
		else if (click_location.y_q6() > last_line)
		{
			line_detected = m_lines.size() -1;
		}
	}

	if (line_detected != UINT32_MAX)
	{
		Point line_position;

		line_position.move(text_area.position());
		line_position.move(text_shift);
		line_position.move(m_lines[line_detected].position);

		uint32_t char_start = m_lines[line_detected].line_start;
		uint32_t char_end   = m_lines[line_detected].line_end;

		// If click is before the text
		if (click_location.x_q6() < line_position.x_q6())
		{
			// Cursor is on the start of line
			result = m_lines[line_detected].line_start;
		}
		// If click is after the text
		else if (click_location.x_q6() > (line_position.x_q6() + (Coord)m_lines[line_detected].size.width_q6()))
		{
			// Cursor is on the end of line
			result = m_lines[line_detected].line_end;
		}
		else
		{
			Point coord_char;
			const String & clean = m_rich_text.clean_text();

			// Search in line where is the cursor position
			for(uint32_t i = char_start ; i < char_end; i++)
			{
				// Use per-character font size from rich text
				Size char_size = m_rich_text.char_size_at(i);
				if (i < m_character_widths.size())
				{
					char_size.width_q6(m_character_widths[i]);
				}

				// If cursor position found
				if (click_location.x_q6() >= (line_position.x_q6() + coord_char.x_q6()) &&
					click_location.x_q6() <= (line_position.x_q6() + coord_char.x_q6() + (Coord)char_size.width_q6()))
				{
					result = i;
					// If the click past the half of char
					if (click_location.x_q6() >= (line_position.x_q6() + coord_char.x_q6() + ((Coord)char_size.width_q6()/2)))
					{
						// If not the last character
						if (i < char_end)
						{
							// Select the next character
							result = i+1;
						}
					}
					break;
				}
				coord_char.move_q6(char_size.width_q6(),0);
			}
		}
	}
	return result;
}

/** Moves the text to make the area containing the cursor visible. */
void TextBox::text_shift(Point & cursor_shift, const Area & text_area, bool insertion, bool cursor_visible)
{
	Area cursor_clip(m_cursor_pos,m_cursor_size);
	if (cursor_visible == false)
	{
		// Hidden cursor: only keep the character under it in view, never the blank space after the end of line
		Dim available_width = 0;
		if (m_cursor_line < m_lines.size())
		{
			Coord end_of_line = m_lines[m_cursor_line].position.x_q6() + (Coord)m_lines[m_cursor_line].size.width_q6();
			if (end_of_line > m_cursor_pos.x_q6())
			{
				available_width = (Dim)(end_of_line - m_cursor_pos.x_q6());
			}
		}
		if (available_width < cursor_clip.size().width_q6())
		{
			cursor_clip.size().width_q6(available_width);
		}
	}
	else if (insertion)
	{
		cursor_clip.size().width_q6(INSERTION_CURSOR_WIDTH << 6);
	}
	cursor_clip.move(text_area.position());

	Coord movex = horizontal_shift(cursor_clip, cursor_shift, text_area);
	Coord movey = vertical_shift(cursor_clip, cursor_shift, text_area);

	// If text must be moved
	if (movex != 0 || movey != 0)
	{
		cursor_shift.move(movex, movey);
	}
}

/** Moves the text to make the area containing the cursor visible. */
Coord TextBox::vertical_shift(Area & cursor_clip, Point & cursor_shift, const Area & text_area)
{
	Coord movey = 0;

	// If cursor is before text edit field in y
	if (cursor_clip.position().y() + cursor_shift.y() < text_area.position().y())
	{
		movey = text_area.position().y() - (cursor_clip.position().y() + cursor_shift.y());

		// If the height of edit field is smaller than cursor height
		if (text_area.size().height() < cursor_clip.size().height())
		{
			movey -= (cursor_clip.size().height() - text_area.size().height())/2;
		}
	}
	// If cursor is after text edit field in y
	else if (cursor_clip.position().y() + cursor_shift.y() + cursor_clip.size().height() > text_area.position().y() + text_area.size().height())
	{
		movey -= (cursor_clip.position().y() + cursor_shift.y() + cursor_clip.size().height()) - (text_area.position().y() + text_area.size().height());

		if ((text_area.position().y() - (cursor_clip.position().y() + cursor_shift.y())) == 0)
		{
			if (movey == 1 || movey == -1)
			{
				// Avoid text jittering during mouse selection
				movey = 0;
			} 
		}

		// If the height of edit field is smaller than cursor height
		if (text_area.size().height() < cursor_clip.size().height())
		{
			movey += (cursor_clip.size().height() - text_area.size().height())/2;
		}
	}
	return movey;
}

/** Moves the text to make the area containing the cursor visible. */
Coord TextBox::horizontal_shift(Area & cursor_clip, Point & cursor_shift, const Area & text_area)
{
	Coord movex = 0;
	if (m_cursor_line < m_lines.size())
	{
		Coord start_of_line   = m_lines[m_cursor_line].position.x();
		Coord end_of_line     = ((Coord)m_lines[m_cursor_line].size.width()) + start_of_line;
		Coord dist_from_end   = end_of_line - m_cursor_pos.x();
		Coord dist_from_start = m_cursor_pos.x() - start_of_line;

		// If cursor is before text edit field in x
		if (cursor_clip.position().x() + cursor_shift.x() < text_area.position().x())
		{
			if (dist_from_start > (Coord)(text_area.size().width()/4))
			{
				// Move the text to see the cursor
				movex = text_area.position().x() - (cursor_clip.position().x() + cursor_shift.x());

				// Add offset in move
				movex += text_area.size().width ()/4;
			}
			else
			{
				// Remove the cursor offset to go to the start of field
				cursor_shift.x(0-m_lines[m_cursor_line].position.x());
				movex = 0;
			}
		}
		// If cursor is after text edit field in x
		else if (cursor_clip.position().x() + cursor_shift.x() + cursor_clip.size().width() > text_area.position().x() + text_area.size().width ())
		{
			// Move the text to see the cursor
			movex -= (cursor_clip.position().x() + cursor_shift.x() + cursor_clip.size().width ()) - (text_area.position().x() + text_area.size().width ());

			// If the cursor is far from the end of the edited line
			if (dist_from_end > (Coord)(text_area.size().width()/4))
			{
				// Add offset in move
				movex -= text_area.size().width ()/4;
			}
			else
			{
				movex -= dist_from_end;
			}
		}
	}
	else
	{
		cursor_shift.set(0,0);
	}
	return movex;
}

/** Get the size of the TextBox content.
@return Size object representing the content size of the TextBox */
Size TextBox::content_size()
{
	return m_lines_size;
}

/** Paint the text lines */
void TextBox::paint(Font& font,
	const String& text, const Point& position, const Point& center,
	const Margin& margin, Coord angle, uint32_t text_color)
{
	Point cursor_shift;
	paint(cursor_shift, font,
		text, position, center, margin, angle, text_color,
		0, 0, true);
}

void TextBox::paint(Font& font, const String& text, const Point& position, const Area& area, uint32_t text_color)
{
	Point shift;
	paint(shift, font, text, position, area, text_color, 0, 0, true);
}


void TextBox::paint(const Point & cursor_shift, Font & font, 
	const String & text, const Point & position, const Area & area, uint32_t text_color, 
	uint32_t cursor_color, uint32_t select_color, bool insertion)
{
	Point  center;
	Margin  margin;
	Exporter * exporter = UIManager::exporter();

	if (exporter)
	{
		exporter->open_group(area.position(), area.size());
	}

	paint(cursor_shift, font, text, position, center, margin, 0, text_color, cursor_color, select_color, insertion);

	if (exporter)
	{
		exporter->close_group();
	}
}

void TextBox::paint(const Point & cursor_shift, Font & font, const String & text, 
			const Point & position, const Point & center, const Margin & margin,
			Coord angle, uint32_t text_color, uint32_t cursor_color, uint32_t select_color, bool insertion)
{
	Point line_center(center);
	Dim accumulated_height = 0;

	// Parse all character to search new lines
	for (uint32_t i = 0; i < m_lines.size(); i++)
	{
		const LineInfo & line = m_lines[i];

		// Display selection
		if (line.selection_start != line.selection_end && select_color != 0)
		{
			paint_selection(line, position, cursor_shift, accumulated_height, line_center, angle, select_color);
		}

		// Display text line segment by segment (each segment has the same font and color)
		paint_line_segments(line, position, cursor_shift, accumulated_height, line_center, margin, angle, text_color);

		// If the current line has a cursor
		if (i == m_cursor_line && cursor_color != 0)
		{
			if (m_cursor_size.width_q6() > 0 && m_cursor_size.height_q6() > 0)
			{
				paint_cursor(line, position, cursor_shift, accumulated_height, line_center, angle, cursor_color, insertion);
			}
		}

		// Move rotation center to the next line (use actual line height)
		accumulated_height += line.size.height_q6();
		line_center.y_q6(line_center.y_q6() - line.size.height_q6());
	}
}

/** Paint the selection background rectangle for a single line, if it has a selection */
void TextBox::paint_selection(const LineInfo & line, const Point & position, const Point & cursor_shift,
	Dim accumulated_height, const Point & line_center, Coord angle, uint32_t select_color)
{
	Point shift;

	// Compute selection position according to the line and center
	Point select_pos;
		select_pos = position;
		select_pos.move(cursor_shift);
		select_pos.move_q6(0, line.position.y_q6());
		select_pos.move_q6(0,0-accumulated_height);

	// Compute the center
	Point select_center(line_center);
		select_center.move_q6(0-line.selection_start,0);

	// Draw rectangle
	Rect rect(0);
		rect.size_q6((line.selection_end-line.selection_start), line.size.height_q6());
		rect.position(select_pos);
		rect.center(select_center);
		rect.thickness_q6(0);
		rect.radius_q6(0);
		rect.angle((angle>>6) + (90<<6));
		rect.color(select_color);
		rect.paint(shift);
}

/** Paint a single line's text, segment by segment (each segment shares the same font and color) */
void TextBox::paint_line_segments(const LineInfo & line, const Point & position, const Point & cursor_shift,
	Dim accumulated_height, const Point & line_center, const Margin & margin, Coord angle, uint32_t text_color)
{
	const String & clean = m_rich_text.clean_text();
	uint32_t seg_start = line.line_start;
	uint32_t line_end = line.line_end;

	// Compute base position for this line
	Point line_base(position);
		line_base.move(cursor_shift);
		line_base.move(line.position);
		line_base.move_q6(0,0-accumulated_height);

	Point seg_offset;
	Coord seg_x = 0;
	Point seg_line_center(line_center);

	// The trailing line end may also represent the cursor position after the final character.
	while (seg_start <= line_end && seg_start < clean.count())
	{
		if (seg_start < clean.count() && clean.get(seg_start) == L'\v')
		{
			if (seg_start < m_character_widths.size())
			{
				seg_x += m_character_widths[seg_start];
			}
			seg_start++;
			continue;
		}

		const TextSpan & span = m_rich_text.span_at(seg_start);

		uint32_t seg_end = line_end;
		if (span.end != UINT32_MAX && span.end - 1 < seg_end)
		{
			seg_end = span.end - 1;
		}

		if (seg_end < seg_start)
		{
			seg_end = seg_start;
		}
		if (span.image == 0)
		{
			for (uint32_t i = seg_start; i <= seg_end && i < clean.count(); i++)
			{
				if (clean.get(i) == L'\v')
				{
					seg_end = i - 1;
					break;
				}
			}
		}

		if (span.image != 0)
		{
			paint_image_segment(seg_start, span, line_base, seg_x, seg_line_center, line, angle, text_color);
		}
		else
		{
			paint_text_segment(clean, seg_start, seg_end, line_base, seg_x,	seg_line_center, line, margin, angle, text_color);
		}

		seg_start = seg_end + 1;
	}
}

/** Paint a text segment and advance the horizontal position */
void TextBox::paint_text_segment(const String & clean, uint32_t seg_start, uint32_t seg_end,
	const Point & line_base, Coord & seg_x, const Point & line_center,
	const LineInfo & line, const Margin & margin, Coord angle, uint32_t text_color)
{
	Font & seg_font = m_rich_text.font_at(seg_start);
	uint32_t seg_color = m_rich_text.color_at(seg_start);
	if (seg_color == 0)
	{
		seg_color = text_color;
	}

	String seg_text;
	clean.slice(seg_start, seg_end + 1, seg_text);

	Point seg_pos(line_base);

	// Align this segment's baseline to the line's maximum baseline.
	Coord baseline_offset = line.baseline_ref - seg_font.baseline_q6();

	Point seg_center(line_center);
	seg_center.x_q6(seg_center.x_q6() - seg_x);
	seg_center.y_q6(seg_center.y_q6() - baseline_offset);

	seg_font.draw(seg_text, seg_pos, seg_center, margin, angle, seg_color);

	// Advance using the extracted text to avoid rescanning clean after slice().
	uint32_t seg_char_count = seg_text.count();
	for (uint32_t k = 0; k < seg_char_count; k++)
	{
		uint32_t clean_index = seg_start + k;
		if (clean_index < m_character_widths.size())
		{
			seg_x += m_character_widths[clean_index];
		}
	}
}

/** Paint an inline image segment and advance the horizontal position */
void TextBox::paint_image_segment(uint32_t seg_start,
	const TextSpan & span, const Point & line_base, Coord & seg_x, const Point & line_center,
	const LineInfo & line, Coord angle, uint32_t text_color)
{
	Point seg_pos(line_base);

	Dim zoom = span.image->fit_zoom_q6(span.image->image_size());
	Size image_size = span.image->content_size(zoom);

	uint32_t color = span.image->image_color();

	// If not color defined in image
	if (color == 0)
	{
		// Get the text color
		color = text_color;
	}

	// Place the image bottom at its computed line offset.
	Point seg_center(line_center);
		seg_center.x_q6(seg_center.x_q6() - seg_x);
		seg_center.y_q6(seg_center.y_q6() - (line.baseline_ref + span.image_baseline_offset - (Coord)image_size.height_q6()));

	Point no_shift;
	span.image->paint(seg_pos, no_shift, seg_center, angle, zoom, color, 0, span.image_center_content);
	seg_x += image_size.width_q6();
}

/** Paint the text cursor rectangle if it is located on this line */
void TextBox::paint_cursor(const LineInfo & line, const Point & position, const Point & cursor_shift,
	Dim accumulated_height, const Point & line_center, Coord angle, uint32_t cursor_color, bool insertion)
{
	Point shift;

	// Compute cursor position according to the line and center
	Point cursor_pos;
		cursor_pos = position;
		cursor_pos.move(cursor_shift);
		cursor_pos.move_q6(0, line.position.y_q6());
		cursor_pos.move_q6(0,0-accumulated_height);

	// Compute the center
	Point cursor_center(line_center);
	cursor_center.move_q6(0-m_cursor_pos.x_q6(),0);

	// Draw cursor
	Rect rect(0);
		if (insertion)
		{
			rect.size_q6(INSERTION_CURSOR_WIDTH << 6, m_cursor_size.height_q6());
			cursor_center.move(1,0);
		}
		else
		{
			cursor_center.move_q6(0, 0-(m_cursor_size.height_q6()-(3<<6)));
			rect.size_q6(m_cursor_size.width_q6(), 3<<6);
		}

		rect.position(cursor_pos);
		rect.center(cursor_center);
		rect.thickness_q6(0);
		rect.radius_q6(0);
		rect.angle((angle>>6) + (90<<6));
		rect.color(cursor_color);
		rect.paint(shift);
}



