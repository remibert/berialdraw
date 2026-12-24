#include "pybind/pyberialdraw.hpp"

void bind_file_system_dialog(py::module_& m)
{
	py::class_<berialdraw::FileSystemDialog, berialdraw::DialogBase,
		std::unique_ptr<berialdraw::FileSystemDialog, py::nodelete>>(m, "FileSystemDialog")
		.def_property("initial_directory",
			[](const berialdraw::FileSystemDialog& self)
			{
				return std::string(self.initial_directory().c_str());
			},
			[](berialdraw::FileSystemDialog& self, const std::string& path)
			{
				self.initial_directory(berialdraw::String(path.c_str()));
			})
		.def_property("show_hidden_files",
			[](const berialdraw::FileSystemDialog& self) { return self.show_hidden_files(); },
			[](berialdraw::FileSystemDialog& self, bool show) { self.show_hidden_files(show); })
		.def("show", &berialdraw::FileSystemDialog::show)
		.def("close", &berialdraw::FileSystemDialog::close)
		.def("cancel", &berialdraw::FileSystemDialog::cancel)
		.def_property_readonly("accepted", &berialdraw::FileSystemDialog::accepted);
}
