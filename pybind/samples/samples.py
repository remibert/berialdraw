"""Python port of samples/samples.cpp"""
from pyberialdraw import *

from samples.sample_button import sample_button
from samples.sample_canvas import sample_canvas
from samples.sample_calendar import sample_calendar
from samples.sample_column import sample_column
from samples.sample_edit import sample_edit
from samples.sample_directory_dialog import sample_directory_dialog
from samples.sample_entry_dialog import sample_entry_dialog
from samples.sample_file_dialog import sample_file_dialog
from samples.sample_message_dialog import sample_message_dialog
from samples.sample_grid import sample_grid
from samples.sample_gradient import sample_gradient
from samples.sample_icon import sample_icon
from samples.sample_keyboard import sample_keyboard
from samples.sample_label import sample_label
from samples.sample_pane import sample_pane
from samples.sample_progress_bar import sample_progress_bar
from samples.sample_row import sample_row
from samples.sample_scrollview import sample_scroll_view
from samples.sample_slider import sample_slider
from samples.sample_separator import sample_separator
from samples.sample_spacer import sample_spacer
from samples.sample_switch import sample_switch
from samples.sample_window import sample_window
from samples.sample_speedometer import sample_speedometer
from samples.sample_theme import sample_palette
from samples.sample_tableview import sample_tableview
from samples.sample_treegrid import sample_treegrid
from samples.sample_treefile import sample_treefile
from samples.sample_picture import sample_picture
from samples.sample_roller import sample_roller
from samples.sample_combo import sample_combo
from samples.sample_timer import sample_timer
from samples.sample_date_entry import sample_date_entry
from samples.sample_color_picker import sample_color_picker
from samples.sample_list import sample_list
from samples.sample_tab_view import sample_tab_view
from samples.sample_popup import sample_popup
from samples.sample_chart import sample_line_chart, sample_bar_chart, sample_pie_chart


# Shared menu choices: ID, label, icon, tile color, callback.
menu_bindings = [
	("BarChart",    "$(ui.icons)/bar_chart.icn",          Color.PALETTE_RED,      sample_bar_chart),
	("Button",      "$(ui.icons)/view_agenda.icn",        Color.PALETTE_ORANGE,   sample_button),
	("Calendar",    "$(ui.icons)/calendar_month.icn",     Color.PALETTE_LIME,     sample_calendar),
	("Canvas",      "$(ui.icons)/draw_abstract.icn",      Color.PALETTE_YELLOW,   sample_canvas),
	("Column",      "$(ui.icons)/table_rows_narrow.icn",  Color.PALETTE_GREEN,    sample_column),
	("Combo",       "$(ui.icons)/sort.icn",               Color.PALETTE_JADE,     sample_combo),
	("DateEntry",   "$(ui.icons)/calendar_month.icn",     Color.PALETTE_BLUE,     sample_date_entry),
	("ColorPicker", "$(ui.icons)/palette.icn",            Color.PALETTE_FUSHIA,   sample_color_picker),
	("DirDialog",   "$(ui.icons)/folder_open.icn",        Color.PALETTE_BLUE,     sample_directory_dialog),
	("Edit",        "$(ui.icons)/text_fields_alt.icn",    Color.PALETTE_CYAN,     sample_edit),
	("EntryDlg",    "$(ui.icons)/text_fields_alt.icn",    Color.PALETTE_PURPLE,   sample_entry_dialog),
	("FileDialog",  "$(ui.icons)/file.icn",               Color.PALETTE_AZURE,    sample_file_dialog),
	("Gradient",    "$(ui.icons)/blur_linear.icn",        Color.PALETTE_ROSEWOOD, sample_gradient),
	("Grid",        "$(ui.icons)/grid_on.icn",            Color.PALETTE_VIOLET,   sample_grid),
	("Icon",        "$(ui.icons)/image.icn",              Color.PALETTE_FUSHIA,   sample_icon),
	("Keyboard",    "$(ui.icons)/keyboard.icn",           Color.PALETTE_ROSEWOOD, sample_keyboard),
	("Label",       "$(ui.icons)/format_size.icn",        Color.PALETTE_SAND,     sample_label),
	("LineChart",   "$(ui.icons)/bar_chart.icn",          Color.PALETTE_ASH,      sample_line_chart),
	("List",        "$(ui.icons)/sort.icn",               Color.PALETTE_PINK,     sample_list),
	("MessageDlg",  "$(ui.icons)/select_window.icn",      Color.PALETTE_INDIGO,   sample_message_dialog),
	("Pane",        "$(ui.icons)/featured_video.icn",     Color.PALETTE_GRAY,     sample_pane),
	("Picture",     "$(ui.icons)/image.icn",              Color.PALETTE_ZINC,     sample_picture),
	("PieChart",    "$(ui.icons)/filter_vintage.icn",     Color.PALETTE_SLATE,    sample_pie_chart),
	("Popup",       "$(ui.icons)/more_vert.icn",          Color.PALETTE_RED,      sample_popup),
	("ProgressBar", "$(ui.icons)/sliders.icn",            Color.PALETTE_ORANGE,   sample_progress_bar),
	("Roller",      "$(ui.icons)/menu_open.icn",          Color.PALETTE_ROSEWOOD, sample_roller),
	("Row",         "$(ui.icons)/calendar_view_week.icn", Color.PALETTE_YELLOW,   sample_row),
	("ScrollView",  "$(ui.icons)/scrollable_header.icn",  Color.PALETTE_LIME,     sample_scroll_view),
	("Separator",   "$(ui.icons)/remove.icn",             Color.PALETTE_AZURE,    sample_separator),
	("Slider",      "$(ui.icons)/tune.icn",               Color.PALETTE_GREEN,    sample_slider),
	("Spacer",      "$(ui.icons)/calendar_view_week.icn", Color.PALETTE_VIOLET,   sample_spacer),
	("Speedometer", "$(ui.icons)/speed.icn",              Color.PALETTE_AZURE,    sample_speedometer),
	("Switch",      "$(ui.icons)/toggle_on.icn",          Color.PALETTE_JADE,     sample_switch),
	("TableView",   "$(ui.icons)/grid_on.icn",            Color.PALETTE_BLUE,     sample_tableview),
	("TabView",     "$(ui.icons)/tab_group.icn",          Color.PALETTE_VIOLET,   sample_tab_view),
	("Timer",       "$(ui.icons)/timer.icn",              Color.PALETTE_CYAN,     sample_timer),
	("TreeFile",    "$(ui.icons)/folder_open.icn",        Color.PALETTE_PURPLE,   sample_treefile),
	("TreeGrid",    "$(ui.icons)/account_tree.icn",       Color.PALETTE_INDIGO,   sample_treegrid),
	("Window",      "$(ui.icons)/select_window.icn",      Color.PALETTE_CYAN,     sample_window),
	("Theme",       "$(ui.icons)/filter_vintage.icn",     Color.PALETTE_FUSHIA,   sample_palette),
]


class SampleMenuState:
	def __init__(self):
		self.result = None
		self.choice_id = 0
		self.position = Point()

	def on_menu_result(self, widget, event):
		self.result = event.result
		self.choice_id = event.choice_id
		self.position = event.position
		UIManager.desktop().quit()


def run_sample_menu(presentation):
	owner = Window()
	owner.size = (0, 0)
	dialog = MenuDialog(owner, presentation)
	state = SampleMenuState()
	owner.on_menu_dialog_result = state.on_menu_result
	dialog.title = "Samples"

	widgets = {}
	callbacks = {}
	for choice_id, (text, icon, background_color, callback) in enumerate(menu_bindings, 1):
		widgets[choice_id] = dialog.add_choice(
			choice_id, text, icon, UIManager.colors().color(background_color))
		callbacks[choice_id] = callback

	while True:
		state.result = None
		if not dialog.show():
			break
		UIManager.desktop().mainloop()
		if state.result != MenuDialogResult.SELECTED:
			break
		widget = widgets.get(state.choice_id)
		callback = callbacks.get(state.choice_id)
		if widget is not None and callback is not None:
			callback(widget, ClickEvent(state.position, widget))


def sample_icon_menu():
	"""Sample of icon-grid menu"""
	# UIManager.notifier().log()                   # Log all user events if it uncommented
	UIManager.style = "pearl"                       # Select the style pearl
	UIManager.appearance = "light"                  # Select the light appearance
	UIManager.palette = Color.PALETTE_LIME          # Select the color palette

	run_sample_menu(MenuPresentation.ICON_GRID)


def sample_menu():
	"""Sample of menu"""
	UIManager.style = "pearl"                       # Select the style pearl
	UIManager.appearance = "light"                  # Select the light appearance
	UIManager.palette = Color.PALETTE_LIME          # Select the color palette

	run_sample_menu(MenuPresentation.LIST)
