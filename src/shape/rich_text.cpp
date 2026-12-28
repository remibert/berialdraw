#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Release inline images owned by the spans */
RichText::~RichText()
{
	clear_spans();
}

/** Parse a raw text string with inline formatting tags */
void RichText::parse(const String & raw_text, Font & default_font, uint32_t default_color,
	bool parse_tags, const Size * path_size_override)
{
	m_clean_text = "";
	clear_spans();
	m_raw_to_clean.clear();
	m_clean_to_raw.clear();
	m_default_font = &default_font;
	m_default_color = default_color;
	m_font_ptrs_count = 0;
	m_span_cache_index = 0;
	// Safety check: ensure default_font is valid
	if (m_default_font != 0)
	{
		uint32_t raw_count = raw_text.count();
		uint32_t clean_index = 0;
		uint32_t i = 0;
		String tag_content;

		TextSpan span;
		init_default_span(span, 0, default_font, default_color);
		m_raw_to_clean.reserve(raw_count);

		while (i < raw_count)
		{
			wchar_t ch = raw_text.get(i);

			// Parse formatting tags
			if (parse_tags && ch == L'$' && i + 1 < raw_count)
			{
				wchar_t next = raw_text.get(i + 1);

				if (next == L'<')
				{
					// Find the closing tag delimiter
					int32_t pattern_pos = raw_text.search_pattern(tag_content, "$<", ">", i);

					if (pattern_pos == (int32_t)i)
					{
						uint32_t pattern_len = 2 + tag_content.count() + 1;
						for (uint32_t j = 0; j < pattern_len; j++)
						{
							m_raw_to_clean.push_back(clean_index);
						}
						i += pattern_len;

						close_span(span, clean_index);
						TextSpan new_span;
						new_span.start = clean_index;
						parse_tag(tag_content, default_font, default_color, new_span, path_size_override);

						// If an image is in rich text
						if (new_span.image != 0)
						{
							// Insert the image as a single placeholder character
							new_span.end = clean_index + 1;
							m_spans.push_back(new_span);
							m_clean_to_raw.push_back(i - pattern_len);
							m_clean_text.write_char(0xFFFC);
							clean_index++;
							span.start = clean_index;
							span.end = UINT32_MAX;
						}
						else
						{
							span = new_span;
						}
						continue;
					}
				}
				else if (next == L'$')
				{
					// Reset to the default style
					m_raw_to_clean.push_back(clean_index);
					i += 2;

					close_span(span, clean_index);
					init_default_span(span, clean_index, default_font, default_color);
					continue;
				}
			}

			// Copy a regular character and record its indices
			m_raw_to_clean.push_back(clean_index);
			m_clean_to_raw.push_back(i);
			m_clean_text.write_char(ch);
			clean_index++;
			i++;

			// Split spans at line breaks so each span has one line's metrics
			if (ch == L'\n')
			{
				TextSpan next_span = span;
				close_span(span, clean_index);
				next_span.start = clean_index;
				next_span.end = UINT32_MAX;
				next_span.image = 0;
				span = next_span;
			}
		}

		close_span(span, clean_index);

		// Ensure there's always at least one span with a valid font
		if (m_spans.size() == 0)
		{
			TextSpan default_span;
			init_default_span(default_span, 0, default_font, default_color);
			default_span.end = clean_index;
			m_spans.push_back(default_span);
		}

		// Add a final mapping entry for end-of-text
		m_clean_to_raw.push_back(raw_count);

		calculate_line_heights();
	}
}

/** Delete span-owned images and clear the span list */
void RichText::clear_spans()
{
	for (uint32_t i = 0; i < m_spans.size(); i++)
	{
		if (m_spans[i].image != 0)
		{
			delete m_spans[i].image;
			m_spans[i].image = 0;
		}
	}
	m_spans.clear();
}

/** Compute each line's height, baseline, and inline-image offsets */
void RichText::calculate_line_heights()
{
	uint32_t line_start = 0;
	uint32_t text_count = m_clean_text.count();

	while (line_start < text_count)
	{
		uint32_t line_end = line_start;
		int64_t text_ascent = 0;
		int64_t text_descent = 0;

		// Find the line boundary and maximum text ascent and descent
		while (line_end < text_count)
		{
			uint32_t span_index = span_index_at(line_end);
			if (span_index != UINT32_MAX && m_spans[span_index].image == 0)
			{
				const TextSpan & span = m_spans[span_index];
				int64_t ascent = span.baseline;
				int64_t descent = span.height > (Dim)ascent ? span.height - ascent : 0;
				if (ascent > text_ascent)
				{
					text_ascent = ascent;
				}
				if (descent > text_descent)
				{
					text_descent = descent;
				}
			}

			bool is_newline = m_clean_text.get(line_end) == L'\n';
			line_end++;
			if (is_newline)
			{
				break;
			}
		}

		// Use the default font metrics for lines containing only images
		if (text_ascent == 0 && m_default_font != 0)
		{
			text_ascent = m_default_font->baseline_q6();
			Dim default_height = m_default_font->real_size().height_q6();
			text_descent = default_height > (Dim)text_ascent ? default_height - (Dim)text_ascent : 0;
		}

		int64_t min_y = -text_ascent;
		int64_t max_y = text_descent;

		// Include each image according to its requested vertical alignment
		for (uint32_t i = 0; i < m_spans.size(); i++)
		{
			TextSpan & span = m_spans[i];
			if (span.start >= line_end || span.end <= line_start || span.image == 0)
			{
				continue;
			}

			int64_t image_height = span.image->image_size().height_q6();
			int64_t image_bottom = 0;
			if (span.image_center)
			{
				image_bottom = (text_descent - text_ascent + image_height) / 2;
			}
			int64_t image_top = image_bottom - image_height;
			if (image_top < min_y)
			{
				min_y = image_top;
			}
			if (image_bottom > max_y)
			{
				max_y = image_bottom;
			}
			span.image_baseline_offset = (Coord)image_bottom;
		}

		Dim line_height = (Dim)(max_y - min_y);
		Coord line_baseline = (Coord)(-min_y);

		// Store the computed line metrics on every span in the line
		for (uint32_t i = 0; i < m_spans.size(); i++)
		{
			TextSpan & span = m_spans[i];
			if (span.start < line_end && span.end > line_start)
			{
				span.line_height = line_height;
				span.baseline = line_baseline;
			}
		}

		line_start = line_end;
	}
}

/** Initialize a text span with default values */
void RichText::init_default_span(TextSpan & span, uint32_t start, Font & font, uint32_t color)
{
	span.start = start;
	span.end = UINT32_MAX;
	span.font = &font;
	span.color = color;
	span.color_set = false;
	span.height = font.real_size().height_q6();
	span.baseline = font.baseline_q6();
	span.image = 0;
	span.image_center = false;
	span.image_center_content = false;
	span.image_baseline_offset = 0;
}

/** Close the current span and add it to the list if it has content */
void RichText::close_span(TextSpan & span, uint32_t clean_index)
{
	if (clean_index > span.start)
	{
		span.end = clean_index;
		m_spans.push_back(span);
	}
}

/** Get the clean text (without formatting tags) */
const String & RichText::clean_text() const
{
	return m_clean_text;
}

/** Get the font to use at a given clean text index */
Font & RichText::font_at(uint32_t clean_index) const
{
	Font * result = 0;
	uint32_t idx = span_index_at(clean_index);
	if (idx != UINT32_MAX && m_spans[idx].font != 0)
	{
		result = m_spans[idx].font;
	}
	else if (m_spans.size() > 0 && m_spans[0].font != 0)
	{
		result = m_spans[0].font;
	}
	else
	{
		// Should never reach here if parse() was called properly
		// All spans are initialized with a valid font
		assert(false && "RichText::font_at() - no valid font available");
		
		// This is unreachable, but needed for compiler
		static Font * fallback = 0;
		result = fallback;
	}
	return *result;
}

/** Get the full span (font, color, line height, baseline) at a given clean text index in a single lookup */
const TextSpan & RichText::span_at(uint32_t clean_index) const
{
	static const TextSpan fallback;
	const TextSpan * result = &fallback;
	uint32_t idx = span_index_at(clean_index);
	if (idx != UINT32_MAX)
	{
		// Vector::operator[] returns by value on a const vector, use data() to get a real reference
		result = &m_spans.data()[idx];
	}
	return *result;
}

/** Get the color to use at a given clean text index */
uint32_t RichText::color_at(uint32_t clean_index) const
{
	uint32_t idx = span_index_at(clean_index);
	if (idx != UINT32_MAX && m_spans[idx].color_set)
	{
		return m_spans[idx].color;
	}
	return m_default_color;
}

/** Get the character size at a given clean text index */
Size RichText::char_size_at(uint32_t clean_index) const
{
	Font & font = font_at(clean_index);
	Size result = font.real_size();
	
	// Bounds check on clean text
	if (clean_index < m_clean_text.count())
	{
		wchar_t ch = m_clean_text.get(clean_index);
		result = font.char_size(ch);
	}
	return result;
}

/** Get the line height for the font at a given clean text index */
Dim RichText::line_height_at(uint32_t clean_index) const
{
	// Use the span's cached line height directly, avoids resolving the font just to read its size
	return span_at(clean_index).height;
}

/** Get the baseline for the font at a given clean text index */
Coord RichText::baseline_at(uint32_t clean_index) const
{
	Coord result = 0;
	uint32_t idx = span_index_at(clean_index);
	if (idx != UINT32_MAX)
	{
		result = m_spans[idx].baseline;
	}
	return result;
}

/** Check if the text contains any rich formatting */
bool RichText::has_spans() const
{
	bool result = false;
	
	// Has spans if there are multiple spans, or a single span with custom font/color
	if (m_spans.size() > 1)
	{
		result = true;
	}
	else if (m_spans.size() == 1)
	{
		if (m_spans[0].font != 0 || m_spans[0].color_set)
		{
			result = true;
		}
	}
	return result;
}

/** Convert a raw text index to a clean text index */
uint32_t RichText::raw_to_clean(uint32_t raw_index) const
{
	uint32_t result = 0;
	if (raw_index < m_raw_to_clean.size())
	{
		result = m_raw_to_clean[raw_index];
	}
	else if (m_raw_to_clean.size() > 0)
	{
		result = m_clean_text.count();
	}
	return result;
}

/** Convert a clean text index to a raw text index */
uint32_t RichText::clean_to_raw(uint32_t clean_index) const
{
	uint32_t result = 0;
	if (clean_index < m_clean_to_raw.size())
	{
		result = m_clean_to_raw[clean_index];
	}
	else if (m_clean_to_raw.size() > 0)
	{
		result = m_clean_to_raw[m_clean_to_raw.size() - 1];
	}
	return result;
}

/** Find the span index that contains the given clean text index */
uint32_t RichText::span_index_at(uint32_t clean_index) const
{
	uint32_t result = UINT32_MAX;

	// Resume from the last resolved span instead of rescanning from the start, as long as
	// we are moving forward: parse() and paint() both walk the text with increasing indices
	uint32_t start = 0;
	if (m_span_cache_index < m_spans.size() && clean_index >= m_spans[m_span_cache_index].start)
	{
		start = m_span_cache_index;
	}

	for (uint32_t i = start; i < m_spans.size(); i++)
	{
		if (clean_index >= m_spans[i].start && clean_index < m_spans[i].end)
		{
			result = i;
			break;
		}
	}
	
	// If no exact match found, return the last span as fallback
	// (handles boundary cases where spans are adjacent but don't overlap)
	if (result == UINT32_MAX && m_spans.size() > 0)
	{
		result = m_spans.size() - 1;
	}

	if (result != UINT32_MAX)
	{
		m_span_cache_index = result;
	}
	
	return result;
}

/** Parse a JSON formatting tag using TextStyle and create a font span */
void RichText::parse_tag(const String & tag_content, Font & default_font, 
	uint32_t default_color, TextSpan & span, const Size * path_size_override)
{
	init_default_span(span, span.start, default_font, default_color);

	bool valid_json = false;
	String json_str;
	json_str.print("{%s}", tag_content.c_str());

	Json json;
	try
	{
		json.unserialize(json_str.c_str());
		valid_json = true;
	}
	catch (JsonUnserializeError &)
	{
		bd_printf_release("Unable to decode the rich text\n");
		valid_json = false;
	}

	if (valid_json)
	{
		JsonIterator it(json);

		if (it.exists(StyleNames::TEXT_SKETCH) || it.exists(StyleNames::TEXT_PATH))
		{
			parse_image_tag(json, it, span, path_size_override);
		}
		else if (it.exists(StyleNames::TEXT_FONT_FAMILY) || it.exists(StyleNames::TEXT_FONT_SIZE) || 
			it.exists(StyleNames::TEXT_COLOR))
		{
			parse_style_tag(it, default_font, default_color, span);
		}

		// Update line_height and baseline from resolved font
		if (span.font != 0)
		{
			span.height = span.font->real_size().height_q6();
			span.baseline = span.font->baseline_q6();
		}

	}
}

/** Load an inline sketch or vector path from a formatting tag */
void RichText::parse_image_tag(Json & json, JsonIterator & it, TextSpan & span,
	const Size * path_size_override)
{
	String align = it[StyleNames::COMMON_ALIGN] | "bottom";
	span.image_center = align == "center";
	span.image_center_content = span.image_center && it.exists(StyleNames::TEXT_PATH);
	span.image = new VectorImage(0);
	if (span.image != 0)
	{
		bool loaded = false;
		if (it.exists(StyleNames::TEXT_PATH))
		{
			String path = json[StyleNames::TEXT_PATH];
			if (path.size() > 0)
			{
				span.image->resolution(24, 24);
				span.image->add_path((uint32_t)Color::BLACK, path);
				loaded = true;
			}
		}
		else
		{
			String filename = json[StyleNames::TEXT_SKETCH];
			span.image->filename(filename);
			loaded = span.image->load();
		}

		if (loaded)
		{
			Size image_size = span.image->image_size();
			image_size.unserialize(StyleNames::COMMON_SIZE, it);
			if (it.exists(StyleNames::TEXT_PATH) && path_size_override != 0)
			{
				image_size = *path_size_override;
			}
			span.image->image_size(image_size);
			span.image->image_color((uint32_t)(it[StyleNames::COMMON_COLOR] | (int)Color::TRANSPARENT));
		}
		else
		{
			delete span.image;
			span.image = 0;
		}
	}
}

/** Apply font and color properties from a formatting tag */
void RichText::parse_style_tag(JsonIterator & it, Font & default_font, uint32_t default_color, TextSpan & span)
{
	TextStyle style;
	style.font_size(default_font.pixel_size());
	style.text_color(default_color);
	style.unserialize(it);
	style.select_font();

	if (it.exists(StyleNames::TEXT_COLOR))
	{
		span.color = style.text_color();
		span.color_set = true;
	}

	if (it.exists(StyleNames::TEXT_FONT_FAMILY) || it.exists(StyleNames::TEXT_FONT_SIZE))
	{
		Fonts * fonts = UIManager::fonts();
		if (fonts != 0)
		{
			FontPtr font_ptr = fonts->select(style.font_familly(), style.font_size());
			if (font_ptr.get() != 0)
			{
				if (m_font_ptrs_count < 16)
				{
					m_font_ptrs[m_font_ptrs_count] = font_ptr;
					m_font_ptrs_count++;
				}
				span.font = font_ptr.get();
			}
		}
	}
}
