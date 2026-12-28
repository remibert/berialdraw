#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a directory picker and bind its directory-specific controls.
DirectoryDialog::DirectoryDialog(Window* owner) :
	FileSystemDialog(owner, StyleNames::TYPE_DIRECTORY_DIALOG, "directory_dialog_title", "directory_dialog_name",
		"directory_dialog_show_hidden_folders")
{
	m_allow_create_directory = false;
	m_selected_directory.clear();
	bind(this, &DirectoryDialog::on_create_directory_result);
	bind_widgets();
}

// Destroy the directory picker.
DirectoryDialog::~DirectoryDialog()
{
	if (m_create_directory_dialog)
	{
		m_create_directory_dialog->close();
		delete m_create_directory_dialog;
		m_create_directory_dialog = nullptr;
	}
}

// Clear the previous result before opening the shared browser.
bool DirectoryDialog::show()
{
	m_selected_directory.clear();
	m_pending_directory_name.clear();
	other_text(translate("directory_dialog_create"));
	return FileSystemDialog::show();
}

// Load and bind controls specific to directory selection.
void DirectoryDialog::bind_widgets()
{
	m_select_button = dynamic_cast<Button*>(search(SELECT_BUTTON_ID));
	bool complete = common_widgets_ready() && m_select_button && m_other_button;
	if (complete)
	{
		m_file_grid->selection_mode(ListSelectionMode::LIST_SINGLE_SELECTION);
		m_file_grid->bind(this, &DirectoryDialog::on_directory_selection);
		m_file_grid->bind(this, &DirectoryDialog::on_directory_key);
		m_select_button->text(translate("directory_dialog_select"));
		other_text(translate("directory_dialog_create"));
		other_visible(m_allow_create_directory);
	}
	else
	{
		bd_printf_release("DirectoryDialog: incomplete widget_layout in directory_dialog.sty\n");
	}
}

// Enable or disable the optional create-directory controls.
void DirectoryDialog::allow_create_directory(bool enabled)
{
	m_allow_create_directory = enabled;
	other_text(translate("directory_dialog_create"));
	other_visible(enabled);
}

// Create the entered folder directly beneath the currently browsed directory.
bool DirectoryDialog::create_directory()
{
	return create_directory(m_pending_directory_name);
}

// Create the named folder directly beneath the currently browsed directory.
bool DirectoryDialog::create_directory(const String& name)
{
	bool result = false;
	if (m_allow_create_directory && m_current_directory.size() > 0)
	{
		bool valid_name = name.size() > 0 && name != "." && name != ".." &&
			name.find("/", 0) == INT32_MAX && name.find("\\", 0) == INT32_MAX;
		if (valid_name)
		{
			String path = FileTools::join_path(m_current_directory, name);
			if (!File::exists(path.c_str()) && !LocalDirectory::exists(path.c_str()) && bd_create_directory(path.c_str()))
			{
				rebuild_entries();
				Vector<TreeItem*> items = m_file_grid->visible_items();
				for (uint32_t index = 0; index < items.size(); index++)
				{
					String entry_path;
					bool is_directory = false;
					if (m_file_grid->entry(items[(int32_t)index]->node_id(), entry_path, is_directory) &&
						is_directory && entry_path == path)
					{
						m_selection_directory = path;
						m_file_grid->select(items[(int32_t)index]);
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
	String path = m_current_directory;
	TreeItem* item = m_file_grid ? m_file_grid->selected_item() : nullptr;
	if (item && m_file_grid)
	{
		String selected_path;
		bool is_directory = false;
		if (m_file_grid->entry(item->node_id(), selected_path, is_directory) && is_directory)
		{
			path = selected_path;
		}
	}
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

// Close the picker and discard any active folder-name prompt.
void DirectoryDialog::close()
{
	if (m_create_directory_dialog)
	{
		m_create_directory_dialog->close();
		delete m_create_directory_dialog;
		m_create_directory_dialog = nullptr;
	}
	DialogBase::close();
}

// Populate the main grid with the current directory's folders and a parent row.
void DirectoryDialog::rebuild_entries()
{
	m_selection_directory.clear();
	if (m_file_grid)
	{
		m_file_grid->configure(m_current_directory, false, m_show_hidden_files, "*");
	}
}

// Close the picker and publish its accepted or cancelled directory.
void DirectoryDialog::publish_result(bool accepted)
{
	if (m_visible)
	{
		m_accepted = accepted;
		if (!accepted)
		{
			m_selected_directory.clear();
		}
		UIManager::notifier()->push_event(new DirectoryDialogEvent(m_accepted, m_selected_directory, m_owner));
		close();
	}
}

// Accept the current directory from the Select action.
void DirectoryDialog::on_select_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	accept();
}

// Open a text prompt to collect the new folder name.
void DirectoryDialog::other()
{
	if (m_allow_create_directory && m_visible)
	{
		if (m_create_directory_dialog)
		{
			m_create_directory_dialog->close();
			delete m_create_directory_dialog;
			m_create_directory_dialog = nullptr;
		}
		m_create_directory_dialog = new TextInputDialog(this);
		m_create_directory_dialog->title(translate("directory_dialog_create_title"));
		m_create_directory_dialog->prompt(translate("directory_dialog_new_name"));
		m_create_directory_dialog->accept_text(translate("directory_dialog_create"));
		m_create_directory_dialog->max_length(255);
		m_create_directory_dialog->show();
	}
}

// Navigate into the keyboard-focused directory.
void DirectoryDialog::on_directory_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && m_file_grid && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		TreeItem* item = m_file_grid->focused_item();
		String path;
		bool is_directory = false;
		if (item && m_file_grid->entry(item->node_id(), path, is_directory) && is_directory)
		{
			navigate_to(path);
		}
	}
}

// Select a directory without immediately navigating into it.
void DirectoryDialog::on_directory_selection(Widget* widget, const TreeSelectionEvent& event)
{
	(void)event;
	if (widget == m_file_grid && m_file_grid)
	{
		m_selection_directory.clear();
		TreeItem* item = m_file_grid->selected_item();
		if (item)
		{
			String path;
			bool is_directory = false;
			if (m_file_grid->entry(item->node_id(), path, is_directory) && is_directory)
			{
				m_selection_directory = path;
			}
		}
	}
}

// Create a folder from the accepted text prompt and release the prompt window.
void DirectoryDialog::on_create_directory_result(Widget* widget, const TextInputDialogEvent& event)
{
	(void)widget;
	TextInputDialog* prompt = m_create_directory_dialog;
	m_create_directory_dialog = nullptr;
	if (event.accepted())
	{
		m_pending_directory_name = event.text();
		create_directory();
		m_pending_directory_name.clear();
	}
	delete prompt;
}
