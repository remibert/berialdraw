"""Python port of samples/sample_chart.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleLineChart(SampleScreen):
	"""Line chart that grows each time a month is added"""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)                       # Stacks the chart and the button vertically
		content.size_policy = SizePolicy.ENLARGE_ALL
		content.extend = Extend.EXTEND_ALL
		content.margin = 8                                   # Adds space around the sample content

		canvas = Canvas(content)                             # Charts are shapes drawn in a canvas
		canvas.size_policy = SizePolicy.ENLARGE_ALL
		canvas.extend = Extend.EXTEND_ALL

		self.chart = LineChart(canvas)                       # Creates the chart in the canvas
		self.chart.title = "Average temperature"             # Title displayed above the plot
		self.chart.x_axis().title = "Month"                  # Title of the axis of categories
		self.chart.y_axis().title = "Celsius"                # Title of the axis of values
		self.chart.legend_position = ChartLegendPosition.BOTTOM  # Legend below the plot

		self.chart.category(["Jan", "Feb", "Mar", "Apr", "May", "Jun"])  # Labels of the X axis, one per value
		self.paris = self.chart.add_series("Paris", [4.5, 5.25, 9.5, 12.25, 16.75, 20.5])  # Fractional values, color from the default palette
		self.oslo = self.chart.add_series("Oslo", [-4, -3, 1, 6, 12, 16])   # Negative values are supported
		self.oslo.marker_size = 6                            # Displays a marker on each point

		add = Button(content)                                # Button appending a new month
		add.text = "Add a month"
		add.on_click = self._on_add                          # Updates the chart on click

	def _on_add(self, widget, event):
		index = self.chart.category_count()                  # Index of the new category
		self.chart.category(f"M{index + 1}")                 # Name of the new category
		self.paris.add(10 + (index * 7) % 15)                # A single value (a list works too)
		self.oslo.add((index * 5) % 12 - 4)


class SampleBarChart(SampleScreen):
	"""Grouped bar chart"""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)                       # Stacks the chart vertically
		content.size_policy = SizePolicy.ENLARGE_ALL
		content.extend = Extend.EXTEND_ALL
		content.margin = 8                                   # Adds space around the sample content

		canvas = Canvas(content)                             # Charts are shapes drawn in a canvas
		canvas.size_policy = SizePolicy.ENLARGE_ALL
		canvas.extend = Extend.EXTEND_ALL

		chart = BarChart(canvas)                             # Creates the chart in the canvas
		chart.title = "Revenue by quarter"                   # Title displayed above the plot
		chart.x_axis().title = "Quarter"                     # Title of the axis of categories
		chart.y_axis().title = "Million"                     # Title of the axis of values
		chart.legend_position = ChartLegendPosition.RIGHT    # Legend on the right of the plot
		chart.group_spacing = 30                             # Space between two groups of bars (percent)

		chart.category(["Q1", "Q2", "Q3", "Q4"])                # One label per group of bars

		chart.add_series("North", [120, 150, 90, 200])       # Values given as a list
		chart.add_series("South", [80, 110, 140, 60])
		chart.add_series("West", [50, 70, 30, -40])          # A negative bar goes under the zero line
		chart.series(2).add(None)                            # None adds a missing value: no bar

		self.chart = chart                                   # Keeps the chart alive with the dialog


class SamplePieChart(SampleScreen):
	"""Pie chart with percentages"""

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = Column(self.content)                       # Stacks the chart vertically
		content.size_policy = SizePolicy.ENLARGE_ALL
		content.extend = Extend.EXTEND_ALL
		content.margin = 8                                   # Adds space around the sample content

		canvas = Canvas(content)                             # Charts are shapes drawn in a canvas
		canvas.size_policy = SizePolicy.ENLARGE_ALL
		canvas.extend = Extend.EXTEND_ALL

		chart = PieChart(canvas)                             # Creates the chart in the canvas
		chart.title = "Market share"                         # Title displayed above the plot
		chart.legend_position = ChartLegendPosition.RIGHT    # Legend on the right of the pie
		chart.percent_labels = True                          # Displays the percentage in the slices

		chart.add([                                          # Slices given as (name, value[, color]) tuples
			("Alpha", 40),
			("Beta", 25),
			("Gamma", 20),
			("Delta", 10),
			("Epsilon", 5, int(Color.GRAY)),                 # A color can be forced
		])                                                   # A dict {name: value} is accepted too

		self.chart = chart                                   # Keeps the chart alive with the dialog


def sample_line_chart(widget, event):
	"""Sample function to show LineChart"""
	sample = SampleLineChart()            # Creates the line chart dialog
	sample.title("Line chart")            # Add dialog title
	sample.add_back_button("Back")        # Add back button
	sample.exec()                         # Starts the interface and its main loop


def sample_bar_chart(widget, event):
	"""Sample function to show BarChart"""
	sample = SampleBarChart()             # Creates the bar chart dialog
	sample.title("Bar chart")             # Add dialog title
	sample.add_back_button("Back")        # Add back button
	sample.exec()                         # Starts the interface and its main loop


def sample_pie_chart(widget, event):
	"""Sample function to show PieChart"""
	sample = SamplePieChart()             # Creates the pie chart dialog
	sample.title("Pie chart")             # Add dialog title
	sample.add_back_button("Back")        # Add back button
	sample.exec()                         # Starts the interface and its main loop
