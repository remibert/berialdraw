#include "pybind/pyberialdraw.hpp"

void bind_dialog_base(py::module_& m)
{
	py::class_<berialdraw::DialogBase, berialdraw::Window,
		std::unique_ptr<berialdraw::DialogBase, py::nodelete>>(m, "DialogBase")
		.def("show", &berialdraw::DialogBase::show)
		.def("close", &berialdraw::DialogBase::close)
		.def("accept", &berialdraw::DialogBase::accept)
		.def("cancel", &berialdraw::DialogBase::cancel)
		.def_property_readonly("accepted", &berialdraw::DialogBase::accepted)
		.def_property("title",
			[](const berialdraw::DialogBase& self)
			{
				return std::string(self.title().c_str());
			},
			[](berialdraw::DialogBase& self, const std::string& value)
			{
				self.title(berialdraw::String(value.c_str()));
			})
		.def_property("title_visible",
			[](const berialdraw::DialogBase& self) { return self.title_visible(); },
			[](berialdraw::DialogBase& self, bool visible) { self.title_visible(visible); })
		.def_property("modal",
			[](const berialdraw::DialogBase& self) { return self.modal(); },
			[](berialdraw::DialogBase& self, bool enabled) { self.modal(enabled); })
		.def_property("full_screen",
			[](const berialdraw::DialogBase& self) { return self.full_screen(); },
			[](berialdraw::DialogBase& self, bool enabled) { self.full_screen(enabled); })
		.def_property("shadow",
			[](const berialdraw::DialogBase& self) { return self.shadow(); },
			[](berialdraw::DialogBase& self, bool enabled) { self.shadow(enabled); })
		.def_property("retry_visible",
			[](const berialdraw::DialogBase& self) { return self.retry_visible(); },
			[](berialdraw::DialogBase& self, bool visible) { self.retry_visible(visible); })
		.def_property("other_visible",
			[](const berialdraw::DialogBase& self) { return self.other_visible(); },
			[](berialdraw::DialogBase& self, bool visible) { self.other_visible(visible); })
		.def("cancel_text", [](berialdraw::DialogBase& self, const std::string& value)
		{
			self.cancel_text(berialdraw::String(value.c_str()));
		})
		.def("accept_text", [](berialdraw::DialogBase& self, const std::string& value)
		{
			self.accept_text(berialdraw::String(value.c_str()));
		})
		.def("retry_text", [](berialdraw::DialogBase& self, const std::string& value)
		{
			self.retry_text(berialdraw::String(value.c_str()));
		})
		.def("other_text", [](berialdraw::DialogBase& self, const std::string& value)
		{
			self.other_text(berialdraw::String(value.c_str()));
		})
		.def("panel_size", [](berialdraw::DialogBase& self, uint32_t width, uint32_t height)
		{
			self.panel_size(berialdraw::Size(width, height));
		}, py::arg("width"), py::arg("height"));
}