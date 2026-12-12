#include "pybind/pyberialdraw.hpp"

void bind_tree_grid_style(pybind11::module_& m)
{
	pybind11::class_<berialdraw::TreeGridStyle, berialdraw::Style>(m, "TreeGridStyle")
		.def_property("selection_mode",
			[](const berialdraw::TreeGridStyle& self) { return self.selection_mode(); },
			[](berialdraw::TreeGridStyle& self, berialdraw::ListSelectionMode value)
			{
				self.selection_mode(value);
			})
		.def_property("indentation",
			[](const berialdraw::TreeGridStyle& self) { return self.indentation(); },
			[](berialdraw::TreeGridStyle& self, berialdraw::Dim value) { self.indentation(value); })
		.def_property("row_height",
			[](const berialdraw::TreeGridStyle& self) { return self.row_height(); },
			[](berialdraw::TreeGridStyle& self, berialdraw::Dim value) { self.row_height(value); })
		.def_property("header_height",
			[](const berialdraw::TreeGridStyle& self) { return self.header_height(); },
			[](berialdraw::TreeGridStyle& self, berialdraw::Dim value) { self.header_height(value); })
		.def_property("cell_spacing",
			[](const berialdraw::TreeGridStyle& self) { return self.cell_spacing(); },
			[](berialdraw::TreeGridStyle& self, berialdraw::Dim value) { self.cell_spacing(value); })
		.def_property("header_text_padding",
			[](const berialdraw::TreeGridStyle& self) { return self.header_text_padding(); },
			[](berialdraw::TreeGridStyle& self, const berialdraw::Margin& value) { self.header_text_padding(value); })
		.def_property("row_padding",
			[](const berialdraw::TreeGridStyle& self) { return self.row_padding(); },
			[](berialdraw::TreeGridStyle& self, const berialdraw::Margin& value) { self.row_padding(value); })
		.def_property("sort_ascending_icon",
			[](const berialdraw::TreeGridStyle& self) { return std::string(self.sort_ascending_icon().c_str()); },
			[](berialdraw::TreeGridStyle& self, const std::string& value)
			{
				self.sort_ascending_icon(berialdraw::String(value.c_str()));
			})
		.def_property("sort_descending_icon",
			[](const berialdraw::TreeGridStyle& self) { return std::string(self.sort_descending_icon().c_str()); },
			[](berialdraw::TreeGridStyle& self, const std::string& value)
			{
				self.sort_descending_icon(berialdraw::String(value.c_str()));
			});
}
