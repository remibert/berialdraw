"""Python port of samples/sample_gradient.cpp"""
from pyberialdraw import *
from samples.sample_screen import SampleScreen


class SampleGradient(SampleScreen):
	"""Interactively adjust gradient endpoint colors and HSL lightness."""
	START_HUE_SLIDER = 8101
	STOP_HUE_SLIDER = 8102
	START_LIGHT_SLIDER = 8103
	STOP_LIGHT_SLIDER = 8104

	def __init__(self):
		super().__init__(scrollable_content=False)
		content = self.content

		self.start_hue = 0
		self.stop_hue = 255
		self.start_light = 50
		self.stop_light = 50
		color_label = Label(content)
		color_label.text = "Hue 0-255"
		self._create_slider(content, "Start", self.START_HUE_SLIDER, 255, self.start_hue)
		self._create_slider(content, "Stop", self.STOP_HUE_SLIDER, 255, self.stop_hue)
		self.color_panel = self._create_gradient_panel(content)
		self.color_gradient = LinearGradient()
		self.color_gradient.endpoints(0, 0, LinearGradient.MAX_VALUE, 0)
		self._update_color_gradient()

		light_label = Label(content)
		light_label.text = "Light 0-100"
		self._create_slider(content, "Start", self.START_LIGHT_SLIDER, 100, self.start_light)
		self._create_slider(content, "Stop", self.STOP_LIGHT_SLIDER, 100, self.stop_light)
		self.light_panel = self._create_gradient_panel(content)
		self.light_gradient = LinearGradient()
		self.light_gradient.endpoints(0, 0, LinearGradient.MAX_VALUE, 0)
		self.start_base_color = UIManager.colors().color(Color.PALETTE_RED)
		self.stop_base_color = UIManager.colors().color(Color.PALETTE_BLUE)
		self._update_light_gradient()

	def _create_gradient_panel(self, parent):
		panel = Pane(parent)
		panel.size = (320, 48)
		panel.color = Color.TRANSPARENT
		panel.border_color = Color.TRANSPARENT
		panel.thickness = 0
		panel.radius = 0
		return panel

	def _create_slider(self, parent, label_text, identifier, maximum, value):
		row = Row(parent)
		label = Label(row)
		label.text = label_text
		slider = Slider(row)
		slider.id = identifier
		slider.min_value = 0
		slider.max_value = maximum
		slider.value = value
		slider.on_slide = self._on_slide
		return slider

	def _on_slide(self, widget, event):
		identifier = widget.id
		value = event.value()
		if identifier == self.START_HUE_SLIDER:
			self.start_hue = value
			self._update_color_gradient()
		elif identifier == self.STOP_HUE_SLIDER:
			self.stop_hue = value
			self._update_color_gradient()
		elif identifier == self.START_LIGHT_SLIDER:
			self.start_light = value
			self._update_light_gradient()
		elif identifier == self.STOP_LIGHT_SLIDER:
			self.stop_light = value
			self._update_light_gradient()

	def _update_color_gradient(self):
		start_hue = (self.start_hue * 359 + 127) // 255
		stop_hue = (self.stop_hue * 359 + 127) // 255
		start = Hsl.to_rgb(start_hue, 100, 50)
		stop = Hsl.to_rgb(stop_hue, 100, 50)
		self.color_gradient.clear_stops()
		self.color_gradient.add_stop(0, start)
		self.color_gradient.add_stop(LinearGradient.MAX_VALUE, stop)
		self.color_panel.linear_gradient = self.color_gradient

	def _update_light_gradient(self):
		start_hue, start_saturation, _ = Hsl.from_rgb(self.start_base_color)
		stop_hue, stop_saturation, _ = Hsl.from_rgb(self.stop_base_color)
		start_color = Hsl.to_rgb(start_hue, start_saturation, self.start_light)
		stop_color = Hsl.to_rgb(stop_hue, stop_saturation, self.stop_light)
		self.light_gradient.clear_stops()
		self.light_gradient.add_stop(0, start_color)
		self.light_gradient.add_stop(LinearGradient.MAX_VALUE, stop_color)
		self.light_panel.linear_gradient = self.light_gradient


def sample_gradient(widget, event):
	"""Sample function to demonstrate gradient color and lightness controls."""
	sample = SampleGradient()
	sample.title("Gradient")
	sample.add_back_button("Back")
	sample.exec()
