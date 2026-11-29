#include "pybind/pyberialdraw.hpp"
void bind_sketch(py::module& m) {
    py::class_<berialdraw::Path>(m, "Path")
        .def(py::init<void*>(),
             py::arg("parent"),
             "Constructor")
        .def_property("path", 
            py::overload_cast<>(&berialdraw::Path::path, py::const_),
            py::overload_cast<const berialdraw::String&>(&berialdraw::Path::path),
            "Path value")
        .def_property("color", 
            py::overload_cast<>(&berialdraw::Path::color, py::const_),
            [](berialdraw::Path& self, py::object value) {
                if (py::isinstance<py::tuple>(value)) {
                    auto tuple = value.cast<py::tuple>();
                    if (tuple.size() == 2) {
                        self.color(tuple[0].cast<uint32_t>(), tuple[1].cast<uint8_t>());
                    }
                } else {
                    self.color(value.cast<uint32_t>());
                }
            }, "Color value (int for RGB, tuple(color, alpha) for RGBA)");

    py::class_<berialdraw::Sketch, berialdraw::Shape, std::unique_ptr<berialdraw::Sketch, py::nodelete>>(m, "Sketch")
        .def(py::init<berialdraw::Canvas*>(),
             py::arg("canvas"),
             "Constructor for sketch")
        .def(py::init<berialdraw::Widget*>(),
             py::arg("widget"),
             "Constructor for sketch")
        .def(py::init<const berialdraw::Sketch&>(),
             py::arg("other"),
             "Copy constructor for sketch")
        .def("add_path", &berialdraw::Sketch::add_path,
             py::arg("color"), py::arg("path"),
             "Add bezier path")
        .def("clear_paths", &berialdraw::Sketch::clear_paths,
             "Clear all bezier path")
        
        .def_property("resolution", 
            py::overload_cast<>(&berialdraw::Sketch::resolution, py::const_),
            [](berialdraw::Sketch& self, py::object value) {
                if (py::isinstance<py::tuple>(value)) {
                    auto tuple = value.cast<py::tuple>();
                    if (tuple.size() == 2) {
                        if (!py_is_float(tuple[0]) && !py_is_float(tuple[1])) {
                            self.resolution(tuple[0].cast<int>(), tuple[1].cast<int>());
                        } else {
                            self.resolution_f(static_cast<float>(tuple[0].cast<double>()),
                                              static_cast<float>(tuple[1].cast<double>()));
                        }
                    }
                } else if (py::isinstance<berialdraw::Size>(value)) {
                    self.resolution(value.cast<berialdraw::Size>());
                } else if (py::isinstance<py::int_>(value)) {
                    self.resolution(value.cast<int>());
                } else {
                    self.resolution_f(static_cast<float>(value.cast<double>()));
                }
            }, "Resolution (Size object, int, float for high precision, or tuple(w,h))")

        .def_property("filename", 
            py::overload_cast<>(&berialdraw::Sketch::filename, py::const_),
            py::overload_cast<const berialdraw::String&>(&berialdraw::Sketch::filename),
            "Filename value")
            
        .def("load", &berialdraw::Sketch::load,
             "Load the icon from filename");
}