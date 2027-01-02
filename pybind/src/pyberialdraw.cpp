#include "pybind/pyberialdraw.hpp"

namespace py = pybind11;
using namespace berialdraw;

PYBIND11_MODULE(pyberialdraw, m) {
    m.doc() = "Berialdraw Python bindings";
    
    // Initialize bd_printf to redirect to Python's print automatically
    redirect_print();
    
    // Bind font classes first (fundamental classes)
    bind_font(m);
    bind_fonts(m);
    
    // Bind tool classes next (fundamental classes)
    bind_string(m);
    bind_file(m);
    bind_directory(m);
    bind_json(m);
    bind_settings(m);
    bind_language(m);
    bind_date(m);
    bind_clipboard(m);
    bind_hsl(m);
    
    // Bind vector classes next (fundamental classes)
    bind_point(m);
    bind_size(m);
    bind_area(m);
    bind_margin(m);
    bind_size_policy(m);
    bind_linear_gradient(m);
    bind_extend(m);
    bind_align(m);
    bind_image_fit_mode(m);
    bind_scroll_direction(m);
    
    // Bind styles next (base classes)
    bind_style(m);
    bind_calendar_style(m);
    bind_styles(m);
    bind_color(m);
    bind_colors(m);
    bind_common_style(m);
    bind_widget_style(m);
    bind_padding_style(m);
    bind_text_style(m);
    bind_border_style(m);
    bind_line_style(m);
    bind_icon_style(m);
    bind_round_style(m);
    bind_slider_style(m);
    bind_switch_style(m);
    bind_checkbox_style(m);
    bind_radio_style(m);
    bind_progress_bar_style(m);
    bind_edit_style(m);
    bind_combo_style(m);
    bind_roller_style(m);
    bind_pie_style(m);
    bind_scroll_view_style(m);
    bind_scrollbar_style(m);
    bind_table_view_style(m);
    bind_tab_view_style(m);
    bind_grid_style(m);
    bind_cell_style(m);
    bind_cells_style(m);
    bind_picture_style(m);
    bind_timer_style(m);
    bind_list_item_style(m);
    bind_list_style(m);
    bind_list_selection_mode(m);
    bind_tree_grid_style(m);
    bind_tree_item_style(m);
    
    // Bind framebuf classes
    bind_framebuf(m);
    bind_argb8888(m);
    
    // Bind device classes
    bind_device(m);
    bind_device_screen(m);
    // Bind shape classes  
    bind_shape(m);
    bind_polygon(m);
    bind_marker(m);
    bind_rect(m);
    bind_line(m);
    bind_grid_shape(m);
    bind_circle(m);
    bind_triangle(m);
    bind_square(m);
    bind_cross(m);
    bind_star(m);
    bind_text(m);
    bind_pie(m);
    bind_compass(m);
    bind_poly_lines(m);
    bind_poly_points(m);
    bind_sketch(m);
    bind_image(m);
    
    // Bind chart classes (styles and series before the charts)
    bind_chart_style(m);
    bind_chart_axis(m);
    bind_chart_series(m);
    bind_chart(m);
    bind_cartesian_chart(m);
    bind_line_chart(m);
    bind_bar_chart(m);
    bind_pie_chart(m);
    
    // Event bindings
    bind_event(m);
    bind_click_event(m);
    bind_key_event(m);
    bind_check_event(m);
    bind_select_event(m);
    bind_text_event(m);
    bind_selection_event(m);
    bind_slide_event(m);
    bind_scroll_event(m);
    bind_focus_event(m);
    bind_touch_event(m);
    bind_timer_event(m);
    bind_calendar_event(m);
    bind_color_event(m);
    bind_file_dialog_event(m);
    bind_directory_dialog_event(m);
    bind_menu_dialog_event(m);
    bind_message_box_dialog_event(m);
    bind_text_input_dialog_event(m);
    bind_event_managers(m);
    bind_notifier(m);
    
    // Bind widget classes (derived classes)
    bind_widget(m);
    bind_button(m);
    bind_tab(m);
    bind_tab_view(m);
    bind_label(m);
    bind_window(m);
    bind_canvas(m);
    bind_entry(m);
    bind_edit(m);
    bind_combo(m);
    bind_roller(m);
    bind_slider(m);
    bind_progress_bar(m);
    bind_row(m);
    bind_column(m);
    bind_separator(m);
    bind_spacer(m);
    bind_switch(m);
    bind_checkbox(m);
    bind_radio(m);
    bind_grid(m);
    bind_pane(m);
    bind_popup(m);
    bind_scrollable_content(m);
    bind_scroll_view(m);
    bind_table_view(m);
    bind_tree_item(m);
    bind_tree_grid(m);
    bind_tree_file(m);
    bind_calendar(m);
    bind_date_entry(m);
    bind_color_selector(m);
    bind_color_picker(m);
    bind_list(m);
    bind_list_item(m);
    bind_icon(m);
    bind_picture(m);
    bind_keyboard(m);
    bind_desktop(m);
    bind_timer(m);

    // Bind dialog classes after their Window and overlay dependencies.
    bind_overlay_base(m);
    bind_screen_base(m);
    bind_navigator(m);
    bind_menu_dialog_base(m);
    bind_menu_dialog(m);
    bind_dialog_base(m);
    bind_file_system_dialog(m);
    bind_file_dialog(m);
    bind_directory_dialog(m);
    bind_message_box_dialog(m);
    bind_text_input_dialog(m);
    bind_uimanager(m);
    
    // Register atexit handler to automatically call UIManager.deinit() on exit
    try 
    {
        py::module_ atexit = py::module_::import("atexit");
        atexit.attr("register")(py::cpp_function([]() 
        {
            if (UIManager::is_initialized()) 
            {
                UIManager::deinit();
            }
        }));
    }
    catch (...)
    {
        // If atexit registration fails, ignore - it's not critical
    }
}