#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a menu result event routed to the requesting window.
MenuDialogEvent::MenuDialogEvent(MenuDialogResult result, uint32_t choice_id, const Point& position, Widget* owner) :
	Event(MenuDialogEvent::type_id()),
	m_owner(owner),
	m_result(result),
	m_choice_id(choice_id),
	m_position(position)
{
}

// Return the window that requested the menu.
Widget* MenuDialogEvent::widget() const
{
	return m_owner;
}

// Return the stable runtime event type identifier.
uint32_t MenuDialogEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(MenuDialogEvent).hash_code();
	}
	return result;
}

// Format a concise menu result for event logging.
void MenuDialogEvent::to_string(String& str) const
{
	if (m_result == MenuDialogResult::SELECTED)
	{
		str.print("{'type':'menu-dialog','result':'selected','choice_id':%u},", m_choice_id);
	}
	else
	{
		str.print("{'type':'menu-dialog','result':'cancelled'},");
	}
}