#include "berialdraw_imp.hpp"
#include <cmath>
#include <cstdlib>
#include <string>

using namespace berialdraw;

namespace
{
	struct SortValue
	{
		double value = 0;
		std::string group;
	};

	bool valid_grouped_integer(const std::string& token, size_t start, size_t end, char separator)
	{
		bool result = true;
		bool has_separator = false;
		size_t group_start = start;
		uint32_t group_index = 0;
		for (size_t index = start; index < end && result; index++)
		{
			if (token[index] == separator)
			{
				size_t group_length = index - group_start;
				if ((group_index == 0 && (group_length == 0 || group_length > 3)) ||
					(group_index > 0 && group_length != 3))
				{
					result = false;
				}
				has_separator = true;
				group_index++;
				group_start = index + 1;
			}
			else if (!std::isdigit((unsigned char)token[index]))
			{
				result = false;
			}
		}
		size_t final_group_length = end - group_start;
		if (result && has_separator && final_group_length != 3)
		{
			result = false;
		}
		return result;
	}

	bool normalize_sort_number(const std::string& token, TreeGrid::SortMode mode, double& number)
	{
		size_t sign_end = 0;
		if (!token.empty() && (token[0] == '+' || token[0] == '-'))
		{
			sign_end = 1;
		}

		size_t exponent_position = token.find_first_of("eE", sign_end);
		size_t mantissa_end = exponent_position == std::string::npos ? token.size() : exponent_position;
		size_t comma_count = 0;
		size_t dot_count = 0;
		size_t last_comma = std::string::npos;
		size_t last_dot = std::string::npos;
		for (size_t index = sign_end; index < mantissa_end; index++)
		{
			if (token[index] == ',')
			{
				comma_count++;
				last_comma = index;
			}
			else if (token[index] == '.')
			{
				dot_count++;
				last_dot = index;
			}
		}

		size_t decimal_position = std::string::npos;
		char grouping_separator = '\0';
		if (mode == TreeGrid::SortMode::NUMBER_COMMA)
		{
			decimal_position = last_comma;
			grouping_separator = '.';
			if (comma_count > 1)
			{
				decimal_position = std::string::npos;
			}
		}
		else if (mode == TreeGrid::SortMode::NUMBER_DOT)
		{
			decimal_position = last_dot;
			grouping_separator = ',';
			if (dot_count > 1)
			{
				decimal_position = std::string::npos;
			}
		}
		else if (comma_count > 0 && dot_count > 0)
		{
			decimal_position = last_comma > last_dot ? last_comma : last_dot;
			grouping_separator = token[decimal_position] == ',' ? '.' : ',';
		}
		else if (comma_count > 1 || dot_count > 1)
		{
			char separator = comma_count > 0 ? ',' : '.';
			bool groups_of_three = valid_grouped_integer(token, sign_end, mantissa_end, separator);
			if (groups_of_three)
			{
				grouping_separator = separator;
			}
			else
			{
				decimal_position = separator == ',' ? last_comma : last_dot;
				grouping_separator = separator;
			}
		}
		else if (comma_count == 1)
		{
			decimal_position = last_comma;
		}
		else if (dot_count == 1)
		{
			decimal_position = last_dot;
		}

		size_t integer_end = decimal_position == std::string::npos ? mantissa_end : decimal_position;
		bool valid = valid_grouped_integer(token, sign_end, integer_end, grouping_separator);
		bool has_mantissa_digit = false;
		for (size_t index = sign_end; index < mantissa_end; index++)
		{
			if (std::isdigit((unsigned char)token[index]))
			{
				has_mantissa_digit = true;
			}
			else if (token[index] == ',' || token[index] == '.')
			{
				if (index != decimal_position && token[index] != grouping_separator)
				{
					valid = false;
				}
				if (index == decimal_position && index + 1 == mantissa_end)
				{
					valid = false;
				}
			}
			else
			{
				valid = false;
			}
		}
		if (!has_mantissa_digit)
		{
			valid = false;
		}

		std::string normalized;
		for (size_t index = 0; index < token.size(); index++)
		{
			if (index < sign_end || (token[index] >= '0' && token[index] <= '9') ||
				token[index] == 'e' || token[index] == 'E' ||
				(exponent_position != std::string::npos && index > exponent_position &&
					(token[index] == '+' || token[index] == '-')))
			{
				normalized.push_back(token[index]);
			}
			else if (index == decimal_position)
			{
				normalized.push_back('.');
			}
			else if (token[index] != grouping_separator)
			{
				valid = false;
			}
		}

		if (exponent_position != std::string::npos)
		{
			size_t exponent_digits = exponent_position + 1;
			if (exponent_digits < token.size() && (token[exponent_digits] == '+' || token[exponent_digits] == '-'))
			{
				exponent_digits++;
			}
			if (exponent_digits == token.size())
			{
				valid = false;
			}
			for (size_t index = exponent_digits; index < token.size(); index++)
			{
				if (!std::isdigit((unsigned char)token[index]))
				{
					valid = false;
				}
			}
		}

		char* end = nullptr;
		number = std::strtod(normalized.c_str(), &end);
		if (end == normalized.c_str() || *end != '\0' || !std::isfinite(number))
		{
			valid = false;
		}
		return valid;
	}

	std::string normalized_sort_unit(const std::string& suffix, bool& valid)
	{
		std::string result;
		bool has_unit_character = false;
		valid = true;
		for (size_t index = 0; index < suffix.size(); index++)
		{
			unsigned char character = (unsigned char)suffix[index];
			if (std::isspace(character))
			{
				continue;
			}
			if (std::isalnum(character) || character == '%' || character == '/' ||
				character == '^' || character >= 0x80)
			{
				result.push_back((char)std::tolower(character));
				has_unit_character = true;
			}
			else
			{
				valid = false;
			}
		}
		if (!has_unit_character && !suffix.empty())
		{
			valid = false;
		}
		return result;
	}

	bool parse_sort_value(const String& text, TreeGrid::SortMode mode, SortValue& result)
	{
		bool parsed = false;
		if (mode != TreeGrid::SortMode::TEXT)
		{
			std::string source(text.c_str());
			size_t start = 0;
			while (start < source.size() && std::isspace((unsigned char)source[start]))
			{
				start++;
			}
			size_t cursor = start;
			if (cursor < source.size() && (source[cursor] == '+' || source[cursor] == '-'))
			{
				cursor++;
			}
			bool has_digit = false;
			while (cursor < source.size() &&
				(std::isdigit((unsigned char)source[cursor]) || source[cursor] == ',' || source[cursor] == '.'))
			{
				has_digit = has_digit || std::isdigit((unsigned char)source[cursor]);
				cursor++;
			}
			if (has_digit && cursor < source.size() && (source[cursor] == 'e' || source[cursor] == 'E'))
			{
				size_t exponent_cursor = cursor + 1;
				if (exponent_cursor < source.size() &&
					(source[exponent_cursor] == '+' || source[exponent_cursor] == '-'))
				{
					exponent_cursor++;
				}
				size_t exponent_start = exponent_cursor;
				while (exponent_cursor < source.size() && std::isdigit((unsigned char)source[exponent_cursor]))
				{
					exponent_cursor++;
				}
				if (exponent_cursor > exponent_start)
				{
					cursor = exponent_cursor;
				}
			}

			std::string number_token = source.substr(start, cursor - start);
			double number = 0;
			bool number_valid = has_digit && normalize_sort_number(number_token, mode, number);
			while (cursor < source.size() && std::isspace((unsigned char)source[cursor]))
			{
				cursor++;
			}
			std::string suffix = source.substr(cursor);
			while (!suffix.empty() && std::isspace((unsigned char)suffix[suffix.size() - 1]))
			{
				suffix.erase(suffix.size() - 1);
			}
			bool unit_valid = false;
			std::string unit = normalized_sort_unit(suffix, unit_valid);
			bool valid_suffix_start = suffix.empty() ||
				std::isalpha((unsigned char)suffix[0]) || suffix[0] == '%' || (unsigned char)suffix[0] >= 0x80;
			if (number_valid && unit_valid && valid_suffix_start)
			{
				result.value = number;
				result.group = "custom:" + unit;
				double scale = 1.0;
				if (unit.empty())
				{
					result.group = "dimensionless";
				}
				else if (unit == "%")
				{
					result.group = "dimensionless";
					scale = 0.01;
				}
				else if (unit == "b" || unit == "byte" || unit == "bytes" ||
					unit == "o" || unit == "octet" || unit == "octets")
				{
					result.group = "storage";
				}
				else if (unit == "kb" || unit == "ko" || unit == "kilobyte" || unit == "kilobytes")
				{
					result.group = "storage";
					scale = 1000.0;
				}
				else if (unit == "mb" || unit == "mo" || unit == "megabyte" || unit == "megabytes")
				{
					result.group = "storage";
					scale = 1000000.0;
				}
				else if (unit == "gb" || unit == "go" || unit == "gigabyte" || unit == "gigabytes")
				{
					result.group = "storage";
					scale = 1000000000.0;
				}
				else if (unit == "tb" || unit == "to" || unit == "terabyte" || unit == "terabytes")
				{
					result.group = "storage";
					scale = 1000000000000.0;
				}
				else if (unit == "kib" || unit == "kio")
				{
					result.group = "storage";
					scale = 1024.0;
				}
				else if (unit == "mib" || unit == "mio")
				{
					result.group = "storage";
					scale = 1048576.0;
				}
				else if (unit == "gib" || unit == "gio")
				{
					result.group = "storage";
					scale = 1073741824.0;
				}
				else if (unit == "tib" || unit == "tio")
				{
					result.group = "storage";
					scale = 1099511627776.0;
				}
				else if (unit == "ns" || unit == "nanosecond" || unit == "nanoseconds")
				{
					result.group = "time";
					scale = 0.000000001;
				}
				else if (unit == "us" || unit == "microsecond" || unit == "microseconds")
				{
					result.group = "time";
					scale = 0.000001;
				}
				else if (unit == "ms" || unit == "millisecond" || unit == "milliseconds")
				{
					result.group = "time";
					scale = 0.001;
				}
				else if (unit == "s" || unit == "sec" || unit == "second" || unit == "seconds")
				{
					result.group = "time";
				}
				else if (unit == "min" || unit == "minute" || unit == "minutes")
				{
					result.group = "time";
					scale = 60.0;
				}
				else if (unit == "h" || unit == "hr" || unit == "hour" || unit == "hours")
				{
					result.group = "time";
					scale = 3600.0;
				}
				else if (unit == "d" || unit == "day" || unit == "days")
				{
					result.group = "time";
					scale = 86400.0;
				}
				result.value *= scale;
				parsed = std::isfinite(result.value);
			}
		}
		return parsed;
	}

	int32_t compare_sort_text(const String& left, const String& right)
	{
		const unsigned char* left_text = (const unsigned char*)left.c_str();
		const unsigned char* right_text = (const unsigned char*)right.c_str();
		int32_t result = 0;
		while (*left_text != '\0' && *right_text != '\0' && result == 0)
		{
			int left_character = std::tolower(*left_text);
			int right_character = std::tolower(*right_text);
			if (left_character < right_character)
			{
				result = -1;
			}
			else if (left_character > right_character)
			{
				result = 1;
			}
			left_text++;
			right_text++;
		}
		if (result == 0)
		{
			if (*left_text != '\0')
			{
				result = 1;
			}
			else if (*right_text != '\0')
			{
				result = -1;
			}
		}
		return result;
	}
}

TreeGrid::TreeGrid(Widget* parent):
	TreeGrid(parent, sizeof(TreeGrid))
{
}

TreeGrid::TreeGrid(Widget* parent, size_t size_of_widget):
	ScrollableContent(StyleNames::TYPE_TREE_GRID, parent, size_of_widget),
	m_deserializing(false),
	m_drag_started(false)
{
	UIManager::styles()->apply(this, (TextStyle*)this);
	UIManager::styles()->apply(this, (TreeGridStyle*)this);
	UIManager::styles()->apply(StyleNames::TYPE_TREE_ITEM, (TreeItemStyle*)this);
	UIManager::styles()->apply(this, (PaddingStyle*)this);
	scroll_direction(SCROLL_ALL_DIRECTIONS);
	focusable(true);
	bind(this, &TreeGrid::on_key);
	bind(this, &TreeGrid::on_click);
	bind(this, &TreeGrid::on_touch);
}

TreeGrid::~TreeGrid()
{
	m_placed_items.clear();
	while (!m_roots.empty())
	{
		remove_subtree(m_roots[(int32_t)m_roots.size() - 1]);
		m_roots.remove((int32_t)m_roots.size() - 1);
	}
}

uint64_t TreeGrid::add_column(const String& title, uint32_t width, uint32_t min_width, uint32_t max_width, bool resizable)
{
	uint64_t result = m_next_column_id++;
	Column column;
	column.id = result;
	column.cell_index = m_columns.size();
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
	Vector<TreeItem*> items = all_items();
	for (uint32_t index = 0; index < items.size(); index++)
	{
		items[(int32_t)index]->m_cells.resize(m_columns.size());
	}
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	return result;
}

// Move a column to a new display index
bool TreeGrid::move_column(uint64_t id, int32_t display_index)
{
	bool result = false;
	int32_t source_index = column_index(id);
	if (source_index >= 0 && display_index >= 0 && (uint32_t)display_index < m_columns.size())
	{
		result = true;
		if (source_index != display_index)
		{
			Column moving = m_columns[source_index];
			if (source_index < display_index)
			{
				for (int32_t index = source_index; index < display_index; index++)
				{
					m_columns[index] = m_columns[index + 1];
				}
			}
			else
			{
				for (int32_t index = source_index; index > display_index; index--)
				{
					m_columns[index] = m_columns[index - 1];
				}
			}
			m_columns[display_index] = moving;
			UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		}
	}
	return result;
}

// Set the sorting mode for one column
bool TreeGrid::sort_mode(uint64_t id, SortMode mode)
{
	bool result = false;
	int32_t index = column_index(id);
	if (index >= 0 && mode <= SortMode::NUMBER_DOT)
	{
		Column& column = m_columns[index];
		column.sort_mode = mode;
		column.sort_function = SortFunction();
		invalidate_projection();
		result = true;
	}
	return result;
}

// Return the sorting mode for one column
TreeGrid::SortMode TreeGrid::sort_mode(uint64_t id) const
{
	SortMode result = SortMode::AUTO;
	int32_t index = column_index(id);
	if (index >= 0)
	{
		result = m_columns[index].sort_mode;
	}
	return result;
}

// Set a custom sort function for one column
bool TreeGrid::sort_function(uint64_t id, SortFunction comparator)
{
	bool result = false;
	int32_t index = column_index(id);
	if (index >= 0)
	{
		m_columns[index].sort_function = comparator;
		invalidate_projection();
		result = true;
	}
	return result;
}

bool TreeGrid::hierarchy_column(uint64_t id)
{
	bool result = false;
	if (m_hierarchy_column == 0 && m_roots.empty() && column_index(id) >= 0)
	{
		m_hierarchy_column = id;
		result = true;
		invalidate_projection();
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

// Return the title of a configured column.
String TreeGrid::column_title(uint64_t id) const
{
	String result;
	int32_t index = column_index(id);
	if (index >= 0)
	{
		result = m_columns[index].title;
	}
	return result;
}

// Set a column title without rebuilding its item projection.
void TreeGrid::column_title(uint64_t id, const String& title)
{
	int32_t index = column_index(id);
	if (index >= 0 && m_columns[index].title != title)
	{
		m_columns[index].title = title;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

// Size columns to fit their headers and item content
void TreeGrid::auto_size_columns()
{
	select_font();
	Vector<TreeItem*> items = all_items();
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

		for (uint32_t item_index = 0; item_index < items.size(); item_index++)
		{
			TreeItem* item = items[(int32_t)item_index];
			if (!item->hidden())
			{
				String value = column.id == m_hierarchy_column ? item->text() : item->cell(column.id);
				Size text_size = measure_text_size_q6(value);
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

					Dim icon_width = icon_slot_width_q6(item);

					item_width_q6 += (uint64_t)depth * (indentation() << 6);
					item_width_q6 += expander_slot_width_q6(item);
					item_width_q6 += icon_width;
					item_width_q6 += cell_spacing() << 6;
				}
				item_width_q6 += row_padding().left_q6() + row_padding().right_q6();
				if (item_width_q6 > required_width_q6)
				{
					required_width_q6 = item_width_q6;
				}
			}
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

// Cycle one column through ascending, descending, and original row order
void TreeGrid::toggle_sort(uint64_t id)
{
	int32_t index = column_index(id);
	if (index >= 0)
	{
		if (m_sort_column_id != id || m_sort_direction == SortDirection::NONE)
		{
			m_sort_column_id = id;
			m_sort_direction = SortDirection::ASCENDING;
		}
		else if (m_sort_direction == SortDirection::ASCENDING)
		{
			m_sort_direction = SortDirection::DESCENDING;
		}
		else
		{
			m_sort_column_id = 0;
			m_sort_direction = SortDirection::NONE;
		}
		invalidate_projection();
	}
}

// Mark the flattened row projection and row metrics for rebuild
void TreeGrid::invalidate_projection()
{
	bool was_clean = !m_projection_dirty;
	m_projection_dirty = true;
	if (was_clean)
	{
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

// Return every model node in preorder, including hidden and collapsed descendants
Vector<TreeItem*> TreeGrid::all_items() const
{
	Vector<TreeItem*> result;
	Vector<TreeItem*> pending;
	for (int32_t index = (int32_t)m_roots.size() - 1; index >= 0; index--)
	{
		pending.push_back(m_roots[index]);
	}
	while (!pending.empty())
	{
		TreeItem* item = pending[(int32_t)pending.size() - 1];
		pending.remove((int32_t)pending.size() - 1);
		result.push_back(item);
		for (int32_t index = (int32_t)item->m_children_items.size() - 1; index >= 0; index--)
		{
			pending.push_back(item->m_children_items[index]);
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
		result = new TreeItem(this, m_next_node_id++);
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
		invalidate_projection();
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
	return item && item->m_owner == this;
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

// Append one item and its expanded descendants in display order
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
			Vector<TreeItem*> children;
			for (uint32_t index = 0; index < current->m_children_items.size(); index++)
			{
				TreeItem* child = current->m_children_items[(int32_t)index];
				if (!child->hidden())
				{
					children.push_back(child);
				}
			}
			sort_siblings(children);
			for (int32_t index = (int32_t)children.size() - 1; index >= 0; index--)
			{
				pending.push_back(children[index]);
			}
		}
	}
}

// Return visible items in prefix/display order
Vector<TreeItem*> TreeGrid::visible_items() const
{
	ensure_projection();
	return m_projection_items;
}

// Build the flattened expanded-row projection
Vector<TreeItem*> TreeGrid::build_visible_items() const
{
	Vector<TreeItem*> result;
	Vector<TreeItem*> roots;
	for (uint32_t index = 0; index < m_roots.size(); index++)
	{
		TreeItem* root = m_roots[(int32_t)index];
		if (!root->hidden())
		{
			roots.push_back(root);
		}
	}
	sort_siblings(roots);
	for (uint32_t index = 0; index < roots.size(); index++)
	{
		append_visible(roots[(int32_t)index], result);
	}
	return result;
}

// Rebuild the row projection and cumulative row metrics when invalidated
void TreeGrid::ensure_projection() const
{
	if (m_projection_dirty)
	{
		m_projection_items = build_visible_items();
		m_projection_offsets.resize(m_projection_items.size());
		m_projection_heights.resize(m_projection_items.size());
		m_projection_height = 0;
		for (uint32_t index = 0; index < m_projection_items.size(); index++)
		{
			m_projection_offsets[(int32_t)index] = m_projection_height;
			Dim height = row_height_q6(m_projection_items[(int32_t)index]);
			m_projection_heights[(int32_t)index] = height;
			m_projection_height += height;
		}
		m_projection_dirty = false;
	}
}

// Sort one sibling group without changing its stored order
void TreeGrid::sort_siblings(Vector<TreeItem*>& siblings) const
{
	if (m_sort_direction != SortDirection::NONE && siblings.size() > 1)
	{
		std::stable_sort(siblings.data(), siblings.data() + siblings.size(),
			[this](TreeItem* left, TreeItem* right)
			{
				return compare_items(left, right) < 0;
			});
	}
}

// Compare two items using the active column and sort direction
int32_t TreeGrid::compare_items(TreeItem* left, TreeItem* right) const
{
	int32_t column_index_value = column_index(m_sort_column_id);
	const Column& column = m_columns[column_index_value];
	const String& left_value = m_sort_column_id == m_hierarchy_column ?
		left->text() : left->cell(m_sort_column_id);
	const String& right_value = m_sort_column_id == m_hierarchy_column ?
		right->text() : right->cell(m_sort_column_id);
	int32_t result = 0;
	if (column.sort_function)
	{
		result = column.sort_function(m_sort_column_id, left_value, right_value);
		if (result < 0)
		{
			result = -1;
		}
		else if (result > 0)
		{
			result = 1;
		}
	}
	else if (column.sort_mode == SortMode::TEXT)
	{
		result = compare_sort_text(left_value, right_value);
	}
	else
	{
		SortValue left_sort;
		SortValue right_sort;
		bool left_is_number = parse_sort_value(left_value, column.sort_mode, left_sort);
		bool right_is_number = parse_sort_value(right_value, column.sort_mode, right_sort);
		if (left_is_number && right_is_number)
		{
			if (left_sort.group == right_sort.group)
			{
				if (left_sort.value < right_sort.value)
				{
					result = -1;
				}
				else if (left_sort.value > right_sort.value)
				{
					result = 1;
				}
			}
			else
			{
				result = compare_sort_text(String(left_sort.group.c_str()), String(right_sort.group.c_str()));
			}
		}
		else if (left_is_number != right_is_number)
		{
			result = left_is_number ? -1 : 1;
		}
		else
		{
			result = compare_sort_text(left_value, right_value);
		}
	}
	if (m_sort_direction == SortDirection::DESCENDING)
	{
		result = -result;
	}
	return result;
}

// Measure text with the TreeGrid's shared row font
Size TreeGrid::measure_text_size_q6(const String& value) const
{
	Size result;
	select_font();
	if (m_font.get() && value.size() > 0)
	{
		TextBox box;
		Area measure_area(0, 0, 0, 0, false);
		String text(value);
		box.parse(measure_area, *m_font, text, UINT32_MAX, UINT32_MAX, UINT32_MAX, Align::ALIGN_LEFT);
		result = box.content_size();
	}
	return result;
}

// Return the width reserved for row expander icons
Dim TreeGrid::expander_slot_width_q6(const TreeItem* item) const
{
	select_font();
	Font* selected_font = m_font.get();
	Dim result = 0;
	if (m_expander_slot_cache_valid &&
		m_cached_expander_font == selected_font &&
		m_cached_expanded_icon == expanded_icon() &&
		m_cached_collapsed_icon == collapsed_icon())
	{
		result = item && item->has_children() && !item->expanded() ?
			m_cached_collapsed_expander_width_q6 : m_cached_expanded_expander_width_q6;
		if (!item && m_cached_collapsed_expander_width_q6 > result)
		{
			result = m_cached_collapsed_expander_width_q6;
		}
	}
	else
	{
		m_cached_expanded_expander_width_q6 = 0;
		m_cached_collapsed_expander_width_q6 = 0;
		if (selected_font)
		{
			m_cached_expanded_expander_width_q6 = measure_text_size_q6(expanded_icon()).width_q6();
			m_cached_collapsed_expander_width_q6 = measure_text_size_q6(collapsed_icon()).width_q6();
		}
		result = item && item->has_children() && !item->expanded() ?
			m_cached_collapsed_expander_width_q6 : m_cached_expanded_expander_width_q6;
		if (!item && m_cached_collapsed_expander_width_q6 > result)
		{
			result = m_cached_collapsed_expander_width_q6;
		}
		m_cached_expander_font = selected_font;
		m_cached_expanded_icon = expanded_icon();
		m_cached_collapsed_icon = collapsed_icon();
		m_expander_slot_cache_valid = true;
	}
	return result;
}

// Resolve the icon to display for an item
String TreeGrid::resolved_icon(const TreeItem* item) const
{
	String result;
	if (item && TreeItemStyle::show_icons())
	{
		if (item->has_children())
		{
			result = item->expanded() ? folder_open_icon() : folder_closed_icon();
		}
		else
		{
			result = leaf_icon();
		}
	}
	return result;
}

// Return the width reserved for an item's icon
Dim TreeGrid::icon_slot_width_q6(TreeItem* item) const
{
	Dim result = 0;
	if (item && TreeItemStyle::show_icons())
	{
		select_font();
		Font* selected_font = m_font.get();
		if (!m_node_icon_metrics_valid || m_cached_node_icon_font != selected_font)
		{
			Size open_folder = measure_text_size_q6(folder_open_icon());
			Size closed_folder = measure_text_size_q6(folder_closed_icon());
			Size leaf = measure_text_size_q6(leaf_icon());
			m_cached_folder_open_icon_width_q6 = open_folder.width_q6();
			m_cached_folder_open_icon_height_q6 = open_folder.height_q6();
			m_cached_folder_closed_icon_width_q6 = closed_folder.width_q6();
			m_cached_folder_closed_icon_height_q6 = closed_folder.height_q6();
			m_cached_leaf_icon_width_q6 = leaf.width_q6();
			m_cached_leaf_icon_height_q6 = leaf.height_q6();
			m_cached_node_icon_font = selected_font;
			m_node_icon_metrics_valid = true;
		}
		result = item->has_children() ?
			(item->expanded() ? m_cached_folder_open_icon_width_q6 : m_cached_folder_closed_icon_width_q6) :
			m_cached_leaf_icon_width_q6;
	}
	return result;
}

// Return the row height for an item
Dim TreeGrid::row_height_q6(TreeItem* item) const
{
	Dim result = row_height() << 6;
	if (item && TreeItemStyle::show_icons())
	{
		icon_slot_width_q6(item);
		Dim icon_height = item->has_children() ?
			(item->expanded() ? m_cached_folder_open_icon_height_q6 : m_cached_folder_closed_icon_height_q6) :
			m_cached_leaf_icon_height_q6;
		if (icon_height > result)
		{
			result = icon_height;
		}
	}
	uint64_t padded_height = (uint64_t)result + row_padding().top_q6() + row_padding().bottom_q6();
	return (Dim)(padded_height > UINT32_MAX ? UINT32_MAX : padded_height);
}

// Return the screen-space area for a projected row
Area TreeGrid::item_area(const TreeItem* item) const
{
	Area result;
	if (item)
	{
		for (uint32_t index = 0; index < m_placed_items.size(); index++)
		{
			const VisibleRow& row = m_placed_items[(int32_t)index];
			if (row.item == item)
			{
				result = item_area(item, row.projection_index);
				break;
			}
		}
	}
	return result;
}

Area TreeGrid::item_area(const TreeItem*, uint32_t projection_index) const
{
	Area result;
	if (projection_index < m_projection_items.size())
	{
		Coord x = m_contentclip.x_q6() - scroll_position().x_q6();
		int64_t y = (int64_t)m_contentclip.y_q6() - scroll_position().y_q6() +
			(int64_t)m_projection_offsets[(int32_t)projection_index];
		uint64_t width = TableLayout::total_width(m_columns);
		Coord row_y = (Coord)(y > INT32_MAX ? INT32_MAX : (y < INT32_MIN ? INT32_MIN : y));
		Dim row_width = (Dim)(width > UINT32_MAX ? UINT32_MAX : width);
		result = Area(x, row_y, row_width,
			m_projection_heights[(int32_t)projection_index], false);
	}
	return result;
}

// Find the visible item under a pointer position
TreeItem* TreeGrid::item_at(const Point& position) const
{
	TreeItem* result = nullptr;
	for (uint32_t index = 0; index < m_placed_items.size() && !result; index++)
	{
		const VisibleRow& row = m_placed_items[(int32_t)index];
		TreeItem* item = row.item;
		Area area = item_area(item, row.projection_index);
		int64_t right = (int64_t)area.x_q6() + area.width_q6();
		int64_t bottom = (int64_t)area.y_q6() + area.height_q6();
		if (!item->hidden() && position.x_q6() >= area.x_q6() &&
			position.x_q6() < right && position.y_q6() >= area.y_q6() &&
			position.y_q6() < bottom)
		{
			result = item;
		}
	}
	return result;
}

// Invalidate cached row metrics when shared font metrics change
void TreeGrid::on_text_metrics_changed()
{
	TextStyle::on_text_metrics_changed();
	m_expander_slot_cache_valid = false;
	m_node_icon_metrics_valid = false;
	invalidate_projection();
}

// Invalidate cached row metrics when shared item icon styles change
void TreeGrid::on_tree_item_metrics_changed()
{
	TreeItemStyle::on_tree_item_metrics_changed();
	m_expander_slot_cache_valid = false;
	m_node_icon_metrics_valid = false;
	invalidate_projection();
}

// Paint one data node into its visible row
void TreeGrid::paint_item(TreeItem* item, const Area& area, const Region& parent_region)
{
	if (item && !item->hidden())
	{
		Region region(parent_region);
		region.intersect(area);
		if (region.is_inside(area.position(), area.size()) != Overlap::OUT)
		{
			UIManager::renderer()->region(region);
			uint32_t depth = 0;
			TreeItem* ancestor = item->m_parent_item;
			while (ancestor)
			{
				depth++;
				ancestor = ancestor->m_parent_item;
			}

			Coord origin_x = area.x_q6();
			Dim expander_width = expander_slot_width_q6(item);
			Dim icon_width = icon_slot_width_q6(item);
			for (uint32_t index = 0; index < m_columns.size(); index++)
			{
				const Column& column = m_columns[(int32_t)index];
				Coord x = TableLayout::column_start(m_columns, index, origin_x, 0);
				Area cell(x, area.y_q6(), column.width, area.height_q6(), false);
				Area content(cell);
				const Margin& cell_padding = row_padding();
				uint64_t horizontal_padding = cell_padding.left_q6() + cell_padding.right_q6();
				if (horizontal_padding >= content.width_q6() ||
					cell_padding.left_q6() > INT32_MAX)
				{
					content.size().width_q6(0);
				}
				else
				{
					content.position().move_q6((Coord)cell_padding.left_q6(), 0);
					content.size().decrease_q6((Dim)horizontal_padding, 0);
				}
				uint64_t vertical_padding = cell_padding.top_q6() + cell_padding.bottom_q6();
				if (vertical_padding >= content.height_q6() || cell_padding.top_q6() > INT32_MAX)
				{
					content.size().height_q6(0);
				}
				else
				{
					content.position().move_q6(0, (Coord)cell_padding.top_q6());
					content.size().decrease_q6(0, (Dim)vertical_padding);
				}

				String value;
				if (column.id == m_hierarchy_column)
				{
					value = item->text();
					Coord indent = (Coord)((uint64_t)depth * (indentation() << 6));
					if (item->has_children())
					{
						Area mark_area(content);
						mark_area.position().move_q6(indent, 0);
						mark_area.size().width_q6(expander_width);
						String mark = item->expanded() ? expanded_icon() : collapsed_icon();
						Region mark_region(region);
						mark_region.intersect(content);
						mark_region.intersect(mark_area);
						uint32_t mark_color = item->selected() ?
							expander_selected_color() : expander_color();
						draw_text(mark_region, mark, mark_area,
							stated_color(mark_color, focused()), Align::ALIGN_DEFAULT);
					}
					if (icon_width > 0)
					{
						Area icon_area(content);
						icon_area.position().move_q6(indent + (Coord)expander_width, 0);
						icon_area.size().width_q6(icon_width);
						Region icon_region(region);
						icon_region.intersect(content);
						icon_region.intersect(icon_area);
						uint32_t icon_color = item->selected() ?
							expander_selected_color() : expander_color();
						draw_text(icon_region, resolved_icon(item), icon_area,
							stated_color(icon_color, focused()), Align::ALIGN_DEFAULT);
					}
					Dim inset = (Dim)indent + expander_width + icon_width + (cell_spacing() << 6);
					if (inset >= content.width_q6())
					{
						content.size().width_q6(0);
					}
					else
					{
						content.position().move_q6((Coord)inset, 0);
						content.size().decrease_q6(inset, 0);
					}
				}
				else
				{
					value = item->cell(column.id);
				}

				uint32_t text_color = (!enabled() || !item->enabled()) ?
					stated_color(disabled_text_color(), focused()) :
					(item->selected() ? stated_color(selected_text_color(), focused()) :
					((m_hovered_item == item || m_focused_item == item) ? stated_color(hover_text_color(), focused()) :
					stated_color(row_text_color(), focused())));
				Region cell_region(region);
				cell_region.intersect(content);
				draw_text(cell_region, value, content, text_color, Align::ALIGN_LEFT);
			}
		}
	}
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
			Vector<TreeItem*> items = all_items();
			for (uint32_t index = 0; index < items.size(); index++)
			{
				TreeItem* candidate = items[(int32_t)index];
				if (candidate != item && candidate->m_selected)
				{
					candidate->m_selected = false;
				}
			}
		}
		item->m_selected = selected;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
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
	Vector<TreeItem*> items = all_items();
	bool changed = false;
	for (uint32_t index = 0; index < items.size(); index++)
	{
		TreeItem* item = items[(int32_t)index];
		if (item->m_selected)
		{
			item->m_selected = false;
			changed = true;
		}
	}
	publish_selection_change(previous);
	if (changed)
	{
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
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
		m_placed_items.clear();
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
		invalidate_projection();
		publish_selection_change(previous);
	}
}

void TreeGrid::clear()
{
	Vector<uint64_t> previous = selection_ids();
	reset_click_sequence();
	m_placed_items.clear();
	while (!m_roots.empty())
	{
		remove_subtree(m_roots[(int32_t)m_roots.size() - 1]);
		m_roots.remove((int32_t)m_roots.size() - 1);
	}
	m_focused_item = nullptr;
	m_hovered_item = nullptr;
	m_pending_scroll_item = nullptr;
	invalidate_projection();
	publish_selection_change(previous);
}

void TreeGrid::expand_all()
{
	Vector<TreeItem*> items = all_items();
	for (uint32_t index = 0; index < items.size(); index++)
	{
		items[(int32_t)index]->expanded(true);
	}
}

void TreeGrid::collapse_all()
{
	Vector<TreeItem*> items = all_items();
	for (uint32_t index = 0; index < items.size(); index++)
	{
		items[(int32_t)index]->expanded(false);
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
	ensure_projection();
	uint64_t width = TableLayout::total_width(m_columns);
	uint64_t height = (uint64_t)header_total_height_q6() + m_projection_height;
	Size result;
	if (m_size.is_width_undefined())
	{
		uint64_t desired = width + padding().left_q6() + padding().right_q6() + ((uint64_t)thickness_q6() << 1);
		result.width_q6((Dim)(desired > UINT32_MAX ? UINT32_MAX : desired));
	}
	else
	{
		result.width_q6(m_size.width_q6());
	}
	if (m_size.is_height_undefined())
	{
		uint64_t desired = height + padding().top_q6() + padding().bottom_q6() + ((uint64_t)thickness_q6() << 1);
		result.height_q6((Dim)(desired > UINT32_MAX ? UINT32_MAX : desired));
	}
	else
	{
		result.height_q6(m_size.height_q6());
	}
	return result;
}

StyleCascadeMode TreeGrid::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

// Serialize style, columns, sort state, and the hierarchical item model
void TreeGrid::serialize(JsonIterator& it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	ScrollableContent::serialize(it);
	TextStyle::serialize(it);
	TreeGridStyle::serialize(it);
	TreeItemStyle::serialize(it);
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
		columns[(int32_t)index][StyleNames::TREEGRID_COLUMN_SORT_MODE] = (int)column.sort_mode;
	}
	it[StyleNames::TREEGRID_HIERARCHY_COLUMN] = (int64_t)m_hierarchy_column;
	it[StyleNames::TREEGRID_SORT_COLUMN] = (int64_t)m_sort_column_id;
	it[StyleNames::TREEGRID_SORT_DIRECTION] = (int)m_sort_direction;
	JsonIterator roots = it[StyleNames::TREEGRID_ROOTS];
	for (uint32_t index = 0; index < m_roots.size(); index++)
	{
		JsonIterator root = roots[(int32_t)index];
		m_roots[(int32_t)index]->serialize(root);
	}
}

// Restore style, columns, sort state, and the hierarchical item model
void TreeGrid::unserialize(JsonIterator& it)
{
	m_deserializing = true;
	clear();
	m_columns.clear();
	m_hierarchy_column = 0;
	m_sort_column_id = 0;
	m_sort_direction = SortDirection::NONE;
	ScrollableContent::unserialize(it);
	TextStyle::unserialize(it);
	TreeGridStyle::unserialize(it);
	TreeItemStyle::unserialize(it);
	PaddingStyle::unserialize(it);
	JsonIterator columns = it[StyleNames::TREEGRID_COLUMNS];
	for (int32_t index = 0; index < columns.count(); index++)
	{
		JsonIterator column_data = columns[index];
		Column column;
		column.id = (uint64_t)(long long)(column_data[StyleNames::TREEGRID_COLUMN_ID] | (long long)m_next_column_id);
		column.cell_index = m_columns.size();
		column.title = column_data[StyleNames::TREEGRID_COLUMN_TITLE] | "";
		column.width = (Dim)(column_data[StyleNames::TREEGRID_COLUMN_WIDTH] | (long long)(100 << 6));
		column.min_width = (Dim)(column_data[StyleNames::TREEGRID_COLUMN_MIN_WIDTH] | (long long)(20 << 6));
		column.max_width = (Dim)(column_data[StyleNames::TREEGRID_COLUMN_MAX_WIDTH] | (long long)UINT32_MAX);
		column.resizable = column_data[StyleNames::TREEGRID_COLUMN_RESIZABLE] | true;
		int sort_mode = column_data[StyleNames::TREEGRID_COLUMN_SORT_MODE] | (int)SortMode::AUTO;
		if (sort_mode >= (int)SortMode::AUTO && sort_mode <= (int)SortMode::NUMBER_DOT)
		{
			column.sort_mode = (SortMode)sort_mode;
		}
		if (column.id >= m_next_column_id)
		{
			m_next_column_id = column.id + 1;
		}
		m_columns.push_back(column);
	}
	m_hierarchy_column = (uint64_t)(long long)(it[StyleNames::TREEGRID_HIERARCHY_COLUMN] | (long long)0);
	uint64_t sort_column_id = (uint64_t)(long long)(it[StyleNames::TREEGRID_SORT_COLUMN] | (long long)0);
	int sort_direction = it[StyleNames::TREEGRID_SORT_DIRECTION] | 0;
	if (column_index(sort_column_id) >= 0 &&
		(sort_direction == (int)SortDirection::ASCENDING ||
		 sort_direction == (int)SortDirection::DESCENDING))
	{
		m_sort_column_id = sort_column_id;
		m_sort_direction = (SortDirection)sort_direction;
	}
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
	Dim thickness = grid_thickness() << 6;
	for (uint32_t row = 0; row < m_placed_items.size(); row++)
	{
		const VisibleRow& visible_row = m_placed_items[(int32_t)row];
		TreeItem* item = visible_row.item;
		Area row_clip = item_area(item, visible_row.projection_index);
		Region row_region(viewport);
		row_region.intersect(row_clip);
		if (row_region.is_inside(row_clip.position(), row_clip.size()) != Overlap::OUT)
		{
			uint32_t row_color = (!enabled() || !item->enabled()) ? disabled_color() :
				(item->selected() ? selected_color() :
				((m_hovered_item == item || m_focused_item == item) ? hover_color() :
				(visible_row.projection_index % 2 == 0 ? m_alternating_row_color1 : m_alternating_row_color2)));
			uint32_t background = stated_color(row_color, focused());
			UIManager::renderer()->region(row_region);
			RectRenderer::paint_rect(row_clip, background);

			if (grid_visible() && thickness > 0)
			{
				Coord x = row_clip.x_q6();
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
	ensure_projection();
	uint64_t width = TableLayout::total_width(m_columns);
	uint64_t height = m_projection_height;
	Coord max_x = (Coord)(width > INT32_MAX ? INT32_MAX : width);
	Coord max_y = (Coord)(height > INT32_MAX ? INT32_MAX : height);
	if (max_x > max_position.x_q6())
	{
		max_position.x_q6(max_x);
	}
	if (max_y > max_position.y_q6())
	{
		max_position.y_q6(max_y);
	}
}

void TreeGrid::place(const Area& area, bool in_layout)
{
	ensure_projection();
	uint64_t total_width = TableLayout::total_width(m_columns);
	Dim width_q6 = (Dim)(total_width > UINT32_MAX ? UINT32_MAX : total_width);
	uint64_t total_height = m_projection_height;
	Dim height_q6 = (Dim)(total_height > UINT32_MAX ? UINT32_MAX : total_height);
	Size expected_scroll_size(width_q6, height_q6, false);
	const Size& current_scroll_size = scroll_size();
	if (current_scroll_size.width_q6() != expected_scroll_size.width_q6() ||
		current_scroll_size.height_q6() != expected_scroll_size.height_q6())
	{
		scroll_size(expected_scroll_size);
	}

	ScrollableContent::place(area, in_layout);
	if (m_pending_scroll_item && is_logically_visible(m_pending_scroll_item))
	{
		int32_t target_index = -1;
		for (uint32_t index = 0; index < m_projection_items.size() && target_index < 0; index++)
		{
			if (m_projection_items[(int32_t)index] == m_pending_scroll_item)
			{
				target_index = (int32_t)index;
			}
		}
		if (target_index >= 0)
		{
			int64_t target_y = (int64_t)m_contentclip.y_q6() - m_scroll_position.y_q6() +
				(int64_t)m_projection_offsets[target_index];
			Coord target_position = (Coord)(target_y > INT32_MAX ? INT32_MAX :
				(target_y < INT32_MIN ? INT32_MIN : target_y));
			Coord shift_y = calc_shift_focus(target_position, m_projection_heights[target_index],
				m_contentclip.y_q6(), m_contentclip.height_q6());
			if (shift_y != 0)
			{
				Point position(m_scroll_position);
				position.move_q6(0, shift_y);
				scroll_position(position);
				ScrollableContent::place(area, in_layout);
			}
		}
		m_pending_scroll_item = nullptr;
	}
}

// Place only rows intersecting the scroll viewport and its overscan
void TreeGrid::place_scroll_children(const Area& area)
{
	ScrollableContent::place_scroll_children(area);
	m_placed_items.clear();

	if (!m_projection_items.empty() && m_contentclip.height_q6() > 0)
	{
		int64_t viewport_top = m_scroll_position.y_q6();
		if (viewport_top < 0)
		{
			viewport_top = 0;
		}
		uint64_t viewport_bottom = (uint64_t)viewport_top + m_contentclip.height_q6();
		uint32_t low = 0;
		uint32_t high = m_projection_items.size();
		while (low < high)
		{
			uint32_t middle = low + (high - low) / 2;
			uint64_t row_end = m_projection_offsets[(int32_t)middle] +
				m_projection_heights[(int32_t)middle];
			if (row_end <= (uint64_t)viewport_top)
			{
				low = middle + 1;
			}
			else
			{
				high = middle;
			}
		}

		uint32_t first = low > 0 ? low - 1 : 0;
		uint32_t end = first;
		while (end < m_projection_items.size() &&
			m_projection_offsets[(int32_t)end] < viewport_bottom)
		{
			end++;
		}
		if (end < m_projection_items.size())
		{
			end++;
		}

		for (uint32_t index = first; index < end; index++)
		{
			TreeItem* item = m_projection_items[(int32_t)index];
			m_placed_items.push_back(VisibleRow(item, index));
		}
	}
}

// Paint only rows currently placed in the viewport
void TreeGrid::paint_scroll_children(const Region& region)
{
	for (uint32_t index = 0; index < m_placed_items.size(); index++)
	{
		const VisibleRow& visible_row = m_placed_items[(int32_t)index];
		TreeItem* item = visible_row.item;
		Area area = item_area(item, visible_row.projection_index);
		paint_item(item, area, region);
	}
	ScrollableContent::paint_scroll_children(region);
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

// Draw the column header cells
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
			Area sort_area(text_area);
			Dim sort_icon_width = 20 << 6;
			Dim sort_icon_gap = 3 << 6;
			bool sorted_column = column.id == m_sort_column_id &&
				m_sort_direction != SortDirection::NONE &&
				text_area.width_q6() >= sort_icon_width + sort_icon_gap;
			if (sorted_column)
			{
				sort_area.position().move_q6((Coord)(text_area.width_q6() - sort_icon_width), 0);
				sort_area.size().width_q6(sort_icon_width);
				text_area.size().decrease_q6(sort_icon_width + sort_icon_gap, 0);
				// Draw the active direction as a small vector triangle.
				Region sort_region(region);
				sort_region.intersect(sort_area);
				const String& icon = m_sort_direction == SortDirection::ASCENDING ?
					sort_ascending_icon() : sort_descending_icon();
				draw_text(sort_region, icon, sort_area,
					stated_color(text_color(), focused()), Align::CENTER);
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
	TreeItem* hovered_item = nullptr;
	if (region.is_inside(position) != Overlap::OUT)
	{
		result = this;
		Area header(m_foreclip.position(), m_foreclip.size());
		header.size().height_q6(header_total_height_q6());
		if (position.y_q6() >= header.y_q6() + (Coord)header.height_q6())
		{
			hovered_item = item_at(position);
		}
	}
	if (hovered_item != m_hovered_item)
	{
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
		m_hovered_item = hovered_item;
	}
	return result;
}

// Clear the pending double-click sequence.
void TreeGrid::reset_click_sequence()
{
	m_last_clicked_node_id = 0;
	m_last_click_time = 0;
}

// Handle a pointer click on one data row
void TreeGrid::on_item_click(TreeItem* item, const ClickEvent& event)
{
	if (item && enabled() && item->enabled() && is_logically_visible(item))
	{
		m_focused_item = item;
		focus_to(this);
		bool expander_clicked = false;
		if (item->has_children())
		{
			uint32_t depth = 0;
			TreeItem* ancestor = item->m_parent_item;
			while (ancestor)
			{
				depth++;
				ancestor = ancestor->m_parent_item;
			}
			for (uint32_t index = 0; index < m_columns.size(); index++)
			{
				if (m_columns[(int32_t)index].id == m_hierarchy_column)
				{
					Area area = item_area(item);
					Coord cell_x = TableLayout::column_start(m_columns, index, area.x_q6(), 0);
					Coord indent = (Coord)((uint64_t)depth * (indentation() << 6));
					Coord x = event.position().x_q6() - cell_x - indent -
						(Coord)row_padding().left_q6();
					if (x >= 0 && x <= (Coord)expander_slot_width_q6(item))
					{
						item->toggle();
						expander_clicked = true;
					}
					break;
				}
			}
		}
		if (!expander_clicked)
		{
			uint64_t click_time = SystemTime::get_time_ms();
			int64_t delta_x = (int64_t)event.position().x_q6() - m_last_click_position.x_q6();
			int64_t delta_y = (int64_t)event.position().y_q6() - m_last_click_position.y_q6();
			bool double_click = m_last_clicked_node_id == item->node_id() &&
				click_time >= m_last_click_time &&
				click_time - m_last_click_time <= MULTI_CLICK_TIME_MS &&
				delta_x >= -MULTI_CLICK_DISTANCE && delta_x <= MULTI_CLICK_DISTANCE &&
				delta_y >= -MULTI_CLICK_DISTANCE && delta_y <= MULTI_CLICK_DISTANCE;

			if (selection_mode() == ListSelectionMode::LIST_MULTI_SELECTION)
			{
				bool toggle_selection = (event.modifier() & KeyEvent::MODIFIER_CONTROL) != 0;
				if (toggle_selection)
				{
					item->selected(!item->selected());
				}
				else
				{
					Vector<TreeItem*> selected = selected_items();
					bool already_only_selection = selected.size() == 1 && selected[0] == item;
					if (!already_only_selection)
					{
						clear_selection();
						select(item);
					}
				}
			}
			else if (selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION)
			{
				select(item);
			}

			if (double_click)
			{
				reset_click_sequence();
				UIManager::notifier()->push_event(new TreeActivationEvent(item->node_id(), this));
			}
			else
			{
				m_last_clicked_node_id = item->node_id();
				m_last_click_time = click_time;
				m_last_click_position = event.position();
			}
		}
		else
		{
			reset_click_sequence();
		}
	}
	else
	{
		reset_click_sequence();
	}
}

// Handle pointer clicks on rows and column headers
void TreeGrid::on_click(Widget*, const ClickEvent& event)
{
	Coord header_bottom = m_foreclip.y_q6() + (Coord)header_total_height_q6();
	if (event.position().y_q6() >= m_foreclip.y_q6() && event.position().y_q6() < header_bottom)
	{
		reset_click_sequence();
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
				toggle_sort(column.id);
				UIManager::notifier()->push_event(new TreeColumnHeaderEvent(column.id, this));
			}
		}
	}
	else
	{
		TreeItem* item = item_at(event.position());
		if (item)
		{
			on_item_click(item, event);
		}
		else
		{
			reset_click_sequence();
			if (selection_mode() == ListSelectionMode::LIST_MULTI_SELECTION)
			{
				clear_selection();
			}
		}
	}
}

// Handle column resize and drag gestures
void TreeGrid::on_touch(Widget*, const TouchEvent& event)
{
	if (event.state() == TouchEvent::TOUCH_DOWN)
	{
		m_resize_column = -1;
		m_drag_column_id = 0;
		m_drag_started = false;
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
			else
			{
				int32_t index = TableLayout::hit_column(m_columns, event.position().x_q6(),
					m_foreclip.x_q6() + (Coord)padding().left_q6() + (Coord)thickness_q6(),
					scroll_position().x_q6());
				if (index >= 0)
				{
					m_drag_column_id = m_columns[index].id;
					m_drag_start_x = event.position().x_q6();
					UIManager::notifier()->capture_touch(this);
				}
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
	else if (event.state() == TouchEvent::TOUCH_MOVE && m_drag_column_id != 0)
	{
		int64_t delta = (int64_t)event.position().x_q6() - m_drag_start_x;
		if (delta < 0)
		{
			delta = -delta;
		}
		if (!m_drag_started && delta >= (5 << 6))
		{
			m_drag_started = true;
		}
		if (m_drag_started)
		{
			int32_t source_index = column_index(m_drag_column_id);
			if (source_index >= 0)
			{
				int32_t insertion_index = 0;
				Coord origin = m_foreclip.x_q6() + (Coord)padding().left_q6() +
					(Coord)thickness_q6();
				for (uint32_t index = 0; index < m_columns.size(); index++)
				{
					Coord start = TableLayout::column_start(m_columns, index, origin,
						scroll_position().x_q6());
					Coord midpoint = start + (Coord)(m_columns[(int32_t)index].width >> 1);
					if (event.position().x_q6() >= midpoint)
					{
						insertion_index = (int32_t)index + 1;
					}
					else
					{
						break;
					}
				}

				int32_t display_index = insertion_index;
				if (display_index > source_index)
				{
					display_index--;
				}
				if (display_index >= (int32_t)m_columns.size())
				{
					display_index = (int32_t)m_columns.size() - 1;
				}
				move_column(m_drag_column_id, display_index);
			}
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
	else if (event.state() == TouchEvent::TOUCH_UP && m_drag_column_id != 0)
	{
		if (!m_drag_started)
		{
			toggle_sort(m_drag_column_id);
			UIManager::notifier()->push_event(new TreeColumnHeaderEvent(m_drag_column_id, this));
		}
		m_drag_column_id = 0;
		m_drag_started = false;
		UIManager::notifier()->release_touch(this);
	}
}

// Navigate visible items with keyboard input
void TreeGrid::on_key(Widget*, const KeyEvent& event)
{
	reset_click_sequence();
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
			key == (wchar_t)ReservedKey::KEY_HOME || key == (wchar_t)ReservedKey::KEY_END ||
			key == (wchar_t)ReservedKey::KEY_PAGE_UP || key == (wchar_t)ReservedKey::KEY_PAGE_DOWN)
		{
			int32_t direction = (key == (wchar_t)ReservedKey::KEY_UP ||
				key == (wchar_t)ReservedKey::KEY_END ||
				key == (wchar_t)ReservedKey::KEY_PAGE_UP) ? -1 : 1;
			int32_t candidate = index;
			if (key == (wchar_t)ReservedKey::KEY_HOME)
			{
				candidate = 0;
				direction = 1;
			}
			else if (key == (wchar_t)ReservedKey::KEY_END)
			{
				candidate = (int32_t)items.size() - 1;
				direction = -1;
			}
			else if (candidate < 0)
			{
				candidate = direction > 0 ? 0 : (int32_t)items.size() - 1;
			}
			else if (key == (wchar_t)ReservedKey::KEY_PAGE_UP ||
				key == (wchar_t)ReservedKey::KEY_PAGE_DOWN)
			{
				ensure_projection();
				uint64_t page_distance = m_contentclip.height_q6();
				if (page_distance == 0)
				{
					page_distance = m_projection_heights[(int32_t)index];
				}
				uint64_t current_offset = m_projection_offsets[(int32_t)index];
				uint64_t target_offset = current_offset;
				if (direction > 0)
				{
					target_offset = current_offset > UINT64_MAX - page_distance ?
						UINT64_MAX : current_offset + page_distance;
				}
				else
				{
					target_offset = current_offset > page_distance ?
						current_offset - page_distance : 0;
				}

				uint32_t low = 0;
				uint32_t high = m_projection_offsets.size();
				while (low < high)
				{
					uint32_t middle = low + (high - low) / 2;
					if (m_projection_offsets[(int32_t)middle] <= target_offset)
					{
						low = middle + 1;
					}
					else
					{
						high = middle;
					}
				}
				candidate = low > 0 ? (int32_t)low - 1 : 0;
				if (candidate == index && candidate + direction >= 0 &&
					candidate + direction < (int32_t)items.size())
				{
					candidate += direction;
				}
			}
			else
			{
				candidate += direction;
			}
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
