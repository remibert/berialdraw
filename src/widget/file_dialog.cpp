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

// Read the current directory and populate its flat file listing.
void FileDialog::rebuild_entries()
{
	m_file_entries.clear();
	m_selected_files.clear();
	m_filename_overrides_selection = false;
	if (m_filename_edit)
	{
		m_filename_edit->text("");
	}

	if (m_file_grid && m_current_directory.size() > 0)
	{
		m_file_grid->clear();
		String parent = FileTools::parent_path(m_current_directory);
		if (parent != m_current_directory)
		{
			TreeItem* parent_item = m_file_grid->append("..");
			parent_item->cell(2, "");
			parent_item->cell(3, "");
			parent_item->cell(4, "");
			FileEntry parent_entry;
			parent_entry.node_id = parent_item->node_id();
			parent_entry.path = parent;
			parent_entry.directory = true;
			m_file_entries.push_back(parent_entry);
		}
		Directory directory;
		bool opened = directory.open(m_current_directory);
		if (opened && directory.first())
		{
			bool more = true;
			while (more)
			{
				String filename = directory.filename();
				if (filename != "." && filename != "..")
				{
					String path = directory.full_path();
					bool is_directory = bd_is_directory(path.c_str());
					String patterns = current_filter_patterns();
					bool visible_hidden = m_show_hidden_files || !bd_is_hidden(path.c_str());
					if (visible_hidden && (is_directory || matches_filter(directory, patterns)))
					{
						String extension;
						int32_t dot = filename.rfind(".", (int32_t)filename.count());
						if (!is_directory && dot != INT32_MAX && dot > 0 && (uint32_t)dot + 1 < filename.count())
						{
							filename.slice(dot + 1, (int32_t)filename.count(), extension);
						}

						TreeItem* item = m_file_grid->append(normalize_display_text(filename));
						item->cell(2, is_directory ? String() : extension);
						item->cell(3, is_directory ? String("-") : File::file_date(path));
						item->cell(4, is_directory ? String("-") : File::file_size(path));
						if (is_directory)
						{
							TreeItem* child = item->append_child("");
							child->hidden(true);
							child->cell(2, "");
							child->cell(3, "");
							child->cell(4, "");
							item->expanded(false);
						}

						FileEntry entry;
						entry.node_id = item->node_id();
						entry.path = path;
						entry.directory = is_directory;
						m_file_entries.push_back(entry);
					}
				}
				more = directory.next();
			}
		}
	}
	if (m_file_grid)
	{
		m_file_grid->auto_size_columns();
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
			FileEntry* entry = find_file_entry(selected[(int32_t)index]->node_id());
			if (entry && !entry->directory)
			{
				m_selected_files.push_back(entry->path);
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

// Check the filename against a semicolon-separated list of wildcard patterns.
bool FileDialog::matches_filter(Directory& directory, const String& patterns) const
{
	bool result = false;
	uint32_t start = 0;
	uint32_t count = patterns.count();
	for (uint32_t index = 0; index <= count; index++)
	{
		if (index == count || patterns.get((int32_t)index) == L';')
		{
			String pattern;
			patterns.slice((int32_t)start, (int32_t)index, pattern);
			if (pattern.size() > 0 && directory.match(pattern.c_str(), true))
			{
				result = true;
			}
			start = index + 1;
		}
	}
	return result;
}

// Find the filesystem entry associated with a TreeGrid item identifier.
FileDialog::FileEntry* FileDialog::find_file_entry(uint64_t node_id)
{
	FileEntry* result = nullptr;
	for (uint32_t index = 0; index < m_file_entries.size() && result == nullptr; index++)
	{
		if (m_file_entries[(int32_t)index].node_id == node_id)
		{
			result = &m_file_entries[(int32_t)index];
		}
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
		FileEntry* entry = item ? find_file_entry(item->node_id()) : nullptr;
		wchar_t key = event.key();
		bool navigation_key = key == (wchar_t)ReservedKey::KEY_UP || key == (wchar_t)ReservedKey::KEY_DOWN ||
			key == (wchar_t)ReservedKey::KEY_HOME || key == (wchar_t)ReservedKey::KEY_END ||
			key == (wchar_t)ReservedKey::KEY_PAGE_UP || key == (wchar_t)ReservedKey::KEY_PAGE_DOWN;
		if (navigation_key && entry)
		{
			m_file_grid->clear_selection();
			if (!entry->directory)
			{
				m_file_grid->select(item);
			}
		}
		else if (key == (wchar_t)ReservedKey::KEY_ENTER && entry && entry->directory)
		{
			navigate_to(entry->path);
		}
		else if (key == (wchar_t)ReservedKey::KEY_ENTER && entry)
		{
			m_selected_files.clear();
			m_selected_files.push_back(entry->path);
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

// Navigate into a selected directory or refresh the selected file paths.
void FileDialog::on_file_selection(Widget* widget, const TreeSelectionEvent& event)
{
	(void)widget;
	bool navigated = false;
	const Vector<uint64_t>& ids = event.selected_ids();
	for (uint32_t index = 0; index < ids.size() && !navigated; index++)
	{
		bool newly_selected = true;
		const Vector<uint64_t>& previous_ids = event.previous_ids();
		for (uint32_t previous_index = 0; previous_index < previous_ids.size() && newly_selected; previous_index++)
		{
			if (previous_ids[(int32_t)previous_index] == ids[(int32_t)index])
			{
				newly_selected = false;
			}
		}
		FileEntry* entry = newly_selected ? find_file_entry(ids[(int32_t)index]) : nullptr;
		if (entry && entry->directory)
		{
			String path = entry->path;
			navigate_to(path);
			navigated = true;
		}
	}
	if (!navigated)
	{
		refresh_selection();
	}
}
