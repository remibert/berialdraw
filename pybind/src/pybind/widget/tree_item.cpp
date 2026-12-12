#include "pybind/pyberialdraw.hpp"

void bind_tree_item(pybind11::module_& m)
{
	pybind11::class_<berialdraw::TreeItem,
		std::unique_ptr<berialdraw::TreeItem, pybind11::nodelete>>(m, "TreeItem")
		.def("append_child",
			[](berialdraw::TreeItem& self, const std::string& text)
			{
				return self.append_child(berialdraw::String(text.c_str()));
			},
			pybind11::return_value_policy::reference_internal)
		.def_property("text",
			[](const berialdraw::TreeItem& self) { return std::string(self.text().c_str()); },
			[](berialdraw::TreeItem& self, const std::string& value)
			{
				self.text(berialdraw::String(value.c_str()));
			})
		.def("cell",
			[](const berialdraw::TreeItem& self, uint64_t column_id)
			{
				return std::string(self.cell(column_id).c_str());
			})
		.def("cell",
			[](berialdraw::TreeItem& self, uint64_t column_id, const std::string& value)
			{
				self.cell(column_id, berialdraw::String(value.c_str()));
			})
		.def_property("expanded",
			[](const berialdraw::TreeItem& self) { return self.expanded(); },
			[](berialdraw::TreeItem& self, bool value) { self.expanded(value); })
		.def_property("selected",
			[](const berialdraw::TreeItem& self) { return self.selected(); },
			[](berialdraw::TreeItem& self, bool value) { self.selected(value); })
		.def_property("enabled",
			[](const berialdraw::TreeItem& self) { return self.enabled(); },
			[](berialdraw::TreeItem& self, bool value) { self.enabled(value); })
		.def_property("hidden",
			[](const berialdraw::TreeItem& self) { return self.hidden(); },
			[](berialdraw::TreeItem& self, bool value) { self.hidden(value); })
		.def("child_count", &berialdraw::TreeItem::child_count, PYBIND11_RELEASE_GIL);
}
