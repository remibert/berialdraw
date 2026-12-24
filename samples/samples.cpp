#include "samples/samples.hpp"

using namespace berialdraw;

// Menu items configuration (shared between icon and plain menus)
struct MenuBinding {
	const char* text;
	const char* icon;
	void (*callback)(Widget*, const ClickEvent&);
};

static const MenuBinding menu_bindings[] = {
	{"BarChart",    "$(ui.icons)/bar_chart.icn",          sample_bar_chart   },
	{"Button",      "$(ui.icons)/view_agenda.icn",        sample_button      },
	{"Canvas",      "$(ui.icons)/draw_abstract.icn",      sample_canvas      },
	{"Calendar",    "$(ui.icons)/calendar_month.icn",     sample_calendar    },
	{"Column",      "$(ui.icons)/table_rows_narrow.icn",  sample_column      },
	{"Combo",       "$(ui.icons)/sort.icn",               sample_combo       },
	{"Edit",        "$(ui.icons)/text_fields_alt.icn",    sample_edit        },
	{"FileDlg",     "$(ui.icons)/file.icn",               sample_file_dialog },
	{"DirDlg",      "$(ui.icons)/folder_open.icn",        sample_directory_dialog },
	{"MessageDlg",  "$(ui.icons)/info.icn",               sample_message_dialog },
	{"EntryDlg",    "$(ui.icons)/text_fields_alt.icn",    sample_entry_dialog },
	{"Grid",        "$(ui.icons)/grid_on.icn",            sample_grid        },
	{"Icon",        "$(ui.icons)/image.icn",              sample_icon        },
	{"List",        "$(ui.icons)/sort.icn",               sample_list        },
	{"Keyboard",    "$(ui.icons)/keyboard.icn",           sample_keyboard    },
	{"Label",       "$(ui.icons)/format_size.icn",        sample_label       },
	{"LineChart",   "$(ui.icons)/bar_chart.icn",          sample_line_chart  },
	{"Pane",        "$(ui.icons)/featured_video.icn",     sample_pane        },
	{"Picture",     "$(ui.icons)/image.icn",              sample_picture     },
	{"PieChart",    "$(ui.icons)/filter_vintage.icn",     sample_pie_chart   },
	{"Popup",       "$(ui.icons)/more_vert.icn",          sample_popup       },
	{"ProgressBar", "$(ui.icons)/sliders.icn",            sample_progress_bar},
	{"Row",         "$(ui.icons)/calendar_view_week.icn", sample_row         },
	{"ScrollView",  "$(ui.icons)/scrollable_header.icn",  sample_scroll_view },
	{"Slider",      "$(ui.icons)/tune.icn",               sample_slider      },
	{"Switch",      "$(ui.icons)/toggle_on.icn",          sample_switch      },
	{"Window",      "$(ui.icons)/select_window.icn",      sample_window      },
	{"Speedometer", "$(ui.icons)/speed.icn",              sample_speedometer },
	{"TableView",   "$(ui.icons)/grid_on.icn",            sample_tableview   },
	{"TreeGrid",    "$(ui.icons)/account_tree.icn",       sample_treegrid    },
	{"TreeFile",    "$(ui.icons)/folder_open.icn",      sample_treefile    },
	{"TabView",     "$(ui.icons)/tab_group.icn",          sample_tab_view    },
	{"Theme",       "$(ui.icons)/filter_vintage.icn",     sample_palette     },
};

template<class DialogType>
void populate_menu(DialogType& dialog) {
	for (const auto& binding : menu_bindings) {
		dialog.bind(binding.text, binding.icon, binding.callback);
	}
}

void sample_icon_menu()
{
	// UIManager::notifier()->log();                 // Log all user events if it uncommented
	UIManager::styles()->style("pearl");                // Select the style pearl
	UIManager::colors()->appearance("light");           // Select the light appearance
	UIManager::colors()->palette(Color::PALETTE_LIME);  // Select the color palette

	IconMenuDialog dialog;

	dialog.title("Samples");
	dialog.add_back_button("Back");

	populate_menu(dialog);
	while (dialog.exec() != "<quit>");
}


/** Sample of menu */
void sample_menu()
{
	UIManager::styles()->style("pearl");            // Select the style pearl
	UIManager::colors()->appearance("light");       // Select the light appearance
	UIManager::colors()->palette(Color::PALETTE_LIME);  // Select the color palette

	MenuDialog dialog;

	dialog.title("Samples");
	dialog.add_back_button("Back");
	populate_menu(dialog);
	while (dialog.exec() != "<quit>");
}
