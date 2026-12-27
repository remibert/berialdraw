#include "samples/samples.hpp"

using namespace berialdraw;

class SampleGradient : public Dialog
{
public:
	SampleGradient() :
		Dialog(Dialog::ContentMode::PLAIN)
	{
		Column * content = dynamic_cast<Column*>(m_content);

		(new Label(content))->text("Color 0-255");
		create_slider(content, "Start", START_COLOR_SLIDER, 255, 0);
		create_slider(content, "Stop", STOP_COLOR_SLIDER, 255, 255);
		m_color_panel = create_gradient_panel(content);
		m_color_gradient.endpoints(0, 0, LinearGradient::MAX_VALUE, 0);
		update_color_gradient();

		(new Label(content))->text("Light 0-100");
		create_slider(content, "Start", START_LIGHT_SLIDER, 100, 50);
		create_slider(content, "Stop", STOP_LIGHT_SLIDER, 100, 50);
		m_light_panel = create_gradient_panel(content);
		m_light_gradient.endpoints(0, 0, LinearGradient::MAX_VALUE, 0);
		m_start_base_color = UIManager::colors()->color(Color::PALETTE_RED);
		m_stop_base_color = UIManager::colors()->color(Color::PALETTE_BLUE);
		update_light_gradient();
	}

private:
	Pane * create_gradient_panel(Widget * parent)
	{
		Pane * panel = new Pane(parent);
		panel->size(320, 48);
		panel->color(Color::TRANSPARENT);
		panel->border_color(Color::TRANSPARENT);
		panel->thickness(0);
		panel->radius(0);
		return panel;
	}

	void create_slider(Widget * parent, const char * label_text, Dim id, int32_t maximum, int32_t value)
	{
		Row * row = new Row(parent);
		Label * label = new Label(row);
		label->text(label_text);
		Slider * slider = new Slider(row);
		slider->id(id);
		slider->min_value(0);
		slider->max_value(maximum);
		slider->value(value);
		slider->bind(this, &SampleGradient::on_slide);
	}

	void on_slide(Widget * widget, const SlideEvent& event)
	{
		Slider * slider = dynamic_cast<Slider*>(widget);
		if (slider)
		{
			if (slider->id() == START_COLOR_SLIDER)
			{
				m_start_color = (uint8_t)event.value();
				update_color_gradient();
			}
			else if (slider->id() == STOP_COLOR_SLIDER)
			{
				m_stop_color = (uint8_t)event.value();
				update_color_gradient();
			}
			else if (slider->id() == START_LIGHT_SLIDER)
			{
				m_start_light = (uint32_t)event.value();
				update_light_gradient();
			}
			else if (slider->id() == STOP_LIGHT_SLIDER)
			{
				m_stop_light = (uint32_t)event.value();
				update_light_gradient();
			}
		}
	}

	void update_color_gradient()
	{
		uint32_t start_color = 0xFF000000 | ((uint32_t)m_start_color << 16) |
			((uint32_t)m_start_color << 8) | m_start_color;
		uint32_t stop_color = 0xFF000000 | ((uint32_t)m_stop_color << 16) |
			((uint32_t)m_stop_color << 8) | m_stop_color;
		m_color_gradient.clear_stops();
		m_color_gradient.add_stop(0, start_color);
		m_color_gradient.add_stop(LinearGradient::MAX_VALUE, stop_color);
		m_color_panel->linear_gradient(m_color_gradient);
	}

	void update_light_gradient()
	{
		uint32_t start_hue, start_saturation, start_light;
		uint32_t stop_hue, stop_saturation, stop_light;
		Hsl::from_rgb(m_start_base_color, start_hue, start_saturation, start_light);
		Hsl::from_rgb(m_stop_base_color, stop_hue, stop_saturation, stop_light);
		(void)start_light;
		(void)stop_light;
		uint32_t start_color = Hsl::to_rgb(start_hue, start_saturation, m_start_light);
		uint32_t stop_color = Hsl::to_rgb(stop_hue, stop_saturation, m_stop_light);
		m_light_gradient.clear_stops();
		m_light_gradient.add_stop(0, start_color);
		m_light_gradient.add_stop(LinearGradient::MAX_VALUE, stop_color);
		m_light_panel->linear_gradient(m_light_gradient);
	}

	static constexpr Dim START_COLOR_SLIDER = 8101;
	static constexpr Dim STOP_COLOR_SLIDER = 8102;
	static constexpr Dim START_LIGHT_SLIDER = 8103;
	static constexpr Dim STOP_LIGHT_SLIDER = 8104;
	Pane * m_color_panel = nullptr;
	Pane * m_light_panel = nullptr;
	LinearGradient m_color_gradient;
	LinearGradient m_light_gradient;
	uint32_t m_start_base_color = 0;
	uint32_t m_stop_base_color = 0;
	uint8_t m_start_color = 0;
	uint8_t m_stop_color = 255;
	uint32_t m_start_light = 50;
	uint32_t m_stop_light = 50;
};

/** Sample function to demonstrate linear gradient color and lightness controls. */
void sample_gradient(Widget * widget, const ClickEvent & event)
{
	(void)widget;
	(void)event;
	SampleGradient sample;
	sample.title("Gradient");
	sample.add_back_button("Back");
	sample.exec();
}
