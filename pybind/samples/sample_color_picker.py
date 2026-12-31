"""Python sample for the combo-like ColorPicker and reusable ColorSelector."""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleColorPicker(SampleScreen):
	"""Demonstrate the popup picker and embedded selector surfaces."""

	def __init__(self):
		super().__init__()
		content = Column(self.content)
		content.margin = 16

		label = Label(content)
		label.text = "Color picker"
		self.picker = ColorPicker(content)
		self.picker.color = 0xFFB5050E
		self.picker.on_color_changed = self._on_color_changed
		self.picker_value = Label(content)
		self.picker_value.text_align = Align.ALIGN_LEFT

	def _on_color_changed(self, widget, event):
		if widget is self.picker:
			self._update_value(self.picker_value, event.color)
		elif widget is self.selector:
			self._update_value(self.selector_value, event.color)

	@staticmethod
	def _update_value(label, color):
		label.text = f"Selected ARGB: #{color:08X}"


def sample_color_picker(_widget, _event):
	"""Open the color picker sample."""
	sample = SampleColorPicker()
	sample.title("Color picker sample")
	sample.add_back_button("Back")
	sample.exec()