#include "samples/samples.hpp"

using namespace berialdraw;

// Declaration of the SampleCalendar class, demonstrating calendar selection and date-change events.
class SampleCalendar : public SampleScreen
{
public:
	// Constructor initializes the Calendar sample dialog.
	SampleCalendar() :
		SampleScreen()
	{
		Column * content = new Column(m_content);                           // Stack the instructions, date preview, and calendar.
		content->margin(16);                                                // Add spacing around the sample content.

		Label * instructions = new Label(content);                          // Explain how to interact with the calendar.
		instructions->text("Choose a date");                                // Describe the available date selection controls.
		instructions->margin(8);                                            // Separate the instructions from the preview.

		m_selected_date = new Label(content);                               // Show the currently selected date.
		m_selected_date->margin(8);                                         // Add spacing around the date preview.

		Calendar * calendar = new Calendar(content, CalendarDate{2026, 11, 28}); // Use a fixed date for reproducible automated snapshots.
		calendar->margin(8);                                                // Separate the calendar from the preview.
		calendar->bind(this, &SampleCalendar::on_date_changed);             // Listen for date changes from the calendar.
		update_selected_date(calendar->date());                             // Display the initial selection immediately.
	}

private:
	// Update the date preview when the calendar selection changes.
	void on_date_changed(Widget * widget, const CalendarEvent & event)
	{
		(void)widget;                                                       // The calendar widget is not needed by this handler.
		update_selected_date(event.date());                                 // Display the date carried by the event.
	}

	// Format and display the selected date, or indicate when it is unavailable.
	void update_selected_date(const CalendarDate & date)
	{
		if (date.is_valid())
		{
			m_selected_date->text("Selected date: %04d-%02u-%02u",
				date.year, (unsigned int)date.month, (unsigned int)date.day);   // Format the date as YYYY-MM-DD.
		}
		else
		{
			m_selected_date->text("Selected date: unavailable");          // Handle an unavailable or invalid initial date.
		}
	}

	Label * m_selected_date = nullptr;                                    // Label displaying the selected date.
};

// Sample function to show the Calendar widget.
void sample_calendar(Widget * widget, const ClickEvent & event)
{
	(void)widget;                                                         // The menu widget is not needed by this sample.
	(void)event;                                                          // The menu click details are not needed.
	SampleCalendar sample;                                                // Create the calendar demonstration dialog.
	sample.title("Calendar sample");                                      // Set the dialog title.
	sample.add_back_button("Back");                                       // Add a button to return to the samples menu.
	sample.exec();                                                        // Run the dialog event loop.
}
