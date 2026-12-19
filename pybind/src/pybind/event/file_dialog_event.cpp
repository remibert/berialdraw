#include "pybind/pyberialdraw.hpp"

void bind_file_dialog_event(py::module_& m)
{
	py::class_<berialdraw::FileDialogEvent, berialdraw::Event>(m, "FileDialogEvent")
		.def_property_readonly("accepted", &berialdraw::FileDialogEvent::accepted)
		.def_property_readonly("paths", [](const berialdraw::FileDialogEvent& self)
		{
			py::list result;
			const auto& paths = self.paths();
			for (uint32_t index = 0; index < paths.size(); index++)
			{
				result.append(paths[(int32_t)index].c_str());
			}
			return result;
		})
		.def_static("type_id", &berialdraw::FileDialogEvent::type_id);
}
