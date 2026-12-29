#include "pybind/pyberialdraw.hpp"
void bind_text_style(pybind11::module_& m) {
    pybind11::class_<berialdraw::TextStyle, berialdraw::Style> cls(m, "TextStyle");
    cls.def(pybind11::init<>());
        
    // font_familly property 
    cls.def_property(berialdraw::StyleNames::TEXT_FONT_FAMILY,
        [](berialdraw::TextStyle& self) -> std::string { return std::string(self.font_familly().c_str()); },
        [](berialdraw::TextStyle& self, const std::string& value) { self.font_familly(value.c_str()); }, "Font family name");
    
    // font_size property avec plusieurs formats - use bind_size_property
    bind_size_property(cls, berialdraw::StyleNames::TEXT_FONT_SIZE,
        static_cast<const berialdraw::Size& (berialdraw::TextStyle::*)() const>(&berialdraw::TextStyle::font_size),
        static_cast<void (berialdraw::TextStyle::*)(berialdraw::Dim, berialdraw::Dim)>(&berialdraw::TextStyle::font_size),
        &berialdraw::TextStyle::font_size_q6,
        &berialdraw::TextStyle::font_size_f,
        "Font size: int/float (same w/h) or (width, height); float for high precision");
    cls.def("font_size_named",
        [](berialdraw::TextStyle& self, const std::string& role) {
            self.font_size(berialdraw::String(role.c_str()));
        },
        py::arg("role"), "Set the font size using a named size");

    cls.def_property(berialdraw::StyleNames::TEXT_CONTENT,
        [](berialdraw::TextStyle& self) -> std::string { return std::string(self.text().c_str()); },
        [](berialdraw::TextStyle& self, const std::string& value) { self.text(berialdraw::String(value.c_str())); }, "Text content");
    bind_color_property(cls, berialdraw::StyleNames::TEXT_COLOR,
        &berialdraw::TextStyle::text_color,
        static_cast<void (berialdraw::TextStyle::*)(uint32_t)>(&berialdraw::TextStyle::text_color),
        static_cast<void (berialdraw::TextStyle::*)(uint32_t, uint8_t)>(&berialdraw::TextStyle::text_color),
        "Text color");
    cls.def_property(berialdraw::StyleNames::TEXT_ALIGN,
        [](berialdraw::TextStyle& self) -> berialdraw::Align { return self.text_align(); },
        [](berialdraw::TextStyle& self, berialdraw::Align value) { self.text_align(value); }, "Text alignment");
}
