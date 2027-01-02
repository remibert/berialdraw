#include "samples/samples.hpp"

using namespace berialdraw;

// Demonstrate three compact rollers composed into an hour-minute-second selector.
class SampleRoller : public SampleScreen
{
public:
	// Create hour, minute, and second rollers with a live value preview.
	SampleRoller() :
		SampleScreen()
	{
		Column* content = new Column(m_content);
		content->margin(16);

		Label* instructions = new Label(content);
		instructions->text("Drag to scroll; release to snap. Tap a value or press Enter to close.");
		instructions->margin(8);

		Row* fields = new Row(content);
		fields->margin(8);
		new Spacer(fields, SpacerDirection::HORIZONTAL);

		m_hours = new Roller(fields);
		// Size roller_width;
		// roller_width.width(64);
		// m_hours->size(roller_width);
		m_hours->bind(this, &SampleRoller::on_selection_changed);

		Label* first_separator = new Label(fields);
		first_separator->text(":");
		first_separator->align(Align::CENTER);

		m_minutes = new Roller(fields);
		// m_minutes->size(roller_width);
		m_minutes->bind(this, &SampleRoller::on_selection_changed);

		Label* second_separator = new Label(fields);
		second_separator->text(":");
		second_separator->align(Align::CENTER);

		m_seconds = new Roller(fields);
		// m_seconds->size(roller_width);
		m_seconds->bind(this, &SampleRoller::on_selection_changed);

		new Spacer(fields, SpacerDirection::HORIZONTAL);

		for (uint32_t hour = 0; hour < 24; hour++)
		{
			String option;
			option.print("%02u", (unsigned int)hour);
			m_hours->append(option);
		}
		for (uint32_t minute = 0; minute < 60; minute++)
		{
			String option;
			option.print("%02u", (unsigned int)minute);
			m_minutes->append(option);
		}
		for (uint32_t second = 0; second < 60; second++)
		{
			String option;
			option.print("%02u", (unsigned int)second);
			m_seconds->append(option);
		}

		m_hours->select(9);
		m_minutes->select(30);
		m_seconds->select(0);
		m_preview = new Label(content);
		m_preview->margin(12, 8);
		update_preview();
	}

private:
	// Refresh the combined time after any roller changes.
	void on_selection_changed(Widget* widget, const SelectionEvent& event)
	{
		(void)widget;
		(void)event;
		update_preview();
	}

	// Display the currently selected hour, minute, and second.
	void update_preview()
	{
		m_preview->text("Selected time: %s:%s:%s",
			m_hours->value().c_str(), m_minutes->value().c_str(), m_seconds->value().c_str());
	}

	Roller* m_hours = nullptr;
	Roller* m_minutes = nullptr;
	Roller* m_seconds = nullptr;
	Label* m_preview = nullptr;
};

// Open the Roller sample.
void sample_roller(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleRoller sample;
	sample.title("Roller sample");
	sample.add_back_button("Back");
	sample.exec();
}
