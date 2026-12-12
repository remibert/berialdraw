#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeGridStyle::TreeGridStyle()
{
}

void TreeGridStyle::serialize(JsonIterator& it)
{
	JsonIterator selection_mode = it[StyleNames::TREEGRID_SELECTION_MODE];
	if (m_selection_mode == ListSelectionMode::LIST_NO_SELECTION)
	{
		selection_mode = "no-selection";
	}
	else if (m_selection_mode == ListSelectionMode::LIST_MULTI_SELECTION)
	{
		selection_mode = "multi-selection";
	}
	else
	{
		selection_mode = "single-selection";
	}
	it[StyleNames::TREEGRID_INDENTATION] = (int64_t)(m_indentation >> 6);
	it[StyleNames::TREEGRID_ROW_HEIGHT] = (int64_t)(m_row_height >> 6);
	it[StyleNames::TREEGRID_HEADER_HEIGHT] = (int64_t)(m_header_height >> 6);
	it[StyleNames::TREEGRID_CELL_SPACING] = (int64_t)(m_cell_spacing >> 6);
	m_header_text_padding.serialize(StyleNames::TREEGRID_HEADER_TEXT_PADDING, it);
	m_row_padding.serialize(StyleNames::TREEGRID_ROW_PADDING, it);
	it[StyleNames::TREEGRID_SORT_ASCENDING_ICON] = m_sort_ascending_icon;
	it[StyleNames::TREEGRID_SORT_DESCENDING_ICON] = m_sort_descending_icon;
	it[StyleNames::TREEGRID_HEADER_COLOR] = (int64_t)m_header_color;
	it[StyleNames::TREEGRID_ALTERNATING_ROW_COLOR_1] = (int64_t)m_alternating_row_color1;
	it[StyleNames::TREEGRID_ALTERNATING_ROW_COLOR_2] = (int64_t)m_alternating_row_color2;
	it[StyleNames::TREEGRID_GRID_VISIBLE] = m_grid_visible;
	it[StyleNames::TREEGRID_GRID_COLOR] = (int64_t)m_grid_color;
	it[StyleNames::TREEGRID_GRID_THICKNESS] = (int64_t)(m_grid_thickness >> 6);
}

void TreeGridStyle::unserialize(JsonIterator& it)
{
	JsonIterator selection_mode = it[StyleNames::TREEGRID_SELECTION_MODE];
	if (selection_mode == "no-selection")
	{
		m_selection_mode = ListSelectionMode::LIST_NO_SELECTION;
	}
	else if (selection_mode == "multi-selection")
	{
		m_selection_mode = ListSelectionMode::LIST_MULTI_SELECTION;
	}
	else if (selection_mode == "single-selection")
	{
		m_selection_mode = ListSelectionMode::LIST_SINGLE_SELECTION;
	}
	m_indentation = (Dim)(it[StyleNames::TREEGRID_INDENTATION] | (int64_t)(m_indentation >> 6)) << 6;
	m_row_height = (Dim)(it[StyleNames::TREEGRID_ROW_HEIGHT] | (int64_t)(m_row_height >> 6)) << 6;
	m_header_height = (Dim)(it[StyleNames::TREEGRID_HEADER_HEIGHT] | (int64_t)(m_header_height >> 6)) << 6;
	m_cell_spacing = (Dim)(it[StyleNames::TREEGRID_CELL_SPACING] | (int64_t)(m_cell_spacing >> 6)) << 6;
	m_header_text_padding.unserialize(StyleNames::TREEGRID_HEADER_TEXT_PADDING, it);
	m_row_padding.unserialize(StyleNames::TREEGRID_ROW_PADDING, it);
	m_sort_ascending_icon = it[StyleNames::TREEGRID_SORT_ASCENDING_ICON] | m_sort_ascending_icon;
	m_sort_descending_icon = it[StyleNames::TREEGRID_SORT_DESCENDING_ICON] | m_sort_descending_icon;
	m_header_color = (uint32_t)(it[StyleNames::TREEGRID_HEADER_COLOR] | (int64_t)m_header_color);
	m_alternating_row_color1 = (uint32_t)(it[StyleNames::TREEGRID_ALTERNATING_ROW_COLOR_1] | (int64_t)m_alternating_row_color1);
	m_alternating_row_color2 = (uint32_t)(it[StyleNames::TREEGRID_ALTERNATING_ROW_COLOR_2] | (int64_t)m_alternating_row_color2);
	m_grid_visible = it[StyleNames::TREEGRID_GRID_VISIBLE] | m_grid_visible;
	m_grid_color = (uint32_t)(it[StyleNames::TREEGRID_GRID_COLOR] | (int64_t)m_grid_color);
	m_grid_thickness = (Dim)(it[StyleNames::TREEGRID_GRID_THICKNESS] | (int64_t)(m_grid_thickness >> 6)) << 6;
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
		m_header_text_padding = other.m_header_text_padding;
		m_row_padding = other.m_row_padding;
		m_sort_ascending_icon = other.m_sort_ascending_icon;
		m_sort_descending_icon = other.m_sort_descending_icon;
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
	TreeGrid* tree = dynamic_cast<TreeGrid*>(this);
	if (tree)
	{
		tree->invalidate_projection();
	}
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

void TreeGridStyle::header_text_padding(const Margin& padding)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_header_text_padding = padding;
}

// Set padding around each TreeGrid row cell
void TreeGridStyle::row_padding(const Margin& padding)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_row_padding = padding;
	TreeGrid* tree = dynamic_cast<TreeGrid*>(this);
	if (tree)
	{
		tree->invalidate_projection();
	}
}

// Set the icon displayed for ascending column sorting
void TreeGridStyle::sort_ascending_icon(const String& icon)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_sort_ascending_icon = icon;
}

// Set the icon displayed for descending column sorting
void TreeGridStyle::sort_descending_icon(const String& icon)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_sort_descending_icon = icon;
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
