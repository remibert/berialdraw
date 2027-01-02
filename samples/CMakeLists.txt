# CMakeLists.txt for samples

set(SRCS_SAMPLE
	sample_speedometer.cpp
	sample_screen.cpp
	samples.cpp
	sample_button.cpp
	sample_column.cpp
	sample_row.cpp
	sample_canvas.cpp
	sample_progress_bar.cpp
	sample_slider.cpp
	sample_separator.cpp
	sample_spacer.cpp
	sample_grid.cpp
	sample_gradient.cpp
	sample_label.cpp
	sample_edit.cpp
	sample_icon.cpp
	sample_pane.cpp
	sample_switch.cpp
	sample_keyboard.cpp
	sample_scrollview.cpp
	sample_theme.cpp
	sample_tableview.cpp
	sample_treegrid.cpp
	sample_treefile.cpp
	sample_tab_view.cpp
	sample_picture.cpp
	sample_combo.cpp
	sample_roller.cpp
	sample_timer.cpp
	sample_calendar.cpp
	sample_date_entry.cpp
	sample_color_picker.cpp
	sample_chart.cpp
	sample_list.cpp
	sample_popup.cpp
	sample_file_dialog.cpp
	sample_directory_dialog.cpp
	sample_message_dialog.cpp
	sample_entry_dialog.cpp
	sample_window.cpp
	sample_hello_world.cpp
)

# Static library for samples (used by pybind)
add_library(${BD_SAMPLE_LIB} STATIC ${SRCS_SAMPLE})
target_include_directories(${BD_SAMPLE_LIB} PRIVATE ${INCLUDES_LIB})
target_compile_definitions(${BD_SAMPLE_LIB} PRIVATE ${COMPILE_DEF})
target_link_libraries(${BD_SAMPLE_LIB} PRIVATE ${BD_LIB} ${DEVICE_LIBRARIES})

# Unitary test application
# New test/dialog/*_test.cpp files are included automatically and trigger reconfiguration.
file(GLOB_RECURSE SRCS_TEST CONFIGURE_DEPENDS ../test/*_test.cpp)
set(SRCS_TEST_DEBUG)
foreach(test_source IN LISTS SRCS_TEST)
	list(APPEND SRCS_TEST_DEBUG "$<$<CONFIG:Debug>:${test_source}>")
endforeach()

add_executable(${BD_APP_TEST} ../test/main.cpp ../test/test.cpp ${SRCS_SAMPLE} ${SRCS_TEST_DEBUG})
target_include_directories(${BD_APP_TEST} PRIVATE ${INCLUDES_LIB})
target_compile_definitions(${BD_APP_TEST} PRIVATE ${COMPILE_DEF})
target_link_libraries(${BD_APP_TEST} PRIVATE ${BD_LIB} ${DEVICE_LIBRARIES})

# Sample application
add_executable(${BD_APP_SAMPLE} main.cpp ${SRCS_SAMPLE})
target_include_directories(${BD_APP_SAMPLE} PRIVATE ${INCLUDES_LIB})
target_compile_definitions(${BD_APP_SAMPLE} PRIVATE ${COMPILE_DEF})
target_link_libraries(${BD_APP_SAMPLE} PRIVATE ${BD_LIB} ${DEVICE_LIBRARIES})
