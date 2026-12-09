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

		folder_names = ["alpha", "beta", "gamma", "delta", "epsilon"]
		file_names = ["README.md", "main.cpp", "config.json", "data.csv", "notes.txt"]
		file_sizes = ["12 KB", "28 KB", "4 KB", "36 KB", "8 KB"]
		dates = ["2026-03-01", "2026-03-05", "2026-03-09", "2026-03-12", "2026-03-16"]

		tree_data = {
			"hierarchy": "name",
			"columns": [
				{"key": "name", "title": "Folder / File"},
				{"key": "size", "title": "Size"},
				{"key": "date", "title": "Date"},
			],
			"rows": [
				{
					"name": folder_name,
					"size": "-",
					"date": dates[folder_index % len(dates)],
					"show_icons": True,
					"children": [
						{
							"name": file_name,
							"size": file_sizes[(folder_index + file_index) % len(file_sizes)],
							"date": dates[(folder_index + file_index) % len(dates)],
							"show_icons": True,
						}
						for file_index, file_name in enumerate(file_names)
					],
				}
				for folder_index, folder_name in enumerate(folder_names)
			],
		}
		self.tree.load_data(tree_data)


def sample_treegrid(widget, event):
	"""Open the TreeGrid sample"""
	sample = SampleTreeGrid()
	sample.title("TreeGrid sample")
	sample.add_back_button("Back")
	sample.exec()
