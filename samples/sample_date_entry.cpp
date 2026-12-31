#include "samples/samples.hpp"

using namespace berialdraw;

// Demonstrate editable date fields with configurable formats and calendar popups.
class SampleDateEntry : public SampleScreen
{
public:
	// Create date entries in day-first and year-first formats.
	SampleDateEntry() :
		SampleScreen()
	{
		Column * content = new Column(m_content);
		content->margin(16);

		Label * instructions = new Label(content);
		instructions->text("Type a date or use the calendar button. Alt+Down opens the calendar.");
		instructions->margin(8);

		Label * label = new Label(content);
		label->text("Day.Month.Year (DD.MM.YYYY)");
		label->margin(8);
		m_day_first = new DateEntry(content);
		m_day_first->size(320, 44);
		m_day_first->format("DD.MM.YYYY");
		m_day_first->date(CalendarDate{2026, 12, 28});
		m_day_first->bind(this, &SampleDateEntry::on_date_changed);
		m_day_first->bind(this, &SampleDateEntry::on_text_changed);
		m_day_first_status = new Label(content);
		m_day_first_status->margin(4, 8);
		update_status(m_day_first, m_day_first_status);

		label = new Label(content);
		label->text("Year/Month/Day (YYYY/MM/DD)");
		label->margin(8);
		m_year_first = new DateEntry(content);
		m_year_first->size(320, 44);
		m_year_first->format("YYYY/MM/DD");
		m_year_first->date(CalendarDate{2024, 2, 29});
		m_year_first->bind(this, &SampleDateEntry::on_date_changed);
		m_year_first->bind(this, &SampleDateEntry::on_text_changed);
		m_year_first_status = new Label(content);
		m_year_first_status->margin(4, 8);
		update_status(m_year_first, m_year_first_status);
	}

private:
	// Refresh the status for the field that raised a date event.
	void on_date_changed(Widget * widget, const CalendarEvent & event)
	{
		(void)event;
		DateEntry * entry = dynamic_cast<DateEntry*>(widget);
		if (entry == m_day_first)
		{
			update_status(m_day_first, m_day_first_status);
		}
		else if (entry == m_year_first)
		{
			update_status(m_year_first, m_year_first_status);
		}
	}

	// Show valid or invalid feedback as text is edited.
	void on_text_changed(Widget * widget, const TextEvent & event)
	{
		(void)event;
		DateEntry * entry = dynamic_cast<DateEntry*>(widget);
		if (entry == m_day_first)
		{
			update_status(m_day_first, m_day_first_status);
		}
		else if (entry == m_year_first)
		{
			update_status(m_year_first, m_year_first_status);
		}
	}

	// Display the current text and retain the last valid date in the feedback.
	void update_status(DateEntry * entry, Label * status)
	{
		if (entry->is_valid())
		{
			status->text("Valid date: %s", entry->input().c_str());
		}
		else
		{
			const CalendarDate & last_valid = entry->date();
			status->text("Incomplete or invalid; last valid: %04d-%02u-%02u",
				last_valid.year, (unsigned int)last_valid.month, (unsigned int)last_valid.day);
		}
	}

	DateEntry * m_day_first = nullptr;
	DateEntry * m_year_first = nullptr;
	Label * m_day_first_status = nullptr;
	Label * m_year_first_status = nullptr;
};

// Open the DateEntry sample dialog.
void sample_date_entry(Widget * widget, const ClickEvent & event)
{
	(void)widget;
	(void)event;
	SampleDateEntry sample;
	sample.title("DateEntry sample");
	sample.add_back_button("Back");
	sample.exec();
}
