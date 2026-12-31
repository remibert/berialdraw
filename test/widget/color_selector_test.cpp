#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class ColorSelectorTestReceiver
	{
	public:
		void on_color(Widget* widget, const ColorEvent& event)
		{
			(void)widget;
			color = event.color();
			selection = event.selection();
			count++;
		}

		uint32_t color = 0;
		uint32_t count = 0;
		bool selection = false;
	};
}

// Verify HSL updates, hex entry validation, palette selection and selector events.
void ColorSelector::test1()
{
	MemoryLeakLog
	Json spacing_style("{'margin':0,'padding':3}");
	JsonIterator spacing_iterator(spacing_style);
	Margin uniform_margin(1);
	Margin uniform_padding(1);
	uniform_margin.unserialize("margin", spacing_iterator);
	uniform_padding.unserialize("padding", spacing_iterator);
	assert(uniform_margin.top_q6() == 0 && uniform_margin.left_q6() == 0 &&
		uniform_margin.bottom_q6() == 0 && uniform_margin.right_q6() == 0);
	assert(uniform_padding.top_q6() == (3 << 6) && uniform_padding.left_q6() == (3 << 6) &&
		uniform_padding.bottom_q6() == (3 << 6) && uniform_padding.right_q6() == (3 << 6));
	Window owner;
	ColorSelectorTestReceiver receiver;
	ColorSelector selector(&owner, 0xFF336699);
	selector.bind(&receiver, &ColorSelectorTestReceiver::on_color);
	assert(selector.color() == 0xFF336699);
	assert(selector.style_cascade_mode() == StyleCascadeMode::NONE);
	selector.hue(120);
	assert(selector.color() != 0xFF336699);
	UIManager::notifier()->dispatch();
	assert(receiver.count == 1);
	assert(receiver.color == selector.color());
	assert(receiver.selection == false);
	selector.hue(720);
	assert(selector.hue() == 359);
	selector.saturation(120);
	assert(selector.saturation() == 100);
	selector.lightness(120);
	assert(selector.lightness() == 100);
	selector.color(0xFF336699);

	selector.hue(210);
	selector.saturation(90);
	selector.lightness(0);
	UIManager::notifier()->dispatch();
	assert(selector.hue() == 210);
	assert(selector.saturation() == 90);
	assert(selector.lightness() == 0);
	selector.hue(30);
	assert(selector.hue() == 30);
	assert(selector.saturation() == 90);
	assert(selector.lightness() == 0);
	selector.lightness(50);
	assert(selector.hue() == 30);
	assert(selector.saturation() == 90);
	SlideEvent hue_slide(270, selector.m_hue_slider);
	selector.on_hue_slide(selector.m_hue_slider, hue_slide);
	assert(selector.hue() == 270);
	SlideEvent saturation_slide(65, selector.m_saturation_slider);
	selector.on_saturation_slide(selector.m_saturation_slider, saturation_slide);
	assert(selector.saturation() == 65);
	SlideEvent lightness_slide(35, selector.m_lightness_slider);
	selector.on_lightness_slide(selector.m_lightness_slider, lightness_slide);
	assert(selector.lightness() == 35);
	UIManager::notifier()->dispatch();
	assert(receiver.color == selector.color());
	assert(receiver.selection == false);
	uint32_t parsed_hex = 0;
	assert(selector.parse_hex("abcdef", parsed_hex));
	assert(parsed_hex == 0xFFABCDEF);
	assert(selector.parse_hex("ABCDEF", parsed_hex));
	assert(parsed_hex == 0xFFABCDEF);
	parsed_hex = 0x12345678;
	assert(selector.parse_hex("000000", parsed_hex));
	assert(parsed_hex == 0xFF000000);
	parsed_hex = 0x12345678;
	assert(selector.parse_hex("12G456", parsed_hex) == false);
	assert(parsed_hex == 0x12345678);
	assert(selector.parse_hex("G23456", parsed_hex) == false);
	assert(parsed_hex == 0x12345678);

	uint32_t color_before_partial_hex = selector.color();
	assert(selector.m_hex_edit->mask() == "%06X");
	String hex_mask("%06X");
	MaskValidator hex_validator(hex_mask);
	assert(hex_validator.validate("0") == MaskValidator::ValidResult::ACCEPTED);
	assert(hex_validator.validate("01") == MaskValidator::ValidResult::ACCEPTED);
	assert(hex_validator.validate("0123AF") == MaskValidator::ValidResult::ACCEPTED);
	assert(hex_validator.validate("1234AF") == MaskValidator::ValidResult::ACCEPTED);
	assert(hex_validator.validate("0123af") == MaskValidator::ValidResult::REFUSED);
	assert(hex_validator.validate("01234AF") == MaskValidator::ValidResult::REFUSED);
	String partial_hex("80402");
	selector.m_hex_edit->text(partial_hex);
	UIManager::notifier()->dispatch();
	assert(selector.color() == color_before_partial_hex);
	String complete_hex("804020");
	selector.m_hex_edit->text(complete_hex);
	UIManager::notifier()->dispatch();
	assert(selector.color() == 0xFF804020);
	uint32_t expected_hue = 0;
	uint32_t expected_saturation = 0;
	uint32_t expected_lightness = 0;
	Hsl::from_rgb(0xFF804020, expected_hue, expected_saturation, expected_lightness);
	assert(selector.hue() == expected_hue);
	assert(selector.saturation() == expected_saturation);
	assert(selector.lightness() == expected_lightness);
	selector.m_hex_edit->text("80402010");
	UIManager::notifier()->dispatch();
	assert(selector.color() == 0xFF804020);
	Button* white_swatch = dynamic_cast<Button*>(selector.search(8100));
	Button* theme_swatch = dynamic_cast<Button*>(selector.search(8101));
	Button* black_swatch = dynamic_cast<Button*>(selector.search(8121));
	assert(white_swatch && theme_swatch && black_swatch);
	ClickEvent theme_click(Point(), theme_swatch);
	selector.on_palette_click(theme_swatch, theme_click);
	assert(selector.color() == UIManager::colors()->color(Color::FIRST_PALETTE_COLOR));
	ClickEvent palette_click(Point(), black_swatch);
	selector.on_palette_click(black_swatch, palette_click);
	assert(selector.color() == 0xFF000000);
	ClickEvent white_click(Point(), white_swatch);
	selector.on_palette_click(white_swatch, white_click);
	assert(selector.color() == 0xFFFFFFFF);
	Json selector_json;
	JsonIterator selector_iterator(selector_json);
	selector.serialize(selector_iterator);
	assert(selector_json[StyleNames::WIDGET_TYPE].exist());
	assert((uint32_t)(int)(selector_iterator["selected_color"] | 0) == selector.color());
	KeyEvent selector_enter((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	selector.on_key(nullptr, selector_enter);
	UIManager::notifier()->dispatch();
	assert(receiver.selection);
}

// Verify slider callbacks, preview notifications, serialization and keyboard acceptance.
void ColorSelector::test2()
{
	MemoryLeakLog
	Window owner;
	owner.size(480, 480);
	ColorSelector selector(&owner, 0xFF336699);
	selector.position(20, 20);
	selector.size(280, 280);
	ColorSelectorTestReceiver receiver;
	selector.bind(&receiver, &ColorSelectorTestReceiver::on_color);
	UIManager::desktop()->dispatch("$(ui.tests)/out/color_selector1.svg");

	SlideEvent hue_event(120, selector.m_hue_slider);
	selector.on_hue_slide(selector.m_hue_slider, hue_event);
	assert(selector.hue() == 120);
	SlideEvent saturation_event(70, selector.m_saturation_slider);
	selector.on_saturation_slide(selector.m_saturation_slider, saturation_event);
	assert(selector.saturation() == 70);
	SlideEvent lightness_event(45, selector.m_lightness_slider);
	selector.on_lightness_slide(selector.m_lightness_slider, lightness_event);
	assert(selector.lightness() == 45);
	UIManager::notifier()->dispatch();
	assert(receiver.count == 3);
	assert(receiver.color == selector.color());
	assert(receiver.selection == false);
	auto click_gradient = [](Pane* gradient, Slider* slider, uint32_t numerator, uint32_t denominator)
	{
		const Area& area = gradient->foreclip();
		Coord x = area.x() + (Coord)(((uint64_t)area.width_q6() * numerator / denominator + 32) >> 6);
		Coord y = area.y() + (Coord)(area.height_q6() >> 7);
		int64_t offset = ((int64_t)x << 6) - area.x_q6();
		int64_t width = area.width_q6();
		int32_t expected = slider->min_value() +
			(int32_t)((offset * (slider->max_value() - slider->min_value())) / width);
		UIManager::notifier()->click(x, y, gradient);
		UIManager::notifier()->dispatch();
		return expected;
	};
	int32_t clicked_hue = click_gradient(selector.m_hue_gradient, selector.m_hue_slider, 1, 4);
	assert(selector.hue() == (uint32_t)clicked_hue);
	assert(selector.m_hue_slider->value() == clicked_hue);
	int32_t clicked_saturation = click_gradient(selector.m_saturation_gradient,
		selector.m_saturation_slider, 3, 4);
	assert(selector.saturation() == (uint32_t)clicked_saturation);
	assert(selector.m_saturation_slider->value() == clicked_saturation);
	int32_t clicked_lightness = click_gradient(selector.m_lightness_gradient,
		selector.m_lightness_slider, 1, 3);
	assert(selector.lightness() == (uint32_t)clicked_lightness);
	assert(selector.m_lightness_slider->value() == clicked_lightness);
	assert(receiver.color == selector.color());
	assert(receiver.selection == false);
	UIManager::desktop()->dispatch("$(ui.tests)/out/color_selector2.svg");

	Json serialized;
	JsonIterator serialized_iterator(serialized);
	selector.serialize(serialized_iterator);
	assert(serialized[StyleNames::WIDGET_TYPE].exist());
	assert((uint32_t)(int)(serialized_iterator["selected_color"] | 0) == selector.color());

	KeyEvent enter((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	selector.on_key(nullptr, enter);
	UIManager::notifier()->dispatch();
	assert(receiver.count == 7);
	assert(receiver.color == selector.color());
	assert(receiver.selection);
}

// Run ColorSelector tests once.
void ColorSelector::test()
{
	static bool done = false;
	if (!done)
	{
		MemoryLeakLog
		done = true;
		test2();
		test1();
	}
}
#endif
