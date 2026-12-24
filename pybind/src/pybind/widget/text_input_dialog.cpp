#include "pybind/pyberialdraw.hpp"

void bind_text_input_dialog(py::module_& m)
{
	py::class_<berialdraw::TextInputDialog, berialdraw::DialogBase,
		std::unique_ptr<berialdraw::TextInputDialog, py::nodelete>>(m, "TextInputDialog")
		.def(py::init<berialdraw::Window*>(), py::return_value_policy::reference_internal,
			py::keep_alive<1, 2>())
		.def_property("prompt",
			[](const berialdraw::TextInputDialog& self)
			{
				return std::string(self.prompt().c_str());
			},
			[](berialdraw::TextInputDialog& self, const std::string& value)
			{
				self.prompt(berialdraw::String(value.c_str()));
			})
		.def_property("text",
			[](const berialdraw::TextInputDialog& self)
			{
				return std::string(self.text().c_str());
			},
			[](berialdraw::TextInputDialog& self, const std::string& value)
			{
				self.text(berialdraw::String(value.c_str()));
			})
		.def("max_length", &berialdraw::TextInputDialog::max_length);
}