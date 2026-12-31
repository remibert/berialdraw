"""Python port of samples/sample_directory_dialog.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleDirectoryDialog(SampleScreen):
	"""Simple interface that opens a directory picker."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)

		browse_button = Button(content)
		browse_button.text = "Open directory..."
		browse_button.on_click = self._on_browse_click
		browse_button.extend = Extend.EXTEND_WIDTH
		browse_button.size_policy = SizePolicy.SHRINK_HEIGHT

		self.result = Label(content)
		self.result.text = "No directory selected."
		self.result.text_align = Align.ALIGN_LEFT

		spacer = Label(content)
		spacer.size_policy = SizePolicy.ENLARGE_ALL

		self.directory_dialog = DirectoryDialog(self.window)
		self.directory_dialog.allow_create_directory = True
		self.window.on_directory_dialog_result = self._on_directory_dialog_result

	def _on_browse_click(self, _widget, _event):
		self.directory_dialog.show()

	def _on_directory_dialog_result(self, _widget, event):
		if event.accepted:
			self.result.text = event.path
		else:
			self.result.text = "Selection cancelled."


def sample_directory_dialog(_widget, _event):
	"""Sample function to show DirectoryDialog."""
	sample = SampleDirectoryDialog()
	sample.title("Directory dialog sample")
	sample.add_back_button("Back")
	sample.exec()
	sample.directory_dialog.destroy()
