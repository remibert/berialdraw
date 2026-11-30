#include "pybind/pyberialdraw.hpp"

void bind_chart_series(py::module& m) {
    // Series are created by Chart.add_series() and owned by the chart
    py::class_<berialdraw::ChartSeries, std::unique_ptr<berialdraw::ChartSeries, py::nodelete>>(m, "ChartSeries")
        .def_property("name",
            [](const berialdraw::ChartSeries& self) { return std::string(self.name().c_str()); },
            [](berialdraw::ChartSeries& self, const std::string& value) { self.name(berialdraw::String(value.c_str())); },
            "Name displayed in the legend")
        .def_property("color",
            [](const berialdraw::ChartSeries& self) { return self.color(); },
            [](berialdraw::ChartSeries& self, uint32_t value) { self.color(value); },
            "Color of the series")
        .def_property("thickness",
            [](const berialdraw::ChartSeries& self) { return self.thickness(); },
            [](berialdraw::ChartSeries& self, berialdraw::Dim value) { self.thickness(value); },
            "Line thickness in pixels")
        .def_property("marker_size",
            [](const berialdraw::ChartSeries& self) { return self.marker_size(); },
            [](berialdraw::ChartSeries& self, berialdraw::Dim value) { self.marker_size(value); },
            "Size in pixels of the markers drawn on the points of a line (0 for no marker)")
        .def("add", [](berialdraw::ChartSeries& self, const py::object& value) {
            chart_series_add(self, value);
        }, py::arg("value"),
            "Append a value, None for a missing value, or a list of them")
        .def("add_missing", &berialdraw::ChartSeries::add_missing,
            "Append a missing value")
        .def("set", &berialdraw::ChartSeries::set, py::arg("index"), py::arg("value"),
            "Set the value at the index, the series is extended with missing values if needed")
        .def("clear", &berialdraw::ChartSeries::clear,
            "Remove all values")
        .def("count", &berialdraw::ChartSeries::count,
            "Quantity of values, including the missing ones")
        .def("value", [](const berialdraw::ChartSeries& self, uint32_t index) -> std::optional<int32_t> {
            int32_t result = 0;
            std::optional<int32_t> value;
            if (self.value(index, result))
            {
                value = result;
            }
            return value;
        }, py::arg("index"),
            "Get the value at the index, None if the index is out of range or the value is missing")
        .def("range", [](const berialdraw::ChartSeries& self) -> std::optional<std::pair<int32_t, int32_t>> {
            int32_t minimum = 0;
            int32_t maximum = 0;
            std::optional<std::pair<int32_t, int32_t>> value;
            if (self.range(minimum, maximum))
            {
                value = std::make_pair(minimum, maximum);
            }
            return value;
        }, "Get (minimum, maximum) of the values present, None if there is no value");
}
