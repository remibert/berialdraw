"""Python port of samples/sample_treegrid.cpp"""
from time import perf_counter

from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleTreeGrid(SampleScreen):
	"""Scrollable hierarchical file listing with folder and file icons"""

	def __init__(self):
		super().__init__(scrollable_content=False)
		column = Column(self.content)                           # Adds the TreeGrid to the dialog content
		self.tree = TreeGrid(column)
		self.tree.scroll_direction = ScrollDirection.SCROLL_ALL_DIRECTIONS
		self.tree.scrollbar_visible = True
		self.tree.show_icons = True                                  # Shared by all rows


		file_sizes = ["12 KB", "28 KB", "4 KB", "36 KB", "8 KB"]
		dates = ["2026-03-01", "2026-03-05", "2026-03-09", "2026-03-12", "2026-03-16"]

		folder_count = 20
		files_per_folder = 20
		started_at = perf_counter()
		tree_data = {
			"hierarchy": "name",
			"columns": [
				{"key": "name", "title": "Folder / File", "width": 270, "min_width": 200, "max_width": 360},
				{"key": "size", "title": "Size", "width": 90, "min_width": 70, "max_width": 140},
				{"key": "date", "title": "Date", "width": 140, "min_width": 110, "max_width": 180},
			],
			"rows": [
				{
					"name": f"folder_{folder_index + 1:03}",
					"size": "-",
					"date": dates[folder_index % len(dates)],
					"children": [
						{
							"name": f"file_{folder_index * files_per_folder + file_index + 1:04}.dat",
							"size": file_sizes[(folder_index * files_per_folder + file_index) % len(file_sizes)],
							"date": dates[(folder_index * files_per_folder + file_index) % len(dates)],
						}
						for file_index in range(files_per_folder)
					],
				}
				for folder_index in range(folder_count)
			],
		}
		data_created_at = perf_counter()
		self.tree.load_data(tree_data)
		loaded_at = perf_counter()
		print(f"TreeGrid data creation: {data_created_at - started_at:.3f}s")
		print(f"TreeGrid model loading: {loaded_at - data_created_at:.3f}s")


def sample_treegrid(widget, event):
	"""Open the TreeGrid sample"""
	sample = SampleTreeGrid()
	sample.title("TreeGrid sample")
	sample.add_back_button("Back")
	sample.exec()
