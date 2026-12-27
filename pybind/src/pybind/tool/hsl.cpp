#include "pybind/pyberialdraw.hpp"

void bind_hsl(py::module_& m)
{
	py::class_<berialdraw::Hsl> hsl(m, "Hsl");
	hsl.def_static("to_rgb", &berialdraw::Hsl::to_rgb,
		py::arg("hue"), py::arg("saturation"), py::arg("light"));
	hsl.def_static("from_rgb", [](uint32_t color)
	{
		uint32_t hue = 0;
		uint32_t saturation = 0;
		uint32_t light = 0;
		berialdraw::Hsl::from_rgb(color, hue, saturation, light);
		return py::make_tuple(hue, saturation, light);
	}, py::arg("color"));
}
