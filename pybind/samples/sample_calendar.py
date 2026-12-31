"""Python port of samples/sample_calendar.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleCalendar(SampleScreen):
    """Demonstrate the Calendar widget and its date-change event"""

    def __init__(self):
        super().__init__()
        content = Column(self.content)                               # Stack the instructions, date preview, and calendar
        content.margin = 16                                          # Add spacing around the sample content

        instructions = Label(content)                                # Explain how to interact with the calendar
        instructions.text = "Choose a date"                          # Describe the date selection control
        instructions.margin = 8                                      # Separate the instructions from the preview

        self.selected_date = Label(content)                          # Show the currently selected date
        self.selected_date.margin = 8                                # Add spacing around the date preview

        calendar = Calendar(content)                                 # Create a calendar initialized to today's date
        calendar.margin = 8                                          # Separate the calendar from the preview
        calendar.on_date_changed = self._on_date_changed             # Listen for date changes from the calendar
        self._update_selected_date(calendar.date)                    # Display the initial selection immediately

    def _on_date_changed(self, _widget, event):
        """Update the date preview when the calendar selection changes"""
        self._update_selected_date(event.date)                       # Display the date carried by the event

    def _update_selected_date(self, date):
        """Format and display the selected date, or indicate when it is unavailable"""
        if date.is_valid():
            self.selected_date.text = (
                f"Selected date: {date.year:04d}-{date.month:02d}-{date.day:02d}"
            )                                                        # Format the date as YYYY-MM-DD
        else:
            self.selected_date.text = "Selected date: unavailable"   # Handle an unavailable or invalid initial date


def sample_calendar(_widget, _event):
    """Sample function to show the Calendar widget"""
    sample = SampleCalendar()               # Create the calendar demonstration dialog
    sample.title("Calendar sample")         # Set the dialog title
    sample.add_back_button("Back")          # Add a button to return to the samples menu
    sample.exec()                           # Run the dialog event loop
