#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create an event containing the previous and current selected node IDs.
TreeSelectionEvent::TreeSelectionEvent(const Vector<uint64_t>& previous, const Vector<uint64_t>& current, Widget* source):
	Event(type_id()), m_previous(previous), m_current(current), m_source(source)
{
}

// Return the event type identifier.
uint32_t TreeSelectionEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeSelectionEvent).hash_code(); }
	return result;
}

// Serialize the event type for diagnostics.
void TreeSelectionEvent::to_string(String& str) const
{
	str += "{'type':'tree_selection'}";
}

// Create an expansion event for a tree node.
TreeExpansionEvent::TreeExpansionEvent(uint64_t node_id, bool expanded, Widget* source):
	Event(type_id()), m_node_id(node_id), m_expanded(expanded), m_source(source)
{
}

// Return the event type identifier.
uint32_t TreeExpansionEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeExpansionEvent).hash_code(); }
	return result;
}

// Serialize the event type for diagnostics.
void TreeExpansionEvent::to_string(String& str) const
{
	str += "{'type':'tree_expansion'}";
}

// Create an activation event for a tree node.
TreeActivationEvent::TreeActivationEvent(uint64_t node_id, Widget* source):
	Event(type_id()), m_node_id(node_id), m_source(source)
{
}

// Return the event type identifier.
uint32_t TreeActivationEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeActivationEvent).hash_code(); }
	return result;
}

// Serialize the event type for diagnostics.
void TreeActivationEvent::to_string(String& str) const
{
	str += "{'type':'tree_activation'}";
}

// Create a resize event for a column.
TreeColumnResizeEvent::TreeColumnResizeEvent(uint64_t column_id, uint32_t width, Widget* source):
	Event(type_id()), m_column_id(column_id), m_width(width), m_source(source)
{
}

// Return the event type identifier.
uint32_t TreeColumnResizeEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeColumnResizeEvent).hash_code(); }
	return result;
}

// Serialize the event type for diagnostics.
void TreeColumnResizeEvent::to_string(String& str) const
{
	str += "{'type':'tree_column_resize'}";
}

// Create a header-click event for a column.
TreeColumnHeaderEvent::TreeColumnHeaderEvent(uint64_t column_id, Widget* source):
	Event(type_id()), m_column_id(column_id), m_source(source)
{
}

// Return the event type identifier.
uint32_t TreeColumnHeaderEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0) { result = (uint32_t)typeid(TreeColumnHeaderEvent).hash_code(); }
	return result;
}

// Serialize the event type for diagnostics.
void TreeColumnHeaderEvent::to_string(String& str) const
{
	str += "{'type':'tree_column_header'}";
}
