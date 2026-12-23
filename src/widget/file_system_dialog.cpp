#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Resolve a standard user directory through the platform system layer.
static String system_user_directory(bd_user_directory directory)
{
	char path[4096] = { 0 };
	String result = "";
	if (bd_get_user_directory(directory, path, sizeof(path)))
	{
		result = path;
	}
	return result;
}

// Create a shared browser base and load the common controls from its style layout.
FileSystemDialog::FileSystemDialog(Window* owner, const char* classname, const char* title_id,
	const char* entry_column_title_id, const char* hidden_entries_label_id) :
	Window(),
	m_owner(owner)
{
	m_classname = classname;
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	m_accepted = false;
	m_visible = false;
	position(0, 0);
	size(0, 0);
	bind_common_widgets(title_id, entry_column_title_id, hidden_entries_label_id);
	bind(this, &FileSystemDialog::on_key);
	back();
}

// Destroy the shared directory browser.
FileSystemDialog::~FileSystemDialog()
{
}

// Load and bind controls shared by file and directory dialogs.
void FileSystemDialog::bind_common_widgets(const char* title_id, const char* entry_column_title_id,
	const char* hidden_entries_label_id)
{
	UIManager::styles()->apply_widget_layout(this);
	m_panel = dynamic_cast<Pane*>(search(PANEL_ID));
	m_title = dynamic_cast<Label*>(search(TITLE_ID));
	m_path_edit = dynamic_cast<Edit*>(search(PATH_EDIT_ID));
	m_location_grid = dynamic_cast<TreeGrid*>(search(LOCATION_GRID_ID));
	m_file_grid = dynamic_cast<TreeFile*>(search(FILE_GRID_ID));
	m_hidden_files_checkbox = dynamic_cast<Checkbox*>(search(HIDDEN_FILES_CHECKBOX_ID));
	m_cancel_button = dynamic_cast<Button*>(search(CANCEL_BUTTON_ID));

	if (m_title)
	{
		m_title->text(translate(title_id));
	}
	if (m_path_edit)
	{
		m_path_edit->bind(this, &FileSystemDialog::on_path_key);
		m_path_edit->max_length(1000);
	}
	if (m_location_grid)
	{
		m_location_grid->column_title(1, translate("file_dialog_locations"));
		m_location_grid->bind(this, &FileSystemDialog::on_location_selection);
	}
	if (m_file_grid)
	{
		m_file_grid->column_title(1, translate(entry_column_title_id));
		m_file_grid->bind(this, &FileSystemDialog::on_tree_file_activation);
	}
	if (m_hidden_files_checkbox)
	{
		m_hidden_files_checkbox->text(translate(hidden_entries_label_id));
		m_hidden_files_checkbox->checked(m_show_hidden_files);
		m_hidden_files_checkbox->bind(this, &FileSystemDialog::on_hidden_files_check);
	}
	if (m_cancel_button)
	{
		m_cancel_button->text(translate("file_dialog_cancel"));
		m_cancel_button->bind(this, &FileSystemDialog::on_cancel_click);
	}
}

// Check the common style-owned browser controls.
bool FileSystemDialog::common_widgets_ready() const
{
	return m_panel && m_title && m_path_edit && m_location_grid && m_file_grid &&
		m_hidden_files_checkbox && m_cancel_button;
}

// Set the initial directory, navigating immediately if the picker is open.
void FileSystemDialog::initial_directory(const String& path)
{
	m_initial_directory = path;
	if (m_visible)
	{
		navigate_to(path);
	}
}

// Set whether hidden filesystem entries are included in the directory listing.
void FileSystemDialog::show_hidden_files(bool show)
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
			rebuild_entries();
		}
	}
}

// Show the dialog and start browsing its initial directory.
bool FileSystemDialog::show()
{
	bool result = false;
	m_accepted = false;
	m_current_directory.clear();
	populate_locations();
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

// Remove the modal dialog window from the desktop without accepting a selection.
void FileSystemDialog::close()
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

// Serialize the transient picker using the base widget representation.
void FileSystemDialog::serialize(JsonIterator& it)
{
	Window::serialize(it);
}

// Restore the base window representation.
void FileSystemDialog::unserialize(JsonIterator& it)
{
	Window::unserialize(it);
	if (m_file_grid)
	{
		m_current_directory = m_file_grid->directory();
	}
}

// Fit the modal window to the current screen size.
void FileSystemDialog::place()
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
	Window::place();
}

// Navigate to an existing directory and rebuild the dialog-specific listing.
void FileSystemDialog::navigate_to(const String& path)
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
		rebuild_entries();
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

// Translate a message using the active UI language.
String FileSystemDialog::translate(const char* message_id) const
{
	Language* language = UIManager::language();
	String result = language ? language->translate(message_id) : String(message_id);
	return result;
}

// Normalize decomposed filesystem text for display while preserving the original path.
String FileSystemDialog::normalize_display_text(const String& text)
{
	return FileTools::normalize_display_text(text);
}

// Populate common user-directory shortcuts that exist on this system.
void FileSystemDialog::populate_locations()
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
			"file_dialog_icloud",
			"file_dialog_onedrive"
		};
		const bd_user_directory directories[] =
		{
			BD_USER_DIRECTORY_HOME,
			BD_USER_DIRECTORY_DESKTOP,
			BD_USER_DIRECTORY_DOCUMENTS,
			BD_USER_DIRECTORY_DOWNLOADS,
			BD_USER_DIRECTORY_PICTURES,
			BD_USER_DIRECTORY_ICLOUD,
			BD_USER_DIRECTORY_ONEDRIVE
		};
		for (uint32_t index = 0; index < 7; index++)
		{
			String path = index == 0 ? home : system_user_directory(directories[index]);
			if (index == 0 || (path.size() > 0 && path != home && LocalDirectory::exists(path.c_str())))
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
#ifdef _WIN32
		char drive_paths[26 * 4 + 1] = { 0 };
		size_t drive_count = bd_get_logical_drives(drive_paths, sizeof(drive_paths));
		size_t offset = 0;
		for (size_t index = 0; index < drive_count; index++)
		{
			const char* drive_path = drive_paths + offset;
			String path = drive_path;
			if (LocalDirectory::exists(path.c_str()))
			{
				char drive_label[3] = { drive_path[0], drive_path[1], '\0' };
				TreeItem* item = m_location_grid->append(drive_label);
				TreeItem* child = item->append_child("");
				child->hidden(true);
				child->cell(2, "");
				child->cell(3, "");
				child->cell(4, "");
				item->expanded(false);
				m_location_paths.push_back(path);
				m_location_node_ids.push_back(item->node_id());
			}
			offset += strlen(drive_path) + 1;
		}
#endif
		update_location_icons();
		m_location_grid->auto_size_columns();
	}
}

// Navigate to the path currently entered by the user.
void FileSystemDialog::go_to_path()
{
	if (m_path_edit)
	{
		navigate_to(m_path_edit->input());
	}
}

// Close the modal window when Escape is pressed.
void FileSystemDialog::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ESCAPE)
	{
		cancel();
	}
}

// Close the picker from its Cancel button.
void FileSystemDialog::on_cancel_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	cancel();
}

// Rebuild the listing when the hidden-files option changes.
void FileSystemDialog::on_hidden_files_check(Widget* widget, const CheckEvent& event)
{
	(void)widget;
	show_hidden_files(event.checked());
}

// Navigate when Enter is pressed in the path field.
void FileSystemDialog::on_path_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		go_to_path();
	}
}

// Navigate to a selected location shortcut.
void FileSystemDialog::on_location_selection(Widget* widget, const TreeSelectionEvent& event)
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

// Synchronize the dialog when TreeFile changes its root on activation.
void FileSystemDialog::on_tree_file_activation(Widget* widget, const TreeActivationEvent& event)
{
	(void)widget;
	(void)event;
	if (m_file_grid)
	{
		String path = m_file_grid->directory();
		if (path.size() > 0 && path != m_current_directory && LocalDirectory::exists(path.c_str()))
		{
			m_current_directory = path;
			if (m_location_grid)
			{
				m_location_grid->clear_selection();
			}
			if (m_path_edit)
			{
				m_path_edit->text(normalize_display_text(m_current_directory));
			}
			for (uint32_t index = 0; index < m_location_paths.size(); index++)
			{
				if (m_location_paths[(int32_t)index] == m_current_directory && m_location_grid)
				{
					m_location_grid->select(m_location_grid->root_at((int32_t)index));
				}
			}
			update_location_icons();
		}
	}
}

// Keep only the current location shortcut displayed as an open folder.
void FileSystemDialog::update_location_icons()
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
