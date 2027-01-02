#pragma once

namespace berialdraw
{
	/**
	 * @brief Centralized JSON key names used in style serialization/unserialization
	 */
	class StyleNames
	{
	public:
		// Generic keys
		static constexpr char KEY_NAME[] = "name";
		static constexpr char KEY_KEY[] = "key";
		static constexpr char KEY_ID[] = "id";
		static constexpr char KEY_TO[] = "to";
		static constexpr char KEY_MAPPING[] = "mapping";
		static constexpr char KEY_MAPPINGS[] = "mappings";

		// StyleItem
		static constexpr char STYLE_STYLES[] = "styles";
		static constexpr char STYLE_NAME[] = "name";
		static constexpr char STYLE_PROPERTIES[] = "properties";

		// Border style
		static constexpr char BORDER_RADIUS[] = "radius";
		static constexpr char BORDER_THICKNESS[] = "thickness";
		static constexpr char BORDER_COLOR[] = "border_color";
		static constexpr char BORDER_FOCUS_COLOR[] = "focus_color";
		static constexpr char BORDER_FOCUS_GAP[] = "focus_gap";
		static constexpr char BORDER_FOCUS_THICKNESS[] = "focus_thickness";

		// Checkbox style
		static constexpr char CHECKBOX_PADDING[] = "check_padding";
		static constexpr char CHECKBOX_COLOR[] = "check_color";
		static constexpr char CHECKBOX_MARK[] = "check_mark";
		static constexpr char CHECKBOX_SIZE[] = "checkbox_size";
		static constexpr char CHECKBOX_TEXT_PADDING[] = "text_padding";

		// Combo style
		static constexpr char COMBO_EDITABLE[] = "editable";
		static constexpr char COMBO_BUTTON_WIDTH[] = "button_width";
		static constexpr char COMBO_MAX_POPUP_HEIGHT[] = "max_popup_height";

		// Roller style
		static constexpr char ROLLER_WHEEL_COLOR[] = "wheel_color";
		static constexpr char ROLLER_TEXT_COLOR[] = "text_color";
		static constexpr char ROLLER_SELECTED_COLOR[] = "selected_color";
		static constexpr char ROLLER_SELECTED_TEXT_COLOR[] = "selected_text_color";
		static constexpr char ROLLER_POPUP_CLOSE_DELAY[] = "popup_close_delay";

		// Common style
		static constexpr char COMMON_COLOR[] = "color";
		static constexpr char COMMON_LINEAR_GRADIENT[] = "linear_gradient";
		static constexpr char COMMON_LIGHT[] = "light";
		static constexpr char COMMON_SATURATION[] = "saturation";
		static constexpr char COMMON_HIDDEN[] = "hidden";
		static constexpr char COMMON_COLLAPSED[] = "collapsed";
		static constexpr char COMMON_ANGLE[] = "angle";
		static constexpr char COMMON_POSITION[] = "position";
		static constexpr char COMMON_SIZE[] = "size";
		static constexpr char COMMON_MARGIN[] = "margin";
		static constexpr char COMMON_CENTER[] = "center";
		static constexpr char COMMON_ALIGN[] = "align";
		static constexpr char GRADIENT_TYPE[] = "type";
		static constexpr char GRADIENT_FROM[] = "from";
		static constexpr char GRADIENT_TO[] = "to";
		static constexpr char GRADIENT_X[] = "x";
		static constexpr char GRADIENT_Y[] = "y";
		static constexpr char GRADIENT_STOPS[] = "stops";
		static constexpr char GRADIENT_OFFSET[] = "offset";
		static constexpr char GRADIENT_COLOR[] = "color";

		// Edit style
		static constexpr char EDIT_MAX_LINES[] = "max_lines";
		static constexpr char EDIT_MAX_COLUMNS[] = "max_columns";
		static constexpr char EDIT_SELECT_COLOR[] = "select_color";
		static constexpr char EDIT_CURSOR_COLOR[] = "cursor_color";
		static constexpr char EDIT_PLACEHOLDER_COLOR[] = "place_holder_color";
		static constexpr char EDIT_PASSWORD[] = "password";
		static constexpr char EDIT_PLACEHOLDER[] = "place_holder";
		static constexpr char EDIT_NO_CONTEXT_MENU[] = "no_context_menu";

		// Icon style
		static constexpr char ICON_FILENAME[] = "filename";
		static constexpr char ICON_COLOR[] = "icon_color";
		static constexpr char ICON_FRAME_SIZE[] = "icon_frame_size";
		static constexpr char ICON_PADDING[] = "icon_padding";
		static constexpr char ICON_TEXT_PADDING[] = "text_padding";

		// Line style
		static constexpr char LINE_POINT1[] = "point1";
		static constexpr char LINE_POINT2[] = "point2";

		// Pie style
		static constexpr char PIE_SWEEP_ANGLE[] = "sweep_angle";
		static constexpr char PIE_START_ANGLE[] = "start_angle";
		static constexpr char PIE_ROPE[] = "rope";

		// Range style (used by both Progress Bar and Slider)
		static constexpr char RANGE_VALUE[] = "value";
		static constexpr char RANGE_MIN_VALUE[] = "min_value";
		static constexpr char RANGE_MAX_VALUE[] = "max_value";
		static constexpr char RANGE_STEP_VALUE[] = "step_value";

		// Progress bar style
		static constexpr char PROGRESSBAR_TRACK_COLOR[] = "track_color";
		static constexpr char PROGRESSBAR_FILL_COLOR[] = "fill_color";
		static constexpr char PROGRESSBAR_TRACK_SIZE[] = "track_size";
		static constexpr char PROGRESSBAR_FILL_SIZE[] = "fill_size";

		// Radio style
		static constexpr char RADIO_PADDING[] = "radio_padding";
		static constexpr char RADIO_COLOR[] = "radio_color";
		static constexpr char RADIO_MARK[] = "radio_mark";
		static constexpr char RADIO_GROUP[] = "group";
		static constexpr char RADIO_SIZE[] = "radio_size";
		static constexpr char RADIO_TEXT_PADDING[] = "text_padding";

		// Scroll view style
		static constexpr char SCROLLVIEW_SIZE[] = "scroll_size";
		static constexpr char SCROLLVIEW_POSITION[] = "scroll_position";
		static constexpr char SCROLLVIEW_DIRECTION[] = "scroll_direction";

		// Slider style
		static constexpr char SLIDER_TRACK_COLOR[] = "track_color";
		static constexpr char SLIDER_HANDLE_COLOR[] = "handle_color";
		static constexpr char SLIDER_TRACK_SIZE[] = "track_size";
		static constexpr char SLIDER_HANDLE_SIZE[] = "handle_size";

		// Switch style
		static constexpr char SWITCH_THUMB_PADDING[] = "thumb_padding";
		static constexpr char SWITCH_ON_TRACK_COLOR[] = "on_track_color";
		static constexpr char SWITCH_OFF_TRACK_COLOR[] = "off_track_color";
		static constexpr char SWITCH_THUMB_COLOR[] = "thumb_color";
		static constexpr char SWITCH_SIZE[] = "switch_size";
		static constexpr char SWITCH_TEXT_PADDING[] = "text_padding";

		// Table view style
		static constexpr char TABLEVIEW_ALTERNATING_ROW_COLOR_1[] = "alternating_row_color_1";
		static constexpr char TABLEVIEW_ALTERNATING_ROW_COLOR_2[] = "alternating_row_color_2";
		static constexpr char TABLEVIEW_HEADER_VISIBLE[] = "header_visible";
		static constexpr char TABLEVIEW_HEADER_HEIGHT[] = "header_height";
		static constexpr char TABLEVIEW_HEADER_COLOR[] = "header_color";
		static constexpr char TABVIEW_TAB_POSITION[] = "tab_position";
		static constexpr char TABVIEW_TAB_MARGIN[] = "tab_margin";

		// TreeGrid style
		static constexpr char TREEGRID_SELECTION_MODE[] = "selection_mode";
		static constexpr char TREEGRID_INDENTATION[] = "indentation";
		static constexpr char TREEGRID_ROW_HEIGHT[] = "row_height";
		static constexpr char TREEGRID_HEADER_HEIGHT[] = "header_height";
		static constexpr char TREEGRID_CELL_SPACING[] = "cell_spacing";
		static constexpr char TREEGRID_HEADER_TEXT_PADDING[] = "header_text_padding";
		static constexpr char TREEGRID_ROW_PADDING[] = "row_padding";
		static constexpr char TREEGRID_SORT_ASCENDING_ICON[] = "sort_ascending_icon";
		static constexpr char TREEGRID_SORT_DESCENDING_ICON[] = "sort_descending_icon";
		static constexpr char TREEGRID_HEADER_COLOR[] = "header_color";
		static constexpr char TREEGRID_GRID_VISIBLE[] = "grid_visible";
		static constexpr char TREEGRID_GRID_COLOR[] = "grid_color";
		static constexpr char TREEGRID_GRID_THICKNESS[] = "grid_thickness";
		static constexpr char TREEGRID_ALTERNATING_ROW_COLOR_1[] = "alternating_row_color_1";
		static constexpr char TREEGRID_ALTERNATING_ROW_COLOR_2[] = "alternating_row_color_2";
		static constexpr char TREEGRID_COLUMNS[] = "columns";
		static constexpr char TREEGRID_HIERARCHY_COLUMN[] = "hierarchy_column";
		static constexpr char TREEGRID_SORT_COLUMN[] = "sort_column";
		static constexpr char TREEGRID_SORT_DIRECTION[] = "sort_direction";
		static constexpr char TREEGRID_ROOTS[] = "roots";
		static constexpr char TREEFILE_DIRECTORY[] = "tree_file_directory";
		static constexpr char TREEFILE_SHOW_FILES[] = "tree_file_show_files";
		static constexpr char TREEFILE_SHOW_HIDDEN_FILES[] = "tree_file_show_hidden_files";
		static constexpr char TREEFILE_FILTER[] = "tree_file_filter";
		static constexpr char TREEGRID_COLUMN_ID[] = "id";
		static constexpr char TREEGRID_COLUMN_TITLE[] = "title";
		static constexpr char TREEGRID_COLUMN_WIDTH[] = "width";
		static constexpr char TREEGRID_COLUMN_MIN_WIDTH[] = "min_width";
		static constexpr char TREEGRID_COLUMN_MAX_WIDTH[] = "max_width";
		static constexpr char TREEGRID_COLUMN_RESIZABLE[] = "resizable";
		static constexpr char TREEGRID_COLUMN_SORT_MODE[] = "sort_mode";

		// TreeItem style
		static constexpr char TREEITEM_SELECTED_COLOR[] = "selected_color";
		static constexpr char TREEITEM_SELECTED_TEXT_COLOR[] = "selected_text_color";
		static constexpr char TREEITEM_ROW_TEXT_COLOR[] = "row_text_color";
		static constexpr char TREEITEM_HOVER_COLOR[] = "hover_color";
		static constexpr char TREEITEM_HOVER_TEXT_COLOR[] = "hover_text_color";
		static constexpr char TREEITEM_DISABLED_COLOR[] = "disabled_color";
		static constexpr char TREEITEM_DISABLED_TEXT_COLOR[] = "disabled_text_color";
		static constexpr char TREEITEM_EXPANDER_COLOR[] = "expander_color";
		static constexpr char TREEITEM_EXPANDER_SELECTED_COLOR[] = "expander_selected_color";
		static constexpr char TREEITEM_EXPANDED_ICON[] = "expanded_icon";
		static constexpr char TREEITEM_COLLAPSED_ICON[] = "collapsed_icon";
		static constexpr char TREEITEM_SHOW_ICONS[] = "show_icons";
		static constexpr char TREEITEM_FOLDER_OPEN_ICON[] = "folder_open_icon";
		static constexpr char TREEITEM_FOLDER_CLOSED_ICON[] = "folder_closed_icon";
		static constexpr char TREEITEM_LEAF_ICON[] = "leaf_icon";
		static constexpr char TREEITEM_ICON[] = "icon";
		static constexpr char TREEITEM_CELLS[] = "cells";
		static constexpr char TREEITEM_CHILDREN[] = "children";
		static constexpr char TREEITEM_NODE_ID[] = "id";
		static constexpr char TREEITEM_TEXT[] = "text";
		static constexpr char TREEITEM_EXPANDED[] = "expanded";
		static constexpr char TREEITEM_SELECTED[] = "selected";
		static constexpr char TREEITEM_ENABLED[] = "enabled";
		static constexpr char TREEITEM_HIDDEN[] = "hidden";

		// Calendar style
		static constexpr char CALENDAR_DATE_YEAR[] = "year";
		static constexpr char CALENDAR_DATE_MONTH[] = "month";
		static constexpr char CALENDAR_DATE_DAY[] = "day";
		static constexpr char CALENDAR_WEEKDAY_TEXT_COLOR[] = "weekday_text_color";
		static constexpr char CALENDAR_WEEKDAY_FONT_SIZE[] = "weekday_font_size";
		static constexpr char CALENDAR_OUTSIDE_DAY_TEXT_COLOR[] = "outside_day_text_color";
		static constexpr char CALENDAR_DAY_TEXT_COLOR[] = "day_text_color";
		static constexpr char CALENDAR_DAY_FONT_SIZE[] = "day_font_size";
		static constexpr char CALENDAR_DAY_BACK_COLOR[] = "day_back_color";
		static constexpr char CALENDAR_DAY_SELECTED_TEXT_COLOR[] = "day_selected_text_color";
		static constexpr char CALENDAR_DAY_SELECTED_BACK_COLOR[] = "day_selected_back_color";
		static constexpr char CALENDAR_WEEKDAY_BACK_COLOR[] = "weekday_back_color";
		static constexpr char CALENDAR_OUTSIDE_DAY_BACK_COLOR[] = "outside_day_back_color";
		static constexpr char CALENDAR_GRID_THICKNESS[] = "grid_thickness";
		static constexpr char CALENDAR_DAY_BORDER_COLOR[] = "day_border_color";
		static constexpr char CALENDAR_DAY_BORDER_THICKNESS[] = "day_border_thickness";

		// Grid style
		static constexpr char GRIDSTYLE_GRID_COLOR[] = "grid_color";
		static constexpr char GRIDSTYLE_GRID_VISIBLE[] = "grid_visible";
		static constexpr char GRIDSTYLE_HORIZONTAL_THICKNESS[] = "horizontal_thickness";
		static constexpr char GRIDSTYLE_VERTICAL_THICKNESS[] = "vertical_thickness";

		// Cell style
		static constexpr char CELLSTYLE_ROW_SELECTOR[] = "row_selector";
		static constexpr char CELLSTYLE_COLUMN_SELECTOR[] = "column_selector";

		// Cells style
		static constexpr char CELLSTYLES_CELLS[] = "cells";

		// Colors style
		static constexpr char COLORS_COLORS[] = "colors";

		// Text style
		static constexpr char TEXT_CONTENT[] = "text";
		static constexpr char TEXT_FONT_FAMILY[] = "font_familly";
		static constexpr char TEXT_COLOR[] = "text_color";
		static constexpr char TEXT_FONT_SIZE[] = "font_size";
		static constexpr char TEXT_ALIGN[] = "text_align";
		static constexpr char TEXT_PADDING[] = "padding";
		static constexpr char TEXT_SKETCH[] = "sketch";
		static constexpr char TEXT_PATH[] = "path";

		// Scrollbar style
		static constexpr char SCROLLBAR_VISIBLE    [] = "scrollbar_visible";
		static constexpr char SCROLLBAR_THUMB_COLOR[] = "scrollbar_thumb_color";
		static constexpr char SCROLLBAR_WIDTH[]       = "scrollbar_width";
		static constexpr char SCROLLBAR_RADIUS[]      = "scrollbar_radius";
		static constexpr char SCROLLBAR_MARGIN[]      = "scrollbar_margin";

		// List style
		static constexpr char LISTSTYLE_SELECTION_MODE[] = "selection_mode";

		// Widget style
		static constexpr char WIDGET_CELL[] = "cell";
		static constexpr char WIDGET_ROW[] = "row";
		static constexpr char WIDGET_COLUMN[] = "column";
		static constexpr char WIDGET_PRESSED[] = "pressed";
		static constexpr char WIDGET_CHECKED[] = "checked";
		static constexpr char WIDGET_FOCUSABLE[] = "focusable";
		static constexpr char WIDGET_PARENT_FOCUSABLE[] = "parent_focusable";
		static constexpr char WIDGET_SELECTABLE[] = "selectable";
		static constexpr char WIDGET_FOCUSED[] = "focused";
		static constexpr char WIDGET_SELECTED[] = "selected";
		static constexpr char WIDGET_PRESSABLE[] = "pressable";
		static constexpr char WIDGET_FLOW[] = "flow";
		static constexpr char WIDGET_MIN_SIZE[] = "min_size";
		static constexpr char WIDGET_MAX_SIZE[] = "max_size";
		static constexpr char WIDGET_STYLE[] = "style";
		static constexpr char WIDGET_BORDERS[] = "borders";
		static constexpr char WIDGET_INHERITED_FOCUS_COLOR[] = "inherited_focus_color";
		static constexpr char WIDGET_ENABLED[] = "enabled";

		// Window style
		static constexpr char WIDGET_STYLE_PREFIX[] = "widget";
		static constexpr char WINDOW_SHADOW_COLOR[] = "shadow_color";
		static constexpr char WINDOW_SHADOW_THICKNESS[] = "shadow_thickness";
		
		// List item style
		static constexpr char LIST_ITEM_LEADING[] = "leading";
		static constexpr char LIST_ITEM_TRAILING[] = "trailing";
		static constexpr char LIST_ITEM_SELECTED_COLOR[] = "selected_color";
		static constexpr char LIST_ITEM_SELECTED_TEXT_COLOR[] = "selected_text_color";
		static constexpr char LIST_ITEM_BORDER_COLOR[] = "border_color";


		// Timer style
		static constexpr char TIMER_INTERVAL[] = "interval";
		static constexpr char TIMER_RECURRING[] = "recurring";
		static constexpr char TIMER_ACTIVE[] = "active";

		// Extend (used in CommonStyle and WidgetStyle)
		static constexpr char EXTEND[] = "extend";

		// Size Policy (used in WidgetStyle)
		static constexpr char SIZE_POLICY[] = "size_policy";

		// Picture style
		static constexpr char PICTURE_FILENAME[] = "filename";
		static constexpr char PICTURE_ALPHA[] = "alpha";
		static constexpr char PICTURE_FIT_MODE[] = "fit_mode";

		// Sketch
		static constexpr char SKETCH_COLOR[] = "color";
		static constexpr char SKETCH_PATH[] = "path";
		static constexpr char SKETCH_FILENAME[] = "filename";
		static constexpr char SKETCH_RESOLUTION[] = "resolution";
		static constexpr char SKETCH_PATHS[] = "paths";
		static constexpr char SKETCH_ZOOM[] = "zoom";

		// Margin
		static constexpr char MARGIN_TOP[] = "top";
		static constexpr char MARGIN_LEFT[] = "left";
		static constexpr char MARGIN_BOTTOM[] = "bottom";
		static constexpr char MARGIN_RIGHT[] = "right";

		// Point
		static constexpr char POINT_X[] = "x";
		static constexpr char POINT_Y[] = "y";

		// Size
		static constexpr char SIZE_WIDTH[] = "width";
		static constexpr char SIZE_HEIGHT[] = "height";

		// Widget types
		static constexpr char TYPE_BUTTON[] = "button";
		static constexpr char TYPE_CANVAS[] = "canvas";
		static constexpr char TYPE_CALENDAR[] = "calendar";
		static constexpr char TYPE_CHECKBOX[] = "checkbox";
		static constexpr char TYPE_COLUMN[] = "column";
		static constexpr char TYPE_COMBO[] = "combo";
		static constexpr char TYPE_COLOR_PICKER[] = "color_picker";
		static constexpr char TYPE_COLOR_SELECTOR[] = "color_selector";
		static constexpr char TYPE_DATE_ENTRY[] = "date_entry";
		static constexpr char TYPE_EDIT[] = "edit";
		static constexpr char TYPE_FILE_DIALOG[] = "file_dialog";
		static constexpr char TYPE_DIRECTORY_DIALOG[] = "directory_dialog";
		static constexpr char TYPE_DIALOG[] = "dialog";
		static constexpr char TYPE_GRID[] = "grid";
		static constexpr char TYPE_ICON[] = "icon";
		static constexpr char TYPE_KEYBOARD[] = "keyboard";
		static constexpr char TYPE_LABEL[] = "label";
		static constexpr char TYPE_LIST[] = "list";
		static constexpr char TYPE_LIST_ITEM[] = "list_item";
		static constexpr char TYPE_MENU_DIALOG[] = "menu_dialog";
		static constexpr char TYPE_MESSAGE_BOX_DIALOG[] = "message_box";
		static constexpr char TYPE_PANE[] = "pane";
		static constexpr char TYPE_PICTURE[] = "picture";
		static constexpr char TYPE_PROGRESS_BAR[] = "progress_bar";
		static constexpr char TYPE_RADIO[] = "radio";
		static constexpr char TYPE_ROLLER[] = "roller";
		static constexpr char TYPE_ROW[] = "row";
		static constexpr char TYPE_SCROLL_VIEW[] = "scroll_view";
		static constexpr char TYPE_SEPARATOR[] = "separator";
		static constexpr char TYPE_SLIDER[] = "slider";
		static constexpr char TYPE_SPACER[] = "spacer";
		static constexpr char TYPE_SWITCH[] = "switch";
		static constexpr char TYPE_TEXT_INPUT_DIALOG[] = "text_input_dialog";
		static constexpr char TYPE_TAB[] = "tab";
		static constexpr char TYPE_TAB_VIEW[] = "tab_view";
		static constexpr char TYPE_TABLE_VIEW[] = "table_view";
		static constexpr char TYPE_TREE_GRID[] = "tree_grid";
		static constexpr char TYPE_TREE_FILE[] = "tree_file";
		static constexpr char TYPE_TREE_ITEM[] = "tree_item";
		static constexpr char TYPE_TIMER[] = "timer";
		static constexpr char TYPE_WINDOW[] = "window";

		// Widget serialization
		static constexpr char WIDGET_TYPE[] = "type";
		static constexpr char WIDGET_CHILDREN[] = "children";
		static constexpr char WIDGET_LAYOUT[] = "widget_layout";
		static constexpr char WIDGET_POPUP_LAYOUT[] = "popup_layout";
		static constexpr char SPACER_DIRECTION[] = "direction";
		static constexpr char SEPARATOR_DIRECTION[] = "direction";
		static constexpr char EDIT_MASK[] = "mask";
		static constexpr char DATE_ENTRY_FORMAT[] = "date_format";
	};
}
