#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a result event for the file picker.
FileDialogEvent::FileDialogEvent(bool accepted, const Vector<String>& paths, Widget* source) :
	Event(FileDialogEvent::type_id()),
	m_paths(paths),
	m_source(source),
	m_accepted(accepted)
{
}

// Return the owner window that requested this result.
Widget* FileDialogEvent::widget() const
{
	return m_source;
}

// Return the stable runtime event type identifier.
uint32_t FileDialogEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(FileDialogEvent).hash_code();
	}
	return result;
}

// Format a concise file picker result for event logging.
void FileDialogEvent::to_string(String& str) const
{
	str.print("{'type':'file-dialog','accepted':%s,'count':%u},", m_accepted ? "true" : "false", (unsigned int)m_paths.size());
}
