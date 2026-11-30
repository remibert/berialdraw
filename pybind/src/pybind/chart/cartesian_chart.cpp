#include "pybind/pyberialdraw.hpp"

void bind_cartesian_chart(py::module& m) {
    py::class_<berialdraw::CartesianChart, berialdraw::Chart, std::unique_ptr<berialdraw::CartesianChart, py::nodelete>>(m, "CartesianChart")
        .def("x_axis", &berialdraw::CartesianChart::x_axis, py::return_value_policy::reference_internal,
            "Axis of the categories (bottom of the plot)")
        .def("y_axis", &berialdraw::CartesianChart::y_axis, py::return_value_policy::reference_internal,
            "Axis of the values (left of the plot)");
}
