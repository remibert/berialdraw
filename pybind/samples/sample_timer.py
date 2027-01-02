"""Python port of samples/sample_timer.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleTimer(SampleScreen):
	"""Display a counter updated once per second."""

	def __init__(self):
		super().__init__(scrollable_content=False)
		self.seconds = 0

		self.counter = Label(self.content)
		self.counter.align = Align.CENTER
		self.counter.text = "Time elapsed: 0 s"

		self.timer = Timer(self.window)
		self.timer.interval = 1000
		self.timer.recurring = True
		self.timer.on_timeout = self._on_timer
		self.timer.start()

	def _on_timer(self, _widget, event):
		self.seconds += event.elapsed_ticks
		self.counter.text = f"Time elapsed: {self.seconds} s"

	def _cleanup_sample(self):
		self.timer.stop()


def sample_timer(_widget, _event):
	"""Sample function to show Timer widget"""
	sample = SampleTimer()
	sample.title("Timer sample")
	sample.add_back_button("Back")
	sample.exec()