"""Python port of samples/sample_spacer.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleSpacer(SampleScreen):
	"""Demonstrate flexible horizontal and vertical space in layouts."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = self.content

		horizontal_title = Label(content)
		horizontal_title.text = "Horizontal"

		toolbar = Row(content)
		back = Button(toolbar)
		back.text = "Cancel"
		Spacer(toolbar, SpacerDirection.HORIZONTAL)
		apply = Button(toolbar)
		apply.text = "Apply"

		vertical_title = Label(content)
		vertical_title.text = "Vertical"

		upper_row = Row(content)
		first = Button(upper_row)
		first.text = "Top action"

		Spacer(content, SpacerDirection.VERTICAL)

		lower_row = Row(content)
		last = Button(lower_row)
		last.text = "Bottom action"


def sample_spacer(widget, event):
	"""Sample function to demonstrate horizontal and vertical spacers."""
	sample = SampleSpacer()
	sample.title("Spacer")
	sample.add_back_button("Back")
	sample.exec()
