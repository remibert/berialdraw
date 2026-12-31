"""Python port of samples/sample_separator.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleSeparator(SampleScreen):
	"""Show vertical and horizontal separators with different thicknesses."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = self.content

		first_row = Row(content)
		first_left = Button(first_row)
		first_left.text = "A"
		first_separator = Separator(first_row, SeparatorDirection.VERTICAL)
		first_separator.thickness = 2
		first_separator.border_color = Color.RED
		first_right = Button(first_row)
		first_right.text = "B"

		horizontal_separator = Separator(content, SeparatorDirection.HORIZONTAL)
		horizontal_separator.thickness = 4
		horizontal_separator.border_color = Color.BLUE

		second_row = Row(content)
		second_left = Button(second_row)
		second_left.text = "C"
		second_separator = Separator(second_row, SeparatorDirection.VERTICAL)
		second_separator.thickness = 6
		second_separator.border_color = Color.GREEN
		second_right = Button(second_row)
		second_right.text = "D"


def sample_separator(widget, event):
	"""Sample function to demonstrate horizontal and vertical separators."""
	sample = SampleSeparator()
	sample.title("Separator")
	sample.add_back_button("Back")
	sample.exec()
