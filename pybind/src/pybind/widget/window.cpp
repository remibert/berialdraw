#include "pybind/pyberialdraw.hpp"
#include "pybind/event_system.hpp"

void bind_window(pybind11::module_& m) {
    pybind11::class_<berialdraw::Window, berialdraw::Widget, std::unique_ptr<berialdraw::Window, pybind11::nodelete>>(m, "Window")
        .def(pybind11::init<>())
        .def("back", &berialdraw::Window::back, PYBIND11_RELEASE_GIL)
        .def("front", &berialdraw::Window::front, PYBIND11_RELEASE_GIL)
        
        // Event system integration (useful for background interactions)
        BIND_ROOT_EVENT_PROPERTY(berialdraw::Window, berialdraw::ClickEvent, on_click)
        BIND_ROOT_EVENT_PROPERTY(berialdraw::Window, berialdraw::TouchEvent, on_touch)
        BIND_ROOT_EVENT_PROPERTY(berialdraw::Window, berialdraw::FileDialogEvent, on_file_dialog_result)
        BIND_ROOT_EVENT_PROPERTY(berialdraw::Window, berialdraw::DirectoryDialogEvent, on_directory_dialog_result)
        BIND_ROOT_EVENT_PROPERTY(berialdraw::Window, berialdraw::MenuDialogEvent, on_menu_dialog_result)
        BIND_ROOT_EVENT_PROPERTY(berialdraw::Window, berialdraw::MessageBoxDialogEvent, on_message_box_dialog_result)
        BIND_ROOT_EVENT_PROPERTY(berialdraw::Window, berialdraw::TextInputDialogEvent, on_text_input_dialog_result);
}
