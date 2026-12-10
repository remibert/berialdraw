#include "pybind/pyberialdraw.hpp"

#include <functional>
#include <limits>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
	struct TreeGridDataColumn
	{
		std::string key;
		std::string title;
		uint32_t width = 0;
		uint32_t min_width = 0;
		uint32_t max_width = std::numeric_limits<uint32_t>::max();
		bool has_width = false;
		bool resizable = true;
	};

	struct TreeGridDataRow
	{
		std::string label;
		std::vector<std::string> cells;
		std::vector<TreeGridDataRow> children;
		bool show_icons = false;
	};

	void validate_fields(const pybind11::dict& values, const std::unordered_set<std::string>& allowed_fields,
		const std::string& context)
	{
		for (auto field : values)
		{
			if (!pybind11::isinstance<pybind11::str>(field.first))
			{
				throw pybind11::type_error(context + " field names must be strings");
			}
			std::string name = pybind11::cast<std::string>(field.first);
			if (allowed_fields.find(name) == allowed_fields.end())
			{
				throw pybind11::value_error(context + " contains unknown field '" + name + "'");
			}
		}
	}

	pybind11::object required_field(const pybind11::dict& values, const char* name, const std::string& context)
	{
		pybind11::str key(name);
		if (!values.contains(key))
		{
			throw pybind11::value_error(context + " is missing required field '" + name + "'");
		}
		return pybind11::reinterpret_borrow<pybind11::object>(values[key]);
	}

	std::string required_string(const pybind11::dict& values, const char* name, const std::string& context)
	{
		pybind11::object value = required_field(values, name, context);
		if (!pybind11::isinstance<pybind11::str>(value))
		{
			throw pybind11::type_error(context + "." + name + " must be a string");
		}
		return pybind11::cast<std::string>(value);
	}

	uint32_t required_width(const pybind11::dict& values, const char* name, const std::string& context)
	{
		pybind11::object value = required_field(values, name, context);
		if (!pybind11::isinstance<pybind11::int_>(value) || pybind11::isinstance<pybind11::bool_>(value))
		{
			throw pybind11::type_error(context + "." + name + " must be an integer");
		}
		long long width = pybind11::cast<long long>(value);
		if (width < 0 || (uint64_t)width > (uint64_t)std::numeric_limits<uint32_t>::max())
		{
			throw pybind11::value_error(context + "." + name + " must be between 0 and UINT32_MAX");
		}
		return (uint32_t)width;
	}

	bool optional_width(const pybind11::dict& values, const char* name, const std::string& context,
		uint32_t& width)
	{
		pybind11::str key(name);
		bool result = values.contains(key);
		if (result)
		{
			width = required_width(values, name, context);
		}
		return result;
	}

	std::string cell_text(pybind11::handle value, const std::string& context,
		const std::string& field)
	{
		std::string result;
		if (value.is_none())
		{
			result = "";
		}
		else if (pybind11::isinstance<pybind11::str>(value) ||
			pybind11::isinstance<pybind11::int_>(value) ||
			pybind11::isinstance<pybind11::float_>(value))
		{
			result = pybind11::str(value).cast<std::string>();
		}
		else
		{
			throw pybind11::type_error(context + "." + field + " must be a string, number, or None");
		}
		return result;
	}

	TreeGridDataRow parse_tree_row(pybind11::handle value, const std::string& hierarchy_key,
		const std::vector<TreeGridDataColumn>& columns,
		const std::unordered_set<std::string>& allowed_row_fields, const std::string& context)
	{
		if (!pybind11::isinstance<pybind11::dict>(value))
		{
			throw pybind11::type_error(context + " must be a dictionary");
		}

		pybind11::dict row = pybind11::reinterpret_borrow<pybind11::dict>(value);
		validate_fields(row, allowed_row_fields, context);

		TreeGridDataRow result;
		result.label = required_string(row, hierarchy_key.c_str(), context);
		result.cells.resize(columns.size());
		for (size_t index = 0; index < columns.size(); index++)
		{
			if (columns[index].key != hierarchy_key)
			{
				pybind11::str key(columns[index].key);
				if (row.contains(key))
				{
					pybind11::object cell_value = row[key];
					result.cells[index] = cell_text(cell_value, context, columns[index].key);
				}
			}
		}

		pybind11::str show_icons_key("show_icons");
		if (row.contains(show_icons_key))
		{
			pybind11::object show_icons = pybind11::reinterpret_borrow<pybind11::object>(row[show_icons_key]);
			if (!pybind11::isinstance<pybind11::bool_>(show_icons))
			{
				throw pybind11::type_error(context + ".show_icons must be a boolean");
			}
			result.show_icons = pybind11::cast<bool>(show_icons);
		}

		pybind11::str children_key("children");
		if (row.contains(children_key))
		{
			pybind11::object children_value = pybind11::reinterpret_borrow<pybind11::object>(row[children_key]);
			if (!pybind11::isinstance<pybind11::list>(children_value))
			{
				throw pybind11::type_error(context + ".children must be a list");
			}
			pybind11::list children = pybind11::reinterpret_borrow<pybind11::list>(children_value);
			for (size_t index = 0; index < children.size(); index++)
			{
				pybind11::object child_value = children[index];
				std::string child_context = context;
				child_context += ".children[";
				child_context += std::to_string(index);
				child_context += "]";
				TreeGridDataRow child_row = parse_tree_row(child_value, hierarchy_key, columns,
					allowed_row_fields, child_context);
				result.children.push_back(std::move(child_row));
			}
		}
		return result;
	}
}

void bind_tree_grid(pybind11::module_& m)
{
	pybind11::enum_<berialdraw::TreeGrid::SortMode>(m, "TreeGridSortMode")
		.value("AUTO", berialdraw::TreeGrid::SortMode::AUTO)
		.value("TEXT", berialdraw::TreeGrid::SortMode::TEXT)
		.value("NUMBER_COMMA", berialdraw::TreeGrid::SortMode::NUMBER_COMMA)
		.value("NUMBER_DOT", berialdraw::TreeGrid::SortMode::NUMBER_DOT);

	pybind11::class_<berialdraw::TreeGrid, berialdraw::ScrollableContent, berialdraw::TextStyle, berialdraw::TreeGridStyle,
		std::unique_ptr<berialdraw::TreeGrid, pybind11::nodelete>>(m, "TreeGrid")
		.def(pybind11::init<berialdraw::Widget*>(),
			pybind11::return_value_policy::reference_internal,
			pybind11::keep_alive<1, 2>())
		.def("add_column",
			[](berialdraw::TreeGrid& self, const std::string& title,
				uint32_t width, uint32_t min_width, uint32_t max_width, bool resizable)
			{
				return self.add_column(berialdraw::String(title.c_str()),
					width, min_width, max_width, resizable);
			},
			pybind11::arg("title"),
			pybind11::arg("width"),
			pybind11::arg("min_width"),
			pybind11::arg("max_width"),
			pybind11::arg("resizable") = true)
		.def("move_column", &berialdraw::TreeGrid::move_column,
			pybind11::arg("column_id"),
			pybind11::arg("display_index"),
			"Move a column to a new zero-based display index.")
		.def("sort_mode",
			[](const berialdraw::TreeGrid& self, uint64_t column_id)
			{
				return self.sort_mode(column_id);
			},
			pybind11::arg("column_id"),
			"Return the configured sort mode for a column.")
		.def("sort_mode",
			[](berialdraw::TreeGrid& self, uint64_t column_id, berialdraw::TreeGrid::SortMode mode)
			{
				if (!self.sort_mode(column_id, mode))
				{
					throw pybind11::value_error("Unknown TreeGrid column identifier");
				}
			},
			pybind11::arg("column_id"),
			pybind11::arg("mode"),
			"Set a column sort mode and remove any custom sort function.")
		.def("sort_function",
			[](berialdraw::TreeGrid& self, uint64_t column_id, pybind11::object callback)
			{
				if (!callback.is_none() && !PyCallable_Check(callback.ptr()))
				{
					throw pybind11::type_error("sort_function must be callable or None");
				}
				if (callback.is_none())
				{
					if (!self.sort_function(column_id, berialdraw::TreeGrid::SortFunction()))
					{
						throw pybind11::value_error("Unknown TreeGrid column identifier");
					}
				}
				else
				{
					pybind11::function function = pybind11::reinterpret_borrow<pybind11::function>(callback);
					berialdraw::TreeGrid::SortFunction comparator =
						[function](uint64_t sorted_column, const berialdraw::String& left,
							const berialdraw::String& right)
						{
							pybind11::gil_scoped_acquire acquire;
							pybind11::object result = function(sorted_column,
								std::string(left.c_str()), std::string(right.c_str()));
							if (!pybind11::isinstance<pybind11::int_>(result) ||
								pybind11::isinstance<pybind11::bool_>(result))
							{
								throw pybind11::type_error("sort_function must return a negative, zero, or positive integer");
							}
							return pybind11::cast<int32_t>(result);
						};
					if (!self.sort_function(column_id, comparator))
					{
						throw pybind11::value_error("Unknown TreeGrid column identifier");
					}
				}
			},
			pybind11::arg("column_id"),
			pybind11::arg("callback"),
			"Set a comparator for a column, or pass None to use its configured sort mode. "
			"The callback receives (column_id, left_value, right_value) and returns an integer.")
		.def_property("hierarchy_column",
			[](const berialdraw::TreeGrid& self) { return self.hierarchy_column(); },
			[](berialdraw::TreeGrid& self, uint64_t column_id)
			{
				if (!self.hierarchy_column(column_id))
				{
					throw std::invalid_argument("Unknown or already assigned hierarchy column");
				}
			})
		.def("append",
			[](berialdraw::TreeGrid& self, const std::string& text)
			{
				return self.append(berialdraw::String(text.c_str()));
			},
			pybind11::return_value_policy::reference_internal)
		.def("load_data",
			[](berialdraw::TreeGrid& self, const pybind11::dict& data)
			{
				if (self.column_count() != 0 || self.root_count() != 0)
				{
					throw std::logic_error("load_data requires an empty TreeGrid");
				}

				validate_fields(data, { "hierarchy", "columns", "rows" }, "data");
				std::string hierarchy_key = required_string(data, "hierarchy", "data");
				pybind11::object columns_value = required_field(data, "columns", "data");
				pybind11::object rows_value = required_field(data, "rows", "data");
				if (!pybind11::isinstance<pybind11::list>(columns_value))
				{
					throw pybind11::type_error("data.columns must be a list");
				}
				if (!pybind11::isinstance<pybind11::list>(rows_value))
				{
					throw pybind11::type_error("data.rows must be a list");
				}

				pybind11::list column_list = pybind11::reinterpret_borrow<pybind11::list>(columns_value);
				if (column_list.empty())
				{
					throw pybind11::value_error("data.columns must contain at least one column");
				}

				std::vector<TreeGridDataColumn> columns;
				std::unordered_map<std::string, size_t> column_indices;
				const std::unordered_set<std::string> allowed_column_fields =
					{ "key", "title", "width", "min_width", "max_width", "resizable" };
				for (size_t index = 0; index < column_list.size(); index++)
				{
					std::string context = "data.columns[" + std::to_string(index) + "]";
					pybind11::handle column_value = column_list[index];
					if (!pybind11::isinstance<pybind11::dict>(column_value))
					{
						throw pybind11::type_error(context + " must be a dictionary");
					}

					pybind11::dict column_data = pybind11::reinterpret_borrow<pybind11::dict>(column_value);
					validate_fields(column_data, allowed_column_fields, context);
					TreeGridDataColumn column;
					column.key = required_string(column_data, "key", context);
					if (column.key.empty() || column.key == "children" || column.key == "show_icons")
					{
						throw pybind11::value_error(context + ".key must be non-empty and cannot be 'children' or 'show_icons'");
					}
					column.title = required_string(column_data, "title", context);
					column.has_width = optional_width(column_data, "width", context, column.width);
					optional_width(column_data, "min_width", context, column.min_width);
					optional_width(column_data, "max_width", context, column.max_width);
					if (column.max_width < column.min_width)
					{
						throw pybind11::value_error(context + ".max_width cannot be less than min_width");
					}
					pybind11::str resizable_key("resizable");
					if (column_data.contains(resizable_key))
					{
						pybind11::object resizable = pybind11::reinterpret_borrow<pybind11::object>(column_data[resizable_key]);
						if (!pybind11::isinstance<pybind11::bool_>(resizable))
						{
							throw pybind11::type_error(context + ".resizable must be a boolean");
						}
						column.resizable = pybind11::cast<bool>(resizable);
					}
					if (!column_indices.emplace(column.key, index).second)
					{
						throw pybind11::value_error("data.columns contains duplicate key '" + column.key + "'");
					}
					columns.push_back(column);
				}

				auto hierarchy_index = column_indices.find(hierarchy_key);
				if (hierarchy_index == column_indices.end())
				{
					throw pybind11::value_error("data.hierarchy must match a column key");
				}

				std::unordered_set<std::string> allowed_row_fields = { "children", "show_icons" };
				for (const TreeGridDataColumn& column : columns)
				{
					allowed_row_fields.insert(column.key);
				}

				pybind11::list row_list = pybind11::reinterpret_borrow<pybind11::list>(rows_value);
				std::vector<TreeGridDataRow> rows;
				for (size_t index = 0; index < row_list.size(); index++)
				{
					pybind11::object row_value = row_list[index];
					std::string row_context = "data.rows[";
					row_context += std::to_string(index);
					row_context += "]";
					TreeGridDataRow parsed_row = parse_tree_row(row_value, hierarchy_key, columns,
						allowed_row_fields, row_context);
					rows.push_back(std::move(parsed_row));
				}

				std::vector<uint64_t> column_ids;
				for (const TreeGridDataColumn& column : columns)
				{
					column_ids.push_back(self.add_column(berialdraw::String(column.title.c_str()),
						column.width, column.min_width, column.max_width, column.resizable));
				}
				if (!self.hierarchy_column(column_ids[hierarchy_index->second]))
				{
					throw std::logic_error("Failed to assign the hierarchy column");
				}

				std::function<void(berialdraw::TreeItem*, const TreeGridDataRow&)> append_row;
				append_row = [&](berialdraw::TreeItem* parent, const TreeGridDataRow& row)
				{
					berialdraw::TreeItem* item = parent ?
						parent->append_child(berialdraw::String(row.label.c_str())) :
						self.append(berialdraw::String(row.label.c_str()));
					if (!item)
					{
						throw std::runtime_error("Failed to create a TreeGrid item");
					}
					item->show_icons(row.show_icons);
					for (size_t index = 0; index < columns.size(); index++)
					{
						if (index != hierarchy_index->second)
						{
							item->cell(column_ids[index], berialdraw::String(row.cells[index].c_str()));
						}
					}
					for (const TreeGridDataRow& child : row.children)
					{
						append_row(item, child);
					}
				};
				for (const TreeGridDataRow& row : rows)
				{
					append_row(nullptr, row);
				}

				bool needs_auto_size = false;
				for (const TreeGridDataColumn& column : columns)
				{
					if (!column.has_width)
					{
						needs_auto_size = true;
					}
				}
				if (needs_auto_size)
				{
					self.auto_size_columns();
					for (size_t index = 0; index < columns.size(); index++)
					{
						if (columns[index].has_width)
						{
							self.column_width(column_ids[index], columns[index].width);
						}
					}
				}
			},
			pybind11::arg("data"),
			"Load an empty TreeGrid from hierarchy, columns, and nested rows. "
			"Columns require key and title. Omit width to fit that column to its content; "
			"min_width and max_width optionally constrain the fitted width.")
		.def("auto_size_columns", &berialdraw::TreeGrid::auto_size_columns, PYBIND11_RELEASE_GIL);
}
