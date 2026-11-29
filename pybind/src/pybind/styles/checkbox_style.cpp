#include "pybind/pyberialdraw.hpp"
void bind_checkbox_style(py::module& m) {
    py::class_<berialdraw::CheckboxStyle, berialdraw::Style> cls(m, "CheckboxStyle");
    cls.def(py::init<>(), "Constructor");
        
    // Checkbox box properties
    
    // checkbox_size property - use bind_size_property
    bind_size_property(cls, berialdraw::StyleNames::CHECKBOX_SIZE,
        &berialdraw::CheckboxStyle::checkbox_size,
        static_cast<void (berialdraw::CheckboxStyle::*)(berialdraw::Dim, berialdraw::Dim)>(&berialdraw::CheckboxStyle::checkbox_size),
        &berialdraw::CheckboxStyle::checkbox_size_q6,
        &berialdraw::CheckboxStyle::checkbox_size_f,
        "Checkbox box size: int/float (same w/h) or (width, height) with automatic precision");

    cls.def_property(berialdraw::StyleNames::CHECKBOX_PADDING,
        [](berialdraw::CheckboxStyle& self) -> berialdraw::Dim { return self.check_padding(); },
        [](berialdraw::CheckboxStyle& self, berialdraw::Dim value) { self.check_padding(value); }, 
        "Checkbox padding in pixels");

    // Check mark properties
    
    bind_color_property(cls, berialdraw::StyleNames::CHECKBOX_COLOR,
        &berialdraw::CheckboxStyle::check_color,
        static_cast<void (berialdraw::CheckboxStyle::*)(uint32_t)>(&berialdraw::CheckboxStyle::check_color),
        static_cast<void (berialdraw::CheckboxStyle::*)(uint32_t, uint8_t)>(&berialdraw::CheckboxStyle::check_color),
        "Check mark color");
    
    cls.def_property(berialdraw::StyleNames::CHECKBOX_MARK,
        [](berialdraw::CheckboxStyle& self) -> std::string {
            return self.check_mark().c_str();
        },
        [](berialdraw::CheckboxStyle& self, const std::string& value) {
            self.check_mark(berialdraw::String(value.c_str()));
        },
        "Check mark text or rich-text content");
}
