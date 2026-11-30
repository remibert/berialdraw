#include "pybind/pyberialdraw.hpp"

void bind_bar_chart(py::module& m) {
    py::class_<berialdraw::BarChart, berialdraw::CartesianChart, std::unique_ptr<berialdraw::BarChart, py::nodelete>>(m, "BarChart")
        .def(py::init<berialdraw::Canvas*>(),
             py::arg("canvas"),
             "Constructor for BarChart")
        .def_property("group_spacing",
            [](const berialdraw::BarChart& self) { return self.group_spacing(); },
            [](berialdraw::BarChart& self, uint32_t value) { self.group_spacing(value); },
            "Space between two groups of bars, in percent of the width of a category (0 to 90)")
        .def_property("bar_spacing",
            [](const berialdraw::BarChart& self) { return self.bar_spacing(); },
            [](berialdraw::BarChart& self, berialdraw::Dim value) { self.bar_spacing(value); },
            "Space in pixels between two bars of the same group");
}
