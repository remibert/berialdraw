"""Shared navigable screen host used by the Python widget demonstrations."""
from pyberialdraw import *


class SampleScreen:
	"""ScreenBase page and Navigator host for an interactive Python sample."""
	_PALETTE_COLORS = [
		Color.PALETTE_RED, Color.PALETTE_ORANGE, Color.PALETTE_YELLOW, Color.PALETTE_LIME,
		Color.PALETTE_GREEN, Color.PALETTE_JADE, Color.PALETTE_CYAN, Color.PALETTE_AZURE,
		Color.PALETTE_BLUE, Color.PALETTE_INDIGO, Color.PALETTE_PURPLE, Color.PALETTE_VIOLET,
		Color.PALETTE_FUSHIA, Color.PALETTE_PINK, Color.PALETTE_ROSEWOOD, Color.PALETTE_SAND,
		Color.PALETTE_ASH, Color.PALETTE_GRAY, Color.PALETTE_ZINC, Color.PALETTE_SLATE,
	]

	def __init__(self, scrollable_content=True):
		self.owner = Window()
		self.navigator = Navigator(self.owner)
		self.screen = ScreenBase(self.owner)
		self.navigator.on_empty(self._on_screen_closed)

		# Keep legacy sample field names while the actual page is hosted by ScreenBase.
		self.window = self.screen
		self.main_layout = self.screen.content
		self.back_button = self.screen.back_button
		if scrollable_content:
			self.content = ScrollView(self.main_layout)
			self.content.scroll_direction = ScrollDirection.SCROLL_VERTICAL
			self.content.align = Align.ALIGN_TOP
		else:
			self.content = Column(self.main_layout)
			self.content.size_policy = SizePolicy.ENLARGE_ALL

		self.selected = ""
		self._backcolor_index = 0

	def _next_backcolor(self):
		color = UIManager.colors().color(self._PALETTE_COLORS[self._backcolor_index])
		self._backcolor_index = (self._backcolor_index + 1) % len(self._PALETTE_COLORS)
		return color

	def _on_screen_closed(self):
		self.selected = "<quit>"
		UIManager.desktop().quit()

	def _on_screen_shown(self):
		"""Hook called after the screen is pushed and before the event loop starts."""
		pass

	def title(self, text):
		self.screen.title = text

	def add_back_button(self, text):
		self.screen.back_text(text)

	def exec(self):
		self.selected = ""
		try:
			if self.navigator.push(self.screen):
				self._on_screen_shown()
				UIManager.desktop().mainloop()
			return self.selected
		finally:
			self._cleanup_sample()
			self.navigator.on_empty(None)
			self.navigator.clear()
			screen = self.screen
			owner = self.owner
			self.screen = None
			self.window = None
			self.owner = None
			UIManager.desktop().remove(screen)
			UIManager.desktop().remove(owner)

	def _cleanup_sample(self):
		"""Release sample-specific resources after the event loop has returned."""
		pass