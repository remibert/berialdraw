#include "pybind/pyberialdraw.hpp"

void bind_message_box_dialog(py::module_& m)
{
	py::enum_<berialdraw::MessageBoxIcon>(m, "MessageBoxIcon")
		.value("NONE", berialdraw::MessageBoxIcon::NONE)
		.value("ERROR", berialdraw::MessageBoxIcon::ERROR)
		.value("WARNING", berialdraw::MessageBoxIcon::WARNING)
		.value("HELP", berialdraw::MessageBoxIcon::HELP)
		.value("INFO", berialdraw::MessageBoxIcon::INFO);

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
		.def_property("icon",
			[](const berialdraw::MessageBoxDialog& self)
			{
				return self.icon();
			},
			[](berialdraw::MessageBoxDialog& self, berialdraw::MessageBoxIcon value)
			{
				self.icon(value);
			})
		.def("retry", &berialdraw::MessageBoxDialog::retry)
		.def("other", &berialdraw::MessageBoxDialog::other);
}