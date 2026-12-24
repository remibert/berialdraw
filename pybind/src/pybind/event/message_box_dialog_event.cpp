#include "pybind/pyberialdraw.hpp"

void bind_message_box_dialog_event(py::module_& m)
{
	py::enum_<berialdraw::MessageBoxResult>(m, "MessageBoxResult")
		.value("ACCEPTED", berialdraw::MessageBoxResult::ACCEPTED)
		.value("CANCELLED", berialdraw::MessageBoxResult::CANCELLED)
		.value("RETRY", berialdraw::MessageBoxResult::RETRY)
		.value("OTHER", berialdraw::MessageBoxResult::OTHER)
		.export_values();

	py::class_<berialdraw::MessageBoxDialogEvent, berialdraw::Event>(m, "MessageBoxDialogEvent")
		.def_property_readonly("result", &berialdraw::MessageBoxDialogEvent::result)
		.def_static("type_id", &berialdraw::MessageBoxDialogEvent::type_id);
}