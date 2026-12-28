#include "berialdraw_imp.hpp"

using namespace berialdraw;

TableView::TableView(Widget * parent):
	ScrollableContent(StyleNames::TYPE_TABLE_VIEW, parent, sizeof(TableView)),
	m_grid(nullptr),
	m_table_view_modified(1)
{
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (GridStyle*)this);
	UIManager::styles()->apply(this, (TableViewStyle*)this);
	UIManager::styles()->apply(this, (TextStyle*)this);

	// Create internal grid directly as a child of TableView
	m_grid = new Grid(this);
	bind(this, &TableView::on_touch);
}

TableView::~TableView()
{
}

/** Serialize the content of widget into json */
void TableView::serialize(JsonIterator& it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	ScrollableContent::serialize(it);
	GridStyle::serialize(it);
	TableViewStyle::serialize(it);
	TextStyle::serialize(it);
	it[StyleNames::TABLEVIEW_HEADER_VISIBLE] = m_header_visible;
	JsonIterator columns = it["columns"];
	for (uint32_t index = 0; index < m_columns.size(); index++)
	{
		TableColumn& column = m_columns[(int32_t)index];
		columns[(int32_t)index]["id"] = (int64_t)column.id;
		columns[(int32_t)index]["title"] = column.title;
		columns[(int32_t)index]["width"] = (int64_t)column.width;
		columns[(int32_t)index]["min_width"] = (int64_t)column.min_width;
		columns[(int32_t)index]["max_width"] = (int64_t)column.max_width;
		columns[(int32_t)index]["resizable"] = column.resizable;
	}
}

/** Unserialize the content of widget from json */
void TableView::unserialize(JsonIterator& it)
{
	ScrollableContent::unserialize(it);
	GridStyle::unserialize(it);
	TableViewStyle::unserialize(it);
	TextStyle::unserialize(it);
	m_header_visible = it[StyleNames::TABLEVIEW_HEADER_VISIBLE] | false;
	scroll_direction(m_header_visible ? SCROLL_ALL_DIRECTIONS : SCROLL_VERTICAL);
	scroll_size(Size());
	if (m_grid)
	{
		for (uint32_t index = 0; index < m_columns.size(); index++)
		{
			m_grid->m_cells.column_width_override((Dim)index, 0);
		}
	}
	m_columns.clear();
	JsonIterator columns = it["columns"];
	for (int32_t index = 0; index < columns.count(); index++)
	{
		JsonIterator data = columns[index];
		TableColumn column;
		column.id = (uint64_t)(long long)(data["id"] | (long long)m_next_column_id);
		column.title = data["title"] | "";
		column.width = (Dim)(data["width"] | (long long)(100 << 6));
		column.min_width = (Dim)(data["min_width"] | (long long)(20 << 6));
		column.max_width = (Dim)(data["max_width"] | (long long)UINT32_MAX);
		column.resizable = data["resizable"] | true;
		if (column.id >= m_next_column_id) { m_next_column_id = column.id + 1; }
		m_columns.push_back(column);
		if (m_grid) { m_grid->m_cells.column_width_override((Dim)index, column.width); }
	}
}

StyleCascadeMode TableView::style_cascade_mode() const
{
	return StyleCascadeMode::CASCADING;
}

/** Return the size of content without marges */
Size TableView::content_size()
{
	// Set grid line thickness for cell placement
	if (m_grid)
	{
		m_grid->m_cells.horizontal_line_thickness(horizontal_thickness_q6());
		m_grid->m_cells.vertical_line_thickness(vertical_thickness_q6());
	}
	Size result = ScrollableContent::content_size();

	if (m_header_visible)
	{
		result.increase_q6(0, header_height() << 6);
		uint64_t required_width = TableLayout::total_width(m_columns);
		if (column_count() > 0)
		{
			required_width += (uint64_t)vertical_thickness_q6() * (column_count() + 1);
		}
		if (required_width > result.width_q6())
		{
			result.width_q6((Dim)(required_width > UINT32_MAX ? UINT32_MAX : required_width));
		}
	}
	return result;
}

Dim TableView::scroll_viewport_inset_top_q6() const
{
	return m_header_visible ? (header_height() << 6) : 0;
}

void TableView::place(const Area& area, bool in_layout)
{
	if (m_header_visible && m_grid)
	{
		m_grid->m_cells.horizontal_line_thickness(horizontal_thickness_q6());
		m_grid->m_cells.vertical_line_thickness(vertical_thickness_q6());
		Size body_size = m_grid->content_size();
		uint64_t columns_width = TableLayout::total_width(m_columns);
		uint64_t line_width = (uint64_t)m_grid->m_cells.vertical_line_thickness() * (column_count() + 1);
		uint64_t required_width = columns_width + line_width;
		if (required_width < body_size.width_q6()) { required_width = body_size.width_q6(); }
		Dim width = (Dim)(required_width > UINT32_MAX ? UINT32_MAX : required_width);
		Size required(width, body_size.height_q6(), false);
		const Size& current = scroll_size();
		if (current.width_q6() != required.width_q6() || current.height_q6() != required.height_q6())
		{
			scroll_size(required);
		}
	}
	ScrollableContent::place(area, in_layout);
}


void TableView::paint(const Region & parent_region)
{
	ScrollableContent::paint(parent_region);
	if (m_header_visible)
	{
		draw_header(parent_region);
	}
}

void TableView::paint_content_overlay(const Region&)
{
	paint_row_backgrounds();
	paint_grid_lines();
}

void TableView::paint_row_backgrounds()
{
	if (m_grid)
	{
		const auto& row_positions = m_grid->m_cells.get_row_positions();
		const auto& col_positions = m_grid->m_cells.get_col_positions();
		Dim row_count = m_grid->m_cells.row_count();
		Dim col_count = m_grid->m_cells.column_count();
		const Area& grid_foreclip = m_grid->foreclip();
		
		// Calculate grid content width
		Dim grid_width = grid_foreclip.width_q6();
		if (col_count > 0)
		{
			Dim last_col_x = col_positions[col_count - 1];
			Dim last_col_width = m_grid->m_cells.column_width(col_count - 1);
			grid_width = last_col_x + last_col_width - grid_foreclip.x_q6();
		}

		for (Dim row = 0; row < row_count; row++)
		{
			Dim row_y = row_positions[row];
			Dim row_height = m_grid->m_cells.row_height(row);
			
			// Create rectangle for this row in 64ths, limited to grid content width
			Area row_area(grid_foreclip.x_q6(), row_y, grid_width, row_height, false);
			row_area.nearest_pixel();
			row_area.clip(m_foreclip);
			
			if (row_area.is_not_empty())
			{
				// Choose color based on alternating pattern
				uint32_t row_color = stated_color((row % 2 == 0) ? alternating_row_color1() : alternating_row_color2());
				
				// Create BorderStyle for grid appearance
				BorderStyle border_style;
				border_style.focus_color(Color::TRANSPARENT);
				
				// Draw background with focus support
				RectRenderer::paint_rect(row_area,row_color);
			}
		}
	}
}

void TableView::paint_grid_lines()
{
	if (m_grid && grid_visible())
	{
		const Area& foreclip = m_grid->foreclip();
		const Area& visible_area = m_foreclip;
		const Dim* row_positions = m_grid->m_cells.get_row_positions();
		const Dim* col_positions = m_grid->m_cells.get_col_positions();
		Dim row_count = m_grid->m_cells.row_count();
		Dim col_count = m_grid->m_cells.column_count();
		Dim horizontal_thickness = m_grid->m_cells.horizontal_line_thickness();
		Dim vertical_thickness = m_grid->m_cells.vertical_line_thickness();
		uint32_t line_color = stated_color(grid_color());
		Outline outline;
		bool has_lines = false;
		struct CellGridLineData
		{
			const Cells* cells;
			const Dim* positions;
			Dim cell_count;
			Dim thickness;
			bool horizontal;
		};

		auto get_line_position = [](const void* context, Dim index) -> Coord
		{
			const CellGridLineData& data = *(const CellGridLineData*)context;
			int64_t position;
			if (index == 0)
			{
				position = (int64_t)data.positions[0] - data.thickness;
			}
			else
			{
				Dim cell = index - 1;
				Dim extent = data.horizontal ? data.cells->row_height(cell) : data.cells->column_width(cell);
				position = (int64_t)data.positions[cell] + extent;
				if (cell == data.cell_count - 1)
				{
					position = (position + 63) & ~INT64_C(63);
				}
			}
			return (Coord)position;
		};

		if (row_positions && row_count > 0 && horizontal_thickness > 0)
		{
			CellGridLineData data = {&m_grid->m_cells, row_positions, row_count, horizontal_thickness, true};
			has_lines = GridPainter::add_horizontal_lines(outline, visible_area, foreclip.x_q6(), foreclip.width_q6(),
				horizontal_thickness, row_count + 1, &data, get_line_position) || has_lines;
		}

		if (col_positions && col_count > 0 && vertical_thickness > 0)
		{
			CellGridLineData data = {&m_grid->m_cells, col_positions, col_count, vertical_thickness, false};
			has_lines = GridPainter::add_vertical_lines(outline, visible_area, foreclip.y_q6(), foreclip.height_q6(),
				vertical_thickness, col_count + 1, &data, get_line_position) || has_lines;
		}

		if (has_lines)
		{
			Point origin(0, 0, false);
			Point center(0, 0, false);
			Margin margin;
			UIManager::renderer()->draw_outline(origin, margin, origin, center, line_color, 0, outline);
		}
	}
}

void TableView::draw_header(const Region& parent_region)
{
	Region region(parent_region);
	Area header(m_foreclip.position(), m_foreclip.size());
	Dim header_height_q6 = (header_height() << 6) < header.height_q6() ? (header_height() << 6) : header.height_q6();
	header.size().height_q6(header_height_q6);
	region.intersect(header);
	if (region.is_inside(header.position(), header.size()) != Overlap::OUT)
	{
		UIManager::renderer()->region(region);
		RectRenderer::paint_rect(header, stated_color(header_color()));
		Dim count = column_count();
		const Dim* positions = m_grid ? m_grid->m_cells.get_col_positions() : nullptr;
		Coord origin = m_contentclip.x_q6();
		if (m_grid) { origin += m_grid->m_cells.vertical_line_thickness(); }
		for (Dim index = 0; index < count; index++)
		{
			Dim width = index < m_columns.size() ? m_columns[(int32_t)index].width : (m_grid ? m_grid->m_cells.column_width(index) : 0);
			Coord x = positions && index < m_grid->m_cells.column_count() ? (Coord)positions[index] :
				(index < m_columns.size() ? TableLayout::column_start(m_columns, index, origin, scroll_position().x_q6()) : origin - scroll_position().x_q6());
			String title;
			if (index < m_columns.size()) { title = m_columns[(int32_t)index].title; }
			Area cell(x, header.y_q6(), width, header_height_q6, false);
			if (cell.width_q6() > (8 << 6)) { cell.size().decrease_q6(8 << 6, 0); }
			Region cell_region(region);
			cell_region.intersect(cell);
			if (title.size() > 0)
			{
				select_font();
				if (m_font.get())
				{
					TextBox box;
					box.parse(cell, *m_font, title, UINT32_MAX, UINT32_MAX, UINT32_MAX, text_align());
					UIManager::renderer()->region(cell_region);
					box.paint(*m_font, title, cell.position(), cell, text_color());
				}
			}
			Coord divider_x = x + (Coord)width - (1 << 6);
			Area divider(divider_x, header.y_q6(), 1 << 6, header_height_q6, false);
			Region divider_region(region);
			divider_region.intersect(divider);
			UIManager::renderer()->region(divider_region);
			RectRenderer::paint_rect(divider, grid_color());
		}
	}
}

void TableView::on_touch(Widget*, const TouchEvent& event)
{
	if (!m_header_visible)
	{
		return;
	}
	Coord header_bottom = m_foreclip.y_q6() + (Coord)(header_height() << 6);
	if (event.state() == TouchEvent::TOUCH_DOWN)
	{
		m_resize_column = -1;
		if (event.position().y_q6() >= m_foreclip.y_q6() && event.position().y_q6() < header_bottom)
		{
			Coord origin = m_contentclip.x_q6();
			if (m_grid) { origin += m_grid->m_cells.vertical_line_thickness(); }
			for (int32_t index = 0; index + 1 < (int32_t)m_columns.size(); index++)
			{
				TableColumn& column = m_columns[(int32_t)index];
				Coord boundary = TableLayout::column_start(m_columns, (size_t)index, origin, scroll_position().x_q6()) + (Coord)column.width;
				if (column.resizable && event.position().x_q6() >= boundary - (8 << 6) &&
					event.position().x_q6() <= boundary + (8 << 6))
				{
					m_resize_column = (int32_t)index;
					m_resize_start_x = event.position().x_q6();
					m_resize_start_width = column.width;
					UIManager::notifier()->capture_touch(this);
					break;
				}
			}
		}
	}
	else if (event.state() == TouchEvent::TOUCH_MOVE && m_resize_column >= 0)
	{
		TableColumn& column = m_columns[m_resize_column];
		int64_t requested = (int64_t)m_resize_start_width + event.position().x_q6() - m_resize_start_x;
		if (requested < column.min_width) { requested = column.min_width; }
		if (requested > column.max_width) { requested = column.max_width; }
		column.width = (Dim)requested;
		if (m_grid) { m_grid->m_cells.column_width_override((Dim)m_resize_column, column.width); }
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
	else if (event.state() == TouchEvent::TOUCH_UP && m_resize_column >= 0)
	{
		m_resize_column = -1;
		UIManager::notifier()->release_touch(this);
	}
}

void TableView::set_widget(Dim row, Dim column, Widget* widget)
{
	if (widget && m_grid)
	{
		// Set the cell position
		widget->row(row);
		widget->column(column);
		if (column < m_columns.size() && m_grid)
		{
			m_grid->m_cells.column_width_override(column, m_columns[(int32_t)column].width);
		}
		m_table_view_modified = 1;

		// The widget must be a child of the grid
		if (widget->parent() != m_grid)
		{
			// If it has another parent, this might be an issue
			// In a real implementation, you might need to reparent it
		}
	}
}

Widget* TableView::get_widget(Dim row, Dim column)
{
	Widget* result = nullptr;

	if (m_grid)
	{
		// Search through grid's children
		Widget* child = m_grid->children();
		while (child && !result)
		{
			if (child->row() == row && child->column() == column)
			{
				result = child;
			}
			if (!result)
			{
				child = child->next();
			}
		}
	}

	return result;
}

void TableView::remove_widget(Dim row, Dim column)
{
	Widget* widget = get_widget(row, column);
	if (widget)
	{
		m_table_view_modified = 1;
		delete widget;
	}
}

void TableView::clear()
{
	if (m_grid)
	{
		m_table_view_modified = 1;
		m_grid->clear();
		scroll_size(Size());
	}
}

Dim TableView::row_count() const
{
	Dim result = 0;

	if (m_grid)
	{
		result = m_grid->row_count();
	}

	return result;
}

Dim TableView::column_count() const
{
	Dim result = (Dim)m_columns.size();

	if (m_grid)
	{
		result = max((int32_t)result, (int32_t)m_grid->column_count());
	}

	return result;
}

uint64_t TableView::add_column(const String& title, uint32_t width, uint32_t min_width, uint32_t max_width, bool resizable)
{
	uint64_t id = m_next_column_id++;
	TableColumn column;
	column.id = id;
	column.title = title;
	uint64_t width_q6 = (uint64_t)width << 6;
	uint64_t min_width_q6 = (uint64_t)min_width << 6;
	uint64_t max_width_q6 = (uint64_t)max_width << 6;
	column.width = (Dim)(width_q6 > Size::MAX_SIZE ? Size::MAX_SIZE : width_q6);
	column.min_width = (Dim)(min_width_q6 > Size::MAX_SIZE ? Size::MAX_SIZE : min_width_q6);
	column.max_width = (Dim)(max_width_q6 > Size::MAX_SIZE ? Size::MAX_SIZE : max_width_q6);
	if (column.max_width < column.min_width) { column.max_width = column.min_width; }
	column.width = TableLayout::clamp_width(column.width, column.min_width, column.max_width);
	column.resizable = resizable;
	m_columns.push_back(column);
	if (m_grid)
	{
		m_grid->m_cells.column_width_override((Dim)m_columns.size() - 1, column.width);
	}
	header_visible(true);
	m_table_view_modified = 1;
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	return id;
}

int32_t TableView::column_index(uint64_t id) const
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

uint32_t TableView::column_width(uint64_t id) const
{
	uint32_t result = 0;
	int32_t index = column_index(id);
	if (index >= 0)
	{
		result = m_columns[index].width >> 6;
	}
	return result;
}

void TableView::column_width(uint64_t id, uint32_t width)
{
	int32_t index = column_index(id);
	if (index >= 0)
	{
		TableColumn& column = m_columns[index];
		uint64_t requested = (uint64_t)width << 6;
		Dim new_width = (Dim)(requested > Size::MAX_SIZE ? Size::MAX_SIZE : requested);
		new_width = TableLayout::clamp_width(new_width, column.min_width, column.max_width);
		if (new_width != column.width)
		{
			column.width = new_width;
			if (m_grid) { m_grid->m_cells.column_width_override((Dim)index, new_width); }
			UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		}
	}
}

void TableView::header_visible(bool visible)
{
	if (m_header_visible != visible)
	{
		m_header_visible = visible;
		scroll_direction(visible ? SCROLL_ALL_DIRECTIONS : SCROLL_VERTICAL);
		scroll_size(Size());
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

Widget * TableView::hovered(const Region & parent_region, const Point & position)
{
	Widget* result = nullptr;

	Region region(parent_region);
	region.intersect(m_foreclip);

	if (region.is_inside(position) != Overlap::OUT)
	{
		result = this;
		bool in_header = m_header_visible && position.y_q6() < m_foreclip.y_q6() + (Coord)(header_height() << 6);
		if (m_grid && !in_header)
		{
			Widget* hovered = m_grid->hovered(region, position);
			if (hovered)
			{
				result = hovered;
			}
		}
	}
	return result;
}

void TableView::load(TextStream& stream)
{
	clear();
	load_json_from_stream(stream);
}

void TableView::load_json_from_stream(TextStream& stream)
{
	Json json;
	try
	{
		json.unserialize(stream);
		
		if (json.count() > 0)
		{
			// Load as direct array format: [[...], [...], ...]
			for (int32_t row = 0; row < json.count(); row++)
			{
				JsonIterator row_it = json[row];
				int32_t col_count = row_it.count();
				
				for (int32_t col = 0; col < col_count; col++)
				{
					Label* label = new Label(m_grid);
					String text = row_it[col] | "";
					label->text(text.c_str());
					label->cell(row, col);
				}
			}
		}
	}
	catch(...)
	{
		bd_printf_release("Unable to decode the table view\n");
	}
}

void TableView::save(TextStream& stream)
{
	Json json;
	populate_json_from_data(json);
	json.serialize(stream);
}

void TableView::populate_json_from_data(Json& json)
{
	JsonIterator it(json);
	
	// Save as direct array format: [[...], [...], ...]
	for (Dim row = 0; row < row_count(); row++)
	{
		for (Dim col = 0; col < column_count(); col++)
		{
			Widget* widget = get_widget(row, col);
			String cell_value;
			
			if (widget)
			{
				Label* label = dynamic_cast<Label*>(widget);
				if (label)
				{
					cell_value = label->text();
				}
			}
			
			it[row][col] = cell_value.c_str();
		}
	}
}
