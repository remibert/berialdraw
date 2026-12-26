#include "samples/samples.hpp"

using namespace berialdraw;

// Shared menu entries for both menu presentations.
struct MenuBinding
{
	uint32_t id;
	const char* text;
	const char* icon;
	uint32_t background_color;
	void (*callback)(Widget*, const ClickEvent&);
};

static const MenuBinding menu_bindings[] =
{
	{1,  "BarChart",    "$(ui.icons)/bar_chart.icn",          Color::PALETTE_RED,      sample_bar_chart   },
	{2,  "Button",      "$(ui.icons)/view_agenda.icn",        Color::PALETTE_ORANGE,   sample_button      },
	{3,  "Canvas",      "$(ui.icons)/draw_abstract.icn",      Color::PALETTE_YELLOW,   sample_canvas      },
	{4,  "Calendar",    "$(ui.icons)/calendar_month.icn",     Color::PALETTE_LIME,     sample_calendar    },
	{5,  "Column",      "$(ui.icons)/table_rows_narrow.icn",  Color::PALETTE_GREEN,    sample_column      },
	{6,  "Combo",       "$(ui.icons)/sort.icn",               Color::PALETTE_JADE,     sample_combo       },
	{7,  "Edit",        "$(ui.icons)/text_fields_alt.icn",    Color::PALETTE_CYAN,     sample_edit        },
	{8,  "FileDlg",     "$(ui.icons)/file.icn",               Color::PALETTE_AZURE,    sample_file_dialog },
	{9,  "DirDlg",      "$(ui.icons)/folder_open.icn",        Color::PALETTE_BLUE,     sample_directory_dialog },
	{10, "MessageDlg",  "$(ui.icons)/info.icn",               Color::PALETTE_INDIGO,   sample_message_dialog },
	{11, "EntryDlg",    "$(ui.icons)/text_fields_alt.icn",    Color::PALETTE_PURPLE,   sample_entry_dialog },
	{12, "Grid",        "$(ui.icons)/grid_on.icn",            Color::PALETTE_VIOLET,   sample_grid        },
	{13, "Icon",        "$(ui.icons)/image.icn",              Color::PALETTE_FUSHIA,   sample_icon        },
	{14, "List",        "$(ui.icons)/sort.icn",               Color::PALETTE_PINK,     sample_list        },
	{15, "Keyboard",    "$(ui.icons)/keyboard.icn",           Color::PALETTE_ROSEWOOD, sample_keyboard    },
	{16, "Label",       "$(ui.icons)/format_size.icn",        Color::PALETTE_SAND,     sample_label       },
	{17, "LineChart",   "$(ui.icons)/bar_chart.icn",          Color::PALETTE_ASH,      sample_line_chart  },
	{18, "Pane",        "$(ui.icons)/featured_video.icn",     Color::PALETTE_GRAY,     sample_pane        },
	{19, "Picture",     "$(ui.icons)/image.icn",              Color::PALETTE_ZINC,     sample_picture     },
	{20, "PieChart",    "$(ui.icons)/filter_vintage.icn",     Color::PALETTE_SLATE,    sample_pie_chart   },
	{21, "Popup",       "$(ui.icons)/more_vert.icn",          Color::PALETTE_RED,      sample_popup       },
	{22, "ProgressBar", "$(ui.icons)/sliders.icn",            Color::PALETTE_ORANGE,   sample_progress_bar},
	{23, "Row",         "$(ui.icons)/calendar_view_week.icn", Color::PALETTE_YELLOW,   sample_row         },
	{24, "ScrollView",  "$(ui.icons)/scrollable_header.icn",  Color::PALETTE_LIME,     sample_scroll_view },
	{25, "Slider",      "$(ui.icons)/tune.icn",               Color::PALETTE_GREEN,    sample_slider      },
	{26, "Switch",      "$(ui.icons)/toggle_on.icn",          Color::PALETTE_JADE,     sample_switch      },
	{27, "Window",      "$(ui.icons)/select_window.icn",      Color::PALETTE_CYAN,     sample_window      },
	{28, "Speedometer", "$(ui.icons)/speed.icn",              Color::PALETTE_AZURE,    sample_speedometer },
	{29, "TableView",   "$(ui.icons)/grid_on.icn",            Color::PALETTE_BLUE,     sample_tableview   },
	{30, "TreeGrid",    "$(ui.icons)/account_tree.icn",       Color::PALETTE_INDIGO,   sample_treegrid    },
	{31, "TreeFile",    "$(ui.icons)/folder_open.icn",        Color::PALETTE_PURPLE,   sample_treefile    },
	{32, "TabView",     "$(ui.icons)/tab_group.icn",          Color::PALETTE_VIOLET,   sample_tab_view    },
	{33, "Theme",       "$(ui.icons)/filter_vintage.icn",     Color::PALETTE_FUSHIA,   sample_palette     },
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
	for (const auto& binding : menu_bindings)
	{
		dialog.bind(binding.id, binding.text, binding.icon,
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
