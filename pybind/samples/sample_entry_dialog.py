"""Python sample for TextInputDialog."""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleEntryDialog(SampleScreen):
	"""Show a text-entry dialog and display its result."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)

		show_button = Button(content)
		show_button.text = "Enter a name..."
		show_button.on_click = self._on_show_click
		show_button.extend = Extend.EXTEND_WIDTH
		show_button.size_policy = SizePolicy.SHRINK_HEIGHT

		self.result = Label(content)
		self.result.text = "No value entered."
		self.result.text_align = Align.ALIGN_LEFT

		spacer = Label(content)
		spacer.size_policy = SizePolicy.ENLARGE_ALL

		self.entry_dialog = TextInputDialog(self.window)
		self.entry_dialog.title = "Entry"
		self.entry_dialog.prompt = "Enter your name:"
		self.entry_dialog.max_length(80)
		self.window.on_text_input_dialog_result = self._on_entry_result

	def _on_show_click(self, _widget, _event):
		self.entry_dialog.text = ""
		self.entry_dialog.show()

	def _on_entry_result(self, _widget, event):
		if event.accepted:
			self.result.text = "Entered: " + event.text
		else:
			self.result.text = "Input cancelled."


def sample_entry_dialog(_widget, _event):
	"""Show the TextInputDialog sample."""
	sample = SampleEntryDialog()
	sample.title("Entry dialog sample")
	sample.add_back_button("Back")
	sample.exec()
	sample.entry_dialog.destroy()