#include "pybind/pyberialdraw.hpp"

void bind_roller_style(pybind11::module_& m)
{
	pybind11::class_<berialdraw::RollerStyle, berialdraw::Style>(m, "RollerStyle")
		.def(pybind11::init<>())
		.def_property("wheel_color",
			static_cast<uint32_t (berialdraw::RollerStyle::*)() const>(&berialdraw::RollerStyle::wheel_color),
			static_cast<void (berialdraw::RollerStyle::*)(uint32_t)>(&berialdraw::RollerStyle::wheel_color))
		.def_property("text_color",
			static_cast<uint32_t (berialdraw::RollerStyle::*)() const>(&berialdraw::RollerStyle::text_color),
			static_cast<void (berialdraw::RollerStyle::*)(uint32_t)>(&berialdraw::RollerStyle::text_color))
		.def_property("selected_color",
			static_cast<uint32_t (berialdraw::RollerStyle::*)() const>(&berialdraw::RollerStyle::selected_color),
			static_cast<void (berialdraw::RollerStyle::*)(uint32_t)>(&berialdraw::RollerStyle::selected_color))
		.def_property("selected_text_color",
			static_cast<uint32_t (berialdraw::RollerStyle::*)() const>(&berialdraw::RollerStyle::selected_text_color),
			static_cast<void (berialdraw::RollerStyle::*)(uint32_t)>(&berialdraw::RollerStyle::selected_text_color))
		.def_property("popup_close_delay",
			static_cast<uint32_t (berialdraw::RollerStyle::*)() const>(&berialdraw::RollerStyle::popup_close_delay),
			static_cast<void (berialdraw::RollerStyle::*)(uint32_t)>(&berialdraw::RollerStyle::popup_close_delay));
}
