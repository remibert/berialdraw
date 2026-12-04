#include "pybind/pyberialdraw.hpp"

void bind_chart_axis(py::module& m) {
    py::class_<berialdraw::ChartAxis>(m, "ChartAxis")
        .def(py::init<bool>(), py::arg("grid") = false)
        .def_property("visible",
            [](const berialdraw::ChartAxis& self) { return self.visible(); },
            [](berialdraw::ChartAxis& self, bool value) { self.visible(value); },
            "Axis visibility (line, ticks and labels)")
        .def_property("title",
            [](const berialdraw::ChartAxis& self) { return std::string(self.title().c_str()); },
            [](berialdraw::ChartAxis& self, const std::string& value) { self.title(berialdraw::String(value.c_str())); },
            "Axis title (empty for no title)")
        .def_property("color",
            [](const berialdraw::ChartAxis& self) { return self.color(); },
            [](berialdraw::ChartAxis& self, uint32_t value) { self.color(value); },
            "Color of the axis line, ticks, labels and title")
        .def_property("thickness",
            [](const berialdraw::ChartAxis& self) { return self.thickness(); },
            [](berialdraw::ChartAxis& self, berialdraw::Dim value) { self.thickness(value); },
            "Line thickness in pixels")
        .def_property("tick_length",
            [](const berialdraw::ChartAxis& self) { return self.tick_length(); },
            [](berialdraw::ChartAxis& self, berialdraw::Dim value) { self.tick_length(value); },
            "Tick length in pixels")
        .def_property("grid",
            [](const berialdraw::ChartAxis& self) { return self.grid(); },
            [](berialdraw::ChartAxis& self, bool value) { self.grid(value); },
            "Grid lines visibility")
        .def_property("grid_color",
            [](const berialdraw::ChartAxis& self) { return self.grid_color(); },
            [](berialdraw::ChartAxis& self, uint32_t value) { self.grid_color(value); },
            "Grid lines color")
        .def_property("max_ticks",
            [](const berialdraw::ChartAxis& self) { return self.max_ticks(); },
            [](berialdraw::ChartAxis& self, uint32_t value) { self.max_ticks(value); },
            "Maximum quantity of ticks of the Y axis")
        .def_property("tick_step",
            [](const berialdraw::ChartAxis& self) { return self.tick_step_f(); },
            [](berialdraw::ChartAxis& self, double value) {
                if (!self.tick_step_f(value))
                {
                    throw py::value_error("Tick step must be finite and non-negative");
                }
            },
            "Distance between two ticks of the Y axis (0 for automatic)")
        .def_property("include_zero",
            [](const berialdraw::ChartAxis& self) { return self.include_zero(); },
            [](berialdraw::ChartAxis& self, bool value) { self.include_zero(value); },
            "Force the automatic range of the Y axis to include zero")
        .def_property_readonly("range_set", &berialdraw::ChartAxis::range_set,
            "True if the range of the Y axis is set manually")
        .def_property_readonly("range_min", &berialdraw::ChartAxis::range_min,
            "Minimum of the manual range")
        .def_property_readonly("range_max", &berialdraw::ChartAxis::range_max,
            "Maximum of the manual range")
        .def_property_readonly("range_min_f", &berialdraw::ChartAxis::range_min_f,
            "Floating-point minimum of the manual range")
        .def_property_readonly("range_max_f", &berialdraw::ChartAxis::range_max_f,
            "Floating-point maximum of the manual range")
        .def("range", [](berialdraw::ChartAxis& self, double minimum, double maximum) {
            if (!self.range(minimum, maximum))
            {
                throw py::value_error("Axis range must be finite, in range, and have maximum greater than minimum");
            }
        }, py::arg("minimum"), py::arg("maximum"),
            "Set a manual range for the Y axis")
        .def("auto_range", &berialdraw::ChartAxis::auto_range,
            "Compute the range of the Y axis from the data");
}
