#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a directory selection event routed to the owning window.
DirectoryDialogEvent::DirectoryDialogEvent(bool accepted, const String& path, Widget* source) :
	Event(DirectoryDialogEvent::type_id()),
	m_path(path),
	m_source(source),
	m_accepted(accepted)
{
}

// Return the owner window that requested this dialog.
Widget* DirectoryDialogEvent::widget() const
{
	return m_source;
}

// Return the stable runtime event type identifier.
uint32_t DirectoryDialogEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(DirectoryDialogEvent).hash_code();
	}
	return result;
}

// Append a concise event representation.
void DirectoryDialogEvent::to_string(String& str) const
{
	str += "DirectoryDialogEvent(accepted=";
	str += m_accepted ? "true" : "false";
	str += ", path='";
	str += m_path;
	str += "')";
}
