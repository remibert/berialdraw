#include "pybind/pyberialdraw.hpp"

void bind_chart_style(py::module& m) {
    py::enum_<berialdraw::ChartLegendPosition>(m, "ChartLegendPosition")
        .value("TOP", berialdraw::CHART_LEGEND_TOP, "Legend above the plot")
        .value("BOTTOM", berialdraw::CHART_LEGEND_BOTTOM, "Legend below the plot")
        .value("LEFT", berialdraw::CHART_LEGEND_LEFT, "Legend on the left of the plot")
        .value("RIGHT", berialdraw::CHART_LEGEND_RIGHT, "Legend on the right of the plot");

    py::class_<berialdraw::ChartStyle>(m, "ChartStyle")
        .def(py::init<>())
        .def_property("legend_visible",
            [](const berialdraw::ChartStyle& self) { return self.legend_visible(); },
            [](berialdraw::ChartStyle& self, bool value) { self.legend_visible(value); },
            "Legend visibility")
        .def_property("legend_position",
            [](const berialdraw::ChartStyle& self) { return self.legend_position(); },
            [](berialdraw::ChartStyle& self, berialdraw::ChartLegendPosition value) { self.legend_position(value); },
            "Legend position (ChartLegendPosition)")
        .def_property("chart_padding",
            [](const berialdraw::ChartStyle& self) { return self.chart_padding(); },
            [](berialdraw::ChartStyle& self, berialdraw::Dim value) { self.chart_padding(value); },
            "Space in pixels between the border of the chart and its content")
        .def_property("label_font_size",
            [](const berialdraw::ChartStyle& self) { return self.label_font_size(); },
            [](berialdraw::ChartStyle& self, berialdraw::Dim value) { self.label_font_size(value); },
            "Font height in pixels of the axis labels and of the legend")
        .def_property("label_font_role",
            [](const berialdraw::ChartStyle& self) { return std::string(self.label_font_role().c_str()); },
            [](berialdraw::ChartStyle& self, const std::string& value) { self.label_font_role(berialdraw::String(value.c_str())); },
            "Named font size role for axis labels and the legend")
        .def_property("background_color",
            [](const berialdraw::ChartStyle& self) { return self.background_color(); },
            [](berialdraw::ChartStyle& self, uint32_t value) { self.background_color(value); },
            "Background color (0 for transparent)");
}
