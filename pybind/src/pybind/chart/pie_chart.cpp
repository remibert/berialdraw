#include "pybind/pyberialdraw.hpp"

void bind_pie_chart(py::module& m) {
    py::class_<berialdraw::PieChart, berialdraw::Chart, std::unique_ptr<berialdraw::PieChart, py::nodelete>>(m, "PieChart")
        .def(py::init<berialdraw::Canvas*>(),
             py::arg("canvas"),
             "Constructor for PieChart")
        .def("add", [](berialdraw::PieChart& self, const std::string& label, int32_t value, uint32_t color) {
            return self.add(berialdraw::String(label.c_str()), value, color);
        }, py::arg("label"), py::arg("value"), py::arg("color") = 0,
            "Add a slice, returns False if the value is negative (the slice is then not added)")
        .def_property("percent_labels",
            [](const berialdraw::PieChart& self) { return self.percent_labels(); },
            [](berialdraw::PieChart& self, bool value) { self.percent_labels(value); },
            "Display the percentage in the slices");
}
