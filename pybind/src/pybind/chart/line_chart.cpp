#include "pybind/pyberialdraw.hpp"

void bind_line_chart(py::module& m) {
    py::class_<berialdraw::LineChart, berialdraw::CartesianChart, std::unique_ptr<berialdraw::LineChart, py::nodelete>>(m, "LineChart")
        .def(py::init<berialdraw::Canvas*>(),
             py::arg("canvas"),
             "Constructor for LineChart");
}
