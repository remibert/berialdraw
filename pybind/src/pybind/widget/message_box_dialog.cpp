#include "pybind/pyberialdraw.hpp"

void bind_message_box_dialog(py::module_& m)
{
	py::class_<berialdraw::MessageBoxDialog, berialdraw::DialogBase,
		std::unique_ptr<berialdraw::MessageBoxDialog, py::nodelete>>(m, "MessageBoxDialog")
		.def(py::init<berialdraw::Window*>(), py::return_value_policy::reference_internal,
			py::keep_alive<1, 2>())
		.def_property("message",
			[](const berialdraw::MessageBoxDialog& self)
			{
				return std::string(self.message().c_str());
			},
			[](berialdraw::MessageBoxDialog& self, const std::string& value)
			{
				self.message(berialdraw::String(value.c_str()));
			})
		.def_property("details",
			[](const berialdraw::MessageBoxDialog& self)
			{
				return std::string(self.details().c_str());
			},
			[](berialdraw::MessageBoxDialog& self, const std::string& value)
			{
				self.details(berialdraw::String(value.c_str()));
			})
		.def("retry", &berialdraw::MessageBoxDialog::retry)
		.def("other", &berialdraw::MessageBoxDialog::other);
}