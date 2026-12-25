#include "pybind/pyberialdraw.hpp"

void bind_file_dialog(py::module_& m)
{
	py::class_<berialdraw::FileDialog, berialdraw::FileSystemDialog,
		std::unique_ptr<berialdraw::FileDialog, py::nodelete>>(m, "FileDialog")
		.def(py::init<berialdraw::Window*>(), py::return_value_policy::reference_internal,
			py::keep_alive<1, 2>())
		.def_property("multiple_selection",
			[](const berialdraw::FileDialog& self) { return self.multiple_selection(); },
			[](berialdraw::FileDialog& self, bool enabled) { self.multiple_selection(enabled); })
		.def("add_filter", [](berialdraw::FileDialog& self, const std::string& label, const std::string& patterns)
		{
			self.add_filter(berialdraw::String(label.c_str()), berialdraw::String(patterns.c_str()));
		}, py::arg("label"), py::arg("patterns"))
		.def("clear_filters", &berialdraw::FileDialog::clear_filters)
		.def("accept", &berialdraw::FileDialog::accept)
		.def_property_readonly("selected_files", [](const berialdraw::FileDialog& self)
		{
			py::list result;
			const auto& paths = self.selected_files();
			for (uint32_t index = 0; index < paths.size(); index++)
			{
				result.append(paths[(int32_t)index].c_str());
			}
			return result;
		});
}
