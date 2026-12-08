#include "pybind/pyberialdraw.hpp"

void bind_tree_item(pybind11::module_& m)
{
	pybind11::class_<berialdraw::TreeItem, berialdraw::Widget, berialdraw::TextStyle, berialdraw::TreeItemStyle,
		std::unique_ptr<berialdraw::TreeItem, pybind11::nodelete>>(m, "TreeItem")
		.def("append_child",
			[](berialdraw::TreeItem& self, const std::string& text)
			{
				return self.append_child(berialdraw::String(text.c_str()));
			},
			pybind11::return_value_policy::reference_internal)
		.def("get_cell", [](const berialdraw::TreeItem& self, uint64_t column_id)
			{
				return std::string(self.cell(column_id).c_str());
			})
		.def("set_cell",
			[](berialdraw::TreeItem& self, uint64_t column_id, const std::string& value)
			{
				self.cell(column_id, berialdraw::String(value.c_str()));
			})
		.def_property("icon",
			[](const berialdraw::TreeItem& self) { return std::string(self.icon().c_str()); },
			[](berialdraw::TreeItem& self, const std::string& value)
			{
				self.icon(berialdraw::String(value.c_str()));
			})
		.def_property("expanded",
			[](const berialdraw::TreeItem& self) { return self.expanded(); },
			[](berialdraw::TreeItem& self, bool value) { self.expanded(value); })
		.def("child_count", &berialdraw::TreeItem::child_count, PYBIND11_RELEASE_GIL);
}
