#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a reusable color selector with its own HSL and hex controls.
ColorSelector::ColorSelector(Widget* parent, uint32_t color) :
	Pane(StyleNames::TYPE_COLOR_SELECTOR, parent, sizeof(ColorSelector))
{
	initialize_controls();
	this->color(color);
}

// Return the selected ARGB color.
uint32_t ColorSelector::color() const
{
	return m_color;
}

// Set the selected ARGB color and synchronize all controls.
void ColorSelector::color(uint32_t value)
{
	set_color(value, false);
}

// Return the current hue component in degrees.
uint32_t ColorSelector::hue() const
{
	return m_hue;
}

// Set hue and update the preview color.
void ColorSelector::hue(uint32_t value)
{
	m_hue = value > 359 ? 359 : value;
	update_from_hsl(true);
}

// Return the current saturation percentage.
uint32_t ColorSelector::saturation() const
{
	return m_saturation;
}

// Set saturation and update the preview color.
void ColorSelector::saturation(uint32_t value)
{
	m_saturation = value > 100 ? 100 : value;
	update_from_hsl(true);
}

// Return the current lightness percentage.
uint32_t ColorSelector::lightness() const
{
	return m_lightness;
}

// Set lightness and update the preview color.
void ColorSelector::lightness(uint32_t value)
{
	m_lightness = value > 100 ? 100 : value;
	update_from_hsl(true);
}

// Confirm the current selection.
void ColorSelector::accept()
{
	notify_color(true);
}

// Serialize the selector layout and its current color.
void ColorSelector::serialize(JsonIterator& it)
{
	Pane::serialize(it);
	it["selected_color"] = (int)m_color;
}

// Restore the selector layout and selected color.
void ColorSelector::unserialize(JsonIterator& it)
{
	Pane::unserialize(it);
	uint32_t restored = (uint32_t)(int)(it["selected_color"] | (int)m_color);
	set_color(restored, false);
}

// Use non-cascading style lookup like other composed controls.
StyleCascadeMode ColorSelector::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

// Load the style-defined layout and connect its color controls.
void ColorSelector::initialize_controls()
{
	if (UIManager::styles()->apply_widget_layout(this))
	{
		bind(this, &ColorSelector::on_key);
		m_preview = dynamic_cast<Pane*>(search(PREVIEW_ID));
		m_hue_gradient = dynamic_cast<Pane*>(search(HUE_GRADIENT_ID));
		m_saturation_gradient = dynamic_cast<Pane*>(search(SATURATION_GRADIENT_ID));
		m_lightness_gradient = dynamic_cast<Pane*>(search(LIGHTNESS_GRADIENT_ID));
		m_hue_slider = dynamic_cast<Slider*>(search(HUE_SLIDER_ID));
		m_saturation_slider = dynamic_cast<Slider*>(search(SATURATION_SLIDER_ID));
		m_lightness_slider = dynamic_cast<Slider*>(search(LIGHTNESS_SLIDER_ID));
		m_hex_edit = dynamic_cast<Edit*>(search(HEX_EDIT_ID));
		Label* hex_label = dynamic_cast<Label*>(search(HEX_LABEL_ID));
		if (m_hue_gradient)
		{
			m_hue_gradient->bind(this, &ColorSelector::on_gradient_click);
		}
		if (m_saturation_gradient)
		{
			m_saturation_gradient->bind(this, &ColorSelector::on_gradient_click);
		}
		if (m_lightness_gradient)
		{
			m_lightness_gradient->bind(this, &ColorSelector::on_gradient_click);
		}
		if (hex_label)
		{
			Language* language = UIManager::language();
			hex_label->text(language ? language->translate("color_selector_hex") : String("color_selector_hex"));
		}
		if (m_hue_slider)
		{
			m_hue_slider->bind(this, &ColorSelector::on_hue_slide);
			m_hue_slider->bind(this, &ColorSelector::on_key);
		}
		if (m_saturation_slider)
		{
			m_saturation_slider->bind(this, &ColorSelector::on_saturation_slide);
			m_saturation_slider->bind(this, &ColorSelector::on_key);
		}
		if (m_lightness_slider)
		{
			m_lightness_slider->bind(this, &ColorSelector::on_lightness_slide);
			m_lightness_slider->bind(this, &ColorSelector::on_key);
		}
		if (m_hex_edit)
		{
			m_hex_edit->mask("%06X");
			m_hex_edit->max_length(6);
			m_hex_edit->bind(this, &ColorSelector::on_hex_changed);
			m_hex_edit->bind(this, &ColorSelector::on_key);
		}

		constexpr uint32_t theme_color_count = Color::LAST_PALETTE_COLOR - Color::FIRST_PALETTE_COLOR + 1;
		constexpr uint32_t palette_color_count = theme_color_count + 2;
		for (uint32_t index = 0; index < palette_color_count; index++)
		{
			Button* swatch = dynamic_cast<Button*>(search(PALETTE_BUTTON_BASE + index));
			if (swatch)
			{
				if (index == 0)
				{
					swatch->color(Color::WHITE);
				}
				else if (index <= theme_color_count)
				{
					swatch->color(UIManager::colors()->color(Color::FIRST_PALETTE_COLOR + index - 1));
				}
				else
				{
					swatch->color(Color::BLACK);
				}
				swatch->bind(this, &ColorSelector::on_palette_click);
				swatch->bind(this, &ColorSelector::on_key);
			}
		}
	}
}

// Refresh the preview, numeric sliders, hex value and gradient examples.
void ColorSelector::update_controls(bool update_hex)
{
	if (m_preview)
	{
		m_preview->color(m_color);
	}
	if (m_hue_slider)
	{
		m_hue_slider->value((int32_t)m_hue);
	}
	if (m_saturation_slider)
	{
		m_saturation_slider->value((int32_t)m_saturation);
	}
	if (m_lightness_slider)
	{
		m_lightness_slider->value((int32_t)m_lightness);
	}
	if (update_hex && m_hex_edit)
	{
		m_hex_edit->text(format_hex(m_color));
	}
	update_gradients();
}

// Rebuild the HSL preview ramps without floating-point color calculations.
void ColorSelector::update_gradients()
{
	if (m_hue_gradient)
	{
		m_hue_ramp.clear_stops();
		for (uint32_t index = 0; index <= 6; index++)
		{
			uint16_t offset = (uint16_t)((LinearGradient::MAX_VALUE * index) / 6);
			m_hue_ramp.add_stop(offset, Hsl::to_rgb(index * 60, 100, 50));
		}
		m_hue_gradient->linear_gradient(m_hue_ramp);
	}
	if (m_saturation_gradient)
	{
		m_saturation_ramp.clear_stops();
		m_saturation_ramp.add_stop(0, Hsl::to_rgb(m_hue, 0, m_lightness));
		m_saturation_ramp.add_stop(LinearGradient::MAX_VALUE,
			Hsl::to_rgb(m_hue, 100, m_lightness));
		m_saturation_gradient->linear_gradient(m_saturation_ramp);
	}
	if (m_lightness_gradient)
	{
		m_lightness_ramp.clear_stops();
		m_lightness_ramp.add_stop(0, Hsl::to_rgb(m_hue, m_saturation, 0));
		m_lightness_ramp.add_stop(LinearGradient::MAX_VALUE / 2,
			Hsl::to_rgb(m_hue, m_saturation, 50));
		m_lightness_ramp.add_stop(LinearGradient::MAX_VALUE,
			Hsl::to_rgb(m_hue, m_saturation, 100));
		m_lightness_gradient->linear_gradient(m_lightness_ramp);
	}
}

// Convert the selected HSL components into ARGB while preserving alpha.
void ColorSelector::update_from_hsl(bool notify)
{
	uint32_t rgb = Hsl::to_rgb(m_hue, m_saturation, m_lightness);
	uint32_t value = (m_color & 0xFF000000) | (rgb & 0x00FFFFFF);
	bool changed = m_color != value;
	m_color = value;
	update_controls(true);
	if (notify && changed)
	{
		notify_color(false);
	}
}

// Set a color, derive HSL values and optionally emit a preview event.
void ColorSelector::set_color(uint32_t value, bool notify, bool update_hex)
{
	bool changed = m_color != value;
	m_color = value;
	Hsl::from_rgb(m_color, m_hue, m_saturation, m_lightness);
	update_controls(update_hex);
	if (notify && changed)
	{
		notify_color(false);
	}
}

// Parse exactly six hexadecimal digits.
bool ColorSelector::parse_hex(const String& text, uint32_t& result) const
{
	uint32_t digit_count = text.size();
	bool valid = digit_count == 6;
	int64_t value = 0;
	char* end = nullptr;
	if (valid)
	{
		char first = text.c_str()[0];
		bool first_is_hex = (first >= '0' && first <= '9') ||
			(first >= 'A' && first <= 'F') || (first >= 'a' && first <= 'f');
		value = strtolong(text.c_str(), &end, 16);
		valid = first_is_hex && end == text.c_str() + digit_count;
	}
	if (valid)
	{
		result = (m_color & 0xFF000000) | (uint32_t)value;
	}
	return valid;
}

// Format the RGB channels as exactly six hexadecimal digits.
String ColorSelector::format_hex(uint32_t value) const
{
	String result;
	result.print("%06X", (unsigned int)(value & 0x00FFFFFF));
	return result;
}

// Publish a preview or an explicit selection event.
void ColorSelector::notify_color(bool selection)
{
	UIManager::notifier()->push_event(new ColorEvent(m_color, this, selection));
}

// Update the selected hue from its slider.
void ColorSelector::on_hue_slide(Widget* widget, const SlideEvent& event)
{
	(void)widget;
	m_hue = (uint32_t)event.value();
	update_from_hsl(true);
}

// Update the selected saturation from its slider.
void ColorSelector::on_saturation_slide(Widget* widget, const SlideEvent& event)
{
	(void)widget;
	m_saturation = (uint32_t)event.value();
	update_from_hsl(true);
}

// Update the selected lightness from its slider.
void ColorSelector::on_lightness_slide(Widget* widget, const SlideEvent& event)
{
	(void)widget;
	m_lightness = (uint32_t)event.value();
	update_from_hsl(true);
}

// Set the matching HSL slider from a click along its gradient.
void ColorSelector::on_gradient_click(Widget* widget, const ClickEvent& event)
{
	Pane* gradient = nullptr;
	Slider* slider = nullptr;
	if (widget == m_hue_gradient)
	{
		gradient = m_hue_gradient;
		slider = m_hue_slider;
	}
	else if (widget == m_saturation_gradient)
	{
		gradient = m_saturation_gradient;
		slider = m_saturation_slider;
	}
	else if (widget == m_lightness_gradient)
	{
		gradient = m_lightness_gradient;
		slider = m_lightness_slider;
	}

	if (gradient && slider && gradient->foreclip().width_q6() > 0)
	{
		int64_t offset = (int64_t)event.position().x_q6() - gradient->foreclip().x_q6();
		int64_t width = gradient->foreclip().width_q6();
		if (offset < 0)
		{
			offset = 0;
		}
		else if (offset > width)
		{
			offset = width;
		}
		int32_t range = slider->max_value() - slider->min_value();
		int32_t value = slider->min_value() + (int32_t)((offset * range) / width);
		SlideEvent slide(value, slider);
		if (slider == m_hue_slider)
		{
			on_hue_slide(slider, slide);
		}
		else if (slider == m_saturation_slider)
		{
			on_saturation_slide(slider, slide);
		}
		else
		{
			on_lightness_slide(slider, slide);
		}
	}
}

// Select white, a theme color or black from the quick palette.
void ColorSelector::on_palette_click(Widget* widget, const ClickEvent& event)
{
	(void)event;
	constexpr uint32_t theme_color_count = Color::LAST_PALETTE_COLOR - Color::FIRST_PALETTE_COLOR + 1;
	if (widget && widget->id() >= PALETTE_BUTTON_BASE &&
		widget->id() < PALETTE_BUTTON_BASE + theme_color_count + 2)
	{
		uint32_t index = widget->id() - PALETTE_BUTTON_BASE;
		uint32_t selected_color = 0;
		if (index == 0)
		{
			selected_color = 0xFFFFFFFF;
		}
		else if (index <= theme_color_count)
		{
			selected_color = UIManager::colors()->color(Color::FIRST_PALETTE_COLOR + index - 1);
		}
		else
		{
			selected_color = 0xFF000000;
		}
		set_color(selected_color, true);
	}
}

// Apply a complete hexadecimal value as soon as the user finishes entering it.
void ColorSelector::on_hex_changed(Widget* widget, const TextEvent& event)
{
	(void)widget;
	uint32_t parsed = m_color;
	if (m_hex_edit && event.text() == m_hex_edit->input() && parse_hex(event.text(), parsed))
	{
		if (parsed != m_color)
		{
			set_color(parsed, true, false);
		}
	}
}

// Confirm the current color when Enter is pressed in the selector.
void ColorSelector::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		accept();
	}
}