#include "samples/samples.hpp"

using namespace berialdraw;

// Shared menu entries for both menu presentations.
struct MenuBinding
{
	const char* text;
	const char* icon;
	uint32_t background_color;
	void (*callback)(Widget*, const ClickEvent&);
};

static const MenuBinding menu_bindings[] =
{
	{"BarChart",    "$(ui.icons)/bar_chart.icn",          Color::PALETTE_RED,      sample_bar_chart   },
	{"Button",      "$(ui.icons)/view_agenda.icn",        Color::PALETTE_ORANGE,   sample_button      },
	{"Calendar",    "$(ui.icons)/calendar_month.icn",     Color::PALETTE_LIME,     sample_calendar    },
	{"Canvas",      "$(ui.icons)/draw_abstract.icn",      Color::PALETTE_YELLOW,   sample_canvas      },
	{"Column",      "$(ui.icons)/table_rows_narrow.icn",  Color::PALETTE_GREEN,    sample_column      },
	{"Combo",       "$(ui.icons)/sort.icn",               Color::PALETTE_JADE,     sample_combo       },
	{"DateEntry",   "$(ui.icons)/calendar_month.icn",     Color::PALETTE_BLUE,     sample_date_entry  },
	{"ColorPicker", "$(ui.icons)/palette.icn",            Color::PALETTE_FUSHIA,   sample_color_picker},
	{"DirDlg",      "$(ui.icons)/folder_open.icn",        Color::PALETTE_BLUE,     sample_directory_dialog },
	{"Edit",        "$(ui.icons)/text_fields_alt.icn",    Color::PALETTE_CYAN,     sample_edit        },
	{"EntryDlg",    "$(ui.icons)/text_fields_alt.icn",    Color::PALETTE_PURPLE,   sample_entry_dialog },
	{"FileDlg",     "$(ui.icons)/file.icn",               Color::PALETTE_AZURE,    sample_file_dialog },
	{"Gradient",    "$(ui.icons)/blur_linear.icn",        Color::PALETTE_ROSEWOOD, sample_gradient    },
	{"Grid",        "$(ui.icons)/grid_on.icn",            Color::PALETTE_VIOLET,   sample_grid        },
	{"Icon",        "$(ui.icons)/image.icn",              Color::PALETTE_FUSHIA,   sample_icon        },
	{"Keyboard",    "$(ui.icons)/keyboard.icn",           Color::PALETTE_ROSEWOOD, sample_keyboard    },
	{"Label",       "$(ui.icons)/format_size.icn",        Color::PALETTE_SAND,     sample_label       },
	{"LineChart",   "$(ui.icons)/bar_chart.icn",          Color::PALETTE_ASH,      sample_line_chart  },
	{"List",        "$(ui.icons)/sort.icn",               Color::PALETTE_PINK,     sample_list        },
	{"MessageDlg",  "$(ui.icons)/select_window.icn",      Color::PALETTE_INDIGO,   sample_message_dialog },
	{"Pane",        "$(ui.icons)/featured_video.icn",     Color::PALETTE_GRAY,     sample_pane        },
	{"Picture",     "$(ui.icons)/image.icn",              Color::PALETTE_ZINC,     sample_picture     },
	{"PieChart",    "$(ui.icons)/filter_vintage.icn",     Color::PALETTE_SLATE,    sample_pie_chart   },
	{"Popup",       "$(ui.icons)/more_vert.icn",          Color::PALETTE_RED,      sample_popup       },
	{"ProgressBar", "$(ui.icons)/sliders.icn",            Color::PALETTE_ORANGE,   sample_progress_bar},
	{"Roller",      "$(ui.icons)/menu_open.icn",          Color::PALETTE_ROSEWOOD, sample_roller      },
	{"Row",         "$(ui.icons)/calendar_view_week.icn", Color::PALETTE_YELLOW,   sample_row         },
	{"ScrollView",  "$(ui.icons)/scrollable_header.icn",  Color::PALETTE_LIME,     sample_scroll_view },
	{"Separator",   "$(ui.icons)/remove.icn",             Color::PALETTE_AZURE,    sample_separator   },
	{"Slider",      "$(ui.icons)/tune.icn",               Color::PALETTE_GREEN,    sample_slider      },
	{"Spacer",      "$(ui.icons)/calendar_view_week.icn", Color::PALETTE_VIOLET,   sample_spacer      },
	{"Speedometer", "$(ui.icons)/speed.icn",              Color::PALETTE_AZURE,    sample_speedometer },
	{"Switch",      "$(ui.icons)/toggle_on.icn",          Color::PALETTE_JADE,     sample_switch      },
	{"TableView",   "$(ui.icons)/grid_on.icn",            Color::PALETTE_BLUE,     sample_tableview   },
	{"TabView",     "$(ui.icons)/tab_group.icn",          Color::PALETTE_VIOLET,   sample_tab_view    },
	{"Timer",       "$(ui.icons)/timer.icn",              Color::PALETTE_CYAN,     sample_timer      },
	{"TreeFile",    "$(ui.icons)/folder_open.icn",        Color::PALETTE_PURPLE,   sample_treefile    },
	{"TreeGrid",    "$(ui.icons)/account_tree.icn",       Color::PALETTE_INDIGO,   sample_treegrid    },
	{"Window",      "$(ui.icons)/select_window.icn",      Color::PALETTE_CYAN,     sample_window      },
	{"Theme",       "$(ui.icons)/filter_vintage.icn",     Color::PALETTE_FUSHIA,   sample_palette     },
};

class SampleMenuState
{
public:
	void on_menu_result(Widget* widget, const MenuDialogEvent& event)
	{
		(void)widget;
		cancelled = event.result() == MenuDialogResult::CANCELLED;
		UIManager::desktop()->quit();
	}

	bool cancelled = true;
};

static void populate_menu(MenuDialog& dialog)
{
	uint32_t choice_id = 1;
	for (const auto& binding : menu_bindings)
	{
		dialog.bind(choice_id++, binding.text, binding.icon,
			UIManager::colors()->color(binding.background_color), binding.callback);
	}
}

static void run_sample_menu(MenuPresentation presentation)
{
	SampleMenuState state;
	Window owner;
	owner.size(0, 0);
	MenuDialog dialog(&owner, presentation);
	owner.bind(&state, &SampleMenuState::on_menu_result);
	dialog.title("Samples");
	populate_menu(dialog);

	bool running = true;
	while (running)
	{
		state.cancelled = true;
		if (dialog.show())
		{
			UIManager::desktop()->mainloop();
			running = !state.cancelled;
		}
		else
		{
			running = false;
		}
	}
}

void sample_icon_menu()
{
	// UIManager::notifier()->log();                 // Log all user events if it uncommented
	UIManager::styles()->style("pearl");                // Select the style pearl
	UIManager::colors()->appearance("light");           // Select the light appearance
	UIManager::colors()->palette(Color::PALETTE_LIME);  // Select the color palette

	run_sample_menu(MenuPresentation::ICON_GRID);
}


/** Sample of menu */
void sample_menu()
{
	UIManager::styles()->style("pearl");            // Select the style pearl
	UIManager::colors()->appearance("light");       // Select the light appearance
	UIManager::colors()->palette(Color::PALETTE_LIME);  // Select the color palette

	run_sample_menu(MenuPresentation::LIST);
}
