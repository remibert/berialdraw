#include "pybind/pyberialdraw.hpp"

void bind_color_event(py::module_& m)
{
	py::class_<berialdraw::ColorEvent, berialdraw::Event>(m, "ColorEvent")
		.def_property_readonly("color", &berialdraw::ColorEvent::color)
		.def_property_readonly("selection", &berialdraw::ColorEvent::selection)
		.def_property_readonly("widget", &berialdraw::ColorEvent::widget,
			py::return_value_policy::reference)
		.def_static("type_id", &berialdraw::ColorEvent::type_id);
}