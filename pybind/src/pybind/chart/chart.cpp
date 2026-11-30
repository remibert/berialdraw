#include "pybind/pyberialdraw.hpp"

void bind_chart(py::module& m) {
    py::class_<berialdraw::Chart, berialdraw::Shape, berialdraw::TextStyle, berialdraw::ChartStyle, std::unique_ptr<berialdraw::Chart, py::nodelete>>(m, "Chart")
        .def_property("title",
            [](berialdraw::Chart& self) { return std::string(self.title().c_str()); },
            [](berialdraw::Chart& self, const std::string& value) { self.title(berialdraw::String(value.c_str())); },
            "Title of the chart (empty for no title)")
        .def("add_series", [](berialdraw::Chart& self, const std::string& name, const py::object& values, uint32_t color) {
            berialdraw::ChartSeries * series = self.add_series(berialdraw::String(name.c_str()), color);
            if (values.is_none() == false)
            {
                chart_series_add(*series, values);
            }
            return series;
        }, py::arg("name"), py::arg("values") = py::none(), py::arg("color") = 0, py::return_value_policy::reference_internal,
            "Create a new series owned by the chart, optionally filled with a list of values (None for a missing value); color 0 takes a color of the default palette")
        .def("series", &berialdraw::Chart::series, py::arg("index"), py::return_value_policy::reference_internal,
            "Get a series, None if the index is out of range")
        .def("series_count", &berialdraw::Chart::series_count,
            "Quantity of series")
        .def("remove_series", &berialdraw::Chart::remove_series, py::arg("index"),
            "Remove and destroy a series")
        .def("category", [](berialdraw::Chart& self, const py::object& label, uint32_t color) {
            if (py::isinstance<py::str>(label))
            {
                self.category(berialdraw::String(label.cast<std::string>().c_str()), color);
            }
            else
            {
                for (auto item : py::iter(label))
                {
                    self.category(berialdraw::String(item.cast<std::string>().c_str()), color);
                }
            }
        }, py::arg("label"), py::arg("color") = 0,
            "Append a category (a label of the X axis or the name of a slice), or a list of labels")
        .def("category_count", &berialdraw::Chart::category_count,
            "Quantity of categories")
        .def("category_label", [](const berialdraw::Chart& self, uint32_t index) -> std::optional<std::string> {
            berialdraw::String label;
            std::optional<std::string> value;
            if (self.category_label(index, label))
            {
                value = std::string(label.c_str());
            }
            return value;
        }, py::arg("index"),
            "Get the label of a category, None if the index is out of range")
        .def("category_color", &berialdraw::Chart::category_color, py::arg("index"),
            "Get the color of a category")
        .def("clear", &berialdraw::Chart::clear,
            "Remove all series and categories")
        .def_static("palette_color", &berialdraw::Chart::palette_color, py::arg("index"),
            "Get a color of the default palette");
}
