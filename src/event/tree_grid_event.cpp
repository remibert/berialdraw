#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeSelectionEvent::TreeSelectionEvent(const Vector<uint64_t>& previous, const Vector<uint64_t>& current, Widget* source):
	Event(type_id()), m_previous(previous), m_current(current), m_source(source)
{
}

uint32_t TreeSelectionEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeSelectionEvent).hash_code(); }
	return result;
}

void TreeSelectionEvent::to_string(String& str) const
{
	str += "{'type':'tree_selection'}";
}

TreeExpansionEvent::TreeExpansionEvent(uint64_t node_id, bool expanded, Widget* source):
	Event(type_id()), m_node_id(node_id), m_expanded(expanded), m_source(source)
{
}

uint32_t TreeExpansionEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeExpansionEvent).hash_code(); }
	return result;
}

void TreeExpansionEvent::to_string(String& str) const
{
	str += "{'type':'tree_expansion'}";
}

TreeColumnResizeEvent::TreeColumnResizeEvent(uint64_t column_id, uint32_t width, Widget* source):
	Event(type_id()), m_column_id(column_id), m_width(width), m_source(source)
{
}

uint32_t TreeColumnResizeEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeColumnResizeEvent).hash_code(); }
	return result;
}

void TreeColumnResizeEvent::to_string(String& str) const
{
	str += "{'type':'tree_column_resize'}";
}

TreeColumnHeaderEvent::TreeColumnHeaderEvent(uint64_t column_id, Widget* source):
	Event(type_id()), m_column_id(column_id), m_source(source)
{
}

uint32_t TreeColumnHeaderEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeColumnHeaderEvent).hash_code(); }
	return result;
}

void TreeColumnHeaderEvent::to_string(String& str) const
{
	str += "{'type':'tree_column_header'}";
}
