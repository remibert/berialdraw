#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a FileDialog and load its visual layout from file_dialog.sty.
FileDialog::FileDialog(Window* owner) :
	FileSystemDialog(owner, StyleNames::TYPE_FILE_DIALOG, "file_dialog_title", "file_dialog_name",
		"file_dialog_show_hidden_files")
{
	m_multiple_selection = false;
	m_accepted = false;
	m_filename_overrides_selection = false;
	m_filter_index = 0;
	m_filters.push_back({ translate("file_dialog_all_files"), "*" });
	bind_widgets();
}

// Destroy the file picker.
FileDialog::~FileDialog()
{
}

// Enable or disable selecting several files.
void FileDialog::multiple_selection(bool enabled)
{
	m_multiple_selection = enabled;
	if (m_file_grid)
	{
		m_file_grid->selection_mode(enabled ? ListSelectionMode::LIST_MULTI_SELECTION : ListSelectionMode::LIST_SINGLE_SELECTION);
		m_file_grid->clear_selection();
		refresh_selection();
	}
}

// Add an extension filter to the cycling filter button.
void FileDialog::add_filter(const String& label, const String& patterns)
{
	bool select_first_custom_filter = m_filters.size() == 1;
	Filter filter;
	filter.label = label;
	filter.patterns = patterns;
	m_filters.push_back(filter);
	if (select_first_custom_filter)
	{
		m_filter_index = m_filters.size() - 1;
	}
	if (m_filter_combo)
	{
		m_filter_combo->append(label);
		if (select_first_custom_filter)
		{
			m_filter_combo->select((int)m_filter_index);
			if (m_current_directory.size() > 0)
			{
				rebuild_entries();
			}
		}
	}
}

// Restore the all-files filter.
void FileDialog::clear_filters()
{
	m_filters.clear();
	m_filter_index = 0;
	Filter filter;
	filter.label = translate("file_dialog_all_files");
	filter.patterns = "*";
	m_filters.push_back(filter);
	if (m_filter_combo)
	{
		m_filter_combo->clear();
		m_filter_combo->append(m_filters[0].label);
		m_filter_combo->select(0);
		rebuild_entries();
	}
}

// Clear the previous file selection before opening the shared browser.
bool FileDialog::show()
{
	m_selected_files.clear();
	m_filename_overrides_selection = false;
	return FileSystemDialog::show();
}

// Accept selected files or a valid manually entered filename.
void FileDialog::accept()
{
	if (m_selected_files.empty() || m_filename_overrides_selection)
	{
		m_selected_files.clear();
		String filename = m_filename_edit ? m_filename_edit->input() : String();
		if (filename.size() > 0)
		{
			String path = FileTools::join_path(m_current_directory, filename);
			if (bd_file_exists(path.c_str()))
			{
				m_selected_files.push_back(path);
			}
		}
	}
	if (!m_selected_files.empty())
	{
		publish_result(true);
	}
}

// Cancel the picker and publish an empty result.
void FileDialog::cancel()
{
	publish_result(false);
}

// Load the layout from file_dialog.sty, localize labels, and bind controls.
void FileDialog::bind_widgets()
{
	m_filename_edit = dynamic_cast<Edit*>(search(FILENAME_EDIT_ID));
	m_filter_combo = dynamic_cast<Combo*>(search(FILTER_COMBO_ID));
	m_open_button = dynamic_cast<Button*>(search(OPEN_BUTTON_ID));
	Label* filename_label = dynamic_cast<Label*>(search(FILENAME_LABEL_ID));
	Label* filter_label = dynamic_cast<Label*>(search(FILTER_LABEL_ID));

	bool complete = common_widgets_ready() && m_filename_edit && m_filter_combo && m_open_button &&
		filename_label && filter_label;
	if (complete)
	{
		m_file_grid->column_title(1, translate("file_dialog_name"));
		m_file_grid->column_title(2, translate("file_dialog_extension"));
		m_file_grid->column_title(3, translate("file_dialog_date"));
		m_file_grid->column_title(4, translate("file_dialog_size"));
		m_file_grid->bind(this, &FileDialog::on_file_selection);
		m_file_grid->bind(this, &FileDialog::on_file_key);

		filename_label->text(translate("file_dialog_filename"));
		filter_label->text(translate("file_dialog_extension"));
		m_filename_edit->bind(this, &FileDialog::on_filename_key);
		m_filename_edit->max_length(1000);
		m_filter_combo->editable(false);
		for (uint32_t index = 0; index < m_filters.size(); index++)
		{
			m_filter_combo->append(m_filters[(int32_t)index].label);
		}
		m_filter_combo->select((int)m_filter_index);
		m_filter_combo->bind(this, &FileDialog::on_filter_selection);
		m_open_button->text(translate("file_dialog_open"));
		m_open_button->enabled(false);
		m_open_button->bind(this, &FileDialog::on_open_click);
	}
	else
	{
		bd_printf("FileDialog: incomplete widget_layout in file_dialog.sty\n");
	}
}

// Configure the shared TreeFile for the current dialog directory and filter.
void FileDialog::rebuild_entries()
{
	m_selected_files.clear();
	m_filename_overrides_selection = false;
	if (m_filename_edit)
	{
		m_filename_edit->text("");
	}
	if (m_file_grid)
	{
		m_file_grid->configure(m_current_directory, true, m_show_hidden_files, current_filter_patterns());
	}
	update_open_button();
}

// Rebuild the selected path list and update the filename field.
void FileDialog::refresh_selection()
{
	m_selected_files.clear();
	m_filename_overrides_selection = false;
	String selected_name;
	if (m_file_grid)
	{
		Vector<TreeItem*> selected = m_file_grid->selected_items();
		for (uint32_t index = 0; index < selected.size(); index++)
		{
			String path;
			bool is_directory = false;
			bool found = m_file_grid->entry(selected[(int32_t)index]->node_id(), path, is_directory);
			if (found && !is_directory)
			{
				m_selected_files.push_back(path);
				selected_name = selected[(int32_t)index]->text();
			}
		}
	}
	if (m_filename_edit)
	{
		if (m_selected_files.size() == 1)
		{
			m_filename_edit->text(selected_name);
		}
		else if (m_selected_files.size() > 1)
		{
			String count;
			count.print(translate("file_dialog_files_selected").c_str(), (unsigned int)m_selected_files.size());
			m_filename_edit->text(count);
		}
		else
		{
			m_filename_edit->text("");
		}
	}
	update_open_button();
}

// Enable Open when a file is selected or a filename has been entered.
void FileDialog::update_open_button()
{
	bool enabled = !m_selected_files.empty() && !m_filename_overrides_selection;
	if (m_filename_edit && m_filename_edit->input().size() > 0 &&
		(m_filename_overrides_selection || m_selected_files.empty()))
	{
		enabled = true;
	}
	if (m_open_button)
	{
		m_open_button->enabled(enabled);
	}
}

// Close the picker and publish its accepted or cancelled result.
void FileDialog::publish_result(bool accepted)
{
	m_accepted = accepted;
	if (!accepted)
	{
		m_selected_files.clear();
	}
	UIManager::notifier()->push_event(new FileDialogEvent(m_accepted, m_selected_files, m_owner));
	close();
}

// Return the active wildcard filter.
String FileDialog::current_filter_patterns() const
{
	String result = "*";
	if (!m_filters.empty() && m_filter_index < m_filters.size())
	{
		result = m_filters[(int32_t)m_filter_index].patterns;
	}
	return result;
}

// Handle the Open action.
void FileDialog::on_open_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	accept();
}

// Cycle to the next extension filter.
void FileDialog::on_filter_selection(Widget* widget, const SelectionEvent& event)
{
	(void)widget;
	(void)event;
	if (m_filter_combo && !m_filters.empty())
	{
		int selected = m_filter_combo->selected_index();
		if (selected >= 0 && (uint32_t)selected < m_filters.size() && (uint32_t)selected != m_filter_index)
		{
			m_filter_index = (uint32_t)selected;
			rebuild_entries();
		}
	}
}

// Navigate into the keyboard-focused directory or accept a focused file.
void FileDialog::on_file_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && m_file_grid)
	{
		TreeItem* item = m_file_grid->focused_item();
		String path;
		bool is_directory = false;
		bool found = item && m_file_grid->entry(item->node_id(), path, is_directory);
		wchar_t key = event.key();
		bool navigation_key = key == (wchar_t)ReservedKey::KEY_UP || key == (wchar_t)ReservedKey::KEY_DOWN ||
			key == (wchar_t)ReservedKey::KEY_HOME || key == (wchar_t)ReservedKey::KEY_END ||
			key == (wchar_t)ReservedKey::KEY_PAGE_UP || key == (wchar_t)ReservedKey::KEY_PAGE_DOWN;
		if (navigation_key && found)
		{
			m_file_grid->clear_selection();
			if (!is_directory)
			{
				m_file_grid->select(item);
			}
		}
		else if (key == (wchar_t)ReservedKey::KEY_ENTER && found && is_directory)
		{
			navigate_to(path);
		}
		else if (key == (wchar_t)ReservedKey::KEY_ENTER && found)
		{
			m_selected_files.clear();
			m_selected_files.push_back(path);
			publish_result(true);
		}
	}
}

// Accept the entered filename with Enter and refresh the action state otherwise.
void FileDialog::on_filename_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		m_filename_overrides_selection = true;
		accept();
	}
	else
	{
		if (event.state() == KeyEvent::KEY_DOWN)
		{
			m_filename_overrides_selection = true;
			m_selected_files.clear();
		}
		update_open_button();
	}
}

// Refresh the selected file paths without navigating into directories.
void FileDialog::on_file_selection(Widget* widget, const TreeSelectionEvent& event)
{
	(void)widget;
	(void)event;
	refresh_selection();
}
