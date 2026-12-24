#include "pybind/pyberialdraw.hpp"

void bind_text_input_dialog_event(py::module_& m)
{
	py::class_<berialdraw::TextInputDialogEvent, berialdraw::Event>(m, "TextInputDialogEvent")
		.def_property_readonly("accepted", &berialdraw::TextInputDialogEvent::accepted)
		.def_property_readonly("text", [](const berialdraw::TextInputDialogEvent& self)
		{
			return std::string(self.text().c_str());
		})
		.def_static("type_id", &berialdraw::TextInputDialogEvent::type_id);
}