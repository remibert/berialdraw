#include "samples/samples.hpp"

using namespace berialdraw;

class SampleColorPicker : public Dialog
{
public:
	SampleColorPicker() :
		Dialog()
	{
		Column* content = new Column(m_content);
		content->margin(16);

		Label* label = new Label(content);
		label->text("Color picker");
		m_picker = new ColorPicker(content);
		m_picker->color(0xFFB5050E);
		m_picker->bind(this, &SampleColorPicker::on_color_changed);

		m_picker_value = new Label(content);
		m_picker_value->text_align(Align::ALIGN_LEFT);
	}

private:
	void on_color_changed(Widget* widget, const ColorEvent& event)
	{
		if (widget == m_picker)
		{
			update_value(m_picker_value, event.color());
		}
		else if (widget == m_selector)
		{
			update_value(m_selector_value, event.color());
		}
	}

	void update_value(Label* label, uint32_t color)
	{
		label->text("Selected ARGB: #%08X", (unsigned int)color);
	}

	ColorPicker* m_picker = nullptr;
	ColorSelector* m_selector = nullptr;
	Label* m_picker_value = nullptr;
	Label* m_selector_value = nullptr;
};

// Open the ColorPicker and reusable ColorSelector sample.
void sample_color_picker(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleColorPicker sample;
	sample.title("Color picker sample");
	sample.add_back_button("Back");
	sample.exec();
}