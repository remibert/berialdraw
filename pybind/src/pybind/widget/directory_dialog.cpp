#include "pybind/pyberialdraw.hpp"

void bind_directory_dialog(py::module_& m)
{
	py::class_<berialdraw::DirectoryDialog, berialdraw::FileSystemDialog,
		std::unique_ptr<berialdraw::DirectoryDialog, py::nodelete>>(m, "DirectoryDialog")
		.def(py::init<berialdraw::Window*>(), py::return_value_policy::reference_internal,
			py::keep_alive<1, 2>())
		.def_property("allow_create_directory",
			[](const berialdraw::DirectoryDialog& self) { return self.allow_create_directory(); },
			[](berialdraw::DirectoryDialog& self, bool enabled) { self.allow_create_directory(enabled); })
		.def("create_directory", &berialdraw::DirectoryDialog::create_directory)
		.def("accept", &berialdraw::DirectoryDialog::accept)
		.def_property_readonly("selected_directory", [](const berialdraw::DirectoryDialog& self)
		{
			return std::string(self.selected_directory().c_str());
		});
}
