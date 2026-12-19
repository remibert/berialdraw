#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Resolve a standard user directory through the platform system layer.
static String system_user_directory(bd_user_directory directory)
{
	char path[4096] = { 0 };
	String result = ".";
	if (bd_get_user_directory(directory, path, sizeof(path)))
	{
		result = path;
	}
	return result;
}

// Normalize decomposed filesystem text for display while preserving the original path.
static String normalize_display_text(const String& text)
{
	char normalized[4096] = { 0 };
	String result = text;
	if (bd_normalize_utf8_nfc(text.c_str(), normalized, sizeof(normalized)))
	{
		result = normalized;
	}
	return result;
}

// Create a FileDialog and load its visual layout from file_dialog.sty.
FileDialog::FileDialog(Window* owner) :
	Window(),
	m_owner(owner)
{
	m_classname = StyleNames::TYPE_FILE_DIALOG;
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	m_multiple_selection = false;
	m_accepted = false;
	m_filename_overrides_selection = false;
	m_visible = false;
	m_filter_index = 0;
	position(0, 0);
	size(0, 0);
	m_filters.push_back({ translate("file_dialog_all_files"), "*" });
	bind_widgets();
	populate_locations();
	bind(this, &FileDialog::on_key);
	back();
}

// Destroy the file picker.
FileDialog::~FileDialog()
{
}

// Set the initial directory, navigating immediately if the picker is open.
void FileDialog::initial_directory(const String& path)
{
	m_initial_directory = path;
	if (m_visible)
	{
		navigate_to(path);
	}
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
	Filter filter;
	filter.label = label;
	filter.patterns = patterns;
	m_filters.push_back(filter);
	if (m_filter_combo)
	{
		m_filter_combo->append(label);
	}
}

// Restore the all-files filter.
void FileDialog::clear_filters()
{
	m_filters.clear();
	Filter filter;
	filter.label = translate("file_dialog_all_files");
	filter.patterns = "*";
	m_filters.push_back(filter);
	if (m_filter_combo)
	{
		m_filter_combo->clear();
		m_filter_combo->append(m_filters[0].label);
		m_filter_combo->select(0);
		populate_files();
	}
}

// Set whether hidden filesystem entries are included in the file list.
void FileDialog::show_hidden_files(bool show)
{
	if (m_show_hidden_files != show)
	{
		m_show_hidden_files = show;
		if (m_hidden_files_checkbox)
		{
			m_hidden_files_checkbox->checked(show);
		}
		if (m_current_directory.size() > 0)
		{
			populate_files();
		}
	}
}

// Show the picker and start browsing its initial directory.
bool FileDialog::show()
{
	bool result = false;
	m_accepted = false;
	m_selected_files.clear();
	m_current_directory.clear();
	m_filename_overrides_selection = false;
	String start_directory = m_initial_directory;
	if (start_directory.size() == 0)
	{
		start_directory = FileTools::home_directory();
	}
	navigate_to(start_directory);
	if (m_current_directory.size() == 0)
	{
		navigate_to(FileTools::home_directory());
	}
	if (m_owner && m_file_grid)
	{
		m_visible = true;
		Window::front();
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		focus_to(m_file_grid);
		result = true;
	}
	return result;
}

// Remove the modal file window from the desktop without accepting a selection.
void FileDialog::close()
{
	if (m_visible)
	{
		m_visible = false;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		back();
		if (m_owner)
		{
			m_owner->front();
		}
	}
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

// Serialize the transient picker using the base widget representation.
void FileDialog::serialize(JsonIterator& it)
{
	Window::serialize(it);
}

// Restore the base widget representation.
void FileDialog::unserialize(JsonIterator& it)
{
	Window::unserialize(it);
}

// Fit the modal window and panel to the current screen size.
void FileDialog::place()
{
	Size available = UIManager::renderer()->size();
	if (m_visible)
	{
		size(available);
		position(0, 0);
	}
	else
	{
		size(0, 0);
		position(0, 0);
	}
	// if (m_panel && m_visible)
	{
		// Dim width = available.width() > 20 ? available.width() - 10 : available.width();
		// Dim height = available.height() > 52 ? available.height() - 52 : available.height();
		// m_panel->size(width, height);
	}
	Window::place();
}

// Load the layout from file_dialog.sty, localize labels, and bind controls.
void FileDialog::bind_widgets()
{
	UIManager::styles()->apply_widget_layout(this);
	m_panel = dynamic_cast<Pane*>(search(PANEL_ID));
	m_title = dynamic_cast<Label*>(search(TITLE_ID));
	m_path_edit = dynamic_cast<Edit*>(search(PATH_EDIT_ID));
	m_location_grid = dynamic_cast<TreeGrid*>(search(LOCATION_GRID_ID));
	m_file_grid = dynamic_cast<TreeGrid*>(search(FILE_GRID_ID));
	m_filename_edit = dynamic_cast<Edit*>(search(FILENAME_EDIT_ID));
	m_filter_combo = dynamic_cast<Combo*>(search(FILTER_COMBO_ID));
	m_hidden_files_checkbox = dynamic_cast<Checkbox*>(search(HIDDEN_FILES_CHECKBOX_ID));
	m_cancel_button = dynamic_cast<Button*>(search(CANCEL_BUTTON_ID));
	m_open_button = dynamic_cast<Button*>(search(OPEN_BUTTON_ID));
	Label* filename_label = dynamic_cast<Label*>(search(FILENAME_LABEL_ID));
	Label* filter_label = dynamic_cast<Label*>(search(FILTER_LABEL_ID));

	bool complete = m_panel && m_title && m_path_edit &&
		m_location_grid && m_file_grid && m_filename_edit && m_filter_combo && m_hidden_files_checkbox && m_cancel_button && m_open_button &&
		filename_label && filter_label;
	if (complete)
	{
		m_title->text(translate("file_dialog_title"));
		m_path_edit->bind(this, &FileDialog::on_path_key);
		m_path_edit->max_length(1000);

		m_location_grid->column_title(1, translate("file_dialog_locations"));
		m_location_grid->bind(this, &FileDialog::on_location_selection);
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
		m_hidden_files_checkbox->text(translate("file_dialog_show_hidden_files"));
		m_hidden_files_checkbox->checked(m_show_hidden_files);
		m_hidden_files_checkbox->bind(this, &FileDialog::on_hidden_files_check);
		m_cancel_button->text(translate("file_dialog_cancel"));
		m_cancel_button->bind(this, &FileDialog::on_cancel_click);
		m_open_button->text(translate("file_dialog_open"));
		m_open_button->enabled(false);
		m_open_button->bind(this, &FileDialog::on_open_click);
	}
	else
	{
		bd_printf("FileDialog: incomplete widget_layout in file_dialog.sty\n");
	}
}

// Populate common user-directory shortcuts that exist on this system.
void FileDialog::populate_locations()
{
	if (m_location_grid)
	{
		m_location_grid->clear();
		m_location_paths.clear();
		m_location_node_ids.clear();
		String home = FileTools::home_directory();
		const char* ids[] =
		{
			"file_dialog_home",
			"file_dialog_desktop",
			"file_dialog_documents",
			"file_dialog_downloads",
			"file_dialog_pictures",
			"file_dialog_icloud"
		};
		const bd_user_directory directories[] =
		{
			BD_USER_DIRECTORY_HOME,
			BD_USER_DIRECTORY_DESKTOP,
			BD_USER_DIRECTORY_DOCUMENTS,
			BD_USER_DIRECTORY_DOWNLOADS,
			BD_USER_DIRECTORY_PICTURES,
			BD_USER_DIRECTORY_ICLOUD
		};
		for (uint32_t index = 0; index < 6; index++)
		{
			String path = index == 0 ? home : system_user_directory(directories[index]);
			if (index == 0 || (path != home && LocalDirectory::exists(path.c_str())))
			{
				TreeItem* item = m_location_grid->append(translate(ids[index]));
				TreeItem* child = item->append_child("");
				child->hidden(true);
				child->cell(2, "");
				child->cell(3, "");
				child->cell(4, "");
				item->expanded(false);
				m_location_paths.push_back(path);
				m_location_node_ids.push_back(item->node_id());
			}
		}
		update_location_icons();
		m_location_grid->auto_size_columns();
	}
}

// Read the current directory and populate its flat file listing.
void FileDialog::populate_files()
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

// Navigate to an existing directory.
void FileDialog::navigate_to(const String& path)
{
	String normalized = FileTools::normalize_path(path, m_current_directory);
	if (normalized.size() > 0 && LocalDirectory::exists(normalized.c_str()) && normalized != m_current_directory)
	{
		m_current_directory = normalized;
		if (m_location_grid)
		{
			m_location_grid->clear_selection();
		}
		if (m_path_edit)
		{
			m_path_edit->text(normalize_display_text(m_current_directory));
		}
		populate_files();
		for (uint32_t index = 0; index < m_location_paths.size(); index++)
		{
			if (m_location_paths[(int32_t)index] == m_current_directory && m_location_grid)
			{
				m_location_grid->select(m_location_grid->root_at((int32_t)index));
			}
		}
		update_location_icons();
	}
	else if (normalized == m_current_directory && m_path_edit)
	{
		m_path_edit->text(normalize_display_text(m_current_directory));
	}
}

// Navigate to the path currently entered by the user.
void FileDialog::go_to_path()
{
	if (m_path_edit)
	{
		navigate_to(m_path_edit->input());
	}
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

// Close the modal window when Escape is pressed.
void FileDialog::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ESCAPE)
	{
		cancel();
	}
}

// Translate a message using the active UI language.
String FileDialog::translate(const char* message_id) const
{
	Language* language = UIManager::language();
	String result = language ? language->translate(message_id) : String(message_id);
	return result;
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

// Handle the Cancel action.
void FileDialog::on_cancel_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	cancel();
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
			populate_files();
		}
	}
}

// Rebuild the listing when the hidden-files option changes.
void FileDialog::on_hidden_files_check(Widget* widget, const CheckEvent& event)
{
	(void)widget;
	show_hidden_files(event.checked());
}

// Navigate when Enter is pressed in the path field.
void FileDialog::on_path_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		go_to_path();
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

// Navigate to the selected location shortcut.
void FileDialog::on_location_selection(Widget* widget, const TreeSelectionEvent& event)
{
	(void)widget;
	const Vector<uint64_t>& ids = event.selected_ids();
	if (!ids.empty())
	{
		for (uint32_t index = 0; index < m_location_node_ids.size(); index++)
		{
			if (m_location_node_ids[(int32_t)index] == ids[0])
			{
				String path = m_location_paths[(int32_t)index];
				navigate_to(path);
				break;
			}
		}
	}
}

// Keep only the current location shortcut displayed as an open folder.
void FileDialog::update_location_icons()
{
	if (m_location_grid)
	{
		for (uint32_t index = 0; index < m_location_paths.size(); index++)
		{
			TreeItem* item = m_location_grid->root_at((int32_t)index);
			if (item)
			{
				item->expanded(m_location_paths[(int32_t)index] == m_current_directory);
			}
		}
	}
}
