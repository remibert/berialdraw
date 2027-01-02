"""Python port of samples/sample_roller.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleRoller(SampleScreen):
	"""Time selector composed of hour, minute, and second rollers."""

	def __init__(self):
		super().__init__()
		content = Column(self.content)
		content.margin = 16

		instructions = Label(content)
		instructions.text = "Drag to scroll; release to snap. Tap a value or press Enter to close."
		instructions.margin = 8

		fields = Row(content)
		fields.margin = 8
		Spacer(fields, SpacerDirection.HORIZONTAL)

		self.hours = Roller(fields)
		self.hours.on_selection_changed = self._on_selection_changed

		first_separator = Label(fields)
		first_separator.text = ":"
		first_separator.align = Align.CENTER

		self.minutes = Roller(fields)
		self.minutes.on_selection_changed = self._on_selection_changed

		second_separator = Label(fields)
		second_separator.text = ":"
		second_separator.align = Align.CENTER

		self.seconds = Roller(fields)
		self.seconds.on_selection_changed = self._on_selection_changed
		Spacer(fields, SpacerDirection.HORIZONTAL)

		for hour in range(24):
			self.hours.append(f"{hour:02d}")
		for minute in range(60):
			self.minutes.append(f"{minute:02d}")
		for second in range(60):
			self.seconds.append(f"{second:02d}")

		self.hours.select(9)
		self.minutes.select(30)
		self.seconds.select(0)

		self.preview = Label(content)
		self.preview.margin = (12, 8)
		self._update_preview()

	def _on_selection_changed(self, _widget, _event):
		self._update_preview()

	def _update_preview(self):
		self.preview.text = (
			f"Selected time: {self.hours.value}:{self.minutes.value}:{self.seconds.value}")


def sample_roller(_widget, _event):
	"""Sample function to show Roller widget"""
	sample = SampleRoller()
	sample.title("Roller sample")
	sample.add_back_button("Back")
	sample.exec()