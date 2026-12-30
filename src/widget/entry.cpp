#include "berialdraw_imp.hpp"

using namespace berialdraw;


/** Init the content of the entry */
Entry::Entry(String * str, Widget * widget) : m_input(str), m_widget(widget)
{
	m_selection_start = 0;
	if (m_input)
	{
		m_selection_end = m_input->count();
	}
	else
	{
		m_selection_end = 0;
	}
	m_cursor_position = 0;
	m_entry_align = Align::ALIGN_LEFT;
	m_typing_mode = (unsigned int)TypingMode::INSERTION;
}

// Copy contructor
Entry::Entry(const Entry & other, String * inp)
{
	m_input = inp;
	if (m_input)
	{
		*m_input = *other.m_input;
	}
	m_selection_start = other.m_selection_start;
	m_selection_end   = other.m_selection_end;
	m_cursor_position = other.m_cursor_position;
	m_entry_align     = other.m_entry_align;
	m_typing_mode     = other.m_typing_mode;
	m_max_length      = other.m_max_length;
}

/** Copy assignment operator */
Entry& Entry::operator=(const Entry& other)
{
	if (this != &other)
	{
		m_selection_start = other.m_selection_start;
		m_selection_end   = other.m_selection_end;
		m_cursor_position = other.m_cursor_position;
		m_entry_align     = other.m_entry_align;
		m_typing_mode     = other.m_typing_mode;
		m_max_length      = other.m_max_length;
		m_input          = other.m_input;
	}
	return *this;
}

// Set the maximum number of wide characters accepted by the entry.
void Entry::max_length(uint32_t length)
{
	m_max_length = length;
}

// Return the maximum number of wide characters accepted by the entry.
uint32_t Entry::max_length() const
{
	return m_max_length;
}

/** Deinit the content of the entry */
Entry::~Entry()
{
	delete m_mask;
}

/** Update entry */
void Entry::force_update()
{
	if (m_widget)
	{
		UIManager::invalidator()->dirty(m_widget, Invalidator::REDRAW);
	}
}


/** Keep the cursor and selection within the input text */
void Entry::update_positions()
{
	if (m_input)
	{
		uint32_t count = m_input->count();
		if (m_cursor_position > count)
		{
			m_cursor_position = count;
		}
		if (m_selection_start > count)
		{
			m_selection_start = count;
		}
		if (m_selection_end > count)
		{
			m_selection_end = count;
		}
	}
}


/** Insert or replace a char in the entry at the cursor position 
@param character character to add in the input */
void Entry::append_key(wchar_t character)
{
	if (m_input && (TypingMode)m_typing_mode != TypingMode::READ_ONLY)
	{
		bool selected = (m_selection_start != m_selection_end);
		erase_text_selected();
		if (character && m_input->count() < m_max_length)
		{
			if ((TypingMode)m_typing_mode == TypingMode::INSERTION)
			{
				m_input->insert(character, m_cursor_position);
			}
			else
			{
				if (m_cursor_position == m_input->count() || selected)
				{
					m_input->insert(character, m_cursor_position);
				}
				else
				{
					m_input->replace(character, m_cursor_position);
				}
			}
			m_cursor_position++;
			m_selection_end = m_selection_start = m_cursor_position;
		}
		force_update();
	}
}

/** Delete a char a the cursor position
@return true if the new character is accepted */
void Entry::backspace_key()
{
	if (m_input && (TypingMode)m_typing_mode != TypingMode::READ_ONLY)
	{
		// If nothing selected
		if (m_selection_start == m_selection_end)
		{
			// If position is not the start of entry
			if (m_cursor_position > 0)
			{
				// Remove character before the position
				m_input->remove(m_cursor_position - 1);

				// Move the cursor
				m_cursor_position--;
			}
		}
		else
		{
			// Erase selection
			erase_text_selected();
		}

		// Set the selection at the current position of the cursor
		m_selection_start = m_selection_end = m_cursor_position;
	}
}

/** Delete a character at the cursor position */
void Entry::delete_key()
{
	if (m_input && (TypingMode)m_typing_mode != TypingMode::READ_ONLY)
	{
		// If nothing selected
		if (m_selection_start == m_selection_end)
		{
			// If the position is correct
			if (m_cursor_position < (int)m_input->count())
			{
				// Remove the character at the position
				m_input->remove(m_cursor_position);
			}
		}
		else
		{
			// Erase selection
			erase_text_selected();
		}

		// Set the selection at the current position of the cursor
		m_selection_start = m_selection_end = m_cursor_position;
	}
}

/** Position of the cursor in line and column */
void Entry::line_column(uint32_t & line, uint32_t & column)
{
	if (m_input)
	{
		uint32_t count = m_input->count();
		line = 0;
		column = 0;
		wchar_t character;
		for (uint32_t i = 0; i < count && i < m_cursor_position; i++)
		{
			character = m_input->get(i);
			if (character == '\n')
			{
				line ++;
				column = 0;
			}
			else
			{
				column ++;
			}
		}
		force_update();
	}
}

/** Move the position of the cursor in line and column */
void Entry::move_cursor(uint32_t line, uint32_t column, bool selected)
{
	if (m_input)
	{
		uint32_t count = m_input->count();
		uint32_t new_line = 0;
		uint32_t new_column = 0;
		wchar_t character;
		uint32_t new_position = 0;
		bool found = false;
		for (new_position = 0; new_position < count; new_position++)
		{
			character = m_input->get(new_position);
			if (character == '\n')
			{
				if (line == new_line)
				{
					found = true;
					break;
				}
				new_line ++;
				new_column = 0;
			}
			else
			{
				if (new_line == line && new_column == column)
				{
					found = true;
					break;
				}
				new_column ++;
			}
		}
		if (found == false)
		{
			if (new_line == line)
			{
				found = true;
				new_position = count;
			}
		}
	
		if (found)
		{
			if (selected)
			{
				if (new_position < m_cursor_position)
				{
					if (m_selection_start == m_cursor_position)
					{
						m_selection_start = new_position;
					}
					else
					{
						m_selection_end = new_position;
					}
				}
				else
				{
					if (m_selection_end == m_cursor_position)
					{
						m_selection_end = new_position;
					}
					else
					{
						m_selection_start = new_position;
					}
				}
				if (m_selection_start > m_selection_end)
				{
					uint32_t tmp = m_selection_start;
					m_selection_start = m_selection_end;
					m_selection_end = tmp;
				}
			}
			else
			{
				m_selection_start = m_selection_end = new_position;
			}
			m_cursor_position = new_position;
		}
		force_update();
	}
}

/** Return the count of wide character detected in selected line */
uint32_t Entry::line_length(uint32_t line)
{
	uint32_t result = 0;
	if (m_input)
	{
		uint32_t column = 0;
		uint32_t max = m_input->count();
		column = 0;

		uint32_t current_line = 0;
		bool found = false;
		for (uint32_t i = 0; i < max; i++)
		{
			wchar_t character = m_input->get(i);
			if (character == '\n')
			{
				if (current_line == line)
				{
					result = column;
					column = 0;
					break;
				}
				current_line ++;
				column = 0;
			}
			else
			{
				column ++;
			}
		}

		result += column;
	}
	return result;
}

/** Move the cursor to the up character  */
void Entry::up_arrow_key(bool selected)
{
	if (m_input)
	{
		uint32_t line = 0;
		uint32_t column = 0;
		line_column(line, column);
		if (line > 0)
		{
			if ((m_entry_align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_LEFT)
			{
				move_cursor(line-1, column, selected);
			}
			else
			{
				move_arrow(line, line-1, column, selected);
			}
		}
	}
}

/** Move the cursor to the down character */
void Entry::down_arrow_key(bool selected)
{
	if (m_input)
	{
		uint32_t line = 0;
		uint32_t column = 0;
		line_column(line, column);
		if ((m_entry_align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_LEFT)
		{
			move_cursor(line+1, column, selected);
		}
		else
		{
			move_arrow(line, line+1, column, selected);
		}
	}
}

/** Move the cursor by one visible page */
void Entry::page_key(bool down, bool selected)
{
	if (m_input)
	{
		uint32_t line = 0;
		uint32_t column = 0;
		line_column(line, column);

		uint32_t visible_lines = 1;
		Edit * edit = dynamic_cast<Edit *>(m_widget);
		if (edit && edit->max_lines() > 0)
		{
			visible_lines = edit->max_lines();
		}

		uint32_t last_line = 0;
		uint32_t count = m_input->count();
		for (uint32_t index = 0; index < count; index++)
		{
			if (m_input->get(index) == '\n')
			{
				last_line++;
			}
		}

		uint64_t target_line = line;
		if (down)
		{
			target_line += visible_lines;
		}
		else if (target_line > visible_lines)
		{
			target_line -= visible_lines;
		}
		else
		{
			target_line = 0;
		}

		if (target_line > last_line)
		{
			target_line = last_line;
		}

		if ((m_entry_align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_LEFT)
		{
			move_cursor((uint32_t)target_line, column, selected);
		}
		else
		{
			move_arrow(line, (uint32_t)target_line, column, selected);
		}
	}
}

/** Move the cursor from the line to another line with the same column */
void Entry::move_arrow(uint32_t from_line, uint32_t to_line, uint32_t column, bool selected)
{
	if (m_input)
	{
		uint32_t length_line_src = line_length(from_line);
		uint32_t length_line_dst = line_length(to_line);

		if ((m_entry_align & Align::ALIGN_HORIZONTAL) == Align::CENTER)
		{
			uint32_t middle_line_src = ((length_line_src * 64)/2 + 33)>>6;
			uint32_t middle_line_dst = ((length_line_dst * 64)/2 + 33)>>6;

			if (column >= middle_line_src)
			{
				uint32_t delta = column - (middle_line_src);
				if (delta + (middle_line_dst) > length_line_dst)
				{
					column = length_line_dst;
				}
				else
				{
					column = delta + (middle_line_dst);
				}
			}
			else
			{
				uint32_t delta = (middle_line_src) - column;

				if (delta > middle_line_dst)
				{
					column = 0;
				}
				else
				{
					column = (middle_line_dst) - delta;
				}
			}
			move_cursor(to_line, column, selected);
		}
		else if ((m_entry_align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_RIGHT)
		{
			if ((length_line_src - column) <= length_line_dst)
			{
				column = length_line_dst - (length_line_src - column);
			}
			else
			{
				column = 0;
			}
			move_cursor(to_line, column, selected);
		}
	}
}

/** Move the cursor to the next character */
void Entry::right_arrow_key(bool selected)
{
	if (m_input)
	{
		// If next with shift pressed
		if (selected)
		{
			// If nothing selected
			if (m_selection_start == m_selection_end)
			{
				// Start selection
				m_selection_start = m_cursor_position;

				// If next char existing
				if (m_cursor_position < (int)m_input->count())
				{
					// Move cursor to the next
					m_cursor_position ++;
					m_selection_end = m_cursor_position;
				}
			}
			// If the cursor is at the end of selection
			else if (m_cursor_position == m_selection_end)
			{
				// If next char existing
				if (m_cursor_position < (int)m_input->count())
				{
					// Move cursor to the next
					m_cursor_position ++;
					m_selection_end = m_cursor_position;
				}
			}
			else
			{
				// If next char existing
				if (m_cursor_position < (int)m_input->count())
				{
					// Move cursor to the next
					m_cursor_position ++;
					m_selection_start = m_cursor_position;
				}
			}
		}
		else
		{
			// If selection opened
			if(m_selection_start != m_selection_end)
			{
				// Set position of cursor at the end of selection
				m_cursor_position = m_selection_start = m_selection_end;
			}
			else
			{
				// If next char existing
				if (m_cursor_position < (int)m_input->count())
				{
					// Move cursor to the next
					m_cursor_position ++;
				}
				// Reset selection
				m_selection_start = m_selection_end = m_cursor_position;
			}
		}
	}
}

/** Move the cursor to the previous character */
void Entry::left_arrow_key(bool selected)
{
	if (m_input)
	{
		// If previous with shift pressed
		if (selected)
		{
			// If nothing selected
			if (m_selection_start == m_selection_end)
			{
				// Selection end at current position
				m_selection_end = m_cursor_position;

				// If previous char existing
				if (m_cursor_position > 0)
				{
					// Move cursor to the previous
					m_cursor_position --;
					m_selection_start = m_cursor_position;
				}
			}
			// If the cursor is at the end of selection
			else if (m_cursor_position == m_selection_end)
			{
				// If previous char existing
				if (m_cursor_position > 0)
				{
					// Move cursor to the previous
					m_cursor_position --;
					m_selection_end = m_cursor_position;
				}
			}
			else
			{
				// If previous char existing
				if (m_cursor_position > 0)
				{
					// Move cursor to the previous
					m_cursor_position --;
					m_selection_start = m_cursor_position;
				}
			}
		}
		else
		{
			// If selection opened
			if(m_selection_start != m_selection_end)
			{
				// Set position of cursor at the start of selection
				m_cursor_position = m_selection_end = m_selection_start;
			}
			else
			{
				// If previous char existing
				if (m_cursor_position > 0)
				{
					// Move cursor to the previous
					m_cursor_position --;
				}
				// Reset selection
				m_selection_start = m_selection_end = m_cursor_position;
			}
		}
	}
}

/** Move the cursor to the beginning of the current line */
void Entry::home_key(bool selected)
{
	if (m_input)
	{
		uint32_t target_position = m_cursor_position;
		while (target_position > 0 && m_input->get(target_position - 1) != '\n')
		{
			target_position--;
		}

		// If home with shift pressed
		if (selected)
		{
			uint32_t anchor = m_cursor_position;
			if (m_selection_start != m_selection_end)
			{
				anchor = (m_cursor_position == m_selection_start) ? m_selection_end : m_selection_start;
			}

			if (target_position < anchor)
			{
				m_selection_start = target_position;
				m_selection_end = anchor;
			}
			else
			{
				m_selection_start = anchor;
				m_selection_end = target_position;
			}
			m_cursor_position = target_position;
		}
		else
		{
			m_selection_start = m_selection_end = m_cursor_position = target_position;
		}
	}
}

/** Move the cursor to the end of the current line */
void Entry::end_key(bool selected)
{
	if (m_input)
	{
		uint32_t target_position = m_cursor_position;
		uint32_t count = m_input->count();
		while (target_position < count && m_input->get(target_position) != '\n')
		{
			target_position++;
		}

		// If end with shift pressed
		if (selected)
		{
			uint32_t anchor = m_cursor_position;
			if (m_selection_start != m_selection_end)
			{
				anchor = (m_cursor_position == m_selection_start) ? m_selection_end : m_selection_start;
			}

			if (target_position < anchor)
			{
				m_selection_start = target_position;
				m_selection_end = anchor;
			}
			else
			{
				m_selection_start = anchor;
				m_selection_end = target_position;
			}
			m_cursor_position = target_position;
		}
		else
		{
			m_selection_start = m_selection_end = m_cursor_position = target_position;
		}
	}
}

/** Clear the content of the entry */
void Entry::clear_input()
{
	if (m_input && (TypingMode)m_typing_mode != TypingMode::READ_ONLY)
	{
		m_input->clear();
		m_selection_start = m_selection_end = m_cursor_position = 0;
	}
}

/** Build the text for the display 
@param display display string */
const String & Entry::input() const
{
	return *m_input;
}

/** Set typing_mode */
void Entry::typing_mode(enum Entry::TypingMode m)
{
	m_typing_mode = (unsigned int)m;
}

/** Set typing_mode */
enum Entry::TypingMode Entry::typing_mode() const
{
	return (TypingMode)m_typing_mode;
}

/** Get the cursor position in entry */
uint32_t Entry::cursor_position() const
{
	return m_cursor_position;
}

/** Move the cursor to a position relative to the beginning or end of entry */
void Entry::cursor_position(int32_t position, bool selected)
{
	if (m_input)
	{
		int64_t target = position;
		int64_t count = m_input->count();
		if (target < 0)
		{
			target += count + 1;
		}
		if (target < 0)
		{
			target = 0;
		}
		if (target > count)
		{
			target = count;
		}

		uint32_t target_position = (uint32_t)target;
		if (selected)
		{
			while (m_cursor_position < target_position)
			{
				right_arrow_key(true);
			}
			while (m_cursor_position > target_position)
			{
				left_arrow_key(true);
			}
		}
		else
		{
			m_cursor_position = target_position;
			m_selection_start = m_selection_end = target_position;
		}
		force_update();
	}
}

/** Get selected text */
void Entry::text_selected(String & text)
{
	if (m_input)
	{
		m_input->slice(m_selection_start,m_selection_end,text);
	}
}

/** Get start of selection */
uint32_t Entry::selection_start() const
{
	return m_selection_start;
}

/** Get end of selection */
uint32_t Entry::selection_end() const
{
	return m_selection_end;
}

/** Select text in entry */
void Entry::select_text(uint32_t from, uint32_t to)
{
	if (m_input)
	{
		uint32_t count = m_input->count();

		// If the start of selection is before the end
		if (from != to )
		{
			uint32_t start;
			uint32_t end;
			if (from < to)
			{
				start = from;
				end   = to;
			}
			else
			{
				start = to;
				end   = from;
			}
			// If the start not exceed the entry
			if (start <= count)
			{
				// Set the selection start
				m_selection_start = start;
			}
			else
			{
				// Set the selection start at the end entry
				m_selection_start = count;
			}

			// If the not exceed the entry
			if (end <= count)
			{
				// Set the selection end
				m_selection_end = end;
			}
			else
			{
				// Set the selection end at the end of entry
				m_selection_end = count;
			}

			if (to <= count)
			{
				m_cursor_position = to;
			}
			else
			{
				m_cursor_position = count;
			}
		}
		// If the start is equal to end (move the cursor only)
		else
		{
			// If the start not exceed the entry
			if (to <= count)
			{
				m_selection_start = m_selection_end = m_cursor_position = to;
			}
			else
			{
				// Set the selection start at the end entry
				m_selection_start = m_selection_end = m_cursor_position = count;
			}
		}
		force_update();
	}
}

/** Select all text in entry */
void Entry::select_all()
{
	if (m_input)
	{
		select_text(m_input->count(),0);
	}
}

/** No text selected */
void Entry::select_none()
{
	if (m_input)
	{
		select_text(0,0);
	}
}

/** Erase text selected */
void Entry::erase_text_selected()
{
	if (m_input && (TypingMode)m_typing_mode != TypingMode::READ_ONLY)
	{
		// If text selected
		if (m_selection_start != m_selection_end)
		{
			// Remove this text
			m_input->remove(m_selection_start,m_selection_end);

			// Set the position at the start of selection
			m_cursor_position = m_selection_end = m_selection_start;
		}
	}
}

/** Set the entry alignement 
@param alignement */
void Entry::entry_align(Align align)
{
	m_entry_align = align;
}

bool Entry::on_key_down(wchar_t key, KeyEvent::Modifier modifier)
{
	bool accept = true;
	bool result = false;
	if (m_input)
	{
		switch(key)
		{
		case (wchar_t)ReservedKey::KEY_TABULATION  :
			result = true;
			break;

		case (wchar_t)ReservedKey::KEY_SHIFT      :
			result = true;
			break;

		case (wchar_t)ReservedKey::KEY_ENTER      :
			result = true;
			append_key((wchar_t)ReservedKey::KEY_ENTER);
			break;

		case (wchar_t)ReservedKey::KEY_HOME:
			home_key(modifier & KeyEvent::MODIFIER_SHIFT);
			break;

		case (wchar_t)ReservedKey::KEY_END:
			end_key(modifier & KeyEvent::MODIFIER_SHIFT);
			break;

		case (wchar_t)ReservedKey::KEY_PAGE_UP:
			page_key(false, modifier & KeyEvent::MODIFIER_SHIFT);
			break;

		case (wchar_t)ReservedKey::KEY_PAGE_DOWN:
			page_key(true, modifier & KeyEvent::MODIFIER_SHIFT);
			break;

		case (wchar_t)ReservedKey::KEY_LEFT :
			left_arrow_key(modifier & KeyEvent::MODIFIER_SHIFT);
			break;

		case (wchar_t)ReservedKey::KEY_RIGHT:
			right_arrow_key(modifier & KeyEvent::MODIFIER_SHIFT);
			break;

		case (wchar_t)ReservedKey::KEY_UP   :
			up_arrow_key(modifier & KeyEvent::MODIFIER_SHIFT);
			break;
				
		case (wchar_t)ReservedKey::KEY_DOWN :
			down_arrow_key(modifier & KeyEvent::MODIFIER_SHIFT);
			break;

		case (wchar_t)ReservedKey::KEY_PAUSE:
		case (wchar_t)ReservedKey::KEY_SNAPSHOT:
			break;

		case (wchar_t)ReservedKey::KEY_DELETE    :
			result = true;
			// If a validator existing
			if (m_mask)
			{
				String text;
				MaskValidator validator(*m_mask);
				Entry in_validation(*this,&text);

				// Remove char in entry to check if the field is still valid
				in_validation.delete_key();

				// If the field is invalid
				if (validator.validate(text) == Validator::REFUSED)
				{
					// Reject key pressed
					accept = false;
				}
			}
			// If key accepted
			if (accept)
			{
				// Delete character in entry
				delete_key();
			}
			break;

		case (wchar_t)ReservedKey::KEY_BACKSPACE  :
			result = true;
			// If a validator existing
			if (m_mask)
			{
				String text;
				MaskValidator validator(*m_mask);
				Entry in_validation(*this,&text);

				// Remove char in entry to check if the field is still valid
				in_validation.backspace_key();

				// If the field is invalid
				if (validator.validate(text) == Validator::REFUSED)
				{
					// Reject key pressed
					accept = false;
				}
			}
			// If key accepted
			if (accept)
			{
				// Backspace character in entry
				backspace_key();
			}
			break;

		case (wchar_t)ReservedKey::KEY_CUT:
			result = true;
			// Cut: Ctrl+X
			{
				// Get selected text
				String selected;
				text_selected(selected);
				
				// Copy to clipboard
				if ((TypingMode)m_typing_mode != TypingMode::READ_ONLY && UIManager::is_initialized() && selected.size() > 0)
				{
					UIManager::clipboard()->cut_text(selected);
					// Delete selected text
					erase_text_selected();
					accept = false;
				}
			}
			break;

		case (wchar_t)ReservedKey::KEY_SELECT_ALL:
			// Select All: Ctrl+A
			select_all();
			accept = false;
			break;

		case (wchar_t)ReservedKey::KEY_COPY:
			// Copy: Ctrl+C
			{
				// Get selected text
				String selected;
				text_selected(selected);
				
				// Copy to clipboard
				if (UIManager::is_initialized() && selected.size() > 0)
				{
					UIManager::clipboard()->copy_text(selected);
					accept = false;
				}
			}
			break;

		case (wchar_t)ReservedKey::KEY_PASTE:
			result = true;
			// Paste: Ctrl+V
			{
				// Get text from clipboard
				String pasted;
				if ((TypingMode)m_typing_mode != TypingMode::READ_ONLY && UIManager::is_initialized() && UIManager::clipboard()->paste_text(pasted))
				{
					// Erase any selected text first
					erase_text_selected();
					
					// Insert pasted text
					for (uint32_t i = 0; i < pasted.count(); i++)
					{
						append_key(pasted.get(i));
					}
					accept = false;
				}
			}
			break;

		default:
			result = true;
			// If a validator existing
			if (m_mask)
			{
				String text = *m_input;
				MaskValidator validator(*m_mask);
				Entry in_validation(*this, &text);

				// Adds the keypress to check if the field is still valid
				in_validation.append_key(key);

				// If the field is invalid
				if (validator.validate(text) == Validator::REFUSED)
				{
					// Search the next separator
					wchar_t  separator = validator.separator(text);
					
					// If next separator found
					if (separator != '\0')
					{
						// Remove key pressed
						in_validation.backspace_key();

						// Add separator
						in_validation.append_key(separator);

						// Add key
						in_validation.append_key(key);

						// If the field is invalid
						if (validator.validate(text) == Validator::REFUSED)
						{
							// Reject the key
							accept = false;
						}
						else
						{
							// Add separator
							append_key(separator);
						}
					}
					else
					{
						// Reject key
						accept = false;
					}
				}
			}
			// If key accepted
			if (accept)
			{
				// Add key in the entry
				append_key(key);
			}
			break;
		}
		force_update();
	}
	return result;
}


/** Set input mask
@param mask :
% followed with : 
	- d:decimal (0-9)
	- a:alphanumeric (A-Z,a-z,0-9)
	- A:alphanumeric (A-Z,0-9)
	- s:string (all characters)
	- l:letter (a-z)
	- L:letter (A-Z)
	- X:hexadecimal (A-F,0-9)
	- x:hexadecimal (a-f,0-9)
	*/
void Entry::mask(const String & mask_)
{
	if (m_mask)
	{
		delete m_mask;
		m_mask = 0;
	}
	if (mask_.size() > 0)
	{
		m_mask = new String(mask_);
	}
	force_update();
}

/** Get input mask */
const String Entry::mask() const
{
	if (m_mask)
	{
		return *m_mask;
	}
	return String::empty;
}


