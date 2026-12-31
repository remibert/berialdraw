#include "pybind/pyberialdraw.hpp"
#include <pybind11/functional.h>

void bind_overlay_base(py::module_& m)
{
	py::class_<berialdraw::OverlayBase, berialdraw::Window,
		std::unique_ptr<berialdraw::OverlayBase, py::nodelete>>(m, "OverlayBase")
		.def("show", &berialdraw::OverlayBase::show)
		.def("close", &berialdraw::OverlayBase::close)
		.def_property("modal",
			[](const berialdraw::OverlayBase& self) { return self.modal(); },
			[](berialdraw::OverlayBase& self, bool enabled) { self.modal(enabled); })
		.def_property("full_screen",
			[](const berialdraw::OverlayBase& self) { return self.full_screen(); },
			[](berialdraw::OverlayBase& self, bool enabled) { self.full_screen(enabled); });
}

void bind_screen_base(py::module_& m)
{
	py::class_<berialdraw::ScreenBase, berialdraw::OverlayBase,
		std::unique_ptr<berialdraw::ScreenBase, py::nodelete>>(m, "ScreenBase")
		.def(py::init<berialdraw::Window*>(), py::arg("owner"), py::keep_alive<1, 2>())
		.def("navigate_back", &berialdraw::ScreenBase::navigate_back)
		.def_property("title",
			[](const berialdraw::ScreenBase& self)
			{
				return std::string(self.title().c_str());
			},
			[](berialdraw::ScreenBase& self, const std::string& value)
			{
				self.title(berialdraw::String(value.c_str()));
			})
		.def("back_text", [](berialdraw::ScreenBase& self, const std::string& value)
		{
			self.back_text(berialdraw::String(value.c_str()));
		})
		.def_property_readonly("back_button", &berialdraw::ScreenBase::back_button,
			py::return_value_policy::reference_internal)
		.def_property_readonly("content", &berialdraw::ScreenBase::content,
			py::return_value_policy::reference_internal);
}

void bind_navigator(py::module_& m)
{
	py::class_<berialdraw::Navigator>(m, "Navigator")
		.def(py::init<berialdraw::Window*>(), py::arg("owner"), py::keep_alive<1, 2>())
		.def("push", &berialdraw::Navigator::push, py::arg("screen"), py::keep_alive<1, 2>())
		.def("back", &berialdraw::Navigator::back)
		.def("clear", &berialdraw::Navigator::clear)
		.def("on_empty", [](berialdraw::Navigator& self, py::object callback)
		{
			if (callback.is_none())
			{
				self.on_empty(std::function<void()>());
			}
			else if (py::isinstance<py::function>(callback))
			{
				auto function = std::shared_ptr<py::function>(
					new py::function(callback.cast<py::function>()),
					[](py::function* value)
					{
						py::gil_scoped_acquire acquire;
						delete value;
					});
				self.on_empty([function]()
				{
					py::gil_scoped_acquire acquire;
					(*function)();
				});
			}
			else
			{
				throw std::invalid_argument("on_empty expects a callable or None");
			}
		}, py::arg("callback"))
		.def_property_readonly("current", &berialdraw::Navigator::current,
			py::return_value_policy::reference_internal)
		.def_property_readonly("depth", &berialdraw::Navigator::depth);
}

void bind_menu_dialog_base(py::module_& m)
{
	py::class_<berialdraw::MenuDialogBase, berialdraw::ScreenBase,
		std::unique_ptr<berialdraw::MenuDialogBase, py::nodelete>>(m, "MenuDialogBase")
		.def("navigate_back", &berialdraw::MenuDialogBase::navigate_back)
		.def_property("title",
			[](const berialdraw::MenuDialogBase& self)
			{
				return std::string(self.title().c_str());
			},
			[](berialdraw::MenuDialogBase& self, const std::string& value)
			{
				self.title(berialdraw::String(value.c_str()));
			})
		.def("back_text", [](berialdraw::MenuDialogBase& self, const std::string& value)
		{
			self.back_text(berialdraw::String(value.c_str()));
		});
}

void bind_menu_dialog_event(py::module_& m)
{
	py::enum_<berialdraw::MenuDialogResult>(m, "MenuDialogResult")
		.value("SELECTED", berialdraw::MenuDialogResult::SELECTED)
		.value("CANCELLED", berialdraw::MenuDialogResult::CANCELLED);

	py::class_<berialdraw::MenuDialogEvent, berialdraw::Event>(m, "MenuDialogEvent")
		.def_property_readonly("result", &berialdraw::MenuDialogEvent::result)
		.def_property_readonly("choice_id", &berialdraw::MenuDialogEvent::choice_id)
		.def_property_readonly("position", [](const berialdraw::MenuDialogEvent& self)
		{
			return self.position();
		})
		.def_static("type_id", &berialdraw::MenuDialogEvent::type_id);
}

void bind_menu_dialog(py::module_& m)
{
	py::enum_<berialdraw::MenuPresentation>(m, "MenuPresentation")
		.value("LIST", berialdraw::MenuPresentation::LIST)
		.value("ICON_GRID", berialdraw::MenuPresentation::ICON_GRID);

	py::class_<berialdraw::MenuDialog, berialdraw::MenuDialogBase,
		std::unique_ptr<berialdraw::MenuDialog, py::nodelete>>(m, "MenuDialog")
		.def(py::init<berialdraw::Window*, berialdraw::MenuPresentation>(),
			py::arg("owner"), py::arg("presentation") = berialdraw::MenuPresentation::LIST,
			py::return_value_policy::reference_internal, py::keep_alive<1, 2>())
		.def("add_choice", [](berialdraw::MenuDialog& self, uint32_t id,
			const std::string& text, const std::string& icon_filename, uint32_t background_color)
		{
			return self.add_choice(id, berialdraw::String(text.c_str()),
				berialdraw::String(icon_filename.c_str()), background_color);
		}, py::arg("id"), py::arg("text"), py::arg("icon_filename") = "",
			py::arg("background_color") = berialdraw::Color::TRANSPARENT,
			py::return_value_policy::reference_internal)
		.def("clear_choices", &berialdraw::MenuDialog::clear_choices)
		.def("choice_widget", &berialdraw::MenuDialog::choice_widget,
			py::return_value_policy::reference_internal)
		.def_property_readonly("choice_count", &berialdraw::MenuDialog::choice_count);
}

void bind_dialog_base(py::module_& m)
{
	py::class_<berialdraw::DialogBase, berialdraw::OverlayBase,
		std::unique_ptr<berialdraw::DialogBase, py::nodelete>>(m, "DialogBase")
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
		.def_property("shadow",
			[](const berialdraw::DialogBase& self) { return self.shadow(); },
			[](berialdraw::DialogBase& self, bool enabled) { self.shadow(enabled); })
		.def_property("movable",
			[](const berialdraw::DialogBase& self) { return self.movable(); },
			[](berialdraw::DialogBase& self, bool enabled) { self.movable(enabled); })
		.def_property("resizable",
			[](const berialdraw::DialogBase& self) { return self.resizable(); },
			[](berialdraw::DialogBase& self, bool enabled) { self.resizable(enabled); })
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
		}, py::arg("width"), py::arg("height"))
		.def("panel_max_size", [](berialdraw::DialogBase& self, uint32_t width, uint32_t height)
		{
			self.panel_max_size(berialdraw::Size(width, height));
		}, py::arg("width"), py::arg("height"));
}