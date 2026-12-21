#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a directory picker and bind its directory-specific controls.
DirectoryDialog::DirectoryDialog(Window* owner) :
	FileSystemDialog(owner, StyleNames::TYPE_DIRECTORY_DIALOG, "directory_dialog_title", "directory_dialog_name",
		"directory_dialog_show_hidden_folders")
{
	m_allow_create_directory = false;
	m_selected_directory.clear();
	bind_widgets();
}

// Destroy the directory picker.
DirectoryDialog::~DirectoryDialog()
{
}

// Clear the previous result before opening the shared browser.
bool DirectoryDialog::show()
{
	m_selected_directory.clear();
	return FileSystemDialog::show();
}

// Load and bind controls specific to directory selection.
void DirectoryDialog::bind_widgets()
{
	m_create_directory_row = dynamic_cast<Row*>(search(CREATE_DIRECTORY_ROW_ID));
	m_new_directory_edit = dynamic_cast<Edit*>(search(NEW_DIRECTORY_EDIT_ID));
	m_create_directory_button = dynamic_cast<Button*>(search(CREATE_DIRECTORY_BUTTON_ID));
	m_select_button = dynamic_cast<Button*>(search(SELECT_BUTTON_ID));
	bool complete = common_widgets_ready() && m_create_directory_row && m_new_directory_edit &&
		m_create_directory_button && m_select_button;
	if (complete)
	{
		m_file_grid->selection_mode(ListSelectionMode::LIST_SINGLE_SELECTION);
		m_file_grid->bind(this, &DirectoryDialog::on_directory_selection);
		m_file_grid->bind(this, &DirectoryDialog::on_directory_key);
		m_file_grid->bind(this, &DirectoryDialog::on_directory_click);
		m_new_directory_edit->place_holder(translate("directory_dialog_new_name"));
		m_new_directory_edit->max_length(255);
		m_new_directory_edit->bind(this, &DirectoryDialog::on_new_directory_key);
		m_create_directory_button->text(translate("directory_dialog_create"));
		m_create_directory_button->bind(this, &DirectoryDialog::on_create_directory_click);
		m_select_button->text(translate("directory_dialog_select"));
		m_select_button->bind(this, &DirectoryDialog::on_select_click);
		m_create_directory_row->hidden(true);
		UIManager::invalidator()->dirty(m_create_directory_row, Invalidator::GEOMETRY);
	}
	else
	{
		bd_printf("DirectoryDialog: incomplete widget_layout in directory_dialog.sty\n");
	}
}

// Enable or disable the optional create-directory controls.
void DirectoryDialog::allow_create_directory(bool enabled)
{
	m_allow_create_directory = enabled;
	if (m_create_directory_row)
	{
		m_create_directory_row->hidden(!enabled);
		// Hiding must also relayout so the row's space is removed
		UIManager::invalidator()->dirty(m_create_directory_row, Invalidator::GEOMETRY);
	}
}

// Create the entered folder directly beneath the currently browsed directory.
bool DirectoryDialog::create_directory()
{
	bool result = false;
	if (m_allow_create_directory && m_new_directory_edit && m_current_directory.size() > 0)
	{
		String name = m_new_directory_edit->input();
		bool valid_name = name.size() > 0 && name != "." && name != ".." &&
			name.find("/", 0) == INT32_MAX && name.find("\\", 0) == INT32_MAX;
		if (valid_name)
		{
			String path = FileTools::join_path(m_current_directory, name);
			if (!File::exists(path.c_str()) && !LocalDirectory::exists(path.c_str()) && bd_create_directory(path.c_str()))
			{
				m_new_directory_edit->text("");
				rebuild_entries();
				for (uint32_t index = 0; index < m_directory_entries.size(); index++)
				{
					if (m_directory_entries[(int32_t)index].path == path)
					{
						m_selection_directory = path;
						Vector<TreeItem*> items = m_file_grid->visible_items();
						for (uint32_t item_index = 0; item_index < items.size(); item_index++)
						{
							if (items[(int32_t)item_index]->node_id() == m_directory_entries[(int32_t)index].node_id)
							{
								m_file_grid->select(items[(int32_t)item_index]);
								break;
							}
						}
						break;
					}
				}
				result = true;
			}
		}
	}
	return result;
}

// Accept the currently browsed directory.
void DirectoryDialog::accept()
{
	String path = m_selection_directory.size() > 0 ? m_selection_directory : m_current_directory;
	if (path.size() > 0 && LocalDirectory::exists(path.c_str()))
	{
		m_selected_directory = path;
		publish_result(true);
	}
}

// Cancel directory selection and emit an empty result.
void DirectoryDialog::cancel()
{
	publish_result(false);
}

// Populate the main grid with only directories and a parent-navigation row.
void DirectoryDialog::rebuild_entries()
{
	m_directory_entries.clear();
	m_selection_directory.clear();
	if (m_file_grid && m_current_directory.size() > 0)
	{
		m_file_grid->clear();
		String parent = FileTools::parent_path(m_current_directory);
		if (parent != m_current_directory)
		{
			TreeItem* parent_item = m_file_grid->append("..");
			TreeItem* parent_child = parent_item->append_child("");
			parent_child->hidden(true);
			DirectoryEntry entry;
			entry.node_id = parent_item->node_id();
			entry.path = parent;
			m_directory_entries.push_back(entry);
		}

		Directory directory;
		if (directory.open(m_current_directory) && directory.first())
		{
			bool more = true;
			while (more)
			{
				String filename = directory.filename();
				if (filename != "." && filename != "..")
				{
					String path = directory.full_path();
					bool is_directory = bd_is_directory(path.c_str());
					bool visible_hidden = m_show_hidden_files || !bd_is_hidden(path.c_str());
					if (is_directory && visible_hidden)
					{
						TreeItem* item = m_file_grid->append(normalize_display_text(filename));
						TreeItem* child = item->append_child("");
						child->hidden(true);
						DirectoryEntry entry;
						entry.node_id = item->node_id();
						entry.path = path;
						m_directory_entries.push_back(entry);
					}
				}
				more = directory.next();
			}
		}
		m_file_grid->auto_size_columns();
	}
}

// Find a browsable directory associated with a tree node.
DirectoryDialog::DirectoryEntry* DirectoryDialog::find_directory_entry(uint64_t node_id)
{
	DirectoryEntry* result = nullptr;
	for (uint32_t index = 0; index < m_directory_entries.size() && result == nullptr; index++)
	{
		if (m_directory_entries[(int32_t)index].node_id == node_id)
		{
			result = &m_directory_entries[(int32_t)index];
		}
	}
	return result;
}

// Close the picker and publish its accepted or cancelled directory.
void DirectoryDialog::publish_result(bool accepted)
{
	m_accepted = accepted;
	if (!accepted)
	{
		m_selected_directory.clear();
	}
	UIManager::notifier()->push_event(new DirectoryDialogEvent(m_accepted, m_selected_directory, m_owner));
	close();
}

// Accept the current directory from the Select button.
void DirectoryDialog::on_select_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	accept();
}

// Create a folder from the optional creation button.
void DirectoryDialog::on_create_directory_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	create_directory();
}

// Create a folder when Enter is pressed in its name field.
void DirectoryDialog::on_new_directory_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		create_directory();
	}
}

// Navigate into the keyboard-focused directory.
void DirectoryDialog::on_directory_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && m_file_grid && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		TreeItem* item = m_file_grid->focused_item();
		DirectoryEntry* entry = item ? find_directory_entry(item->node_id()) : nullptr;
		if (entry)
		{
			navigate_to(entry->path);
		}
	}
}

// Select a directory without immediately navigating into it.
void DirectoryDialog::on_directory_selection(Widget* widget, const TreeSelectionEvent& event)
{
	(void)widget;
	const Vector<uint64_t>& ids = event.selected_ids();
	for (uint32_t index = 0; index < ids.size(); index++)
	{
		DirectoryEntry* entry = find_directory_entry(ids[(int32_t)index]);
		if (entry)
		{
			m_selection_directory = entry->path;
		}
	}
}

// Enter a directory only after a double-click; a single click selects it.
void DirectoryDialog::on_directory_click(Widget* widget, const ClickEvent& event)
{
	(void)event;
	TreeGrid* grid = dynamic_cast<TreeGrid*>(widget);
	TreeItem* item = grid ? grid->focused_item() : nullptr;
	DirectoryEntry* entry = item ? find_directory_entry(item->node_id()) : nullptr;
	uint64_t now = SystemTime::get_time_ms();
	if (entry && entry->node_id == m_last_clicked_node_id && now - m_last_click_time <= DOUBLE_CLICK_INTERVAL_MS)
	{
		String path = entry->path;
		navigate_to(path);
		m_last_clicked_node_id = 0;
		m_last_click_time = 0;
	}
	else if (entry)
	{
		m_last_clicked_node_id = entry->node_id;
		m_last_click_time = now;
	}
	else
	{
		m_last_clicked_node_id = 0;
		m_last_click_time = 0;
	}
}
