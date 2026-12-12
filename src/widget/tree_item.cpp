#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a data node owned by its TreeGrid
TreeItem::TreeItem(TreeGrid* owner, uint64_t id):
	m_owner(owner),
	m_node_id(id),
	m_expanded(true),
	m_selected(false),
	m_enabled(true),
	m_hidden(false)
{
}

// Destroy this data node
TreeItem::~TreeItem()
{
}

// Append a child item with the specified label
TreeItem* TreeItem::append_child(const String& value)
{
	TreeItem* result = nullptr;
	if (m_owner)
	{
		result = m_owner->insert(this, (int)m_children_items.size(), value);
	}
	return result;
}

// Insert a child item at a zero-based position
TreeItem* TreeItem::insert_child(int index, const String& value)
{
	TreeItem* result = nullptr;
	if (m_owner)
	{
		result = m_owner->insert(this, index, value);
	}
	return result;
}

// Set the hierarchy label
void TreeItem::text(const String& value)
{
	if (!(m_text == value))
	{
		m_text = value;
		if (m_owner && m_owner->m_sort_direction != TreeGrid::SortDirection::NONE &&
			m_owner->m_sort_column_id == m_owner->hierarchy_column())
		{
			m_owner->invalidate_projection();
		}
	}
}

// Set the hierarchy label using printf-style formatting
void TreeItem::text(const char* format, ...)
{
	String value;
	va_list arguments;
	va_start(arguments, format);
	value.vprint(format, arguments);
	va_end(arguments);
	text(value);
}

// Return a data-cell value by its stable column identifier
const String& TreeItem::cell(uint64_t column_id) const
{
	const String* result = &String::empty;
	if (m_owner && column_id != m_owner->hierarchy_column())
	{
		int32_t column = m_owner->column_index(column_id);
		if (column >= 0)
		{
			uint32_t cell_index = m_owner->m_columns[column].cell_index;
			if (cell_index < m_cells.size())
			{
				result = &m_cells[(int32_t)cell_index];
			}
		}
	}
	return *result;
}

// Set a data-cell value by its stable column identifier
void TreeItem::cell(uint64_t column_id, const String& value)
{
	if (m_owner && column_id != m_owner->hierarchy_column())
	{
		int32_t column = m_owner->column_index(column_id);
		if (column >= 0)
		{
			uint32_t cell_index = m_owner->m_columns[column].cell_index;
			if (cell_index < m_cells.size() && !(m_cells[(int32_t)cell_index] == value))
			{
				m_cells[(int32_t)cell_index] = value;
				if (m_owner->m_sort_direction != TreeGrid::SortDirection::NONE &&
					m_owner->m_sort_column_id == column_id)
				{
					m_owner->invalidate_projection();
				}
				else
				{
					UIManager::invalidator()->dirty(m_owner, Invalidator::REDRAW);
				}
			}
		}
	}
}

// Expand or collapse this item's descendants
void TreeItem::expanded(bool value)
{
	if (m_expanded != value)
	{
		Vector<uint64_t> previous;
		if (m_owner)
		{
			previous = m_owner->selection_ids();
		}
		m_expanded = value;
		if (!value && m_owner)
		{
			Vector<TreeItem*> pending = m_children_items;
			while (!pending.empty())
			{
				TreeItem* hidden_item = pending[(int32_t)pending.size() - 1];
				pending.remove((int32_t)pending.size() - 1);
				if (hidden_item->m_selected)
				{
					hidden_item->m_selected = false;
				}
				if (m_owner->m_focused_item == hidden_item)
				{
					m_owner->m_focused_item = this;
				}
				for (uint32_t index = 0; index < hidden_item->m_children_items.size(); index++)
				{
					pending.push_back(hidden_item->m_children_items[(int32_t)index]);
				}
			}
			m_owner->publish_selection_change(previous);
		}
		if (m_owner)
		{
			m_owner->invalidate_projection();
			if (!m_owner->m_deserializing)
			{
				UIManager::notifier()->push_event(new TreeExpansionEvent(m_node_id, m_expanded, m_owner));
			}
		}
	}
}

// Toggle this item's expansion state
void TreeItem::toggle()
{
	expanded(!m_expanded);
}

// Select or unselect this item using the owning TreeGrid's selection rules
void TreeItem::selected(bool value)
{
	if (m_owner)
	{
		if (value)
		{
			m_owner->select(this);
		}
		else
		{
			m_owner->unselect(this);
		}
	}
}

// Enable or disable interaction with this item
void TreeItem::enabled(bool value)
{
	if (m_enabled != value)
	{
		m_enabled = value;
		if (m_owner)
		{
			UIManager::invalidator()->dirty(m_owner, Invalidator::REDRAW);
		}
	}
}

// Hide or show this item and its descendants
void TreeItem::hidden(bool value)
{
	if (m_hidden != value)
	{
		m_hidden = value;
		if (m_owner)
		{
			m_owner->invalidate_projection();
		}
	}
}

// Serialize this node's data and recursive children
void TreeItem::serialize(JsonIterator& it) const
{
	it[StyleNames::WIDGET_TYPE] = StyleNames::TYPE_TREE_ITEM;
	it[StyleNames::TREEITEM_NODE_ID] = (int64_t)m_node_id;
	it[StyleNames::TREEITEM_TEXT] = m_text;
	it[StyleNames::TREEITEM_EXPANDED] = m_expanded;
	it[StyleNames::TREEITEM_SELECTED] = m_selected;
	it[StyleNames::TREEITEM_ENABLED] = m_enabled;
	it[StyleNames::TREEITEM_HIDDEN] = m_hidden;
	JsonIterator cells = it[StyleNames::TREEITEM_CELLS];
	if (m_owner)
	{
		for (uint32_t index = 0; index < m_owner->column_count(); index++)
		{
			cells[(int32_t)index] = cell(m_owner->column_id(index));
		}
	}
	JsonIterator children = it[StyleNames::TREEITEM_CHILDREN];
	for (uint32_t index = 0; index < m_children_items.size(); index++)
	{
		JsonIterator child = children[(int32_t)index];
		m_children_items[(int32_t)index]->serialize(child);
	}
}

// Restore this node's data and recursively recreate its children
void TreeItem::unserialize(JsonIterator& it)
{
	m_text = it[StyleNames::TREEITEM_TEXT] | "";
	m_expanded = it[StyleNames::TREEITEM_EXPANDED] | true;
	m_selected = it[StyleNames::TREEITEM_SELECTED] | false;
	m_enabled = it[StyleNames::TREEITEM_ENABLED] | true;
	m_hidden = it[StyleNames::TREEITEM_HIDDEN] | false;
	long long serialized_id = it[StyleNames::TREEITEM_NODE_ID] | (long long)m_node_id;
	if (serialized_id > 0)
	{
		m_node_id = (uint64_t)serialized_id;
		if (m_owner && m_node_id >= m_owner->m_next_node_id)
		{
			m_owner->m_next_node_id = m_node_id + 1;
		}
	}
	JsonIterator cells = it[StyleNames::TREEITEM_CELLS];
	if (m_owner)
	{
		for (uint32_t index = 0; index < m_owner->column_count(); index++)
		{
			cell(m_owner->column_id(index), cells[(int32_t)index] | "");
		}
		JsonIterator children = it[StyleNames::TREEITEM_CHILDREN];
		for (int32_t index = 0; index < children.count(); index++)
		{
			JsonIterator child_data = children[index];
			String child_text = child_data[StyleNames::TREEITEM_TEXT] | "";
			TreeItem* child = append_child(child_text);
			if (child)
			{
				child->unserialize(child_data);
			}
		}
	}
	invalidate_layout();
}

// Invalidate cached row metrics after changing data or layout-affecting state
void TreeItem::invalidate_layout()
{
	if (m_owner)
	{
		m_owner->invalidate_projection();
	}
}
