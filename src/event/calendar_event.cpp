#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a calendar date changed event.
CalendarEvent::CalendarEvent(const CalendarDate & date, Widget * widget, bool selection) :
	Event(CalendarEvent::type_id()),
	m_date(date),
	m_widget(widget),
	m_selection(selection)
{
}

// Destroy the calendar date changed event.
CalendarEvent::~CalendarEvent()
{
}

// Return the changed date.
const CalendarDate & CalendarEvent::date() const
{
	return m_date;
}

// Return whether this event represents an explicit date selection.
bool CalendarEvent::selection() const
{
	return m_selection;
}

// Return the event source widget.
Widget * CalendarEvent::widget() const
{
	return m_widget;
}

// Return the event type identifier.
uint32_t CalendarEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(CalendarEvent).hash_code();
	}
	return result;
}

// Serialize the event for logging.
void CalendarEvent::to_string(String & str) const
{
	str.print("{'type':'calendar_date_changed','year':%d,'month':%u,'day':%u,'selection':%s},",
		m_date.year, (unsigned int)m_date.month, (unsigned int)m_date.day, m_selection ? "true" : "false");
}
