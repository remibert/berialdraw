"""Python port of samples/sample_date_entry.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleDateEntry(SampleScreen):
    """Demonstrate editable date fields with different formats and calendar popups."""

    def __init__(self):
        super().__init__()
        content = Column(self.content)
        content.margin = 16

        instructions = Label(content)
        instructions.text = "Type a date or use the calendar button. Alt+Down opens the calendar."
        instructions.margin = 8

        label = Label(content)
        label.text = "Day.Month.Year (DD.MM.YYYY)"
        label.margin = 8
        self.day_first = DateEntry(content)
        self.day_first.size = (320, 44)
        self.day_first.format = "DD.MM.YYYY"
        self.day_first.date = CalendarDate(2026, 12, 28)
        self.day_first.on_date_changed = self._on_date_changed
        self.day_first.on_text_changed = self._on_text_changed
        self.day_first_status = Label(content)
        self.day_first_status.margin = (4, 8)
        self._update_status(self.day_first, self.day_first_status)

        label = Label(content)
        label.text = "Year/Month/Day (YYYY/MM/DD)"
        label.margin = 8
        self.year_first = DateEntry(content)
        self.year_first.size = (320, 44)
        self.year_first.format = "YYYY/MM/DD"
        self.year_first.date = CalendarDate(2024, 2, 29)
        self.year_first.on_date_changed = self._on_date_changed
        self.year_first.on_text_changed = self._on_text_changed
        self.year_first_status = Label(content)
        self.year_first_status.margin = (4, 8)
        self._update_status(self.year_first, self.year_first_status)

    def _on_date_changed(self, widget, _event):
        """Refresh the status when a valid date is committed."""
        if widget is self.day_first:
            self._update_status(self.day_first, self.day_first_status)
        elif widget is self.year_first:
            self._update_status(self.year_first, self.year_first_status)

    def _on_text_changed(self, widget, _event):
        """Refresh validity feedback while the user edits a date."""
        if widget is self.day_first:
            self._update_status(self.day_first, self.day_first_status)
        elif widget is self.year_first:
            self._update_status(self.year_first, self.year_first_status)

    @staticmethod
    def _format_date(date):
        return f"{date.year:04d}-{date.month:02d}-{date.day:02d}"

    def _update_status(self, entry, status):
        """Show valid text or the last valid date while input is incomplete."""
        if entry.is_valid:
            status.text = f"Valid date: {entry.input}"
        else:
            status.text = f"Incomplete or invalid; last valid: {self._format_date(entry.date)}"


def sample_date_entry(_widget, _event):
    """Open the DateEntry sample dialog."""
    sample = SampleDateEntry()
    sample.title("DateEntry sample")
    sample.add_back_button("Back")
    sample.exec()
