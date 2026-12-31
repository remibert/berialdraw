#include "pybind/pyberialdraw.hpp"
#include "pybind/event_system.hpp"

void bind_color_picker(py::module_& m)
{
	py::class_<berialdraw::ColorPicker, berialdraw::Edit,
		std::unique_ptr<berialdraw::ColorPicker, py::nodelete>>(m, "ColorPicker")
		.def(py::init<berialdraw::Widget*>(), py::arg("parent") = nullptr,
			py::return_value_policy::reference_internal, py::keep_alive<1, 2>())
		.def_property("color",
			[](const berialdraw::ColorPicker& self) { return self.color(); },
			[](berialdraw::ColorPicker& self, uint32_t value) { self.color(value); })
		.def("open", &berialdraw::ColorPicker::open)
		.def("close", &berialdraw::ColorPicker::close)
		.def_property_readonly("is_open", &berialdraw::ColorPicker::is_open)
		BIND_EVENT_PROPERTY(berialdraw::ColorPicker, berialdraw::ColorEvent, on_color_changed);
}