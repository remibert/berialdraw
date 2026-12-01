#include "pybind/pyberialdraw.hpp"

void bind_colors(py::module& m) {
    py::class_<berialdraw::Colors>(m, "Colors")
          .def_property("appearance",
                [](const berialdraw::Colors& colors) {
                     return std::string(colors.appearance().c_str());
                },
                [](berialdraw::Colors& colors, const std::string& name) {
                     colors.appearance(name.c_str());
                }, "Appearance mode (light/dark)")
        .def("palette", &berialdraw::Colors::palette,
             py::arg("color"),
             "Choose the color palette")
        .def("color", static_cast<void (berialdraw::Colors::*)(uint32_t, uint32_t, bool)>(&berialdraw::Colors::color),
             py::arg("id"), py::arg("color"), py::arg("focused") = false,
             "Redefine predefined color")
        .def("color", static_cast<uint32_t (berialdraw::Colors::*)(uint32_t, bool)>(&berialdraw::Colors::color),
             py::arg("id"), py::arg("focused") = false,
             "Return the color according to its id");
}
