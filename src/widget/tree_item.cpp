#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeItem::TreeItem(Widget* parent, TreeGrid* owner, uint64_t id):
	Widget(StyleNames::TYPE_TREE_ITEM, parent, sizeof(TreeItem)),
	m_owner(owner),
	m_node_id(id),
	m_icon_slot_cache_valid(false),
	m_expander_slot_cache_valid(false),
	m_expanded(true),
	m_selected(false),
	m_visible(true)
{
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply(this, (PaddingStyle*)this);
	UIManager::styles()->apply(this, (TextStyle*)this);
	UIManager::styles()->apply(this, (TreeItemStyle*)this);
	focusable(false);
	bind(this, &TreeItem::on_click);
}

TreeItem::~TreeItem()
{
}

TreeItem* TreeItem::append_child(const String& value)
{
	TreeItem* result = nullptr;
	if (m_owner)
	{
		result = m_owner->insert(this, (int)m_children_items.size(), value);
	}
	return result;
}

TreeItem* TreeItem::insert_child(int index, const String& value)
{
	TreeItem* result = nullptr;
	if (m_owner)
	{
		result = m_owner->insert(this, index, value);
	}
	return result;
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
			if (cell_index < m_cells.size())
			{
				m_cells[(int32_t)cell_index] = value;
				if (m_owner->m_sort_direction != TreeGrid::SortDirection::NONE &&
					m_owner->m_sort_column_id == column_id)
				{
					UIManager::invalidator()->dirty(m_owner, Invalidator::GEOMETRY);
				}
				else
				{
					UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
				}
			}
		}
	}
}

// Invalidate sorted row order when the hierarchy label changes
void TreeItem::on_text_changed(const String& previous_text)
{
	TextStyle::on_text_changed(previous_text);
	if (m_owner && m_owner->m_sort_direction != TreeGrid::SortDirection::NONE &&
		m_owner->m_sort_column_id == m_owner->hierarchy_column())
	{
		UIManager::invalidator()->dirty(m_owner, Invalidator::GEOMETRY);
	}
}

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
				TreeItem* hidden = pending[(int32_t)pending.size() - 1];
				pending.remove((int32_t)pending.size() - 1);
				if (hidden->m_selected)
				{
					hidden->m_selected = false;
					UIManager::invalidator()->dirty(hidden, Invalidator::REDRAW);
				}
				if (m_owner->m_focused_item == hidden)
				{
					m_owner->m_focused_item = this;
				}
				for (uint32_t index = 0; index < hidden->m_children_items.size(); index++)
				{
					pending.push_back(hidden->m_children_items[(int32_t)index]);
				}
			}
			m_owner->publish_selection_change(previous);
		}
		UIManager::invalidator()->dirty(m_owner, Invalidator::GEOMETRY);
		if (m_owner && !m_owner->m_deserializing)
		{
			UIManager::notifier()->push_event(new TreeExpansionEvent(m_node_id, m_expanded, m_owner));
		}
	}
}

void TreeItem::toggle()
{
	expanded(!m_expanded);
}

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

StyleCascadeMode TreeItem::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

void TreeItem::serialize(JsonIterator& it)
{
	it[StyleNames::TREEITEM_NODE_ID] = (int64_t)m_node_id;
	it[StyleNames::TREEITEM_TEXT] = text();
	it[StyleNames::TREEITEM_EXPANDED] = m_expanded;
	it[StyleNames::TREEITEM_SELECTED] = m_selected;
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	TextStyle::serialize(it);
	TreeItemStyle::serialize(it);
	PaddingStyle::serialize(it);
	if (m_icon.size() > 0)
	{
		it[StyleNames::TREEITEM_ICON] = m_icon;
	}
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

void TreeItem::unserialize(JsonIterator& it)
{
	CommonStyle::unserialize(it);
	WidgetStyle::unserialize(it);
	text(it[StyleNames::TREEITEM_TEXT] | "");
	m_expanded = it[StyleNames::TREEITEM_EXPANDED] | true;
	m_selected = it[StyleNames::TREEITEM_SELECTED] | false;
	TextStyle::unserialize(it);
	TreeItemStyle::unserialize(it);
	PaddingStyle::unserialize(it);
	m_icon = it[StyleNames::TREEITEM_ICON] | "";
	m_icon_slot_cache_valid = false;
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
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

Size TreeItem::content_size()
{
	Size result;
	if (m_owner && m_visible && !hidden())
	{
		uint64_t width = 0;
		for (size_t index = 0; index < m_owner->column_count(); index++)
		{
			width += (uint64_t)m_owner->column_width(m_owner->column_id(index)) << 6;
		}
		result.set_q6((Dim)(width > UINT32_MAX ? UINT32_MAX : width), row_height_q6());
	}
	return result;
}

void TreeItem::place(const Area& area, bool in_layout)
{
	compute_widget_placement(area, in_layout, 0);
}

void TreeItem::paint(const Region& parent_region)
{
	Region region(parent_region);
	region.intersect(m_foreclip);
	if (m_visible && !hidden() && region.is_inside(m_foreclip.position(), m_foreclip.size()) != Overlap::OUT && m_owner)
	{
		UIManager::renderer()->region(region);
		Coord origin = m_foreclip.x_q6();
		uint32_t item_depth = 0;
		TreeItem* ancestor = m_parent_item;
		while (ancestor)
		{
			item_depth++;
			ancestor = ancestor->m_parent_item;
		}
		for (size_t index = 0; index < m_owner->column_count(); index++)
		{
			uint64_t id = m_owner->column_id(index);
			Dim width = m_owner->column_width(id) << 6;
			Coord x = TableLayout::column_start(m_owner->m_columns, index, origin, 0);
			Area cell_area(x, m_foreclip.y_q6(), width, m_foreclip.height_q6(), false);
			Area content_area(cell_area);
			uint64_t left_padding = padding().left_q6();
			uint64_t horizontal_padding = left_padding + padding().right_q6();
			if (horizontal_padding >= content_area.width_q6() || left_padding > INT32_MAX)
			{
				content_area.size().width_q6(0);
			}
			else
			{
				content_area.position().move_q6((Coord)left_padding, 0);
				content_area.size().decrease_q6((Dim)horizontal_padding, 0);
			}
			uint64_t top_padding = padding().top_q6();
			uint64_t vertical_padding = top_padding + padding().bottom_q6();
			if (vertical_padding >= content_area.height_q6() || top_padding > INT32_MAX)
			{
				content_area.size().height_q6(0);
			}
			else
			{
				content_area.position().move_q6(0, (Coord)top_padding);
				content_area.size().decrease_q6(0, (Dim)vertical_padding);
			}
			String value;
			if (id == m_owner->hierarchy_column())
			{
				value = text();
				Coord indent = (Coord)(item_depth * (m_owner->indentation() << 6));
				Dim expander_slot_width = expander_slot_width_q6();
				if (has_children())
				{
					Area mark_area(content_area);
					mark_area.position().move_q6(indent, 0);
					mark_area.size().width_q6(expander_slot_width);
					String icon = expanded() ? expanded_icon() : collapsed_icon();
					Region mark_region(region);
					mark_region.intersect(content_area);
					mark_region.intersect(mark_area);
					uint32_t icon_color = m_selected ? expander_selected_color() : expander_color();
					paint_text(mark_region, icon, mark_area, stated_color(icon_color, m_owner->focused()), Align::ALIGN_DEFAULT);
				}
				Dim icon_slot_width = icon_slot_width_q6();
				if (icon_slot_width > 0)
				{
					// Node icon, drawn right of the expander slot
					Area node_icon_area(content_area);
					node_icon_area.position().move_q6(indent + (Coord)expander_slot_width, 0);
					node_icon_area.size().width_q6(icon_slot_width);
					Region node_icon_region(region);
					node_icon_region.intersect(content_area);
					node_icon_region.intersect(node_icon_area);
					uint32_t node_icon_color = m_selected ? expander_selected_color() : expander_color();
					paint_text(node_icon_region, resolved_icon(), node_icon_area, stated_color(node_icon_color, m_owner->focused()), Align::ALIGN_DEFAULT);
				}
				Dim inset = (Dim)indent + expander_slot_width + icon_slot_width + (m_owner->cell_spacing() << 6);
				if (inset >= content_area.width_q6())
				{
					content_area.size().width_q6(0);
				}
				else
				{
					content_area.position().move_q6((Coord)inset, 0);
					content_area.size().decrease_q6(inset, 0);
				}
			}
			else
			{
				value = cell(id);
			}
			uint32_t color = !enabled() ? stated_color(disabled_text_color(), m_owner->focused()) :
				(m_selected ? stated_color(selected_text_color(), m_owner->focused()) :
				(m_owner->m_hovered_item == this ? stated_color(hover_text_color(), m_owner->focused()) :
				stated_color(text_color(), m_owner->focused())));
			Region cell_region(region);
			cell_region.intersect(content_area);
			paint_text(cell_region, value, content_area, color, Align::ALIGN_LEFT);
		}
	}
}

Widget* TreeItem::hovered(const Region& parent_region, const Point& position)
{
	Region region(parent_region);
	region.intersect(m_foreclip);
	return m_visible && !hidden() && region.is_inside(position) != Overlap::OUT ? this : nullptr;
}

void TreeItem::paint_text(Region& region, const String& value, const Area& area, uint32_t color, Align align)
{
	if (value.size() > 0 && area.is_not_empty())
	{
		select_font();
		if (m_font.get())
		{
			TextBox box;
			String text_value(value);
			Area text_area(area);
			box.parse(text_area, *m_font, text_value, UINT32_MAX, UINT32_MAX, UINT32_MAX, align);
			UIManager::renderer()->region(region);
			Point text_position(text_area.position());
			if (m_owner && area.height_q6() > (m_owner->row_height() << 6))
			{
				Dim content_height = box.content_size().height_q6();
				if (content_height < area.height_q6())
				{
					text_position.move_q6(0, (Coord)((area.height_q6() - content_height) / 2));
				}
			}
			box.paint(*m_font, text_value, text_position, area, color);
		}
	}
}

Dim TreeItem::expander_slot_width_q6()
{
	Dim configured_width = expander_width() << 6;
	select_font();
	Font* selected_font = m_font.get();
	Dim result = configured_width;
	if (m_expander_slot_cache_valid &&
		m_cached_expander_width_q6 == configured_width &&
		m_cached_expander_font == selected_font &&
		m_cached_expanded_icon == expanded_icon() &&
		m_cached_collapsed_icon == collapsed_icon())
	{
		result = m_cached_expander_slot_width_q6;
	}
	else
	{
		if (selected_font)
		{
			TextBox box;
			Area measure_area(0, 0, 0, 0, false);
			String icon(expanded_icon());
			box.parse(measure_area, *selected_font, icon, UINT32_MAX, UINT32_MAX, UINT32_MAX, Align::ALIGN_LEFT);
			Dim expanded_width = box.content_size().width_q6();
			if (expanded_width > result)
			{
				result = expanded_width;
			}
			icon = collapsed_icon();
			box.parse(measure_area, *selected_font, icon, UINT32_MAX, UINT32_MAX, UINT32_MAX, Align::ALIGN_LEFT);
			Dim collapsed_width = box.content_size().width_q6();
			if (collapsed_width > result)
			{
				result = collapsed_width;
			}
		}
		m_cached_expander_slot_width_q6 = result;
		m_cached_expander_width_q6 = configured_width;
		m_cached_expander_font = selected_font;
		m_cached_expanded_icon = expanded_icon();
		m_cached_collapsed_icon = collapsed_icon();
		m_expander_slot_cache_valid = true;
	}
	return result;
}

// Set the item-specific icon
void TreeItem::icon(const String& value)
{
	if (!(m_icon == value))
	{
		m_icon = value;
		m_icon_slot_cache_valid = false;
		UIManager::invalidator()->dirty(m_owner ? (Widget*)m_owner : (Widget*)this, Invalidator::GEOMETRY);
	}
}

// Return the icon to display: item icon, else style icon by node state, else empty
String TreeItem::resolved_icon() const
{
	String result;
	if (m_icon.size() > 0)
	{
		result = m_icon;
	}
	else if (show_icons())
	{
		if (has_children())
		{
			result = m_expanded ? folder_open_icon() : folder_closed_icon();
		}
		else
		{
			result = leaf_icon();
		}
	}
	return result;
}

// Measure a rich text in Q6 pixels
Size TreeItem::measure_text_size_q6(const String& value)
{
	Size result;
	select_font();
	if (m_font.get() && value.size() > 0)
	{
		TextBox box;
		Area measure_area(0, 0, 0, 0, false);
		String text_value(value);
		box.parse(measure_area, *m_font, text_value, UINT32_MAX, UINT32_MAX, UINT32_MAX, Align::ALIGN_LEFT);
		result = box.content_size();
	}
	return result;
}

// Return the width reserved for the currently displayed icon
Dim TreeItem::icon_slot_width_q6()
{
	select_font();
	Font* selected_font = m_font.get();
	String icon = resolved_icon();
	String key = icon;
	if (!m_icon_slot_cache_valid || m_cached_icon_font != selected_font || !(m_cached_icon_key == key))
	{
		Size result = measure_text_size_q6(icon);
		m_cached_icon_slot_width_q6 = result.width_q6();
		m_cached_icon_height_q6 = result.height_q6();
		m_cached_icon_font = selected_font;
		m_cached_icon_key = key;
		m_icon_slot_cache_valid = true;
	}
	return m_cached_icon_slot_width_q6;
}

// Return the row height, respecting both the configured minimum and rich-text icon size
Dim TreeItem::row_height_q6()
{
	Dim result = m_owner ? (m_owner->row_height() << 6) : 0;
	icon_slot_width_q6();
	if (m_cached_icon_height_q6 > result)
	{
		result = m_cached_icon_height_q6;
	}
	uint64_t padded_height = (uint64_t)result + padding().top_q6() + padding().bottom_q6();
	result = (Dim)(padded_height > UINT32_MAX ? UINT32_MAX : padded_height);
	return result;
}

// Handle click on the item
void TreeItem::on_click(Widget*, const ClickEvent& event)
{
	if (m_owner && m_visible && enabled())
	{
		m_owner->m_focused_item = this;
		m_owner->focus_to(m_owner);
		Coord x = event.position().x_q6() - m_foreclip.x_q6();
		Coord hierarchy_x = 0;
		bool indicator_clicked = false;
		uint32_t item_depth = 0;
		TreeItem* ancestor = m_parent_item;
		while (ancestor)
		{
			item_depth++;
			ancestor = ancestor->m_parent_item;
		}
		for (size_t index = 0; index < m_owner->column_count(); index++)
		{
			uint64_t id = m_owner->column_id(index);
			if (id == m_owner->hierarchy_column())
			{
				Coord indent = (Coord)(item_depth * (m_owner->indentation() << 6));
				if (x >= hierarchy_x + indent && x <= hierarchy_x + indent + (Coord)expander_slot_width_q6() && has_children())
				{
					toggle();
					indicator_clicked = true;
				}
				else
				{
					indicator_clicked = false;
				}
			}
			hierarchy_x += (Coord)(m_owner->column_width(id) << 6);
		}
		if (!indicator_clicked)
		{
			if (m_owner->selection_mode() == ListSelectionMode::LIST_MULTI_SELECTION)
			{
				selected(!selected());
			}
			else if (m_owner->selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION)
			{
				m_owner->select(this);
			}
		}
	}
}
