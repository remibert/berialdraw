#include "pybind/pyberialdraw.hpp"

void bind_linear_gradient(py::module_& m)
{
	py::class_<berialdraw::GradientPoint>(m, "GradientPoint")
		.def(py::init<>())
		.def(py::init<uint16_t, uint16_t>(), py::arg("x"), py::arg("y"))
		.def_readwrite("x", &berialdraw::GradientPoint::x)
		.def_readwrite("y", &berialdraw::GradientPoint::y);

	py::class_<berialdraw::LinearGradient> gradient(m, "LinearGradient");
	gradient
		.def(py::init<>())
		.def("endpoints", py::overload_cast<uint16_t, uint16_t, uint16_t, uint16_t>(&berialdraw::LinearGradient::endpoints),
			py::arg("start_x"), py::arg("start_y"), py::arg("end_x"), py::arg("end_y"))
		.def("add_stop", &berialdraw::LinearGradient::add_stop,
			py::arg("offset"), py::arg("argb"), "Add an ARGB or themed color stop in nondecreasing offset order")
		.def("clear_stops", &berialdraw::LinearGradient::clear_stops,
			"Remove every color stop")
		.def_property_readonly("valid", &berialdraw::LinearGradient::valid)
		.def_property_readonly("stop_count", &berialdraw::LinearGradient::stop_count);
	gradient.attr("MAX_VALUE") = berialdraw::LinearGradient::MAX_VALUE;
}
