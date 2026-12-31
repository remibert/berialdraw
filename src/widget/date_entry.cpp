#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create the edit field, calendar button, and anchored popup.
DateEntry::DateEntry(Widget * parent) :
	Edit(parent)
{
	m_classname = StyleNames::TYPE_DATE_ENTRY;
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply(this, (BorderStyle*)this);
	UIManager::styles()->apply(this, (TextStyle*)this);
	UIManager::styles()->apply(this, (EditStyle*)this);
	UIManager::styles()->apply(this, (PaddingStyle*)this);
	bind(this, &DateEntry::on_key);

	if (UIManager::styles()->apply_widget_layout(this))
	{
		Widget * child = children();
		while (child && m_button == nullptr)
		{
			m_button = dynamic_cast<Button*>(child->search(BUTTON_ID));
			child = child->next();
		}
	}
	if (m_button)
	{
		m_button->bind(this, &DateEntry::on_button_click);
	}
	else
	{
		bd_printf_release("DateEntry: date_entry.sty must define a button with id %u\n", (unsigned int)BUTTON_ID);
	}

	update_input_mask();
	CalendarDate today;
	if (Date::today(today))
	{
		set_date(today, false);
	}
	ensure_popup();
}

// Close and destroy the popup owned by the root window.
DateEntry::~DateEntry()
{
	if (m_popup)
	{
		m_popup->close();
		delete m_popup;
		m_popup = nullptr;
		m_calendar = nullptr;
	}
}

// Return the last committed date.
const CalendarDate & DateEntry::date() const
{
	return m_date;
}

// Set a valid date and update the displayed text.
bool DateEntry::date(const CalendarDate & value)
{
	return set_date(value, true);
}

// Return the active display and input format.
const String & DateEntry::format() const
{
	return m_format;
}

// Change the format and refresh the input mask and displayed date.
bool DateEntry::format(const String & value)
{
	bool result = false;
	String previous_format = m_format;
	m_format = value;
	DateFormatParts parts;
	result = parse_format(parts);
	if (result)
	{
		update_input_mask();
		if (m_date.is_valid())
		{
			set_display_text(format_date(m_date));
			cursor_position(-1);
		}
		else
		{
			set_display_text(String());
			cursor_position(0);
		}
	}
	else
	{
		m_format = previous_format;
	}
	return result;
}

// Check whether the current edit text parses as a valid date.
bool DateEntry::is_valid() const
{
	CalendarDate parsed;
	return parse_date(input(), parsed);
}

// Open the calendar popup and move focus into the calendar.
bool DateEntry::open()
{
	bool result = false;
	if (ensure_popup())
	{
		if (m_date.is_valid())
		{
			m_calendar->date(m_date);
		}
		result = m_popup->open(this);
		if (result)
		{
			Window * window = dynamic_cast<Window*>(root());
			if (window)
			{
				window->focus_to(m_calendar);
			}
		}
	}
	return result;
}

// Close the calendar popup and restore focus to the edit field.
void DateEntry::close()
{
	if (m_popup && m_popup->is_open())
	{
		Window * window = dynamic_cast<Window*>(root());
		if (window)
		{
			window->focus_to(this);
		}
		m_popup->close();
	}
}

// Return whether the calendar popup is open.
bool DateEntry::is_open() const
{
	return m_popup && m_popup->is_open();
}

// Clear the date value while keeping the button and popup controls intact.
void DateEntry::clear()
{
	m_date = CalendarDate();
	set_display_text(String());
	cursor_position(0);
}

// Serialize the edit styles and the active date format.
void DateEntry::serialize(JsonIterator & it)
{
	Edit::serialize(it);
	it[StyleNames::DATE_ENTRY_FORMAT] = m_format;
}

// Restore the edit styles, format, and date parsed from the text.
void DateEntry::unserialize(JsonIterator & it)
{
	m_restoring = true;
	Edit::unserialize(it);
	String restored_format = it[StyleNames::DATE_ENTRY_FORMAT] | m_format;
	String previous_format = m_format;
	m_format = restored_format;
	DateFormatParts parts;
	if (parse_format(parts))
	{
		update_input_mask();
		CalendarDate restored_date;
		if (parse_date(input(), restored_date))
		{
			m_date = restored_date;
			if (m_calendar)
			{
				m_calendar->date(m_date);
			}
		}
		else
		{
			m_date = CalendarDate();
		}
	}
	else
	{
		m_format = previous_format;
		update_input_mask();
		bd_printf_release("DateEntry: invalid serialized date format\n");
	}
	m_restoring = false;
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

// Return the widget style cascade mode.
StyleCascadeMode DateEntry::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

// Commit complete valid dates entered by the user.
void DateEntry::on_text_changed(const String & previous_text)
{
	Edit::on_text_changed(previous_text);
	CalendarDate parsed;
	if (m_restoring == false && parse_date(input(), parsed) && parsed != m_date)
	{
		set_date(parsed, true);
	}
}

// Toggle the calendar popup with Alt+Down.
void DateEntry::on_key(Widget * widget, const KeyEvent & event)
{
	(void)widget;
	if (focused() && event.state() == KeyEvent::KEY_DOWN &&
		event.key() == (wchar_t)ReservedKey::KEY_DOWN &&
		(event.modifier() & KeyEvent::MODIFIER_ALT) != 0)
	{
		if (is_open())
		{
			close();
		}
		else
		{
			open();
		}
	}
}

// Toggle the calendar popup when its button is clicked.
void DateEntry::on_button_click(Widget * widget, const ClickEvent & event)
{
	(void)widget;
	(void)event;
	if (is_open())
	{
		close();
	}
	else
	{
		if (open())
		{
			Window * window = dynamic_cast<Window*>(root());
			if (window)
			{
				window->focus_to(this);
			}
		}
	}
}

// Commit explicit calendar selections, ignoring month navigation events.
void DateEntry::on_calendar_changed(Widget * widget, const CalendarEvent & event)
{
	(void)widget;
	if (event.selection())
	{
		set_date(event.date(), true);
		close();
	}
}

// Return the edit content size including the calendar button.
Size DateEntry::content_size()
{
	Size result = Edit::content_size();
	result.width_q6(result.width_q6() + (BUTTON_WIDTH << 6));
	return result;
}

// Place the edit text and calendar button within the widget area.
void DateEntry::place(const Area & area, bool in_layout)
{
	compute_widget_placement(area, in_layout, m_thickness);
	Dim button_width_q6 = BUTTON_WIDTH << 6;
	if (button_width_q6 > m_contentclip.width_q6())
	{
		button_width_q6 = m_contentclip.width_q6();
	}
	m_contentclip.width_q6(m_contentclip.width_q6() - button_width_q6);
	if (m_contentclip.width_q6() > m_text_size.width_q6())
	{
		m_contentclip.width_q6(m_text_size.width_q6());
	}
	if (m_contentclip.height_q6() > m_text_size.height_q6())
	{
		m_contentclip.height_q6(m_text_size.height_q6());
	}
	Margin margin;
	place_in_layout(m_contentclip, m_text_size, margin, EXTEND_NONE, m_text_foreclip, m_text_align);

	if (m_button)
	{
		Area button_area(m_foreclip);
		Dim actual_button_width = BUTTON_WIDTH << 6;
		if (actual_button_width > button_area.width_q6())
		{
			actual_button_width = button_area.width_q6();
		}
		m_button->position_q6((Coord)(m_foreclip.width_q6() - actual_button_width), 0);
		m_button->size_q6(actual_button_width, m_foreclip.height_q6());
		Widget::place_children(m_foreclip, false);
	}
}

// Return the calendar button when the pointer is over it.
Widget * DateEntry::hovered(const Region & parent_region, const Point & position)
{
	Widget * result = nullptr;
	if (m_button && m_button->hidden() == false)
	{
		Region button_region(parent_region);
		button_region.intersect(m_button->foreclip());
		if (button_region.is_inside(position) != Overlap::OUT)
		{
			result = m_button;
		}
	}
	if (result == nullptr)
	{
		result = Edit::hovered(parent_region, position);
	}
	return result;
}

// Lazily create the popup and bind its calendar selection event.
bool DateEntry::ensure_popup()
{
	bool result = m_popup && m_calendar;
	if (result == false)
	{
		Window * window = dynamic_cast<Window*>(root());
		if (window)
		{
			Popup * popup = new Popup(window);
			if (UIManager::styles()->apply_widget_layout(this, popup, StyleNames::WIDGET_POPUP_LAYOUT))
			{
				Calendar * calendar = dynamic_cast<Calendar*>(popup->search(CALENDAR_ID));
				if (calendar)
				{
					m_popup = popup;
					m_calendar = calendar;
					m_calendar->bind(this, &DateEntry::on_calendar_changed);
					result = true;
				}
				else
				{
					delete popup;
					bd_printf_release("DateEntry: popup_layout must define a calendar with id %u\n", (unsigned int)CALENDAR_ID);
				}
			}
			else
			{
				delete popup;
				bd_printf_release("DateEntry: unable to load popup_layout from date_entry.sty\n");
			}
		}
	}
	return result;
}

// Parse text according to the active format and validate the Gregorian date.
bool DateEntry::parse_date(const String & value, CalendarDate & result) const
{
	DateFormatParts parts;
	bool valid = parse_format(parts) && value.size() == parts.length;
	int year = 0;
	int month = 0;
	int day = 0;
	const char * text_value = value.c_str();
	for (uint32_t index = 0; index < parts.length && valid; index++)
	{
		if (index == parts.year_start)
		{
			for (uint32_t digit = 0; digit < parts.year_width && valid; digit++)
			{
				char character = text_value[index + digit];
				valid = character >= '0' && character <= '9';
				if (valid)
				{
					year = year * 10 + character - '0';
				}
			}
			index += parts.year_width - 1;
		}
		else if (index == parts.month_start || index == parts.day_start)
		{
			int number = 0;
			for (uint32_t digit = 0; digit < 2 && valid; digit++)
			{
				char character = text_value[index + digit];
				valid = character >= '0' && character <= '9';
				if (valid)
				{
					number = number * 10 + character - '0';
				}
			}
			if (index == parts.month_start)
			{
				month = number;
			}
			else
			{
				day = number;
			}
			index++;
		}
		else
		{
			valid = text_value[index] == m_format.c_str()[index];
		}
	}
	if (valid)
	{
		if (parts.year_width == 2)
		{
			year += year >= 50 ? 1900 : 2000;
		}
		CalendarDate parsed{year, (uint8_t)month, (uint8_t)day};
		valid = parsed.is_valid();
		if (valid)
		{
			result = parsed;
		}
	}
	return valid;
}

// Validate the format tokens and record their positions.
bool DateEntry::parse_format(DateFormatParts & result) const
{
	const char * value = m_format.c_str();
	uint32_t length = m_format.size();
	bool valid = length > 0;
	result = DateFormatParts();
	result.length = length;
	for (uint32_t index = 0; index < length && valid;)
	{
		char character = value[index];
		if (character == 'Y')
		{
			if (index + 4 <= length && value[index + 1] == 'Y' && value[index + 2] == 'Y' && value[index + 3] == 'Y' &&
				(index + 4 == length || value[index + 4] != 'Y'))
			{
				valid = result.year_start == UINT32_MAX;
				result.year_start = index;
				result.year_width = 4;
				index += 4;
			}
			else if (index + 2 <= length && value[index + 1] == 'Y' && (index + 2 == length || value[index + 2] != 'Y'))
			{
				valid = result.year_start == UINT32_MAX;
				result.year_start = index;
				result.year_width = 2;
				index += 2;
			}
			else
			{
				valid = false;
			}
		}
		else if (character == 'M' || character == 'D')
		{
			valid = index + 2 <= length && value[index + 1] == character &&
				(index + 2 == length || value[index + 2] != character);
			if (valid && character == 'M')
			{
				valid = result.month_start == UINT32_MAX;
				result.month_start = index;
			}
			else if (valid)
			{
				valid = result.day_start == UINT32_MAX;
				result.day_start = index;
			}
			index += 2;
		}
		else if ((character >= 'A' && character <= 'Z') || (character >= 'a' && character <= 'z') || character == '%' ||
			(unsigned char)character > 0x7F)
		{
			valid = false;
		}
		else
		{
			index++;
		}
	}
	return valid && result.year_start != UINT32_MAX && result.month_start != UINT32_MAX && result.day_start != UINT32_MAX;
}

// Format a valid date with the active token pattern.
String DateEntry::format_date(const CalendarDate & value) const
{
	String result;
	DateFormatParts parts;
	if (value.is_valid() && parse_format(parts))
	{
		const char * format_value = m_format.c_str();
		for (uint32_t index = 0; index < parts.length;)
		{
			String number;
			if (index == parts.year_start)
			{
				if (parts.year_width == 4)
				{
					number.print("%04d", value.year);
				}
				else
				{
					number.print("%02d", value.year % 100);
				}
				result += number;
				index += parts.year_width;
			}
			else if (index == parts.month_start)
			{
				number.print("%02u", (unsigned int)value.month);
				result += number;
				index += 2;
			}
			else if (index == parts.day_start)
			{
				number.print("%02u", (unsigned int)value.day);
				result += number;
				index += 2;
			}
			else
			{
				result += (wchar_t)format_value[index];
				index++;
			}
		}
	}
	return result;
}

// Restrict keyboard input to the format's digit fields and literal separators.
void DateEntry::update_input_mask()
{
	DateFormatParts parts;
	if (parse_format(parts))
	{
		String input_mask;
		const char * format_value = m_format.c_str();
		for (uint32_t index = 0; index < parts.length;)
		{
			if (index == parts.year_start)
			{
				if (parts.year_width == 2)
				{
					input_mask += "%02[0..99]d";
				}
				else
				{
					input_mask += "%04[0..9999]d";
				}
				index += parts.year_width;
			}
			else if (index == parts.month_start)
			{
				input_mask += "%02[0..12]d";
				index += 2;
			}
			else if (index == parts.day_start)
			{
				input_mask += "%02[0..31]d";
				index += 2;
			}
			else
			{
				input_mask += (wchar_t)format_value[index];
				index++;
			}
		}
		mask(input_mask);
		max_length(parts.length);
	}
}

// Set the displayed text without treating an internal refresh as user input.
void DateEntry::set_display_text(const String & value)
{
	bool was_restoring = m_restoring;
	m_restoring = true;
	text(value);
	m_restoring = was_restoring;
}

// Store a valid date, synchronize the edit and calendar, and optionally notify.
bool DateEntry::set_date(const CalendarDate & value, bool notify)
{
	bool result = value.is_valid();
	if (result)
	{
		bool changed = m_date != value;
		m_date = value;
		set_display_text(format_date(m_date));
		cursor_position(-1);
		if (m_calendar && m_calendar->date() != m_date)
		{
			m_calendar->date(m_date);
		}
		if (changed && notify)
		{
			UIManager::notifier()->push_event(new CalendarEvent(m_date, this, false));
		}
	}
	return result;
}