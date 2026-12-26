#include "pybind/pyberialdraw.hpp"
#include "pybind/event_system.hpp"
void bind_pane(pybind11::module_& m) {
    pybind11::class_<berialdraw::Pane, berialdraw::Widget, berialdraw::BorderStyle, std::unique_ptr<berialdraw::Pane, pybind11::nodelete>>(m, "Pane")
        .def(pybind11::init<berialdraw::Widget*>(), pybind11::return_value_policy::reference_internal, pybind11::keep_alive<1, 2>())
    .def("copy", static_cast<void (berialdraw::Pane::*)(const berialdraw::Pane&)>(&berialdraw::Pane::copy))

    // Event system integration
    BIND_EVENT_PROPERTY(berialdraw::Pane, berialdraw::ClickEvent, on_click)
    BIND_EVENT_PROPERTY(berialdraw::Pane, berialdraw::TouchEvent, on_touch);
}
