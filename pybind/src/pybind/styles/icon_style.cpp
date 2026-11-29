#include "pybind/pyberialdraw.hpp"

void bind_icon_style(pybind11::module_& m) {
    pybind11::class_<berialdraw::IconStyle, berialdraw::Style> cls(m, "IconStyle");
    cls.def(pybind11::init<>(), "Constructor");

    // icon_padding - custom inline since signature doesn't match bind_margin_property pattern
    cls.def_property(berialdraw::StyleNames::ICON_PADDING,
        [](berialdraw::IconStyle& self) -> pybind11::tuple {
            const auto& m = self.icon_padding();
            return pybind11::make_tuple(q6_to_python(m.top_q6()), q6_to_python(m.right_q6()),
                                        q6_to_python(m.bottom_q6()), q6_to_python(m.left_q6()));
        },
        [](berialdraw::IconStyle& self, pybind11::object value) {
            if (pybind11::isinstance<pybind11::int_>(value) || pybind11::isinstance<pybind11::float_>(value)) {
                auto dim = value.cast<double>();
                if (pybind11::isinstance<pybind11::int_>(value)) {
                    self.icon_padding(static_cast<berialdraw::Dim>(dim), static_cast<berialdraw::Dim>(dim),
                                      static_cast<berialdraw::Dim>(dim), static_cast<berialdraw::Dim>(dim));
                } else {
                    self.icon_padding_f(static_cast<float>(dim), static_cast<float>(dim),
                                        static_cast<float>(dim), static_cast<float>(dim));
                }
            } else if (pybind11::isinstance<pybind11::tuple>(value) || pybind11::isinstance<pybind11::list>(value)) {
                auto seq = value.cast<pybind11::sequence>();
                if (pybind11::len(seq) == 4) {
                    if (pybind11::isinstance<pybind11::int_>(seq[0]) && pybind11::isinstance<pybind11::int_>(seq[1]) &&
                        pybind11::isinstance<pybind11::int_>(seq[2]) && pybind11::isinstance<pybind11::int_>(seq[3])) {
                        self.icon_padding(seq[0].cast<berialdraw::Dim>(), seq[1].cast<berialdraw::Dim>(),
                                          seq[2].cast<berialdraw::Dim>(), seq[3].cast<berialdraw::Dim>());
                    } else {
                        auto top = seq[0].cast<double>();
                        auto right = seq[1].cast<double>();
                        auto bottom = seq[2].cast<double>();
                        auto left = seq[3].cast<double>();
                        self.icon_padding_f(static_cast<float>(top), static_cast<float>(right),
                                            static_cast<float>(bottom), static_cast<float>(left));
                    }
                } else {
                    throw std::invalid_argument("icon_padding tuple/list must have 4 values");
                }
            } else {
                throw std::invalid_argument("icon_padding must be int/float or tuple/list of 4 values");
            }
        },
        "Icon padding: int/float (all) or (top,right,bottom,left) with automatic precision");

    // filename property
    cls.def_property(berialdraw::StyleNames::ICON_FILENAME,
        [](berialdraw::IconStyle& self) -> std::string {
            return std::string(self.filename().c_str());
        },
        [](berialdraw::IconStyle& self, const std::string& value) {
            self.filename(value.c_str());
        },
        "Icon filename");

    // icon_frame_size property
    bind_size_property(cls, berialdraw::StyleNames::ICON_FRAME_SIZE,
        &berialdraw::IconStyle::icon_frame_size,
        static_cast<void (berialdraw::IconStyle::*)(berialdraw::Dim, berialdraw::Dim)>(&berialdraw::IconStyle::icon_frame_size),
        &berialdraw::IconStyle::icon_frame_size_q6,
        &berialdraw::IconStyle::icon_frame_size_f,
        "Icon frame size: int/float (square) or (width, height); float for high precision");

    // icon_color property
    bind_color_property(cls, berialdraw::StyleNames::ICON_COLOR,
        &berialdraw::IconStyle::icon_color,
        static_cast<void (berialdraw::IconStyle::*)(uint32_t)>(&berialdraw::IconStyle::icon_color),
        static_cast<void (berialdraw::IconStyle::*)(uint32_t, uint8_t)>(&berialdraw::IconStyle::icon_color),
        "Icon color");
}
