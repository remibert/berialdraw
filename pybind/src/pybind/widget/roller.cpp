#include "pybind/pyberialdraw.hpp"
#include "pybind/event_system.hpp"

void bind_roller(pybind11::module_& m)
{
	pybind11::class_<berialdraw::Roller, berialdraw::Widget, berialdraw::BorderStyle,
		berialdraw::RollerStyle,
		std::unique_ptr<berialdraw::Roller, pybind11::nodelete>>(m, "Roller")
		.def(pybind11::init<berialdraw::Widget*>(), pybind11::return_value_policy::reference_internal,
			pybind11::keep_alive<1, 2>())
		.def("open", &berialdraw::Roller::open)
		.def("close", &berialdraw::Roller::close)
		.def_property_readonly("is_open", &berialdraw::Roller::is_open)
		.def("append", [](berialdraw::Roller& self, const std::string& text)
		{
			self.append(berialdraw::String(text.c_str()));
		}, pybind11::arg("text"))
		.def("append", [](berialdraw::Roller& self, const pybind11::list& options)
		{
			for (auto option : options)
			{
				std::string text = pybind11::cast<std::string>(option);
				self.append(berialdraw::String(text.c_str()));
			}
		}, pybind11::arg("options"))
		.def("insert", [](berialdraw::Roller& self, int index, const std::string& text)
		{
			self.insert(index, berialdraw::String(text.c_str()));
		}, pybind11::arg("index"), pybind11::arg("text"))
		.def("remove", &berialdraw::Roller::remove, pybind11::arg("index"))
		.def("clear", &berialdraw::Roller::clear)
		.def("count", &berialdraw::Roller::count)
		.def("at", [](const berialdraw::Roller& self, int index)
		{
			return std::string(self.at(index).c_str());
		}, pybind11::arg("index"))
		.def("select", &berialdraw::Roller::select, pybind11::arg("index"))
		.def_property_readonly("selected_index", &berialdraw::Roller::selected_index)
		.def_property("value",
			[](const berialdraw::Roller& self)
			{
				return std::string(self.value().c_str());
			},
			[](berialdraw::Roller& self, const std::string& text)
			{
				if (self.value(berialdraw::String(text.c_str())) == false)
				{
					throw std::invalid_argument("value must match an existing roller option");
				}
			})
		BIND_EVENT_PROPERTY(berialdraw::Roller, berialdraw::SelectionEvent, on_selection_changed);
}
