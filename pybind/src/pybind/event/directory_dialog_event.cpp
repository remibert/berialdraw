#include "pybind/pyberialdraw.hpp"

void bind_directory_dialog_event(py::module_& m)
{
	py::class_<berialdraw::DirectoryDialogEvent, berialdraw::Event>(m, "DirectoryDialogEvent")
		.def_property_readonly("accepted", &berialdraw::DirectoryDialogEvent::accepted)
		.def_property_readonly("path", [](const berialdraw::DirectoryDialogEvent& self)
		{
			return std::string(self.path().c_str());
		})
		.def_static("type_id", &berialdraw::DirectoryDialogEvent::type_id);
}
