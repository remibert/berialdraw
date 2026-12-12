#include "pybind/pyberialdraw.hpp"

void bind_tree_item_style(pybind11::module_& m)
{
	pybind11::class_<berialdraw::TreeItemStyle, berialdraw::Style>(m, "TreeItemStyle")
		.def_property("show_icons",
			[](const berialdraw::TreeItemStyle& self) { return self.show_icons(); },
			[](berialdraw::TreeItemStyle& self, bool value) { self.show_icons(value); })
		.def_property("row_text_color",
			[](const berialdraw::TreeItemStyle& self) { return self.row_text_color(); },
			[](berialdraw::TreeItemStyle& self, uint32_t value) { self.row_text_color(value); })
		.def_property("folder_open_icon",
			[](const berialdraw::TreeItemStyle& self)
			{
				return std::string(self.folder_open_icon().c_str());
			},
			[](berialdraw::TreeItemStyle& self, const std::string& value)
			{
				self.folder_open_icon(berialdraw::String(value.c_str()));
			})
		.def_property("folder_closed_icon",
			[](const berialdraw::TreeItemStyle& self)
			{
				return std::string(self.folder_closed_icon().c_str());
			},
			[](berialdraw::TreeItemStyle& self, const std::string& value)
			{
				self.folder_closed_icon(berialdraw::String(value.c_str()));
			})
		.def_property("leaf_icon",
			[](const berialdraw::TreeItemStyle& self) { return std::string(self.leaf_icon().c_str()); },
			[](berialdraw::TreeItemStyle& self, const std::string& value)
			{
				self.leaf_icon(berialdraw::String(value.c_str()));
			});
}
