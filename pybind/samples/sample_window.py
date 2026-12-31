"""Python port of samples/sample_window.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleWindow(SampleScreen):
	"""Simple interface demonstrating overlapping top-level windows."""

	def __init__(self):
		super().__init__()
		self.window1 = Window()                                # First sub-window
		self.window2 = Window()                                # Second sub-window
		self.window3 = Window()                                # Third sub-window
		self.bottom_window = Window()                          # Bottom-aligned sub-window
		self.counter_labels = []
		self.counters = [1, 2, 3]
		self.drag_window = None
		self.last_touch_position = None
		self.drag_window_position = None
		self.drag_window_size = None
		self.drag_started = False

		# Configure the first overlapping sub-window
		self.window1.size = (280, 190)
		self.window1.position = (40, 70)
		self.counter_labels.append(self._configure_window(self.window1, "1"))

		# Configure the second overlapping sub-window
		self.window2.size = (280, 190)
		self.window2.position = (90, 110)
		self.counter_labels.append(self._configure_window(self.window2, "2"))

		# Configure the third overlapping sub-window
		self.window3.size = (280, 190)
		self.window3.position = (140, 150)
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

		# Bind activation and drag handling to each top-level window.
		for window in (self.window1, self.window2, self.window3, self.bottom_window):
			window.on_click = self._on_window_click
			window.on_touch = self._on_window_touch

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
		for widget in (pane, column, label, button):
			widget.on_touch = self._on_window_touch
		return label

	def _on_timer(self, _widget, event):
		for index, label in enumerate(self.counter_labels):
			self.counters[index] += event.elapsed_ticks
			label.text = str(self.counters[index])

	def _on_screen_shown(self):
		# Keep the independent top-level demo windows above the full-screen sample page.
		for window in (self.window1, self.window2, self.window3, self.bottom_window):
			window.front()

	def _on_window_click(self, widget, _event):
		window = widget.root                                   # Gets the clicked top-level window
		window.front()                                         # Moves the clicked window to the foreground
		# Reassigning the color requests a redraw after changing z-order.
		window.color = window.color

	def _on_window_touch(self, widget, event):
		if event.state() == TouchState.TOUCH_DOWN:
			window = widget.root
			if window in (self.window1, self.window2, self.window3, self.bottom_window):
				window.front()
				window.color = window.color
				self.drag_window = window
				self.last_touch_position = (event.position().x, event.position().y)
				self.drag_window_position = window.visible_position
				self.drag_window_size = window.visible_size
				self.drag_started = False
				UIManager.notifier().capture_touch(widget)
		elif self.drag_window is not None and event.state() == TouchState.TOUCH_MOVE:
			position = (event.position().x, event.position().y)
			delta_x = position[0] - self.last_touch_position[0]
			delta_y = position[1] - self.last_touch_position[1]
			self.drag_window_position = (
				self.drag_window_position[0] + delta_x,
				self.drag_window_position[1] + delta_y)
			if not self.drag_started:
				self.drag_window.size = self.drag_window_size
				self.drag_started = True
			self.drag_window.position = self.drag_window_position
			self.last_touch_position = position
		elif self.drag_window is not None and event.state() == TouchState.TOUCH_UP:
			UIManager.notifier().release_touch(widget)
			self.drag_window = None
			self.drag_started = False

	def _on_screen_closed(self):
		# These extra top-level windows are not children of the navigated sample screen.
		self.timer.stop()
		UIManager.desktop().remove(self.window1)
		UIManager.desktop().remove(self.window2)
		UIManager.desktop().remove(self.window3)
		UIManager.desktop().remove(self.bottom_window)
		super()._on_screen_closed()


def sample_window(widget, event):
	"""Sample function to show Window widget"""
	sample = SampleWindow()             # Creates a SampleWindow
	sample.title("Window sample")       # Add dialog title
	sample.add_back_button("Back")      # Add back button
	sample.exec()                       # Starts the interface and its main loop
