#include "pybind/pyberialdraw.hpp"

// Add one slice from Python objects
static bool add_slice(berialdraw::PieChart & chart, const py::handle & label, const py::handle & value, uint32_t color) {
    return chart.add(berialdraw::String(label.cast<std::string>().c_str()), value.cast<int32_t>(), color);
}

void bind_pie_chart(py::module& m) {
    py::class_<berialdraw::PieChart, berialdraw::Chart, std::unique_ptr<berialdraw::PieChart, py::nodelete>>(m, "PieChart")
        .def(py::init<berialdraw::Canvas*>(),
             py::arg("canvas"),
             "Constructor for PieChart")
        .def("add", [](berialdraw::PieChart& self, const py::object& label, const py::object& value, int64_t color) {
            bool accepted = true;
            if (py::isinstance<py::str>(label))
            {
                if (value.is_none())
                {
                    throw py::type_error("A value is required with a label");
                }
                accepted = add_slice(self, label, value, static_cast<uint32_t>(color));
            }
            else if (py::isinstance<py::dict>(label))
            {
                for (auto item : py::reinterpret_borrow<py::dict>(label))
                {
                    accepted = add_slice(self, item.first, item.second, 0) && accepted;
                }
            }
            else
            {
                for (auto item : py::iter(label))
                {
                    py::sequence slice = py::reinterpret_borrow<py::sequence>(item);
                    if (py::len(slice) < 2 || py::len(slice) > 3)
                    {
                        throw py::type_error("A slice is (label, value) or (label, value, color)");
                    }
                    uint32_t slice_color = (py::len(slice) == 3) ? static_cast<uint32_t>(slice[2].cast<int64_t>()) : 0; // Accepts signed or unsigned ARGB ints
                    accepted = add_slice(self, slice[0], slice[1], slice_color) && accepted;
                }
            }
            return accepted;
        }, py::arg("label"), py::arg("value") = py::none(), py::arg("color") = 0,
            "Add a slice (label, value, color=0), or several slices from a dict {label: value} or a list of (label, value[, color]); returns False if a value is negative (the slice is then not added)")
        .def_property("percent_labels",
            [](const berialdraw::PieChart& self) { return self.percent_labels(); },
            [](berialdraw::PieChart& self, bool value) { self.percent_labels(value); },
            "Display the percentage in the slices");
}
