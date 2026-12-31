"""Python sample for MessageBoxDialog."""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleMessageDialog(SampleScreen):
	"""Show a confirmation message and display its response."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)

		show_button = Button(content)
		show_button.text = "Show confirmation..."
		show_button.on_click = self._on_show_click
		show_button.extend = Extend.EXTEND_WIDTH
		show_button.size_policy = SizePolicy.SHRINK_HEIGHT

		self.result = Label(content)
		self.result.text = "No response yet."
		self.result.text_align = Align.ALIGN_LEFT

		spacer = Label(content)
		spacer.size_policy = SizePolicy.ENLARGE_ALL

		self.message_box = MessageBoxDialog(self.window)
		self.message_box.title = "Confirmation"
		self.message_box.icon = MessageBoxIcon.WARNING
		self.message_box.message = "Delete the selected document?"
		self.message_box.details = "This action cannot be undone."
		self.message_box.cancel_text("Cancel")
		self.message_box.other_text("Keep")
		self.message_box.other_visible = True
		self.message_box.accept_text("Delete")
		self.window.on_message_box_dialog_result = self._on_message_result

	def _on_show_click(self, _widget, _event):
		self.message_box.show()

	def _on_message_result(self, _widget, event):
		if event.result == MessageBoxResult.ACCEPTED:
			self.result.text = "Delete selected."
		elif event.result == MessageBoxResult.CANCELLED:
			self.result.text = "Cancelled."
		elif event.result == MessageBoxResult.OTHER:
			self.result.text = "Kept the document."
		else:
			self.result.text = "Retry requested."


def sample_message_dialog(_widget, _event):
	"""Show the MessageBoxDialog sample."""
	sample = SampleMessageDialog()
	sample.title("Message dialog sample")
	sample.add_back_button("Back")
	sample.exec()
	sample.message_box.destroy()