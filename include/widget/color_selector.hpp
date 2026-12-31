#pragma once
#include "widget/pane.hpp"
#include "styles/color.hpp"
#include "vector/linear_gradient.hpp"
namespace berialdraw
{
	class Button;
	class Edit;
	class Label;
	class Slider;
	class SlideEvent;
	class ClickEvent;
	class TextEvent;
	class KeyEvent;

	/** Reusable color selection surface with theme swatches, HSL controls and hex input. */
	class ColorSelector : public Pane
	{
	public:
		explicit ColorSelector(Widget* parent, uint32_t color = Color::WHITE);
		/** Return the selected 0xAARRGGBB color. */
		uint32_t color() const;
		/** Set a selected 0xAARRGGBB color. */
		void color(uint32_t value);
		uint32_t hue() const;
		uint32_t saturation() const;
		uint32_t lightness() const;
		void hue(uint32_t value);
		void saturation(uint32_t value);
		void lightness(uint32_t value);
		void accept();
		void serialize(JsonIterator& it) override;
		void unserialize(JsonIterator& it) override;
		StyleCascadeMode style_cascade_mode() const override;

#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
#endif

	private:
		void initialize_controls();
		void update_controls(bool update_hex);
		void update_gradients();
		void update_from_hsl(bool notify);
		void set_color(uint32_t value, bool notify, bool update_hex = true);
		bool parse_hex(const String& text, uint32_t& result) const;
		String format_hex(uint32_t value) const;
		void notify_color(bool selection);
		void on_hue_slide(Widget* widget, const SlideEvent& event);
		void on_saturation_slide(Widget* widget, const SlideEvent& event);
		void on_lightness_slide(Widget* widget, const SlideEvent& event);
		void on_gradient_click(Widget* widget, const ClickEvent& event);
		void on_palette_click(Widget* widget, const ClickEvent& event);
		void on_hex_changed(Widget* widget, const TextEvent& event);
		void on_key(Widget* widget, const KeyEvent& event);

		uint32_t m_color = Color::WHITE;
		uint32_t m_hue = 0;
		uint32_t m_saturation = 0;
		uint32_t m_lightness = 100;
		Pane* m_preview = nullptr;
		Pane* m_hue_gradient = nullptr;
		Pane* m_saturation_gradient = nullptr;
		Pane* m_lightness_gradient = nullptr;
		Slider* m_hue_slider = nullptr;
		Slider* m_saturation_slider = nullptr;
		Slider* m_lightness_slider = nullptr;
		Edit* m_hex_edit = nullptr;
		LinearGradient m_hue_ramp;
		LinearGradient m_saturation_ramp;
		LinearGradient m_lightness_ramp;

		static constexpr Dim PREVIEW_ID = 101;
		static constexpr Dim HUE_GRADIENT_ID = 110;
		static constexpr Dim HUE_SLIDER_ID = 111;
		static constexpr Dim SATURATION_GRADIENT_ID = 120;
		static constexpr Dim SATURATION_SLIDER_ID = 121;
		static constexpr Dim LIGHTNESS_GRADIENT_ID = 130;
		static constexpr Dim LIGHTNESS_SLIDER_ID = 131;
		static constexpr Dim HEX_LABEL_ID = 140;
		static constexpr Dim HEX_EDIT_ID = 141;
		static constexpr Dim PALETTE_BUTTON_BASE = 8100;
	};
}