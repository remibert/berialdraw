#include "pybind/pyberialdraw.hpp"

void bind_tree_grid(pybind11::module_& m)
{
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
		.def("auto_size_columns", &berialdraw::TreeGrid::auto_size_columns, PYBIND11_RELEASE_GIL);
}
