#pragma once

#include "berialdraw.hpp"
#include "sample_screen.hpp"


/** Sample of icon menu */
void sample_icon_menu();

/** Sample of menu */
void sample_menu();

// Sample function to show Button widget
void sample_button(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Column widget
void sample_column(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Row widget
void sample_row(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Separator widget
void sample_separator(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Spacer widget
void sample_spacer(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Grid widget
void sample_grid(berialdraw::Widget * widget, const berialdraw::ClickEvent & evtevt);

// Sample function to show linear gradient fills
void sample_gradient(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Canvas widget
void sample_canvas(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Label widget
void sample_label(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Edit widget
void sample_edit(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Icon widget
void sample_icon(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Pane widget
void sample_pane(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show ProgressBar widget
void sample_progress_bar(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Slider widget
void sample_slider(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Keyboard widget
void sample_keyboard(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show ScrollView widget
void sample_scroll_view(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Switch widget
void sample_switch(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Window widget
void sample_window(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show speedometer on canvas widget
void sample_speedometer(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show all colors palettes
void sample_palette(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show TableView widget
void sample_tableview(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show TreeGrid widget
void sample_treegrid(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show TreeFile widget
void sample_treefile(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show TabView widget
void sample_tab_view(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Picture widget
void sample_picture(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Combo widget date selection
void sample_combo(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show the Roller widget.
void sample_roller(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show the Timer widget.
void sample_timer(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Calendar widget
void sample_calendar(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show DateEntry widget
void sample_date_entry(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show ColorPicker and ColorSelector widgets
void sample_color_picker(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show LineChart
void sample_line_chart(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show BarChart
void sample_bar_chart(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show PieChart
void sample_pie_chart(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show List widget
void sample_list(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show Popup widget
void sample_popup(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show FileDialog
void sample_file_dialog(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show DirectoryDialog
void sample_directory_dialog(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show MessageBoxDialog
void sample_message_dialog(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Sample function to show TextInputDialog
void sample_entry_dialog(berialdraw::Widget * widget, const berialdraw::ClickEvent & evt);

// Simple example of a window displaying a clickable button with the text "hello world",
// the example contains the initialization of the library, as well as the deinitialization
void sample_hello_world();
