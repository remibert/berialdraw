#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create the calendar style.
CalendarStyle::CalendarStyle()
{
}

// Serialize calendar style properties.
void CalendarStyle::serialize(JsonIterator & it)
{
	it[StyleNames::CALENDAR_WEEKDAY_TEXT_COLOR] = m_weekday_text_color;
	if (m_weekday_font_size_role != "")
	{
		it[StyleNames::CALENDAR_WEEKDAY_FONT_SIZE] = m_weekday_font_size_role;
	}
	else
	{
		weekday_font_size().serialize(StyleNames::CALENDAR_WEEKDAY_FONT_SIZE, it);
	}
	it[StyleNames::CALENDAR_WEEKDAY_BACK_COLOR] = m_weekday_back_color;
	it[StyleNames::CALENDAR_OUTSIDE_DAY_TEXT_COLOR] = m_outside_day_text_color;
	it[StyleNames::CALENDAR_OUTSIDE_DAY_BACK_COLOR] = m_outside_day_back_color;
	it[StyleNames::CALENDAR_DAY_TEXT_COLOR] = m_day_text_color;
	if (m_day_font_size_role != "")
	{
		it[StyleNames::CALENDAR_DAY_FONT_SIZE] = m_day_font_size_role;
	}
	else
	{
		day_font_size().serialize(StyleNames::CALENDAR_DAY_FONT_SIZE, it);
	}
	it[StyleNames::CALENDAR_DAY_BACK_COLOR] = m_day_back_color;
	it[StyleNames::CALENDAR_DAY_SELECTED_TEXT_COLOR] = m_day_selected_text_color;
	it[StyleNames::CALENDAR_DAY_SELECTED_BACK_COLOR] = m_day_selected_back_color;
	it[StyleNames::GRIDSTYLE_GRID_COLOR] = m_grid_color;
	it[StyleNames::CALENDAR_GRID_THICKNESS] = (unsigned int)m_grid_thickness;
	it[StyleNames::CALENDAR_DAY_BORDER_COLOR] = m_day_border_color;
	it[StyleNames::CALENDAR_DAY_BORDER_THICKNESS] = (unsigned int)m_day_border_thickness;
}

// Unserialize calendar style properties.
void CalendarStyle::unserialize(JsonIterator & it)
{
	m_weekday_text_color = (uint32_t)(int)(it[StyleNames::CALENDAR_WEEKDAY_TEXT_COLOR] | (int)m_weekday_text_color);
	JsonIterator weekday_size = it[StyleNames::CALENDAR_WEEKDAY_FONT_SIZE];
	if (weekday_size.type() == JsonType::STRING)
	{
		m_weekday_font_size_role = weekday_size | "small";
		update_font_sizes();
	}
	else if (weekday_size.type() == JsonType::OBJECT || weekday_size.type() == JsonType::INT)
	{
		m_weekday_font_size_role = "";
		m_weekday_font_size.unserialize(StyleNames::CALENDAR_WEEKDAY_FONT_SIZE, it);
	}
	m_weekday_back_color = (uint32_t)(int)(it[StyleNames::CALENDAR_WEEKDAY_BACK_COLOR] | (int)m_weekday_back_color);
	m_outside_day_text_color = (uint32_t)(int)(it[StyleNames::CALENDAR_OUTSIDE_DAY_TEXT_COLOR] | (int)m_outside_day_text_color);
	m_outside_day_back_color = (uint32_t)(int)(it[StyleNames::CALENDAR_OUTSIDE_DAY_BACK_COLOR] | (int)m_outside_day_back_color);
	m_day_text_color = (uint32_t)(int)(it[StyleNames::CALENDAR_DAY_TEXT_COLOR] | (int)m_day_text_color);
	JsonIterator day_size = it[StyleNames::CALENDAR_DAY_FONT_SIZE];
	if (day_size.type() == JsonType::STRING)
	{
		m_day_font_size_role = day_size | "small";
		update_font_sizes();
	}
	else if (day_size.type() == JsonType::OBJECT || day_size.type() == JsonType::INT)
	{
		m_day_font_size_role = "";
		m_day_font_size.unserialize(StyleNames::CALENDAR_DAY_FONT_SIZE, it);
	}
	m_day_back_color = (uint32_t)(int)(it[StyleNames::CALENDAR_DAY_BACK_COLOR] | (int)m_day_back_color);
	m_day_selected_text_color = (uint32_t)(int)(it[StyleNames::CALENDAR_DAY_SELECTED_TEXT_COLOR] | (int)m_day_selected_text_color);
	m_day_selected_back_color = (uint32_t)(int)(it[StyleNames::CALENDAR_DAY_SELECTED_BACK_COLOR] | (int)m_day_selected_back_color);
	m_grid_color = (uint32_t)(int)(it[StyleNames::GRIDSTYLE_GRID_COLOR] | (int)m_grid_color);
	m_grid_thickness = (Dim)(it[StyleNames::CALENDAR_GRID_THICKNESS] | (unsigned int)m_grid_thickness);
	m_day_border_color = (uint32_t)(int)(it[StyleNames::CALENDAR_DAY_BORDER_COLOR] | (int)m_day_border_color);
	m_day_border_thickness = (Dim)(it[StyleNames::CALENDAR_DAY_BORDER_THICKNESS] | (unsigned int)m_day_border_thickness);
}

// Return the current weekday font dimensions.
const Size & CalendarStyle::weekday_font_size() const
{
	update_font_sizes();
	return m_weekday_font_size;
}

// Return the current date-cell font dimensions.
const Size & CalendarStyle::day_font_size() const
{
	update_font_sizes();
	return m_day_font_size;
}

// Refresh role-backed dimensions after global typography changes.
void CalendarStyle::update_font_sizes() const
{
	if (UIManager::is_initialized())
	{
		if (m_weekday_font_size_role != "")
		{
			UIManager::fonts()->font_size(m_weekday_font_size_role, m_weekday_font_size);
		}
		if (m_day_font_size_role != "")
		{
			UIManager::fonts()->font_size(m_day_font_size_role, m_day_font_size);
		}
	}
}

// Copy calendar style properties.
CalendarStyle & CalendarStyle::operator=(const CalendarStyle & other)
{
	set(other);
	return *this;
}

// Set calendar style properties.
void CalendarStyle::set(const CalendarStyle & other)
{
	if (this != &other)
	{
		m_weekday_text_color = other.m_weekday_text_color;
		m_weekday_font_size = other.m_weekday_font_size;
		m_weekday_font_size_role = other.m_weekday_font_size_role;
		m_weekday_back_color = other.m_weekday_back_color;
		m_outside_day_text_color = other.m_outside_day_text_color;
		m_outside_day_back_color = other.m_outside_day_back_color;
		m_day_text_color = other.m_day_text_color;
		m_day_font_size = other.m_day_font_size;
		m_day_font_size_role = other.m_day_font_size_role;
		m_day_back_color = other.m_day_back_color;
		m_day_selected_text_color = other.m_day_selected_text_color;
		m_day_selected_back_color = other.m_day_selected_back_color;
		m_grid_color = other.m_grid_color;
		m_grid_thickness = other.m_grid_thickness;
		m_day_border_color = other.m_day_border_color;
		m_day_border_thickness = other.m_day_border_thickness;
	}
}

// Create a calendar style.
Style * CalendarStyle::create()
{
	return new CalendarStyle;
}
