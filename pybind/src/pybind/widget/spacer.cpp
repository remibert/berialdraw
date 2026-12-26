#include "pybind/pyberialdraw.hpp"

void bind_spacer(pybind11::module_& m)
{
	pybind11::enum_<berialdraw::SpacerDirection>(m, "SpacerDirection")
		.value("HORIZONTAL", berialdraw::SpacerDirection::HORIZONTAL)
		.value("VERTICAL", berialdraw::SpacerDirection::VERTICAL)
		.value("BOTH", berialdraw::SpacerDirection::BOTH);

	pybind11::class_<berialdraw::Spacer, berialdraw::Widget, std::unique_ptr<berialdraw::Spacer, pybind11::nodelete>>(m, "Spacer")
		.def(pybind11::init<berialdraw::Widget*, berialdraw::SpacerDirection>(), pybind11::arg("parent"), pybind11::arg("direction") = berialdraw::SpacerDirection::HORIZONTAL, pybind11::return_value_policy::reference_internal, pybind11::keep_alive<1, 2>())
		.def_property("direction",
			[](berialdraw::Spacer& self) { return self.direction(); },
			[](berialdraw::Spacer& self, berialdraw::SpacerDirection value) { self.direction(value); });
}
