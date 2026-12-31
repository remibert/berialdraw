#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a color change or acceptance event.
ColorEvent::ColorEvent(uint32_t color, Widget* source, bool selection) :
	Event(ColorEvent::type_id()),
	m_color(color),
	m_source(source),
	m_selection(selection)
{
}

// Return the stable event type identifier.
uint32_t ColorEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(ColorEvent).hash_code();
	}
	return result;
}

// Serialize the event for logging.
void ColorEvent::to_string(String& text) const
{
	text.print("{'type':'color_changed','color':'#%08X','selection':%s},",
		(unsigned int)m_color, m_selection ? "true" : "false");
}