#include "pybind/pyberialdraw.hpp"
void bind_radio_style(py::module& m) {
    py::class_<berialdraw::RadioStyle, berialdraw::Style> cls(m, "RadioStyle");
    cls.def(py::init<>(), "Constructor");
        
    // Radio box properties
    
    // radio_size property - use bind_size_property
    bind_size_property(cls, berialdraw::StyleNames::RADIO_SIZE,
        &berialdraw::RadioStyle::radio_size,
        static_cast<void (berialdraw::RadioStyle::*)(berialdraw::Dim, berialdraw::Dim)>(&berialdraw::RadioStyle::radio_size),
        &berialdraw::RadioStyle::radio_size_q6,
        &berialdraw::RadioStyle::radio_size_f,
        "Radio box size: int/float (same w/h) or (width, height) with automatic precision");

    cls.def_property(berialdraw::StyleNames::RADIO_PADDING,
        [](berialdraw::RadioStyle& self) -> berialdraw::Dim { return self.radio_padding(); },
        [](berialdraw::RadioStyle& self, berialdraw::Dim value) { self.radio_padding(value); }, 
        "Radio padding in pixels");

    // Radio indicator properties
    
    bind_color_property(cls, berialdraw::StyleNames::RADIO_COLOR,
        &berialdraw::RadioStyle::radio_color,
        static_cast<void (berialdraw::RadioStyle::*)(uint32_t)>(&berialdraw::RadioStyle::radio_color),
        "Radio indicator color");
    
    cls.def_property(berialdraw::StyleNames::RADIO_MARK,
        [](berialdraw::RadioStyle& self) -> std::string {
            return self.radio_mark().c_str();
        },
        [](berialdraw::RadioStyle& self, const std::string& value) {
            self.radio_mark(berialdraw::String(value.c_str()));
        },
        "Radio indicator text or rich-text content");
    
    cls.def_property(berialdraw::StyleNames::RADIO_GROUP,
        [](berialdraw::RadioStyle& self) -> std::string { 
            return self.group().c_str(); 
        },
        [](berialdraw::RadioStyle& self, const std::string& value) { 
            self.group(berialdraw::String(value.c_str())); 
        }, 
        "Radio group name for mutually exclusive selection");
}
