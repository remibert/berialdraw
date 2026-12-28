#include "pybind/pyberialdraw.hpp"
#include "pybind/event_system.hpp"

void bind_date_entry(py::module_& m)
{
	py::class_<berialdraw::DateEntry, berialdraw::Edit,
		std::unique_ptr<berialdraw::DateEntry, py::nodelete>>(m, "DateEntry")
		.def(py::init<berialdraw::Widget*>(), py::arg("parent") = nullptr,
			py::return_value_policy::reference_internal, py::keep_alive<1, 2>())
		.def_property("date",
			[](const berialdraw::DateEntry& self)
			{
				return self.date();
			},
			[](berialdraw::DateEntry& self, const berialdraw::CalendarDate& value)
			{
				if (!self.date(value))
				{
					throw py::value_error("invalid date");
				}
			})
		.def_property("format",
			[](const berialdraw::DateEntry& self)
			{
				return std::string(self.format().c_str());
			},
			[](berialdraw::DateEntry& self, const std::string& value)
			{
				if (!self.format(berialdraw::String(value.c_str())))
				{
					throw py::value_error("invalid date format");
				}
			})
		.def_property_readonly("is_valid", &berialdraw::DateEntry::is_valid)
		.def("open", &berialdraw::DateEntry::open)
		.def("close", &berialdraw::DateEntry::close)
		.def_property_readonly("is_open", &berialdraw::DateEntry::is_open)
		.def("clear", &berialdraw::DateEntry::clear)
		BIND_EVENT_PROPERTY(berialdraw::DateEntry, berialdraw::CalendarEvent, on_date_changed);
}