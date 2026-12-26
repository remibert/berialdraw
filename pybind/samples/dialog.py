"""Shared sample dialog used by the Python widget demonstrations."""
from pyberialdraw import *


class Dialog:
	"""Simple sample window with a header, content area, and blocking demo loop."""
	_PALETTE_COLORS = [
		Color.PALETTE_RED, Color.PALETTE_ORANGE, Color.PALETTE_YELLOW, Color.PALETTE_LIME,
		Color.PALETTE_GREEN, Color.PALETTE_JADE, Color.PALETTE_CYAN, Color.PALETTE_AZURE,
		Color.PALETTE_BLUE, Color.PALETTE_INDIGO, Color.PALETTE_PURPLE, Color.PALETTE_VIOLET,
		Color.PALETTE_FUSHIA, Color.PALETTE_PINK, Color.PALETTE_ROSEWOOD, Color.PALETTE_SAND,
		Color.PALETTE_ASH, Color.PALETTE_GRAY, Color.PALETTE_ZINC, Color.PALETTE_SLATE,
	]

	def __init__(self, scrollable_content=True):
		self.window = Window()
		self.main_layout = Column(self.window)

		self.header = Pane(self.main_layout)
		self.header.color = Color.HEADER_COLOR
		self.header.size_policy = SizePolicy.SHRINK_HEIGHT

		if scrollable_content:
			scroll = ScrollView(self.main_layout)
			scroll.scroll_direction = ScrollDirection.SCROLL_VERTICAL
			self.content = scroll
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

	def _on_menu_quit(self, widget, event):
		if isinstance(widget, Button):
			self.selected = "<quit>"
			UIManager.desktop().remove(self.window)
		UIManager.desktop().quit()

	def title(self, text):
		label = Label(self.header)
		label.text = text
		label.text_color = Color.HEADER_TEXT_COLOR

	def add_back_button(self, text):
		button = Button(self.header)
		button.text = f"< {text}"
		button.text_color = Color.HEADER_TEXT_COLOR
		button.text_align = Align.ALIGN_LEFT
		button.border_color = Color.TRANSPARENT
		button.color = Color.TRANSPARENT
		button.thickness = 0
		button.align = Align.ALIGN_LEFT
		button.extend = Extend.EXTEND_HEIGHT
		button.on_click = self._on_menu_quit
		button.focusable = False

	def exec(self):
		self.selected = ""
		UIManager.desktop().mainloop()
		return self.selected
