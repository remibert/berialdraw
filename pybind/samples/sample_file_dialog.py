"""Python port of samples/sample_file_dialog.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleFileDialog(SampleScreen):
	"""Simple interface that opens a native file picker."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)

		open_button = Button(content)
		open_button.text = "Open files..."
		open_button.on_click = self._on_open_click
		open_button.extend = Extend.EXTEND_WIDTH
		open_button.size_policy = SizePolicy.SHRINK_HEIGHT

		self.result = Label(content)
		self.result.text = "No files selected."
		self.result.text_align = Align.ALIGN_LEFT

		spacer = Label(content)
		spacer.size_policy = SizePolicy.ENLARGE_ALL

		self.file_dialog = FileDialog(self.window)
		self.file_dialog.multiple_selection = True
		self.window.on_file_dialog_result = self._on_file_dialog_result

	def _on_open_click(self, _widget, _event):
		self.file_dialog.show()

	def _on_file_dialog_result(self, _widget, event):
		if event.accepted:
			self.result.text = "\n".join(event.paths) if event.paths else "No files selected."
		else:
			self.result.text = "Selection cancelled."


def sample_file_dialog(_widget, _event):
	"""Sample function to show FileDialog."""
	sample = SampleFileDialog()
	sample.title("File dialog sample")
	sample.add_back_button("Back")
	sample.exec()
	sample.file_dialog.destroy()
