"""Python example of a lazy filesystem tree."""
from pathlib import Path as FilePath

from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleTreeFile(SampleScreen):
	"""Browse folders and files with lazy tree expansion."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)
		self.tree = TreeFile(content)
		self.tree.scrollbar_visible = True
		self.tree.show_icons = True

		name_column = self.tree.add_column("Name", 230, 150, 360)
		self.tree.add_column("Extension", 90, 60, 120)
		self.tree.add_column("Date", 140, 110, 180)
		self.tree.add_column("Size", 90, 70, 120)
		self.tree.hierarchy_column = name_column
		if not self.tree.configure(str(FilePath.home()), True, False, "*"):
			raise RuntimeError("Unable to browse the home directory")


def sample_treefile(widget, event):
	"""Open the TreeFile sample."""
	sample = SampleTreeFile()
	sample.title("TreeFile sample")
	sample.add_back_button("Back")
	sample.exec()
