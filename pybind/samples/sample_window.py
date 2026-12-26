"""Python port of samples/sample_window.cpp"""
from pyberialdraw import *
from samples.dialog import Dialog


class SampleWindow(Dialog):
	"""Simple interface demonstrating overlapping top-level windows."""

	def __init__(self):
		super().__init__()
		self.window1 = Window()                                # First sub-window
		self.window2 = Window()                                # Second sub-window
		self.window3 = Window()                                # Third sub-window
		self.bottom_window = Window()                          # Bottom-aligned sub-window
		self.counter_labels = []
		self.counters = [1, 2, 3]

		# Configure the first overlapping sub-window
		self.window1.size = (280, 190)
		self.window1.position = (40, 70)
		self.counter_labels.append(self._configure_window(self.window1, "1"))

		# Configure the second overlapping sub-window
		self.window2.size = (280, 190)
		self.window2.position = (100, 130)
		self.counter_labels.append(self._configure_window(self.window2, "2"))

		# Configure the third overlapping sub-window
		self.window3.size = (280, 190)
		self.window3.position = (160, 190)
		self.counter_labels.append(self._configure_window(self.window3, "3"))

		# Configure a window aligned to the bottom and extended to screen width
		self.bottom_window.size = (100, 90)
		self.bottom_window.align = Align.ALIGN_BOTTOM
		self.bottom_window.extend = Extend.EXTEND_WIDTH
		self._configure_window(self.bottom_window, "Bottom")

		self.timer = Timer(self.window1)
		self.timer.interval = 1000
		self.timer.recurring = True
		self.timer.on_timeout = self._on_timer
		self.timer.start()

		# Bring any clicked top-level window to the foreground
		for window in (self.window1, self.window2, self.window3, self.bottom_window):
			window.on_click = self._on_window_click

	# Configure the pane, label, and button shared by all sample windows.
	def _configure_window(self, window, title):
		pane = Pane(window)                                    # Adds a pane container inside the window
		pane.radius = 15                                       # Sets the corner radius
		pane.thickness = 1                                     # Sets border thickness
		pane.color = Color.LIGHT_GRAY                          # Sets the pane background color
		pane.border_color = Color.PALETTE_BACK_COLOR_LIGHT_7   # Sets the border color
		pane.margin = 5                                        # Adds a margin around the pane

		column = Column(pane)                                  # Adds a column layout inside the pane
		label = Label(column)                                  # Adds a label inside the column
		label.text = title                                     # Sets the short window label
		label.margin = 5                                       # Adds a margin around the label

		button = Button(column)                                # Adds a button inside the column
		button.text = "Front"                                  # Sets the button text
		button.margin = 5                                      # Adds a margin around the button
		return label

	def _on_timer(self, _widget, event):
		for index, label in enumerate(self.counter_labels):
			self.counters[index] += event.elapsed_ticks
			label.text = str(self.counters[index])

	def _on_window_click(self, widget, _event):
		window = widget.root                                   # Gets the clicked top-level window
		window.front()                                         # Moves the clicked window to the foreground
		# Reassigning the color requests a redraw after changing z-order.
		window.color = window.color

	def _on_menu_quit(self, widget, event):
		if isinstance(widget, Button):
			# These extra top-level windows aren't cleaned up by Dialog.exec()
			self.timer.stop()
			UIManager.desktop().remove(self.window1)
			UIManager.desktop().remove(self.window2)
			UIManager.desktop().remove(self.window3)
			UIManager.desktop().remove(self.bottom_window)
		super()._on_menu_quit(widget, event)


def sample_window(widget, event):
	"""Sample function to show Window widget"""
	sample = SampleWindow()             # Creates a SampleWindow
	sample.title("Window sample")       # Add dialog title
	sample.add_back_button("Back")      # Add back button
	sample.exec()                       # Starts the interface and its main loop
