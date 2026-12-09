#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeGrid::TreeGrid(Widget* parent):
	ScrollableContent(StyleNames::TYPE_TREE_GRID, parent, sizeof(TreeGrid)),
	m_deserializing(false)
{
	UIManager::styles()->apply(this, (TextStyle*)this);
	UIManager::styles()->apply(this, (TreeGridStyle*)this);
	UIManager::styles()->apply(this, (PaddingStyle*)this);
	scroll_direction(SCROLL_ALL_DIRECTIONS);
	focusable(true);
	bind(this, &TreeGrid::on_key);
	bind(this, &TreeGrid::on_click);
	bind(this, &TreeGrid::on_touch);
}

TreeGrid::~TreeGrid()
{
}

uint64_t TreeGrid::add_column(const String& title, uint32_t width, uint32_t min_width, uint32_t max_width, bool resizable)
{
	uint64_t result = m_next_column_id++;
	Column column;
	column.id = result;
	column.title = title;
	uint64_t width_q6 = (uint64_t)width << 6;
	uint64_t min_width_q6 = (uint64_t)min_width << 6;
	uint64_t max_width_q6 = (uint64_t)max_width << 6;
	column.width = (Dim)(width_q6 > Size::MAX_SIZE ? Size::MAX_SIZE : width_q6);
	column.min_width = (Dim)(min_width_q6 > Size::MAX_SIZE ? Size::MAX_SIZE : min_width_q6);
	column.max_width = (Dim)(max_width_q6 > Size::MAX_SIZE ? Size::MAX_SIZE : max_width_q6);
	if (column.max_width < column.min_width)
	{
		column.max_width = column.min_width;
	}
	column.width = TableLayout::clamp_width(column.width, column.min_width, column.max_width);
	column.resizable = resizable;
	m_columns.push_back(column);
	Widget* child = m_children;
	while (child)
	{
		TreeItem* item = dynamic_cast<TreeItem*>(child);
		if (item)
		{
			item->m_cells.resize(m_columns.size());
		}
		child = child->next();
	}
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	return result;
}

bool TreeGrid::hierarchy_column(uint64_t id)
{
	bool result = false;
	if (m_hierarchy_column == 0 && m_roots.empty() && column_index(id) >= 0)
	{
		m_hierarchy_column = id;
		result = true;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
	return result;
}

uint64_t TreeGrid::column_id(size_t index) const
{
	uint64_t result = 0;
	if (index < m_columns.size())
	{
		result = m_columns[(int32_t)index].id;
	}
	return result;
}

uint32_t TreeGrid::column_width(uint64_t id) const
{
	uint32_t result = 0;
	int32_t index = column_index(id);
	if (index >= 0)
	{
		result = m_columns[index].width >> 6;
	}
	return result;
}

void TreeGrid::column_width(uint64_t id, uint32_t width)
{
	int32_t index = column_index(id);
	if (index >= 0)
	{
		Column& column = m_columns[index];
		uint64_t requested = (uint64_t)width << 6;
		Dim width_q6 = (Dim)(requested > Size::MAX_SIZE ? Size::MAX_SIZE : requested);
		width_q6 = TableLayout::clamp_width(width_q6, column.min_width, column.max_width);
		if (column.width != width_q6)
		{
			column.width = width_q6;
			UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		}
	}
}

// Size columns to fit their headers and item content
void TreeGrid::auto_size_columns()
{
	select_font();
	Widget* child = m_children;
	for (uint32_t column_index = 0; column_index < m_columns.size(); column_index++)
	{
		Column& column = m_columns[(int32_t)column_index];
		const Margin& header_padding = header_text_padding();
		uint64_t required_width_q6 = (uint64_t)header_padding.left_q6() + header_padding.right_q6();
		if (m_font.get())
		{
			TextBox box;
			Area measure_area(0, 0, 0, 0, false);
			String title(column.title);
			box.parse(measure_area, *m_font.get(), title, UINT32_MAX, UINT32_MAX, UINT32_MAX, Align::ALIGN_LEFT);
			required_width_q6 += box.content_size().width_q6();
		}

		child = m_children;
		while (child)
		{
			TreeItem* item = dynamic_cast<TreeItem*>(child);
			if (item)
			{
				String value = column.id == m_hierarchy_column ? item->text() : item->cell(column.id);
				Size text_size = item->measure_text_size_q6(value);
				uint64_t item_width_q6 = text_size.width_q6();
				if (column.id == m_hierarchy_column)
				{
					uint32_t depth = 0;
					TreeItem* ancestor = item->m_parent_item;
					while (ancestor)
					{
						depth++;
						ancestor = ancestor->m_parent_item;
					}

					Dim icon_width = item->icon_slot_width_q6();
					if (item->m_icon.size() == 0 && item->show_icons() && item->has_children())
					{
						Size icon_size = item->measure_text_size_q6(item->folder_open_icon());
						Dim alternate_width = item->measure_text_size_q6(item->folder_closed_icon()).width_q6();
						if (alternate_width > icon_size.width_q6())
						{
							icon_size.width_q6(alternate_width);
						}
						if (icon_size.width_q6() > icon_width)
						{
							icon_width = icon_size.width_q6();
						}
					}

					item_width_q6 += (uint64_t)depth * (indentation() << 6);
					item_width_q6 += item->expander_slot_width_q6();
					item_width_q6 += icon_width;
					item_width_q6 += cell_spacing() << 6;
				}
				item_width_q6 += item->padding().left_q6() + item->padding().right_q6();
				if (item_width_q6 > required_width_q6)
				{
					required_width_q6 = item_width_q6;
				}
			}
			child = child->next();
		}

		uint64_t required_width = (required_width_q6 + 63) >> 6;
		if (required_width > UINT32_MAX)
		{
			required_width = UINT32_MAX;
		}
		column_width(column.id, (uint32_t)required_width);
	}
}

int32_t TreeGrid::column_index(uint64_t id) const
{
	int32_t result = -1;
	for (uint32_t index = 0; index < m_columns.size(); index++)
	{
		if (m_columns[(int32_t)index].id == id)
		{
			result = (int32_t)index;
			break;
		}
	}
	return result;
}

TreeItem* TreeGrid::append(const String& value)
{
	return insert(nullptr, (int)m_roots.size(), value);
}

TreeItem* TreeGrid::insert(TreeItem* parent_item, int index, const String& value)
{
	TreeItem* result = nullptr;
	bool valid_parent = !parent_item || contains(parent_item);
	Vector<TreeItem*>* siblings = parent_item ? &parent_item->m_children_items : &m_roots;
	if (m_hierarchy_column != 0 && valid_parent && index >= 0 && index <= (int)siblings->size())
	{
		result = new TreeItem(this, this, m_next_node_id++);
		result->text(value);
		result->m_parent_item = parent_item;
		result->m_cells.resize(m_columns.size());
		if (index == (int)siblings->size())
		{
			siblings->push_back(result);
		}
		else
		{
			siblings->insert(index, result);
		}
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
	return result;
}

TreeItem* TreeGrid::root_at(int index) const
{
	TreeItem* result = nullptr;
	if (index >= 0 && (uint32_t)index < m_roots.size())
	{
		result = m_roots[index];
	}
	return result;
}

bool TreeGrid::contains(const TreeItem* item) const
{
	bool result = false;
	if (item && item->m_owner == this)
	{
		Widget* child = m_children;
		while (child && !result)
		{
			result = child == item;
			child = child->next();
		}
	}
	return result;
}

bool TreeGrid::is_logically_visible(const TreeItem* item) const
{
	bool result = contains(item);
	const TreeItem* current = item;
	while (current && result)
	{
		if (current->hidden() || (current->m_parent_item && !current->m_parent_item->expanded()))
		{
			result = false;
		}
		current = current->m_parent_item;
	}
	return result;
}

void TreeGrid::append_visible(TreeItem* item, Vector<TreeItem*>& items) const
{
	Vector<TreeItem*> pending;
	if (item && !item->hidden())
	{
		pending.push_back(item);
	}
	while (!pending.empty())
	{
		TreeItem* current = pending[(int32_t)pending.size() - 1];
		pending.remove((int32_t)pending.size() - 1);
		items.push_back(current);
		if (current->m_expanded)
		{
			for (int32_t index = (int32_t)current->m_children_items.size() - 1; index >= 0; index--)
			{
				TreeItem* child = current->m_children_items[index];
				if (!child->hidden()) { pending.push_back(child); }
			}
		}
	}
}

Vector<TreeItem*> TreeGrid::visible_items() const
{
	Vector<TreeItem*> result;
	for (uint32_t index = 0; index < m_roots.size(); index++)
	{
		append_visible(m_roots[(int32_t)index], result);
	}
	return result;
}

Vector<TreeItem*> TreeGrid::selected_items() const
{
	Vector<TreeItem*> result;
	Vector<TreeItem*> visible = visible_items();
	for (uint32_t index = 0; index < visible.size(); index++)
	{
		TreeItem* item = visible[(int32_t)index];
		if (item->m_selected)
		{
			result.push_back(item);
		}
	}
	return result;
}

Vector<uint64_t> TreeGrid::selection_ids() const
{
	Vector<uint64_t> result;
	Vector<TreeItem*> visible = visible_items();
	for (uint32_t index = 0; index < visible.size(); index++)
	{
		TreeItem* item = visible[(int32_t)index];
		if (item->m_selected)
		{
			result.push_back(item->node_id());
		}
	}
	return result;
}

void TreeGrid::publish_selection_change(const Vector<uint64_t>& previous)
{
	if (!m_deserializing)
	{
		Vector<uint64_t> current = selection_ids();
		bool changed = previous.size() != current.size();
		for (uint32_t index = 0; index < previous.size() && !changed; index++)
		{
			bool found = false;
			for (uint32_t current_index = 0; current_index < current.size(); current_index++)
			{
				if (previous[(int32_t)index] == current[(int32_t)current_index])
				{
					found = true;
					break;
				}
			}
			changed = !found;
		}
		if (changed)
		{
			UIManager::notifier()->push_event(new TreeSelectionEvent(previous, current, this));
		}
	}
}

TreeItem* TreeGrid::selected_item() const
{
	TreeItem* result = nullptr;
	if (selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION)
	{
		Vector<TreeItem*> selected = selected_items();
		if (!selected.empty())
		{
			result = selected[0];
		}
	}
	return result;
}

void TreeGrid::select_internal(TreeItem* item, bool selected)
{
	if (selection_mode() != ListSelectionMode::LIST_NO_SELECTION && is_logically_visible(item) &&
		(!selected || item->enabled()) && item->m_selected != selected)
	{
		Vector<uint64_t> previous = selection_ids();
		if (selected && selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION)
		{
			Widget* child = m_children;
			while (child)
			{
				TreeItem* candidate = dynamic_cast<TreeItem*>(child);
				if (candidate && candidate != item && candidate->m_selected)
				{
					candidate->m_selected = false;
					UIManager::invalidator()->dirty(candidate, Invalidator::REDRAW);
				}
				child = child->next();
			}
		}
		item->m_selected = selected;
		UIManager::invalidator()->dirty(item, Invalidator::REDRAW);
		publish_selection_change(previous);
	}
}

void TreeGrid::select(TreeItem* item)
{
	select_internal(item, true);
}

void TreeGrid::unselect(TreeItem* item)
{
	select_internal(item, false);
}

void TreeGrid::clear_selection()
{
	Vector<uint64_t> previous = selection_ids();
	Widget* child = m_children;
	while (child)
	{
		TreeItem* item = dynamic_cast<TreeItem*>(child);
		if (item && item->m_selected)
		{
			item->m_selected = false;
			UIManager::invalidator()->dirty(item, Invalidator::REDRAW);
		}
		child = child->next();
	}
	publish_selection_change(previous);
}

void TreeGrid::remove_subtree(TreeItem* item)
{
	if (item)
	{
		Vector<TreeItem*> pending;
		Vector<TreeItem*> subtree;
		pending.push_back(item);
		while (!pending.empty())
		{
			TreeItem* current = pending[(int32_t)pending.size() - 1];
			pending.remove((int32_t)pending.size() - 1);
			subtree.push_back(current);
			for (uint32_t index = 0; index < current->m_children_items.size(); index++)
			{
				pending.push_back(current->m_children_items[(int32_t)index]);
			}
		}
		for (int32_t index = (int32_t)subtree.size() - 1; index >= 0; index--)
		{
			subtree[index]->m_children_items.clear();
			delete subtree[index];
		}
	}
}

void TreeGrid::remove(TreeItem* item)
{
	if (contains(item))
	{
		Vector<uint64_t> previous = selection_ids();
		bool focused_in_subtree = false;
		TreeItem* current = m_focused_item;
		while (current)
		{
			if (current == item)
			{
				focused_in_subtree = true;
				break;
			}
			current = current->m_parent_item;
		}
		if (focused_in_subtree)
		{
			m_focused_item = item->m_parent_item;
		}
		current = m_hovered_item;
		while (current)
		{
			if (current == item)
			{
				m_hovered_item = nullptr;
				break;
			}
			current = current->m_parent_item;
		}
		if (m_pending_scroll_item)
		{
			current = m_pending_scroll_item;
			while (current && current != item)
			{
				current = current->m_parent_item;
			}
			if (current == item)
			{
				m_pending_scroll_item = nullptr;
			}
		}
		Vector<TreeItem*>& siblings = item->m_parent_item ? item->m_parent_item->m_children_items : m_roots;
		for (uint32_t index = 0; index < siblings.size(); index++)
		{
			if (siblings[(int32_t)index] == item)
			{
				siblings.remove((int32_t)index);
				break;
			}
		}
		remove_subtree(item);
		publish_selection_change(previous);
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

void TreeGrid::clear()
{
	Vector<uint64_t> previous = selection_ids();
	while (!m_roots.empty())
	{
		remove_subtree(m_roots[(int32_t)m_roots.size() - 1]);
		m_roots.remove((int32_t)m_roots.size() - 1);
	}
	m_focused_item = nullptr;
	m_hovered_item = nullptr;
	m_pending_scroll_item = nullptr;
	publish_selection_change(previous);
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
}

void TreeGrid::expand_all()
{
	Widget* child = m_children;
	while (child)
	{
		TreeItem* item = dynamic_cast<TreeItem*>(child);
		if (item)
		{
			item->expanded(true);
		}
		child = child->next();
	}
}

void TreeGrid::collapse_all()
{
	Widget* child = m_children;
	while (child)
	{
		TreeItem* item = dynamic_cast<TreeItem*>(child);
		if (item)
		{
			item->expanded(false);
		}
		child = child->next();
	}
}

void TreeGrid::scroll_to(TreeItem* item)
{
	if (is_logically_visible(item))
	{
		m_pending_scroll_item = item;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

Size TreeGrid::content_size()
{
	uint64_t width = TableLayout::total_width(m_columns);
	uint64_t height = header_total_height_q6();
	Vector<TreeItem*> items = visible_items();
	for (uint32_t index = 0; index < items.size(); index++)
	{
		height += items[(int32_t)index]->row_height_q6();
	}
	Size result = ScrollableContent::content_size();
	if (m_size.is_width_undefined())
	{
		uint64_t desired = width + padding().left_q6() + padding().right_q6() + ((uint64_t)thickness_q6() << 1);
		result.width_q6((Dim)(desired > UINT32_MAX ? UINT32_MAX : desired));
	}
	if (m_size.is_height_undefined())
	{
		uint64_t desired = height + padding().top_q6() + padding().bottom_q6() + ((uint64_t)thickness_q6() << 1);
		result.height_q6((Dim)(desired > UINT32_MAX ? UINT32_MAX : desired));
	}
	return result;
}

StyleCascadeMode TreeGrid::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

void TreeGrid::serialize(JsonIterator& it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	ScrollableContent::serialize(it);
	TextStyle::serialize(it);
	TreeGridStyle::serialize(it);
	PaddingStyle::serialize(it);
	JsonIterator columns = it[StyleNames::TREEGRID_COLUMNS];
	for (uint32_t index = 0; index < m_columns.size(); index++)
	{
		Column& column = m_columns[(int32_t)index];
		columns[(int32_t)index][StyleNames::TREEGRID_COLUMN_ID] = (int64_t)column.id;
		columns[(int32_t)index][StyleNames::TREEGRID_COLUMN_TITLE] = column.title;
		columns[(int32_t)index][StyleNames::TREEGRID_COLUMN_WIDTH] = (int64_t)column.width;
		columns[(int32_t)index][StyleNames::TREEGRID_COLUMN_MIN_WIDTH] = (int64_t)column.min_width;
		columns[(int32_t)index][StyleNames::TREEGRID_COLUMN_MAX_WIDTH] = (int64_t)column.max_width;
		columns[(int32_t)index][StyleNames::TREEGRID_COLUMN_RESIZABLE] = column.resizable;
	}
	it[StyleNames::TREEGRID_HIERARCHY_COLUMN] = (int64_t)m_hierarchy_column;
	JsonIterator roots = it[StyleNames::TREEGRID_ROOTS];
	for (uint32_t index = 0; index < m_roots.size(); index++)
	{
		JsonIterator root = roots[(int32_t)index];
		m_roots[(int32_t)index]->serialize(root);
	}
}

void TreeGrid::unserialize(JsonIterator& it)
{
	m_deserializing = true;
	clear();
	m_columns.clear();
	m_hierarchy_column = 0;
	ScrollableContent::unserialize(it);
	TextStyle::unserialize(it);
	TreeGridStyle::unserialize(it);
	PaddingStyle::unserialize(it);
	JsonIterator columns = it[StyleNames::TREEGRID_COLUMNS];
	for (int32_t index = 0; index < columns.count(); index++)
	{
		JsonIterator column_data = columns[index];
		Column column;
		column.id = (uint64_t)(long long)(column_data[StyleNames::TREEGRID_COLUMN_ID] | (long long)m_next_column_id);
		column.title = column_data[StyleNames::TREEGRID_COLUMN_TITLE] | "";
		column.width = (Dim)(column_data[StyleNames::TREEGRID_COLUMN_WIDTH] | (long long)(100 << 6));
		column.min_width = (Dim)(column_data[StyleNames::TREEGRID_COLUMN_MIN_WIDTH] | (long long)(20 << 6));
		column.max_width = (Dim)(column_data[StyleNames::TREEGRID_COLUMN_MAX_WIDTH] | (long long)UINT32_MAX);
		column.resizable = column_data[StyleNames::TREEGRID_COLUMN_RESIZABLE] | true;
		if (column.id >= m_next_column_id)
		{
			m_next_column_id = column.id + 1;
		}
		m_columns.push_back(column);
	}
	m_hierarchy_column = (uint64_t)(long long)(it[StyleNames::TREEGRID_HIERARCHY_COLUMN] | (long long)0);
	JsonIterator roots = it[StyleNames::TREEGRID_ROOTS];
	for (int32_t index = 0; index < roots.count(); index++)
	{
		JsonIterator root_data = roots[index];
		String value = root_data["text"] | "";
		TreeItem* root_item = append(value);
		if (root_item)
		{
			root_item->unserialize(root_data);
		}
	}
	m_deserializing = false;
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

Dim TreeGrid::scroll_viewport_inset_top_q6() const
{
	return header_total_height_q6();
}

Dim TreeGrid::header_total_height_q6() const
{
	uint64_t height = (uint64_t)m_header_height + header_text_padding().top_q6() + header_text_padding().bottom_q6();
	return (Dim)(height > UINT32_MAX ? UINT32_MAX : height);
}

void TreeGrid::paint_content_overlay(const Region& parent_region)
{
	Region viewport(parent_region);
	UIManager::renderer()->region(viewport);
	Vector<TreeItem*> items = visible_items();
	Dim thickness = grid_thickness() << 6;
	Coord origin_x = m_contentclip.x_q6() - scroll_position().x_q6();
	for (uint32_t row = 0; row < items.size(); row++)
	{
		TreeItem* item = items[(int32_t)row];
		const Area& row_clip = item->foreclip();
		Region row_region(viewport);
		row_region.intersect(row_clip);
		if (row_region.is_inside(row_clip.position(), row_clip.size()) != Overlap::OUT)
		{
			uint32_t background = !item->enabled() ? item->stated_color(item->disabled_color(), focused()) :
				(item->selected() ? item->stated_color(item->selected_color(), focused()) :
				(m_hovered_item == item ? item->stated_color(item->hover_color(), focused()) :
				stated_color((row % 2 == 0) ? m_alternating_row_color1 : m_alternating_row_color2, focused())));
			UIManager::renderer()->region(row_region);
			RectRenderer::paint_rect(row_clip, background);

			if (grid_visible() && thickness > 0)
			{
				Coord x = origin_x;
				for (uint32_t column = 0; column + 1 < m_columns.size(); column++)
				{
					x += (Coord)m_columns[(int32_t)column].width;
					Area divider(x - (Coord)thickness, row_clip.y_q6(), thickness, row_clip.height_q6(), false);
					Region divider_region(row_region);
					divider_region.intersect(divider);
					UIManager::renderer()->region(divider_region);
					RectRenderer::paint_rect(divider, stated_color(grid_color(), focused()));
				}
				Area divider(row_clip.x_q6(), row_clip.y_q6() + (Coord)row_clip.height_q6() - (Coord)thickness,
					row_clip.width_q6(), thickness, false);
				Region divider_region(row_region);
				divider_region.intersect(divider);
				UIManager::renderer()->region(divider_region);
				RectRenderer::paint_rect(divider, stated_color(grid_color(), focused()));
			}
		}
	}
	UIManager::renderer()->region(viewport);
}

void TreeGrid::space_occupied(Point& min_position, Point& max_position)
{
	Vector<TreeItem*> items = visible_items();
	for (uint32_t index = 0; index < items.size(); index++)
	{
		TreeItem* item = items[(int32_t)index];
		Point position = item->position();
		Size size = item->content_size();
		if (position.x_q6() + (Coord)size.width_q6() > max_position.x_q6())
		{
			max_position.x_q6(position.x_q6() + (Coord)size.width_q6());
		}
		if (position.y_q6() + (Coord)size.height_q6() > max_position.y_q6())
		{
			max_position.y_q6(position.y_q6() + (Coord)size.height_q6());
		}
	}
}

void TreeGrid::place(const Area& area, bool in_layout)
{
	Vector<TreeItem*> items = visible_items();
	uint64_t total_width = TableLayout::total_width(m_columns);
	Dim width_q6 = (Dim)(total_width > UINT32_MAX ? UINT32_MAX : total_width);
	uint64_t total_height = 0;
	for (uint32_t index = 0; index < items.size(); index++)
	{
		total_height += items[(int32_t)index]->row_height_q6();
	}
	Dim height_q6 = (Dim)(total_height > UINT32_MAX ? UINT32_MAX : total_height);
	Size expected_scroll_size(width_q6, height_q6, false);
	const Size& current_scroll_size = scroll_size();
	if (current_scroll_size.width_q6() != expected_scroll_size.width_q6() ||
		current_scroll_size.height_q6() != expected_scroll_size.height_q6())
	{
		scroll_size(expected_scroll_size);
	}

	Widget* child = m_children;
	while (child)
	{
		TreeItem* item = dynamic_cast<TreeItem*>(child);
		if (item)
		{
			item->m_visible = false;
			item->size_q6(0, 0);
		}
		child = child->next();
	}

	Coord y = 0;
	for (uint32_t index = 0; index < items.size(); index++)
	{
		TreeItem* item = items[(int32_t)index];
		item->m_visible = true;
		item->m_visible_index = index;
		item->position_q6(0, y);
		Dim row_height = item->row_height_q6();
		item->size_q6(width_q6, row_height);
		y += (Coord)row_height;
	}
	ScrollableContent::place(area, in_layout);
	if (m_pending_scroll_item && is_logically_visible(m_pending_scroll_item))
	{
		const Area& target = m_pending_scroll_item->foreclip();
		Coord shift_y = calc_shift_focus(target.y_q6(), target.height_q6(),
			m_contentclip.y_q6(), m_contentclip.height_q6());
		if (shift_y != 0)
		{
			Point position(m_scroll_position);
			position.move_q6(0, shift_y);
			scroll_position(position);
			ScrollableContent::place(area, in_layout);
		}
		m_pending_scroll_item = nullptr;
	}
}

void TreeGrid::draw_text(const Region& region, const String& value, const Area& area, uint32_t color, Align align)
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
			Region text_region(region);
			UIManager::renderer()->region(text_region);
			Point text_position(text_area.position());
			Dim text_height = box.content_size().height_q6();
			if (text_height < area.height_q6())
			{
				text_position.move_q6(0, (Coord)(area.height_q6() - text_height) / 2);
			}
			box.paint(*m_font, text_value, text_position, area, color);
		}
	}
}

void TreeGrid::draw_header(const Region& parent_region)
{
	Region region(parent_region);
	Area header(m_foreclip.position(), m_foreclip.size());
	Dim total_header_height = header_total_height_q6();
	Dim header_height = total_header_height < header.height_q6() ? total_header_height : header.height_q6();
	header.size().height_q6(header_height);
	region.intersect(header);
	if (region.is_inside(header.position(), header.size()) != Overlap::OUT)
	{
		UIManager::renderer()->region(region);
		RectRenderer::paint_rect(header, stated_color(m_header_color, focused()));
		Coord origin = header.x_q6() + (Coord)padding().left_q6() + (Coord)thickness_q6();
		for (uint32_t index = 0; index < m_columns.size(); index++)
		{
			Column& column = m_columns[(int32_t)index];
			Coord x = TableLayout::column_start(m_columns, index, origin, scroll_position().x_q6());
			Area cell(x, header.y_q6(), column.width, header_height, false);
			Area text_area(cell);
			const Margin& header_padding = header_text_padding();
			uint64_t left_padding = header_padding.left_q6();
			uint64_t horizontal_padding = left_padding + header_padding.right_q6();
			if (horizontal_padding >= text_area.width_q6() || left_padding > INT32_MAX)
			{
				text_area.size().width_q6(0);
			}
			else
			{
				text_area.position().move_q6((Coord)left_padding, 0);
				text_area.size().decrease_q6((Dim)horizontal_padding, 0);
			}
			uint64_t top_padding = header_padding.top_q6();
			uint64_t vertical_padding = top_padding + header_padding.bottom_q6();
			if (vertical_padding >= text_area.height_q6() || top_padding > INT32_MAX)
			{
				text_area.size().height_q6(0);
			}
			else
			{
				text_area.position().move_q6(0, (Coord)top_padding);
				text_area.size().decrease_q6(0, (Dim)vertical_padding);
			}
			Region cell_region(region);
			cell_region.intersect(text_area);
			draw_text(cell_region, column.title, text_area, stated_color(text_color(), focused()), Align::ALIGN_LEFT);
			if (grid_visible() && grid_thickness() > 0)
			{
				Dim thickness = grid_thickness() << 6;
				Area divider(x + (Coord)column.width - (Coord)thickness, header.y_q6(), thickness, header_height, false);
				Region divider_region(region);
				divider_region.intersect(divider);
				UIManager::renderer()->region(divider_region);
				RectRenderer::paint_rect(divider, stated_color(grid_color(), focused()));
			}
		}
	}
}

void TreeGrid::paint(const Region& parent_region)
{
	ScrollableContent::paint(parent_region);
	draw_header(parent_region);
}

Widget* TreeGrid::hovered(const Region& parent_region, const Point& position)
{
	Region region(parent_region);
	region.intersect(m_foreclip);
	Widget* result = nullptr;
	if (region.is_inside(position) != Overlap::OUT)
	{
		result = this;
		Area header(m_foreclip.position(), m_foreclip.size());
		header.size().height_q6(header_total_height_q6());
		if (position.y_q6() >= header.y_q6() + (Coord)header.height_q6())
		{
			Vector<TreeItem*> items = visible_items();
			for (uint32_t index = 0; index < items.size(); index++)
			{
				Widget* hovered_item = items[(int32_t)index]->hovered(region, position);
				if (hovered_item)
				{
					result = hovered_item;
					break;
				}
			}
		}
	}
	TreeItem* hovered_item = dynamic_cast<TreeItem*>(result);
	if (hovered_item != m_hovered_item)
	{
		if (m_hovered_item) { UIManager::invalidator()->dirty(m_hovered_item, Invalidator::REDRAW); }
		if (hovered_item) { UIManager::invalidator()->dirty(hovered_item, Invalidator::REDRAW); }
		m_hovered_item = hovered_item;
	}
	return result;
}

void TreeGrid::on_click(Widget*, const ClickEvent& event)
{
	Coord header_bottom = m_foreclip.y_q6() + (Coord)header_total_height_q6();
	if (event.position().y_q6() >= m_foreclip.y_q6() && event.position().y_q6() < header_bottom)
	{
		int32_t index = TableLayout::hit_column(m_columns, event.position().x_q6(),
			m_foreclip.x_q6() + (Coord)padding().left_q6() + (Coord)thickness_q6(), scroll_position().x_q6());
		if (index >= 0)
		{
			Column& column = m_columns[index];
			Coord boundary = TableLayout::column_start(m_columns, (size_t)index, m_foreclip.x_q6() +
				(Coord)padding().left_q6() + (Coord)thickness_q6(), scroll_position().x_q6()) + (Coord)column.width;
			if (!(column.resizable &&
				event.position().x_q6() >= boundary - (8 << 6)))
			{
				UIManager::notifier()->push_event(new TreeColumnHeaderEvent(column.id, this));
			}
		}
	}
}

void TreeGrid::on_touch(Widget*, const TouchEvent& event)
{
	if (event.state() == TouchEvent::TOUCH_DOWN)
	{
		m_resize_column = -1;
		Coord header_bottom = m_foreclip.y_q6() + (Coord)header_total_height_q6();
		if (event.position().y_q6() >= m_foreclip.y_q6() && event.position().y_q6() < header_bottom)
		{
			int32_t resize_candidate = -1;
			int64_t closest_distance = (8 << 6) + 1;
			Coord candidate_boundary = 0;
			for (int32_t index = 0; index < (int32_t)m_columns.size(); index++)
			{
				Column& column = m_columns[(int32_t)index];
				Coord boundary = TableLayout::column_start(m_columns, (size_t)index, m_foreclip.x_q6() +
					(Coord)padding().left_q6() + (Coord)thickness_q6(), scroll_position().x_q6()) + (Coord)column.width;
				int64_t distance = (int64_t)event.position().x_q6() - boundary;
				if (distance < 0)
				{
					distance = -distance;
				}

				bool select_candidate = column.resizable && distance <= (8 << 6) &&
					distance < closest_distance;
				if (column.resizable && distance <= (8 << 6) && distance == closest_distance &&
					boundary == candidate_boundary && resize_candidate >= 0)
				{
					bool candidate_is_collapsed = column.width == 0;
					bool selected_is_collapsed = m_columns[resize_candidate].width == 0;
					if (candidate_is_collapsed != selected_is_collapsed)
					{
						select_candidate = event.position().x_q6() >= boundary ?
							candidate_is_collapsed : !candidate_is_collapsed;
					}
					else
					{
						select_candidate = index < resize_candidate;
					}
				}

				if (select_candidate)
				{
					resize_candidate = index;
					closest_distance = distance;
					candidate_boundary = boundary;
				}
			}
			if (resize_candidate >= 0)
			{
				m_resize_column = resize_candidate;
				m_resize_start_x = event.position().x_q6();
				m_resize_start_width = m_columns[resize_candidate].width;
				UIManager::notifier()->capture_touch(this);
			}
		}
	}
	else if (event.state() == TouchEvent::TOUCH_MOVE && m_resize_column >= 0)
	{
		Column& column = m_columns[m_resize_column];
		int64_t requested = (int64_t)m_resize_start_width + event.position().x_q6() - m_resize_start_x;
		if (requested < column.min_width) { requested = column.min_width; }
		if (requested > column.max_width) { requested = column.max_width; }
		Dim new_width = (Dim)requested;
		if (new_width != column.width)
		{
			column.width = new_width;
			UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		}
	}
	else if (event.state() == TouchEvent::TOUCH_UP && m_resize_column >= 0)
	{
		Column& column = m_columns[m_resize_column];
		if (column.width != m_resize_start_width)
		{
			UIManager::notifier()->push_event(new TreeColumnResizeEvent(column.id, column.width >> 6, this));
		}
		m_resize_column = -1;
		UIManager::notifier()->release_touch(this);
	}
}

void TreeGrid::on_key(Widget*, const KeyEvent& event)
{
	if (focused() && event.state() == KeyEvent::KEY_DOWN)
	{
		Vector<TreeItem*> items = visible_items();
		int32_t index = -1;
		for (uint32_t item_index = 0; item_index < items.size(); item_index++)
		{
			if (items[(int32_t)item_index] == m_focused_item)
			{
				index = (int32_t)item_index;
				break;
			}
		}
		wchar_t key = event.key();
		if (key == (wchar_t)ReservedKey::KEY_DOWN || key == (wchar_t)ReservedKey::KEY_UP ||
			key == (wchar_t)ReservedKey::KEY_HOME || key == (wchar_t)ReservedKey::KEY_END)
		{
			int32_t direction = (key == (wchar_t)ReservedKey::KEY_UP || key == (wchar_t)ReservedKey::KEY_END) ? -1 : 1;
			int32_t candidate = index;
			if (key == (wchar_t)ReservedKey::KEY_HOME) { candidate = 0; direction = 1; }
			else if (key == (wchar_t)ReservedKey::KEY_END) { candidate = (int32_t)items.size() - 1; direction = -1; }
			else if (candidate < 0) { candidate = direction > 0 ? 0 : (int32_t)items.size() - 1; }
			else { candidate += direction; }
			while (candidate >= 0 && candidate < (int32_t)items.size() && !items[candidate]->enabled())
			{
				candidate += direction;
			}
			if (candidate >= 0 && candidate < (int32_t)items.size())
			{
				m_focused_item = items[candidate];
				if (selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION)
				{
					select(m_focused_item);
				}
				scroll_to(m_focused_item);
			}
		}
		else if (m_focused_item && is_logically_visible(m_focused_item) && m_focused_item->enabled())
		{
			if (key == (wchar_t)ReservedKey::KEY_RIGHT)
			{
				if (m_focused_item->has_children() && !m_focused_item->expanded())
				{
					m_focused_item->expanded(true);
				}
				else if (m_focused_item->expanded() && !m_focused_item->m_children_items.empty())
				{
					TreeItem* child = nullptr;
					for (uint32_t child_index = 0; child_index < m_focused_item->m_children_items.size() && !child; child_index++)
					{
						TreeItem* candidate = m_focused_item->m_children_items[(int32_t)child_index];
						if (candidate->enabled() && is_logically_visible(candidate))
						{
							child = candidate;
						}
					}
					if (child)
					{
						m_focused_item = child;
						if (selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION) { select(child); }
						scroll_to(child);
					}
				}
			}
			else if (key == (wchar_t)ReservedKey::KEY_LEFT)
			{
				if (m_focused_item->has_children() && m_focused_item->expanded())
				{
					m_focused_item->expanded(false);
				}
				else if (m_focused_item->m_parent_item)
				{
					TreeItem* parent_item = m_focused_item->m_parent_item;
					while (parent_item && (!parent_item->enabled() || !is_logically_visible(parent_item)))
					{
						parent_item = parent_item->m_parent_item;
					}
					if (parent_item)
					{
						m_focused_item = parent_item;
						if (selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION) { select(m_focused_item); }
						scroll_to(m_focused_item);
					}
				}
			}
			else if (key == (wchar_t)ReservedKey::KEY_SPACE)
			{
				if (selection_mode() == ListSelectionMode::LIST_MULTI_SELECTION)
				{
					m_focused_item->selected(!m_focused_item->selected());
				}
				else if (selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION)
				{
					select(m_focused_item);
				}
			}
			else if (key == (wchar_t)ReservedKey::KEY_ENTER && m_focused_item->has_children())
			{
				m_focused_item->toggle();
			}
		}
	}
}
