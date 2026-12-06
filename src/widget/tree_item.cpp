#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeItem::TreeItem(Widget* parent, TreeGrid* owner, uint64_t id):
	Widget(StyleNames::TYPE_TREE_ITEM, parent, sizeof(TreeItem)),
	m_owner(owner),
	m_node_id(id)
{
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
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

const String& TreeItem::cell(uint64_t column_id) const
{
	static const String empty_value;
	const String* result = &empty_value;
	if (m_owner)
	{
		int32_t index = m_owner->column_index(column_id);
		if (index >= 0 && (uint64_t)index < m_cells.size() && column_id != m_owner->hierarchy_column())
		{
			result = &m_cells[(int32_t)index];
		}
	}
	return *result;
}

void TreeItem::cell(uint64_t column_id, const String& value)
{
	if (m_owner)
	{
		int32_t index = m_owner->column_index(column_id);
		if (index >= 0 && (uint64_t)index < m_cells.size() && column_id != m_owner->hierarchy_column())
		{
			m_cells[index] = value;
			UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
		}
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
	it["id"] = (int64_t)m_node_id;
	it["text"] = text();
	it["expanded"] = m_expanded;
	it["selected"] = m_selected;
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	TextStyle::serialize(it);
	TreeItemStyle::serialize(it);
	JsonIterator cells = it["cells"];
	if (m_owner)
	{
		for (uint32_t index = 0; index < m_cells.size(); index++)
		{
			cells[(int32_t)index] = m_cells[(int32_t)index];
		}
	}
	JsonIterator children = it["children"];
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
	text(it["text"] | "");
	m_expanded = it["expanded"] | true;
	m_selected = it["selected"] | false;
	TextStyle::unserialize(it);
	TreeItemStyle::unserialize(it);
	long long serialized_id = it["id"] | (long long)m_node_id;
	if (serialized_id > 0)
	{
		m_node_id = (uint64_t)serialized_id;
		if (m_owner && m_node_id >= m_owner->m_next_node_id)
		{
			m_owner->m_next_node_id = m_node_id + 1;
		}
	}
	JsonIterator cells = it["cells"];
	if (m_owner)
	{
		for (uint32_t index = 0; index < m_cells.size(); index++)
		{
			m_cells[(int32_t)index] = cells[(int32_t)index] | "";
		}
		JsonIterator children = it["children"];
		for (int32_t index = 0; index < children.count(); index++)
		{
			JsonIterator child_data = children[index];
			String child_text = child_data["text"] | "";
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
		result.set_q6((Dim)(width > UINT32_MAX ? UINT32_MAX : width), m_owner->row_height() << 6);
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
	region.intersect(m_backclip);
	if (m_visible && !hidden() && region.is_inside(m_backclip.position(), m_backclip.size()) != Overlap::OUT && m_owner)
	{
		UIManager::renderer()->region(region);
		if (!enabled())
		{
			RectRenderer::paint_rect(m_foreclip, disabled_color());
		}
		else if (m_selected)
		{
			RectRenderer::paint_rect(m_foreclip, selected_color());
		}
		else if (m_owner->m_hovered_item == this)
		{
			RectRenderer::paint_rect(m_foreclip, hover_color());
		}
		else
		{
			uint32_t color = (m_visible_index % 2 == 0) ? m_owner->m_alternating_row_color1 : m_owner->m_alternating_row_color2;
			RectRenderer::paint_rect(m_foreclip, color);
		}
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
			String value;
			if (id == m_owner->hierarchy_column())
			{
				value = text();
				Coord indent = (Coord)(item_depth * (m_owner->indentation() << 6));
				if (has_children())
				{
					Area mark_area(cell_area);
					mark_area.position().move_q6(indent, 0);
					mark_area.size().width_q6(indicator_size() << 6);
					String mark = expanded() ? "v" : ">";
					Region mark_region(region);
					mark_region.intersect(mark_area);
					paint_text(mark_region, mark, mark_area, indicator_color(), Align::ALIGN_DEFAULT);
				}
				Dim inset = (Dim)indent + (indicator_size() << 6) + (m_owner->cell_spacing() << 6);
				if (inset >= cell_area.width_q6())
				{
					cell_area.size().width_q6(0);
				}
				else
				{
					cell_area.position().move_q6((Coord)inset, 0);
					cell_area.size().decrease_q6(inset, 0);
				}
			}
			else
			{
				value = cell(id);
			}
			uint32_t color = !enabled() ? disabled_text_color() :
				(m_selected ? selected_text_color() : (m_owner->m_hovered_item == this ? hover_text_color() : text_color()));
			Region cell_region(region);
			cell_region.intersect(cell_area);
			paint_text(cell_region, value, cell_area, color, Align::ALIGN_LEFT);
			if (m_owner->grid_visible() && index + 1 < m_owner->column_count() && m_owner->grid_thickness() > 0)
			{
				Dim thickness = m_owner->grid_thickness() << 6;
				Area divider(x + (Coord)width - (Coord)thickness, m_foreclip.y_q6(), thickness, m_foreclip.height_q6(), false);
				Region divider_region(region);
				divider_region.intersect(divider);
				UIManager::renderer()->region(divider_region);
				RectRenderer::paint_rect(divider, m_owner->grid_color());
			}
		}
		if (m_owner->grid_visible() && m_owner->grid_thickness() > 0)
		{
			Dim thickness = m_owner->grid_thickness() << 6;
			Area divider(m_foreclip.x_q6(), m_foreclip.y_q6() + (Coord)m_foreclip.height_q6() - (Coord)thickness,
				m_foreclip.width_q6(), thickness, false);
			Region divider_region(region);
			divider_region.intersect(divider);
			UIManager::renderer()->region(divider_region);
			RectRenderer::paint_rect(divider, m_owner->grid_color());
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
			box.paint(*m_font, text_value, text_area.position(), area, color);
		}
	}
}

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
				if (x >= hierarchy_x + indent && x <= hierarchy_x + indent + (Coord)(indicator_size() << 6) && has_children())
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
