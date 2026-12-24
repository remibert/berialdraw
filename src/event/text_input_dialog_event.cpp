#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a result event for the text input dialog.
TextInputDialogEvent::TextInputDialogEvent(bool accepted, const String& text, Widget* source) :
	Event(TextInputDialogEvent::type_id()),
	m_source(source),
	m_text(text),
	m_accepted(accepted)
{
}

// Return the owner window that requested the text input dialog.
Widget* TextInputDialogEvent::widget() const
{
	return m_source;
}

// Return the stable runtime event type identifier.
uint32_t TextInputDialogEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(TextInputDialogEvent).hash_code();
	}
	return result;
}

// Format a concise text-input result for event logging.
void TextInputDialogEvent::to_string(String& str) const
{
	str.print("{'type':'text-input-dialog','accepted':%s},", m_accepted ? "true" : "false");
}