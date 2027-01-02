# CMakeLists.txt for pybind11 Python wrapper

# Python version targeted by the module (override with -DBD_PYTHON_VERSION=3.12)
set(BD_PYTHON_VERSION "3.14" CACHE STRING "Python major.minor version used to build pyberialdraw")

# Optional hint to locate a specific Python installation (e.g. C:/Development/Python312)
if(BD_PYTHON_ROOT_DIR)
	set(Python_ROOT_DIR "${BD_PYTHON_ROOT_DIR}")
endif()

# Look for exactly the requested version
find_package(Python ${BD_PYTHON_VERSION} EXACT COMPONENTS Interpreter Development REQUIRED)
message(STATUS "Found Python ${Python_VERSION}")

set(PYTHON_INCLUDE_PATH ${Python_INCLUDE_DIRS})
set(PYTHON_LIBRARIES ${Python_LIBRARIES})

message(STATUS "Python version: ${Python_VERSION}")
message(STATUS "Building pyberialdraw for Python ${Python_VERSION_MAJOR}.${Python_VERSION_MINOR}+")

set(SRCS_PYBIND11_LIB
	src/pyberialdraw.cpp
	src/pybind/styles/colors.cpp
	src/pybind/styles/styles.cpp
	src/pybind/styles/calendar_style.cpp
	src/pybind/device/device.cpp
	src/pybind/device/device_screen.cpp
	src/pybind/event/touch_event.cpp
	src/pybind/event/event.cpp
	src/pybind/event/scroll_event.cpp
	src/pybind/event/check_event.cpp
	src/pybind/event/select_event.cpp
	src/pybind/event/text_event.cpp
	src/pybind/event/selection_event.cpp
	src/pybind/event/notifier.cpp
	src/pybind/event/click_event.cpp
	src/pybind/event/focus_event.cpp
	src/pybind/event/slide_event.cpp
	src/pybind/event/key_event.cpp
	src/pybind/event/timer_event.cpp
	src/pybind/event/calendar_event.cpp
	src/pybind/event/color_event.cpp
	src/pybind/event/file_dialog_event.cpp
	src/pybind/event/directory_dialog_event.cpp
	src/pybind/event/message_box_dialog_event.cpp
	src/pybind/event/text_input_dialog_event.cpp
	src/pybind/event/event_managers.cpp
	src/pybind/font/font.cpp
	src/pybind/font/fonts.cpp
	src/pybind/vector/size.cpp
	src/pybind/vector/size_policy.cpp
	src/pybind/vector/linear_gradient.cpp
	src/pybind/vector/extend.cpp
	src/pybind/vector/align.cpp
	src/pybind/vector/scroll_direction.cpp
	src/pybind/vector/point.cpp
	src/pybind/vector/margin.cpp
	src/pybind/vector/area.cpp
	src/pybind/image/image_fit.cpp
	src/pybind/framebuf/framebuf.cpp
	src/pybind/framebuf/argb8888.cpp
	src/pybind/shape/circle.cpp
	src/pybind/shape/compass.cpp
	src/pybind/shape/cross.cpp
	src/pybind/shape/star.cpp
	src/pybind/shape/line.cpp
	src/pybind/shape/grid_shape.cpp
	src/pybind/shape/marker.cpp
	src/pybind/shape/pie.cpp
	src/pybind/shape/polygon.cpp
	src/pybind/shape/poly_lines.cpp
	src/pybind/shape/poly_points.cpp
	src/pybind/shape/rect.cpp
	src/pybind/shape/shape.cpp
	src/pybind/shape/sketch.cpp
	src/pybind/shape/image.cpp
	src/pybind/shape/square.cpp
	src/pybind/shape/text.cpp
	src/pybind/shape/triangle.cpp
	src/pybind/chart/chart_style.cpp
	src/pybind/chart/chart_axis.cpp
	src/pybind/chart/chart_series.cpp
	src/pybind/chart/chart.cpp
	src/pybind/chart/cartesian_chart.cpp
	src/pybind/chart/line_chart.cpp
	src/pybind/chart/bar_chart.cpp
	src/pybind/chart/pie_chart.cpp
	src/pybind/styles/padding_style.cpp
	src/pybind/styles/border_style.cpp
	src/pybind/styles/color.cpp
	src/pybind/styles/common_style.cpp
	src/pybind/styles/edit_style.cpp
	src/pybind/styles/combo_style.cpp
	src/pybind/styles/roller_style.cpp
	src/pybind/styles/icon_style.cpp
	src/pybind/styles/picture_style.cpp
	src/pybind/styles/timer_style.cpp
	src/pybind/styles/list_item_style.cpp
	src/pybind/styles/line_style.cpp
	src/pybind/styles/pie_style.cpp
	src/pybind/styles/progress_bar_style.cpp
	src/pybind/styles/round_style.cpp
	src/pybind/styles/scroll_view_style.cpp
	src/pybind/styles/scrollbar_style.cpp
	src/pybind/styles/list_style.cpp
	src/pybind/styles/list_selection_mode.cpp
	src/pybind/styles/tree_grid_style.cpp
	src/pybind/styles/tree_item_style.cpp
	src/pybind/styles/table_view_style.cpp
	src/pybind/styles/tab_view_style.cpp
	src/pybind/styles/grid_style.cpp
	src/pybind/styles/cell_style.cpp
	src/pybind/styles/cells_style.cpp
	src/pybind/styles/slider_style.cpp
	src/pybind/styles/style.cpp
	src/pybind/styles/switch_style.cpp
	src/pybind/styles/radio_style.cpp
	src/pybind/styles/checkbox_style.cpp
	src/pybind/styles/text_style.cpp
	src/pybind/styles/widget_style.cpp
	src/pybind/tool/directory.cpp
	src/pybind/tool/file.cpp
	src/pybind/tool/string.cpp
	src/pybind/tool/json.cpp
	src/pybind/tool/settings.cpp
	src/pybind/tool/language.cpp
	src/pybind/tool/date.cpp
	src/pybind/tool/clipboard.cpp
	src/pybind/tool/bd_system.cpp
	src/pybind/tool/hsl.cpp
	src/pybind/widget/scrollable_content.cpp
	src/pybind/widget/widget.cpp
	src/pybind/widget/button.cpp
	src/pybind/widget/tab.cpp
	src/pybind/widget/tab_view.cpp
	src/pybind/widget/canvas.cpp
	src/pybind/widget/column.cpp
	src/pybind/widget/desktop.cpp
	src/pybind/widget/edit.cpp
	src/pybind/widget/combo.cpp
	src/pybind/widget/roller.cpp
	src/pybind/widget/entry.cpp
	src/pybind/widget/grid.cpp
	src/pybind/widget/icon.cpp
	src/pybind/widget/picture.cpp
	src/pybind/widget/keyboard.cpp
	src/pybind/widget/label.cpp
	src/pybind/widget/pane.cpp
	src/pybind/widget/popup.cpp
	src/pybind/widget/progress_bar.cpp
	src/pybind/widget/row.cpp
	src/pybind/widget/separator.cpp
	src/pybind/widget/spacer.cpp
	src/pybind/widget/scroll_view.cpp
	src/pybind/widget/list.cpp
	src/pybind/widget/list_item.cpp
	src/pybind/dialog/dialog_base.cpp
	src/pybind/dialog/file_system_dialog.cpp
	src/pybind/dialog/file_dialog.cpp
	src/pybind/dialog/directory_dialog.cpp
	src/pybind/dialog/message_box_dialog.cpp
	src/pybind/dialog/text_input_dialog.cpp
	src/pybind/widget/table_view.cpp
	src/pybind/widget/tree_item.cpp
	src/pybind/widget/tree_grid.cpp
	src/pybind/widget/tree_file.cpp
	src/pybind/widget/calendar.cpp
	src/pybind/widget/date_entry.cpp
	src/pybind/widget/color_selector.cpp
	src/pybind/widget/color_picker.cpp
	src/pybind/widget/slider.cpp
	src/pybind/widget/switch.cpp
	src/pybind/widget/radio.cpp
	src/pybind/widget/checkbox.cpp
	src/pybind/widget/uimanager.cpp
	src/pybind/widget/timer.cpp
	src/pybind/widget/window.cpp
)

# Pybind headers to ensure CMake tracks header dependencies
set(PYBIND_HEADERS
	inc/pybind/pyberialdraw.hpp
	inc/pybind/event_system.hpp
)

# Define pybind includes locally
set(INCLUDES_PYBIND11
	${SDL3_INCLUDE_DIRS}
	"${CMAKE_CURRENT_SOURCE_DIR}/../include;"
	"${CMAKE_CURRENT_SOURCE_DIR}/../external/freetype/include;"
	"${CMAKE_CURRENT_SOURCE_DIR}/../external/freetype/include/freetype;"
	"${CMAKE_CURRENT_SOURCE_DIR}/../external/libpng;"
	"${CMAKE_CURRENT_SOURCE_DIR}/../external/libjpeg-turbo/src;"
	"${CMAKE_CURRENT_SOURCE_DIR}/inc;"
	"${CMAKE_CURRENT_SOURCE_DIR}/.."
	"${CMAKE_CURRENT_SOURCE_DIR}/../external/pybind11/include;"
)

# pybind11 Python wrapper library
add_library(${BD_PY11_LIB} SHARED ${SRCS_PYBIND11_LIB} ${PYBIND_HEADERS})
target_include_directories(${BD_PY11_LIB} PRIVATE ${INCLUDES_PYBIND11} ${PYTHON_INCLUDE_PATH})

# Standard compilation without API limitations
target_compile_definitions(${BD_PY11_LIB} PRIVATE 
	${COMPILE_DEF}
	PACKAGE=1
	HAVE_PTHREAD_SETSPECIFIC=1
	FT2_BUILD_LIBRARY=1
	FT_ERR_PREFIX=FT_Err_
	PYBIND11_SIMPLE_GIL_MANAGEMENT)

# Precompiled Header for faster compilation
target_precompile_headers(${BD_PY11_LIB} PRIVATE 
	inc/pybind/pyberialdraw.hpp)

if(APPLE)
	target_compile_definitions(${BD_PY11_LIB} PRIVATE DVERSION_INFO=\"dev\")
	set_target_properties(${BD_PY11_LIB} PROPERTIES
		CXX_VISIBILITY_PRESET "hidden"
		VISIBILITY_INLINES_HIDDEN ON
	)
endif()

# Link against the static library (BD_SAMPLE_LIB already depends on BD_LIB)
target_link_libraries(${BD_PY11_LIB} ${BD_SAMPLE_LIB} ${DEVICE_LIBRARIES} ${PYTHON_LIBRARIES})

# Platform-specific output settings (file name carries the Python ABI tag, e.g. pyberialdraw.cp314-win_amd64.pyd)
if(Python_SOABI)
	set(BD_PY_ABI_TAG ".${Python_SOABI}")
else()
	set(BD_PY_ABI_TAG "")
endif()
if(WIN32)
	set_target_properties(${BD_PY11_LIB} PROPERTIES 
		SUFFIX "${BD_PY_ABI_TAG}.pyd"
		PREFIX "")
else()
	set_target_properties(${BD_PY11_LIB} PROPERTIES 
		SUFFIX "${BD_PY_ABI_TAG}.so" 
		PREFIX "")
endif()

# Add Info.plist for macOS GUI app recognition
if(APPLE AND USE_COCOA_DEVICE)
	set_target_properties(${BD_PY11_LIB} PROPERTIES
		MACOSX_BUNDLE TRUE
		MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_BINARY_DIR}/Info.plist
	)
endif()

if(APPLE)
	find_program(CODESIGN_EXECUTABLE codesign)
	if(CODESIGN_EXECUTABLE)
		add_custom_command(TARGET ${BD_PY11_LIB} POST_BUILD
			COMMAND ${CODESIGN_EXECUTABLE} --force --sign - --timestamp=none "$<TARGET_FILE:${BD_PY11_LIB}>"
			COMMENT "Ad-hoc signing pyberialdraw for macOS"
			VERBATIM
		)
	endif()
endif()
