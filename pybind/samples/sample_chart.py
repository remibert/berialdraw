"""Python port of samples/sample_chart.cpp"""
from pyberialdraw import *
from samples.dialog import Dialog


class SampleLineChart(Dialog):
	"""Line chart that grows each time a month is added"""

	def __init__(self):
		super().__init__()
		content = Column(self.content)                       # Stacks the chart and the button vertically
		content.margin = 8                                   # Adds space around the sample content

		canvas = Canvas(content)                             # Charts are shapes drawn in a canvas
		canvas.size = (450, 330)                             # Reserves the room of the chart

		self.chart = LineChart(canvas)                       # Creates the chart in the canvas
		self.chart.size = (450, 330)                         # The chart fills the canvas
		self.chart.title = "Average temperature"             # Title displayed above the plot
		self.chart.x_axis().title = "Month"                  # Title of the axis of categories
		self.chart.y_axis().title = "Celsius"                # Title of the axis of values
		self.chart.legend_position = ChartLegendPosition.BOTTOM  # Legend below the plot

		months = ("Jan", "Feb", "Mar", "Apr", "May", "Jun")
		paris = (4, 5, 9, 12, 16, 20)                        # Values of the first series
		oslo = (-4, -3, 1, 6, 12, 16)                        # Values of the second series
		self.paris = self.chart.add_series("Paris")          # The color comes from the default palette
		self.oslo = self.chart.add_series("Oslo")            # Negative values are supported
		self.oslo.marker_size = 6                            # Displays a marker on each point
		for i in range(6):
			self.chart.category(months[i])                   # Label of the X axis
			self.paris.add(paris[i])                         # One value per category
			self.oslo.add(oslo[i])

		add = Button(content)                                # Button appending a new month
		add.text = "Add a month"
		add.on_click = self._on_add                          # Updates the chart on click

	def _on_add(self, widget, event):
		index = self.chart.category_count()                  # Index of the new category
		self.chart.category(f"M{index + 1}")                 # Name of the new category
		self.paris.add(10 + (index * 7) % 15)                # Values of the new category
		self.oslo.add((index * 5) % 12 - 4)


class SampleBarChart(Dialog):
	"""Grouped bar chart"""

	def __init__(self):
		super().__init__()
		content = Column(self.content)                       # Stacks the chart vertically
		content.margin = 8                                   # Adds space around the sample content

		canvas = Canvas(content)                             # Charts are shapes drawn in a canvas
		canvas.size = (450, 380)                             # Reserves the room of the chart

		chart = BarChart(canvas)                             # Creates the chart in the canvas
		chart.size = (450, 380)                              # The chart fills the canvas
		chart.title = "Revenue by quarter"                   # Title displayed above the plot
		chart.x_axis().title = "Quarter"                     # Title of the axis of categories
		chart.y_axis().title = "Million"                     # Title of the axis of values
		chart.legend_position = ChartLegendPosition.RIGHT    # Legend on the right of the plot
		chart.group_spacing = 30                             # Space between two groups of bars (percent)

		for label in ("Q1", "Q2", "Q3", "Q4"):
			chart.category(label)                            # One label per group of bars

		values = (
			(120, 150, 90, 200),
			(80, 110, 140, 60),
			(50, 70, 30, -40),                               # A negative bar goes under the zero line
		)                                                    # One line per series
		for name, series_values in zip(("North", "South", "West"), values):
			series = chart.add_series(name)                  # The color comes from the default palette
			for value in series_values:
				series.add(value)
		chart.series(2).add_missing()                        # A missing value displays no bar

		self.chart = chart                                   # Keeps the chart alive with the dialog


class SamplePieChart(Dialog):
	"""Pie chart with percentages"""

	def __init__(self):
		super().__init__()
		content = Column(self.content)                       # Stacks the chart vertically
		content.margin = 8                                   # Adds space around the sample content

		canvas = Canvas(content)                             # Charts are shapes drawn in a canvas
		canvas.size = (450, 380)                             # Reserves the room of the chart

		chart = PieChart(canvas)                             # Creates the chart in the canvas
		chart.size = (450, 380)                              # The chart fills the canvas
		chart.title = "Market share"                         # Title displayed above the plot
		chart.legend_position = ChartLegendPosition.RIGHT    # Legend on the right of the pie
		chart.percent_labels = True                          # Displays the percentage in the slices

		chart.add("Alpha", 40)                               # Name and value of each slice
		chart.add("Beta", 25)
		chart.add("Gamma", 20)
		chart.add("Delta", 10)
		chart.add("Epsilon", 5, int(Color.GRAY))             # A color can be forced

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
