"""Python port of samples/sample_treegrid.cpp"""
from pyberialdraw import *
from samples.dialog import Dialog


class SampleTreeGrid(Dialog):
	"""Scrollable hierarchical file listing with folder and file icons"""

	def __init__(self):
		super().__init__()
		column = Column(self.content)                           # Adds the TreeGrid to the dialog content
		self.tree = TreeGrid(column)
		self.tree.size = (320, 360)                             # Sets a fixed viewport for both scrollbars
		self.tree.scroll_direction = ScrollDirection.SCROLL_ALL_DIRECTIONS
		self.tree.scrollbar_visible = True

		name_column = self.tree.add_column("Folder / File", 270, 200, 360)
		size_column = self.tree.add_column("Size", 90, 70, 140)
		date_column = self.tree.add_column("Date", 140, 110, 180)
		self.tree.hierarchy_column = name_column                # Keeps the hierarchy in the first column

		folder_names = ["alpha", "beta", "gamma", "delta", "epsilon"]
		file_names = ["README.md", "main.cpp", "config.json", "data.csv", "notes.txt"]
		file_sizes = ["12 KB", "28 KB", "4 KB", "36 KB", "8 KB"]
		dates = ["2026-03-01", "2026-03-05", "2026-03-09", "2026-03-12", "2026-03-16"]

		for folder_index, folder_name in enumerate(folder_names):
			folder = self.tree.append(folder_name)
			folder.set_cell(size_column, "-")
			folder.set_cell(date_column, dates[folder_index % 5])
			folder.show_icons = True

			for file_index, file_name in enumerate(file_names):
				value_index = (folder_index + file_index) % 5
				file = folder.append_child(file_name)
				file.set_cell(size_column, file_sizes[value_index])
				file.set_cell(date_column, dates[value_index])
				file.show_icons = True

		self.tree.auto_size_columns()                           # Fits columns to content within configured limits


def sample_treegrid(widget, event):
	"""Open the TreeGrid sample"""
	sample = SampleTreeGrid()
	sample.title("TreeGrid sample")
	sample.add_back_button("Back")
	sample.exec()
