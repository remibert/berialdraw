#include "pybind/pyberialdraw.hpp"
#include "pybind/event_system.hpp"

void bind_color_selector(py::module_& m)
{
	py::class_<berialdraw::ColorSelector, berialdraw::Pane,
		std::unique_ptr<berialdraw::ColorSelector, py::nodelete>>(m, "ColorSelector")
		.def(py::init<berialdraw::Widget*, uint32_t>(), py::arg("parent") = nullptr,
			py::arg("color") = (uint32_t)berialdraw::Color::WHITE,
			py::return_value_policy::reference_internal, py::keep_alive<1, 2>())
		.def_property("color",
			[](const berialdraw::ColorSelector& self) { return self.color(); },
			[](berialdraw::ColorSelector& self, uint32_t value) { self.color(value); })
		.def_property("hue",
			[](const berialdraw::ColorSelector& self) { return self.hue(); },
			[](berialdraw::ColorSelector& self, uint32_t value) { self.hue(value); })
		.def_property("saturation",
			[](const berialdraw::ColorSelector& self) { return self.saturation(); },
			[](berialdraw::ColorSelector& self, uint32_t value) { self.saturation(value); })
		.def_property("lightness",
			[](const berialdraw::ColorSelector& self) { return self.lightness(); },
			[](berialdraw::ColorSelector& self, uint32_t value) { self.lightness(value); })
		.def("accept", &berialdraw::ColorSelector::accept)
		BIND_EVENT_PROPERTY(berialdraw::ColorSelector, berialdraw::ColorEvent, on_color_changed);
}