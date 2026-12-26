#include "berialdraw_imp.hpp"
#include "widget/spacer.hpp"

using namespace berialdraw;

/** Create widget cells (used to compute the cells sizes)*/
Cells::Cells(Widget * widget)
{
	rebound(widget);
}

Cells::~Cells()
{
	reallocate(0,0);
}

/** Create or recreate cells array 
@param rows_count count of rows
@param columns_count count of columns */
void Cells::reallocate(Dim rows_count, Dim columns_count)
{
	if(rows_count != m_rows_count || columns_count != m_columns_count)
	{
		delete m_widths;
		delete m_heights;
		delete m_row_positions;
		delete m_col_positions;
		m_widths = 0;
		m_heights = 0;
		m_row_positions = 0;
		m_col_positions = 0;

		if(rows_count > 0 && columns_count > 0)
		{
			m_widths       = new Cell[columns_count]();
			m_heights      = new Cell[rows_count]();
			m_row_positions = new Dim[rows_count]();
			m_col_positions = new Dim[columns_count]();
			m_rows_count    = rows_count;
			m_columns_count = columns_count;
		}
	}
	else
	{
		if(m_widths == 0)
		{
			m_widths       = new Cell[columns_count]();
			m_rows_count    = rows_count;
		}
		if(m_heights == 0)
		{
			m_heights      = new Cell[rows_count]();
			m_columns_count = columns_count;
		}
		
		// Keep placed sizes: rebound() can run for measurement after layout.
		for (Dim row = 0; row < rows_count; row ++)
		{
			m_heights[row].m_marged     = 0;
			m_heights[row].m_maxi       = Size::MAX_SIZE;
			m_heights[row].m_mini       = 0;
			m_heights[row].m_size_policy = SizePolicy::NORMAL_SIZE;
			m_heights[row].m_has_spacer = false;
			m_heights[row].m_has_non_spacer = false;
			m_heights[row].m_flexible_spacer = false;
		}
		for (Dim column = 0; column < columns_count; column++)
		{
			m_widths[column].m_marged     = 0;
			m_widths[column].m_maxi       = Size::MAX_SIZE;
			m_widths[column].m_mini       = 0;
			m_widths[column].m_size_policy = SizePolicy::NORMAL_SIZE;
			m_widths[column].m_has_spacer = false;
			m_widths[column].m_has_non_spacer = false;
			m_widths[column].m_flexible_spacer = false;
		}
	}
	if (columns_count > m_column_width_overrides.size())
	{
		m_column_width_overrides.resize(columns_count);
	}
}

void Cells::column_width_override(Dim column, Dim width_q6)
{
	if (column >= m_column_width_overrides.size())
	{
		m_column_width_overrides.resize(column + 1);
	}
	m_column_width_overrides[(int32_t)column] = width_q6;
}

/** Select the first widget according to its row and column
@param widget pointer on widget
@param row the row id
@param column the column id 
@return the widget handle found or null */
Widget * Cells::first(Widget * widget, Dim row, Dim column)
{
	Widget * result = 0;
	if (widget)
	{
		Widget * current = widget->m_children;
		
		while (current)
		{
			if (current->row() == row && current->column() == column)
			{
				result = current;
				break;
			}
			current = current->m_next;
		}
	}
	return result;
}

/** Select the next widget according to its row and column
@param widget pointer on widget
@param row the row id
@param column the column id 
@return the widget handle found or null */
Widget * Cells::next(Widget * widget, Dim row, Dim column)
{
	if (widget)
	{
		Widget * current = widget;
		do
		{
			current = current->m_next;
			if (current && current->row() == row && current->column() == column)
			{
				return current;
			}
		}
		while(current);
	}
	return 0;
}

/** Recompute the min and max size of rows and columns of the widget */
Size Cells::calc_sizes(Widget * widget)
{
	if (widget)
	{
		Size min_size;
		Size max_size;
		Size marged_size;
		Dim row, column;
		Widget * current;
		for (column = 0; column < m_columns_count; column++)
		{
			m_widths[column].m_has_spacer = false;
			m_widths[column].m_has_non_spacer = false;
			m_widths[column].m_flexible_spacer = false;
		}
		for (row = 0; row < m_rows_count; row++)
		{
			m_heights[row].m_has_spacer = false;
			m_heights[row].m_has_non_spacer = false;
			m_heights[row].m_flexible_spacer = false;
		}

		// Iterate through all widgets directly (single traversal)
		current = widget->m_children;
		while(current)
		{
			Dim source_row = current->row();
			Dim source_column = current->column();
			row = source_row < m_row_map.size() ? m_row_map[(int32_t)source_row] : UNDEFINED_CELL;
			column = source_column < m_column_map.size() ?
				m_column_map[(int32_t)source_column] : UNDEFINED_CELL;

			// Collapsed widgets do not contribute to any row or column size.
			if (!current->collapsed() && row != UNDEFINED_CELL && column != UNDEFINED_CELL &&
				row < m_rows_count && column < m_columns_count)
			{
				Spacer* spacer = dynamic_cast<Spacer*>(current);
				bool spacer_width = spacer && (spacer->direction() == SpacerDirection::HORIZONTAL || spacer->direction() == SpacerDirection::BOTH);
				bool spacer_height = spacer && (spacer->direction() == SpacerDirection::VERTICAL || spacer->direction() == SpacerDirection::BOTH);
				m_widths[column].m_has_spacer |= spacer_width;
				m_widths[column].m_has_non_spacer |= !spacer_width;
				m_heights[row].m_has_spacer |= spacer_height;
				m_heights[row].m_has_non_spacer |= !spacer_height;

				min_size = current->min_size();
				max_size = current->max_size();

				if (current->size_policy() != SizePolicy::NORMAL_SIZE)
				{
					if (m_widths [column].m_size_policy == SizePolicy::NORMAL_SIZE)
					{
						switch(current->size_policy())
						{
						case SizePolicy::ENLARGE_WIDTH :
						case SizePolicy::ENLARGE_ALL   :
							m_widths [column].m_size_policy = SizePolicy::ENLARGE_ALL;
							break;
						case SizePolicy::SHRINK_WIDTH  :
						case SizePolicy::SHRINK_ALL    :
							m_widths [column].m_size_policy = SizePolicy::SHRINK_ALL;
							break;
						default:
							break;
						}
					}
					if (m_heights [row].m_size_policy == SizePolicy::NORMAL_SIZE)
					{
						switch(current->size_policy())
						{
						case SizePolicy::ENLARGE_HEIGHT:
						case SizePolicy::ENLARGE_ALL   :
							m_heights [row].m_size_policy = SizePolicy::ENLARGE_ALL;
							break;
						case SizePolicy::SHRINK_HEIGHT :
						case SizePolicy::SHRINK_ALL    :
							m_heights [row].m_size_policy = SizePolicy::SHRINK_ALL;
							break;
						default:
							break;
						}
					}
				}

				// If the min size is greater than the max size
				if(min_size.width_q6() > max_size.width_q6())
				{
					max_size.width_q6(min_size.width_q6());
				}
				if(min_size.height_q6() > max_size.height_q6())
				{
					max_size.height_q6(min_size.height_q6());
				}
	
				marged_size = current->marged_size();

				// If the mininal size is smaller than content size, set to the content size
				if (min_size.width_q6() < marged_size.width_q6())
				{
					min_size.width_q6(marged_size.width_q6());
				}
				if (min_size.height_q6() < marged_size.height_q6())
				{
					min_size.height_q6(marged_size.height_q6());
				}

				// If the maximal size is smaller than content size, set to the content size
				if (max_size.width_q6() < marged_size.width_q6())
				{
					max_size.width_q6(marged_size.width_q6());
				}
				if (max_size.height_q6() < marged_size.height_q6())
				{
					max_size.height_q6(marged_size.height_q6());
				}

				// Keep the maximal of content width
				if(marged_size.width_q6() > m_widths[column].m_marged)
				{
					m_widths[column].m_marged = marged_size.width_q6();
				}

				// Keep the maximal of content height
				if (marged_size.height_q6() > m_heights[row].m_marged)
				{
					m_heights[row].m_marged = marged_size.height_q6();
				}

				// Keep the maximal of minimal width
				if (min_size.width_q6() > m_widths[column].m_mini)
				{
					m_widths [column].m_mini = min_size.width_q6();
				}

				// Keep the maximal of minimal height
				if (min_size.height_q6() > m_heights[row].m_mini)
				{
					m_heights[row].m_mini = min_size.height_q6();
				}

				// Keep the minimal of maximal width
				if (max_size.width_q6() < m_widths[column].m_maxi)
				{
					m_widths [column].m_maxi = max_size.width_q6();
				}

				// Keep the minimal of maximal height
				if (max_size.height_q6() < m_heights[row].m_maxi)
				{
					m_heights[row].m_maxi = max_size.height_q6();
				}
			}
			current = current->m_next;
		}
		for (column = 0; column < m_columns_count; column++)
		{
			m_widths[column].m_flexible_spacer = m_widths[column].m_has_spacer && !m_widths[column].m_has_non_spacer;
		}
		for (row = 0; row < m_rows_count; row++)
		{
			m_heights[row].m_flexible_spacer = m_heights[row].m_has_spacer && !m_heights[row].m_has_non_spacer;
		}

			for (column = 0; column < m_columns_count; column++)
			{
				Dim width_override = m_column_width_overrides[(int32_t)column];
				if (width_override > 0)
				{
					m_widths[column].m_mini = width_override;
					m_widths[column].m_maxi = width_override;
					m_widths[column].m_marged = width_override;
				}
			}

		// Compute all row sizes
		m_min_size.height_q6(0);
		m_max_size.height_q6(0);
		m_marged_size.height_q6(0);
		for (row = 0; row < m_rows_count; row ++)
		{
			m_min_size.increase_q6   (0, m_heights[row].m_mini);
			m_max_size.increase_q6   (0, m_heights[row].m_maxi);
			m_marged_size.increase_q6(0, m_heights[row].m_marged);
		}

		// Compute all column sizes
		m_min_size.width_q6(0);
		m_max_size.width_q6(0);
		m_marged_size.width_q6(0);
		for (column = 0; column < m_columns_count; column++)
		{
			m_min_size.increase_q6   (m_widths[column].m_mini  , 0);
			m_max_size.increase_q6   (m_widths[column].m_maxi  , 0);
			m_marged_size.increase_q6(m_widths[column].m_marged, 0);
		}
	}

	Size result = m_marged_size;

	if (m_min_size.width_q6() > m_marged_size.width_q6())
	{
		result.width_q6(m_min_size.width_q6());
	}

	if (m_min_size.height_q6() > m_marged_size.height_q6())
	{
		result.height_q6(m_min_size.height_q6());
	}

	// Add space reserved for grid lines
	if (m_vertical_line_thickness > 0 && m_columns_count > 0)
	{
		result.increase_q6((m_columns_count + 1) * m_vertical_line_thickness, 0);
	}
	if (m_horizontal_line_thickness > 0 && m_rows_count > 0)
	{
		result.increase_q6(0, (m_rows_count + 1) * m_horizontal_line_thickness);
	}

	return result;
}

Dim Cells::reduce_mini(Cell * cells, Dim count, Dim missing, Dim available)
{
	Dim minsize;
	Dim placed = 0;

	for (Dim i = 0; i < count; i++)
	{
		minsize = cells[i].m_mini;

		// If not enough space
		if(cells[i].m_placed > minsize)
		{
			uint64_t sub = ((((uint64_t)cells[i].m_placed - (uint64_t)minsize) * (uint64_t)missing) <<7)/(uint64_t)available;
			sub = (sub + 64)>>7;
			cells[i].m_placed -= (Dim)sub;
		}
		else
		{
			cells[i].m_placed = minsize;
		}

		placed += cells[i].m_placed;
	}
	return placed;
}


Dim Cells::reduce_marged(Cell * cells, Dim count, Dim missing)
{
	Dim size;
	Dim placed = 0;
	Dim total_available = 0;
	for (Dim i = 0; i < count; i++)
	{
		total_available += cells[i].m_placed - cells[i].m_marged;
	}
	for (Dim i = 0; i < count; i++)
	{
		size = cells[i].m_marged;
		uint64_t sub = (((uint64_t)missing * ((uint64_t)cells[i].m_placed - (uint64_t)cells[i].m_marged))<<7) / (uint64_t)total_available;
		sub = (sub + 64)>>7;
		cells[i].m_placed -= (uint32_t)sub;
		placed += cells[i].m_placed;
	}
	return placed;
}


// Handles the case where the layout still has room, but not enough for all widgets
Dim Cells::flatten_marged(Cell * cells, Dim count, Dim area_size,  Dim missing, Dim available)
{
	Dim placed = 0;
	Dim total_recovered = 0;
	Dim total_missing = 0;
	Dim count_missing = 0;
	
	// Recover space not essential
	for (Dim i = 0; i < count; i++)
	{
		if (cells[i].m_placed > cells[i].m_marged)
		{
			total_recovered += cells[i].m_placed - cells[i].m_marged;
			cells[i].m_placed = cells[i].m_marged;
		}
		else if (cells[i].m_placed < cells[i].m_marged)
		{
			count_missing++;
		}
	}

	Dim used_space;
	Dim to_remove_count;

	// Distributes the recovered space in priority to those who are not too greedy
	do
	{
		used_space = 0;
		to_remove_count = 0;
		placed = 0;
		for (Dim i = 0; i < count; i++)
		{
			if (cells[i].m_placed < cells[i].m_marged)
			{
				uint64_t add = (((total_recovered << 7) / count_missing) + 64)>>7;
				if ((cells[i].m_placed + add) > cells[i].m_marged)
				{
					Dim needed = cells[i].m_marged - cells[i].m_placed;
					if ((uint64_t)used_space + needed <= total_recovered)
					{
						used_space += needed;
						to_remove_count++;
						cells[i].m_placed = cells[i].m_marged;
					}
				}
			}
			placed += cells[i].m_placed;
		}
		count_missing -= to_remove_count;
		total_recovered -= used_space;
	}
	while (to_remove_count != 0);

	// If there is still room, distribute the remaining space to those who do not have enough.
	if (total_recovered > 0 && count_missing > 0)
	{
		placed = 0;
		for (Dim i = 0; i < count; i++)
		{
			if (cells[i].m_placed < cells[i].m_marged)
			{
				uint64_t add = (((total_recovered << 7) / count_missing) + 64)>>7;
				cells[i].m_placed += (uint32_t)add;
				if (cells[i].m_placed %64 > 32)
				{
					cells[i].m_placed = nearest_pixel(cells[i].m_placed) + 64;
				}
			}
			placed += cells[i].m_placed;
		}
	}

	// If this exceeds the allowed space
	if (placed > area_size)
	{
		Dim replaced = placed -area_size;
		placed = 0;

		// Reduce each cell equally
		for (Dim i = 0; i < count; i++)
		{
			cells[i].m_placed -= replaced / count;
			placed += cells[i].m_placed;
		}
	}
	return placed;
}

Dim Cells::resize_dim(Cell * cells, Dim count, Dim area_size, bool on_width)
{
	Dim result           = area_size;
	Dim missing_mini      = 0; 
	Dim available_mini    = 0;
	Dim missing_marged    = 0;
	Dim available_marged  = 0;
	Dim ideal_cell_size    = area_size / count;
	Dim ideal_current_size = 0;
	Dim previous_max_count = 0;
	Dim max_size          = 0;
	Dim max_count         = 0;
	uint32_t policy = 0;

	// Reduce the max size to area size
	for (Dim i = 0; i < count; i++)
	{
		if (cells[i].m_mini == Size::MAX_SIZE)
		{
			cells[i].m_mini = area_size;
		}
		if (cells[i].m_maxi == Size::MAX_SIZE)
		{
			cells[i].m_maxi = area_size;
		}

		if (cells[i].m_size_policy == SizePolicy::ENLARGE_ALL)
		{
			policy++;
		}
		else if (cells[i].m_size_policy == SizePolicy::SHRINK_ALL)
		{
			if (cells[i].m_marged < cells[i].m_mini)
			{
				cells[i].m_maxi = cells[i].m_mini;
			}
			else
			{
				cells[i].m_maxi = cells[i].m_marged;
			}
		}
	}
	
	// Compute the maximals sizes
	do
	{
		previous_max_count = max_count;
		max_size = 0;
		max_count = 0;

		// Set the ideal size of all cells
		for (Dim i = 0; i < count; i++)
		{
			if (ideal_cell_size > cells[i].m_maxi)
			{
				max_size += cells[i].m_maxi;
				max_count ++;
			}
		}

		if (max_size > 0)
		{
			if (max_count < count)
			{
				ideal_cell_size = (area_size - max_size) / (count - max_count);
			}
		}
	}
	while(previous_max_count < max_count);


	// If max size set for all cells but the layout size is greater than total max size
	if(count == max_count)
	{
		ideal_cell_size += (area_size - max_size)/count;
		
		for (Dim i = 0; i < count; i++)
		{
			cells[i].m_maxi += (area_size - max_size)/count;
		}
	}

	// Set the ideal size of all cells
	for (Dim i = 0; i < count; i++)
	{
		ideal_current_size = ideal_cell_size;

		if (ideal_cell_size > cells[i].m_maxi)
		{
			ideal_current_size = cells[i].m_maxi;
		} 

		cells[i].m_placed = ideal_current_size;

		// If the minimal size greater than ideal size
		if(cells[i].m_mini > ideal_current_size)
		{
			// Add missing space for minimal size
			missing_mini += cells[i].m_mini - ideal_current_size;
		}
		else
		{
			// Add available space in minimal size
			available_mini += ideal_current_size -  cells[i].m_mini;
		}

		// If the content size greater than ideal size
		if(cells[i].m_marged > ideal_current_size)
		{
			// Add missing space for content size
			missing_marged += cells[i].m_marged - ideal_current_size;
		}
		else
		{
			// Add available space in content size
			available_marged += ideal_current_size -  cells[i].m_marged;
		}
	}

	// If space missing for all minimal size
	if(missing_mini > 0)
	{
		// If space missing for minimal size but avaible space is enough to place all minimal size
		if(missing_mini <= available_mini)
		{
			result = reduce_mini(cells, count, missing_mini, available_mini);
		}
		// If space missing for content size but available space is enough to place all content size
		else if(missing_marged <= available_marged)
		{
			result = reduce_mini(cells,   count, available_mini, available_mini);
			result = reduce_marged(cells, count, missing_mini-available_mini);
		}
		else
		{
			result = flatten_marged(cells, count, area_size, missing_marged, available_marged);
		}
	}

	// One or more elements push the others
	if (policy > 0)
	{
		Dim reclaimed_space = 0;

		// Reduces all elements that are larger than they should be.
		for (Dim i = 0; i < count; i++)
		{
			if (cells[i].m_size_policy == SizePolicy::NORMAL_SIZE)
			{
				if (cells[i].m_marged >= cells[i].m_mini)
				{
					if (cells[i].m_placed > cells[i].m_marged)
					{
						reclaimed_space += cells[i].m_placed - cells[i].m_marged;
						cells[i].m_placed = cells[i].m_marged;
					}
				}
				else 
				{
					if (cells[i].m_placed > cells[i].m_mini)
					{
						reclaimed_space += cells[i].m_placed - cells[i].m_mini;
						cells[i].m_placed = cells[i].m_mini;
					}
				}
			}
		}

		// Enlarges elements that have a size policy
		result = 0;
		for (Dim i = 0; i < count; i++)
		{
			if (cells[i].m_size_policy == SizePolicy::ENLARGE_ALL)
			{
				cells[i].m_placed += (reclaimed_space/policy);
			}
			result += cells[i].m_placed;
		}
	}

	// Give exclusive spacer tracks the space left after ordinary tracks have been laid out.
	Dim spacer_count = 0;
	Dim ordinary_placed = 0;
	Dim ordinary_minimum = 0;
	for (Dim i = 0; i < count; i++)
	{
		if (cells[i].m_flexible_spacer)
		{
			spacer_count++;
		}
		else
		{
			ordinary_placed += cells[i].m_placed;
			ordinary_minimum += cells[i].m_mini;
		}
	}
	if (spacer_count > 0)
	{
		if (ordinary_minimum > area_size || ordinary_placed > area_size)
		{
			// If ordinary widgets cannot fit at their minimum sizes, collapse spacers first.
			Dim weight_total = ordinary_minimum > 0 ? ordinary_minimum : ordinary_placed;
			Dim distributed = 0;
			for (Dim i = 0; i < count; i++)
			{
				if (cells[i].m_flexible_spacer)
				{
					cells[i].m_placed = 0;
				}
				else
				{
					Dim weight = ordinary_minimum > 0 ? cells[i].m_mini : cells[i].m_placed;
					cells[i].m_placed = weight_total > 0 ? (Dim)(((uint64_t)weight * area_size) / weight_total) : 0;
					distributed += cells[i].m_placed;
				}
			}
			Dim remainder = area_size > distributed ? area_size - distributed : 0;
			for (Dim i = 0; i < count && remainder > 0; i++)
			{
				if (!cells[i].m_flexible_spacer)
				{
					cells[i].m_placed++;
					remainder--;
				}
			}
			result = area_size - remainder;
		}
		else
		{
			Dim spacer_space = area_size - ordinary_placed;
			Dim each_spacer = spacer_space / spacer_count;
			Dim remainder = spacer_space % spacer_count;
			for (Dim i = 0; i < count; i++)
			{
				if (cells[i].m_flexible_spacer)
				{
					cells[i].m_placed = each_spacer;
					if (remainder > 0)
					{
						cells[i].m_placed++;
						remainder--;
					}
				}
			}
			result = ordinary_placed + spacer_space;
		}
	}
 	return result;
}

/** Resize the cells according to the area size */
Size Cells::resize(const Area & area)
{
	Size result;
	Dim available_width = area.width_q6();
	Dim available_height = area.height_q6();
	
	// Reserve space for grid lines BEFORE distributing to cells
	if (m_vertical_line_thickness > 0 && m_columns_count > 0)
	{
		Dim reserved = (m_columns_count + 1) * m_vertical_line_thickness;
		available_width = available_width > reserved ? available_width - reserved : 0;
	}
	if (m_horizontal_line_thickness > 0 && m_rows_count > 0)
	{
		Dim reserved = (m_rows_count + 1) * m_horizontal_line_thickness;
		available_height = available_height > reserved ? available_height - reserved : 0;
	}
	
	// Distribute only the remaining space to cells
	result.width_q6(resize_dim(m_widths, m_columns_count, available_width, true));
	result.height_q6(resize_dim(m_heights, m_rows_count, available_height, false));
	
	return result;
}

/** Places widgets according to the area position */
void Cells::place(Widget *widget, const Area & area)
{
	if (widget)
	{
		Dim row, column;
		Area cell = area;

		rebound(widget);
		calc_sizes(widget);
		resize(area);

		// Precompute row positions
		Dim inc;
		Dim y_pos = area.y_q6() + m_horizontal_line_thickness;
		Dim true_pos = y_pos;
		for (Dim i = 0; i < m_rows_count; i++)
		{
			m_row_positions[i] = y_pos;
			inc = m_heights[i].m_placed + m_horizontal_line_thickness;
			true_pos += inc;
			y_pos += nearest_pixel(inc);

			// If error greater than one pixel
			if ((true_pos - y_pos) > 64)
			{
				// Move position
				y_pos    += 64;

				// Grow the previous size
				m_heights[i].m_placed += 64;
			}
		}

		// Precompute column positions and widths
		Dim x_pos = area.x_q6() + m_vertical_line_thickness;
		true_pos = x_pos;
		for (Dim i = 0; i < m_columns_count; i++)
		{
			m_col_positions[i] = (x_pos);
			inc = m_widths[i].m_placed + m_vertical_line_thickness;
			true_pos += inc;
			x_pos += nearest_pixel(inc);

			// If error greater than one pixel
			if ((true_pos - x_pos) > 64)
			{
				// Move position
				x_pos += 64;

				// Grow the previous size
				m_widths[i].m_placed += 64;
			}
		}

		// Iterate through all widgets directly (single traversal)
		Widget * current = widget->m_children;
		while(current)
		{
			Dim source_row = current->row();
			Dim source_column = current->column();
			row = source_row < m_row_map.size() ? m_row_map[(int32_t)source_row] : UNDEFINED_CELL;
			column = source_column < m_column_map.size() ?
				m_column_map[(int32_t)source_column] : UNDEFINED_CELL;

			// Collapsed widgets have no occupied layout cell.
			if (!current->collapsed() && row != UNDEFINED_CELL && column != UNDEFINED_CELL &&
				row < m_rows_count && column < m_columns_count)
			{
				cell.x_q6(m_col_positions[column]);
				cell.y_q6(m_row_positions[row   ]);
				cell.width_q6(nearest_pixel(m_widths [column].m_placed));
				cell.height_q6(nearest_pixel(m_heights[row   ].m_placed));
				current->place(cell, true);
			}
			current = current->m_next;
		}
	}
}

/** Recalculates the boundaries based on content */
void Cells::rebound(Widget * widget)
{
	Dim rows_count, columns_count;
	rows_count = columns_count = UNDEFINED_CELL;
	Vector<uint8_t> row_state;
	Vector<uint8_t> column_state;

	if(widget)
	{
		Widget * current = widget->m_children;
		while (current)
		{
			if (current->column() != UNDEFINED_CELL && current->row() != UNDEFINED_CELL)
			{
				if (rows_count    == UNDEFINED_CELL || current->row() >= rows_count)
				{
					rows_count = current->row()+1;
				}
				if (columns_count == UNDEFINED_CELL || current->column() >= columns_count)
				{
					columns_count = current->column()+1;
				}
			}
			current = current->m_next;
		}
	}
	if (rows_count != UNDEFINED_CELL && columns_count != UNDEFINED_CELL)
	{
		row_state.resize(rows_count);
		column_state.resize(columns_count);
		for (Dim index = 0; index < rows_count; index++)
		{
			row_state[(int32_t)index] = 0;
		}
		for (Dim index = 0; index < columns_count; index++)
		{
			column_state[(int32_t)index] = 0;
		}
		Widget* current = widget->m_children;
		while (current)
		{
			if (current->row() < rows_count && current->column() < columns_count)
			{
				uint8_t state = current->collapsed() ? 2 : 1;
				row_state[(int32_t)current->row()] |= state;
				column_state[(int32_t)current->column()] |= state;
			}
			current = current->m_next;
		}

		m_row_map.resize(rows_count);
		m_column_map.resize(columns_count);
		Dim compacted_rows = 0;
		for (Dim index = 0; index < rows_count; index++)
		{
			if (row_state[(int32_t)index] == 2)
			{
				m_row_map[(int32_t)index] = UNDEFINED_CELL;
			}
			else
			{
				m_row_map[(int32_t)index] = compacted_rows++;
			}
		}
		Dim compacted_columns = 0;
		for (Dim index = 0; index < columns_count; index++)
		{
			if (column_state[(int32_t)index] == 2)
			{
				m_column_map[(int32_t)index] = UNDEFINED_CELL;
			}
			else
			{
				m_column_map[(int32_t)index] = compacted_columns++;
			}
		}
		rows_count = compacted_rows;
		columns_count = compacted_columns;
	}
	else
	{
		m_row_map.clear();
		m_column_map.clear();
	}

	if (rows_count != UNDEFINED_CELL && columns_count != UNDEFINED_CELL)
	{
		if (rows_count == 0)
		{
			rows_count = 1;
		}
		if (columns_count == 0)
		{
			columns_count = 1;
		}
		reallocate(rows_count, columns_count);
	}
	else
	{
		reallocate(1, 1);
	}
}

