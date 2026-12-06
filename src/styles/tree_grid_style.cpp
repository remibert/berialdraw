#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeGridStyle::TreeGridStyle()
{
}

void TreeGridStyle::serialize(JsonIterator& it)
{
	JsonIterator selection_mode = it["selection_mode"];
	selection_mode = (int)m_selection_mode;
	it["indentation"] = (int64_t)m_indentation;
	it["row_height"] = (int64_t)m_row_height;
	it["header_height"] = (int64_t)m_header_height;
	it["cell_spacing"] = (int64_t)m_cell_spacing;
	it["header_color"] = (int64_t)m_header_color;
	it["alternating_row_color1"] = (int64_t)m_alternating_row_color1;
	it["alternating_row_color2"] = (int64_t)m_alternating_row_color2;
	it["grid_visible"] = m_grid_visible;
	it["grid_color"] = (int64_t)m_grid_color;
	it["grid_thickness"] = (int64_t)m_grid_thickness;
}

void TreeGridStyle::unserialize(JsonIterator& it)
{
	JsonIterator selection_mode = it["selection_mode"];
	int mode = selection_mode | (int)m_selection_mode;
	m_selection_mode = (ListSelectionMode)mode;
	m_indentation = (Dim)(it["indentation"] | (int64_t)m_indentation);
	m_row_height = (Dim)(it["row_height"] | (int64_t)m_row_height);
	m_header_height = (Dim)(it["header_height"] | (int64_t)m_header_height);
	m_cell_spacing = (Dim)(it["cell_spacing"] | (int64_t)m_cell_spacing);
	m_header_color = (uint32_t)(it["header_color"] | (int64_t)m_header_color);
	m_alternating_row_color1 = (uint32_t)(it["alternating_row_color1"] | (int64_t)m_alternating_row_color1);
	m_alternating_row_color2 = (uint32_t)(it["alternating_row_color2"] | (int64_t)m_alternating_row_color2);
	m_grid_visible = it["grid_visible"] | m_grid_visible;
	m_grid_color = (uint32_t)(it["grid_color"] | (int64_t)m_grid_color);
	m_grid_thickness = (Dim)(it["grid_thickness"] | (int64_t)m_grid_thickness);
}

TreeGridStyle& TreeGridStyle::operator=(const TreeGridStyle& other)
{
	set(other);
	return *this;
}

void TreeGridStyle::set(const TreeGridStyle& other)
{
	if (this != &other)
	{
		m_selection_mode = other.m_selection_mode;
		m_indentation = other.m_indentation;
		m_row_height = other.m_row_height;
		m_header_height = other.m_header_height;
		m_cell_spacing = other.m_cell_spacing;
		m_header_color = other.m_header_color;
		m_alternating_row_color1 = other.m_alternating_row_color1;
		m_alternating_row_color2 = other.m_alternating_row_color2;
		m_grid_visible = other.m_grid_visible;
		m_grid_color = other.m_grid_color;
		m_grid_thickness = other.m_grid_thickness;
	}
}

Style* TreeGridStyle::create()
{
	return new TreeGridStyle;
}

void TreeGridStyle::selection_mode(ListSelectionMode mode)
{
	if (m_selection_mode != mode)
	{
		if (mode == ListSelectionMode::LIST_NO_SELECTION)
		{
			TreeGrid* tree = dynamic_cast<TreeGrid*>(this);
			if (tree)
			{
				tree->clear_selection();
			}
		}
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
		m_selection_mode = mode;
	}
}

void TreeGridStyle::indentation(Dim pixels)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_indentation = pixels << 6;
}

void TreeGridStyle::row_height(Dim pixels)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_row_height = pixels << 6;
}

void TreeGridStyle::header_height(Dim pixels)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_header_height = pixels << 6;
}

void TreeGridStyle::cell_spacing(Dim pixels)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_cell_spacing = pixels << 6;
}

void TreeGridStyle::header_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_header_color = color;
}

void TreeGridStyle::alternating_row_color1(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_alternating_row_color1 = color;
}

void TreeGridStyle::alternating_row_color2(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_alternating_row_color2 = color;
}

void TreeGridStyle::grid_visible(bool visible)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_grid_visible = visible;
}

void TreeGridStyle::grid_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_grid_color = color;
}

void TreeGridStyle::grid_thickness(Dim pixels)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_grid_thickness = pixels << 6;
}
