#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a result event for the message box.
MessageBoxDialogEvent::MessageBoxDialogEvent(MessageBoxResult result, Widget* source) :
	Event(MessageBoxDialogEvent::type_id()),
	m_source(source),
	m_result(result)
{
}

// Return the owner window that requested the message box.
Widget* MessageBoxDialogEvent::widget() const
{
	return m_source;
}

// Return the stable runtime event type identifier.
uint32_t MessageBoxDialogEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(MessageBoxDialogEvent).hash_code();
	}
	return result;
}

// Format a concise message-box result for event logging.
void MessageBoxDialogEvent::to_string(String& str) const
{
	const char* name = "cancelled";
	if (m_result == MessageBoxResult::ACCEPTED)
	{
		name = "accepted";
	}
	else if (m_result == MessageBoxResult::RETRY)
	{
		name = "retry";
	}
	else if (m_result == MessageBoxResult::OTHER)
	{
		name = "other";
	}
	str.print("{'type':'message-box','result':'%s'},", name);
}