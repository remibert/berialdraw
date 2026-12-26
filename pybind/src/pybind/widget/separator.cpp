#include "pybind/pyberialdraw.hpp"

void bind_separator(pybind11::module_& m)
{
	pybind11::enum_<berialdraw::SeparatorDirection>(m, "SeparatorDirection")
		.value("HORIZONTAL", berialdraw::SeparatorDirection::HORIZONTAL)
		.value("VERTICAL", berialdraw::SeparatorDirection::VERTICAL);

	pybind11::class_<berialdraw::Separator, berialdraw::Widget, std::unique_ptr<berialdraw::Separator, pybind11::nodelete>>(m, "Separator")
		.def(pybind11::init<berialdraw::Widget*, berialdraw::SeparatorDirection>(), pybind11::arg("parent"), pybind11::arg("direction") = berialdraw::SeparatorDirection::HORIZONTAL, pybind11::return_value_policy::reference_internal, pybind11::keep_alive<1, 2>())
		.def_property("direction",
			[](berialdraw::Separator& self) { return self.direction(); },
			[](berialdraw::Separator& self, berialdraw::SeparatorDirection value) { self.direction(value); })
		.def_property("thickness",
			[](berialdraw::Separator& self) { return self.thickness(); },
			[](berialdraw::Separator& self, berialdraw::Dim value) { self.thickness(value); })
		.def_property("thickness_q6",
			[](berialdraw::Separator& self) { return self.thickness_q6(); },
			[](berialdraw::Separator& self, berialdraw::Dim value) { self.thickness_q6(value); })
		.def_property("border_color",
			[](berialdraw::Separator& self) { return self.border_color(); },
			[](berialdraw::Separator& self, uint32_t value) { self.border_color(value); });
}
