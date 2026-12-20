#include "berialdraw_imp.hpp"
#include <cstdio>

using namespace berialdraw;

namespace
{
	class FileDialogTestReceiver
	{
	public:
		void on_result(Widget* widget, const FileDialogEvent& event)
		{
			(void)widget;
			m_received = true;
			m_accepted = event.accepted();
			m_path_count = event.paths().size();
			if (m_path_count > 0)
			{
				m_first_path = event.paths()[0];
			}
		}

		bool received() const { return m_received; }
		bool accepted() const { return m_accepted; }
		uint32_t path_count() const { return m_path_count; }
		const String& first_path() const { return m_first_path; }

	private:
		bool m_received = false;
		bool m_accepted = false;
		uint32_t m_path_count = 0;
		String m_first_path;
	};
}

// Verify the dialog options and configuration API.
void FileDialog::test1()
{
	MemoryLeakLog
	Window owner;
	FileDialog dialog(&owner);

	assert(dialog.multiple_selection() == false);
	assert(dialog.show_hidden_files() == false);
	assert(dialog.initial_directory().size() == 0);

	String home = FileTools::home_directory();
	dialog.initial_directory(home);
	assert(dialog.initial_directory() == home);

	dialog.multiple_selection(true);
	assert(dialog.multiple_selection());
	dialog.multiple_selection(false);
	assert(dialog.multiple_selection() == false);

	dialog.show_hidden_files(true);
	assert(dialog.show_hidden_files());
	dialog.show_hidden_files(false);
	assert(dialog.show_hidden_files() == false);

	dialog.add_filter("Images", "*.png;*.jpg");
	assert(dialog.m_filter_index == 1);
	assert(dialog.current_filter_patterns() == "*.png;*.jpg");
	assert(dialog.m_filter_combo->selected_index() == 1);
	dialog.clear_filters();
	assert(dialog.m_filter_index == 0);
	assert(dialog.current_filter_patterns() == "*");
}

// Verify cancellation is delivered to the owner as an empty result event.
void FileDialog::test2()
{
	MemoryLeakLog
	FileDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	FileDialog dialog(&owner);
	owner.bind(&receiver, &FileDialogTestReceiver::on_result);

	assert(dialog.show());
	UIManager::desktop()->dispatch();
	dialog.cancel();
	UIManager::notifier()->dispatch();

	assert(receiver.received());
	assert(receiver.accepted() == false);
	assert(receiver.path_count() == 0);
	assert(dialog.accepted() == false);
}

// Verify selection refresh, invalid filename handling, and accepted result delivery.
void FileDialog::test3()
{
	MemoryLeakLog

	FileDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	FileDialog dialog(&owner);
	dialog.multiple_selection(true);
	owner.bind(&receiver, &FileDialogTestReceiver::on_result);
	assert(dialog.show());
	UIManager::desktop()->dispatch();

	Edit* filename_edit = dynamic_cast<Edit*>(dialog.search(7015));
	assert(filename_edit != nullptr);
	filename_edit->text("file_dialog_missing_test_file.invalid");
	dialog.m_filename_overrides_selection = true;
	dialog.accept();
	assert(receiver.received() == false);
	assert(dialog.accepted() == false);

	String expected_path = FileTools::join_path(dialog.m_current_directory, "file_dialog_test.txt");
	dialog.m_file_grid->clear();
	dialog.m_file_entries.clear();
	TreeItem* file_item = dialog.m_file_grid->append("file_dialog_test.txt");
	file_item->cell(2, "txt");
	file_item->cell(3, "-");
	file_item->cell(4, "-");
	FileEntry file_entry;
	file_entry.node_id = file_item->node_id();
	file_entry.path = expected_path;
	file_entry.directory = false;
	dialog.m_file_entries.push_back(file_entry);
	dialog.m_file_grid->auto_size_columns();
	dialog.m_file_grid->select(file_item);
	UIManager::notifier()->dispatch();
	assert(dialog.selected_files().size() == 1);
	assert(dialog.selected_files()[0] == expected_path);
	assert(filename_edit->input() == file_item->text());

	dialog.accept();
	UIManager::notifier()->dispatch();
	assert(receiver.received());
	assert(receiver.accepted());
	assert(receiver.path_count() == 1);
	assert(receiver.first_path() == expected_path);
	assert(dialog.accepted());
}

// Verify selecting the parent-directory row navigates to the parent.
void FileDialog::test4()
{
	MemoryLeakLog
	String initial_directory = FileTools::home_directory();
	if (!LocalDirectory::exists(initial_directory.c_str()))
	{
		return;
	}
	String parent_directory = FileTools::parent_path(initial_directory);
	if (parent_directory == initial_directory || !LocalDirectory::exists(parent_directory.c_str()))
	{
		return;
	}

	Window owner;
	owner.size(480, 480);
	FileDialog dialog(&owner);
	dialog.initial_directory(initial_directory);
	assert(dialog.show());
	UIManager::desktop()->dispatch();

	// Updating the initial directory while visible must navigate immediately.
	dialog.initial_directory(parent_directory);
	assert(dialog.m_current_directory == parent_directory);
	dialog.initial_directory(initial_directory);
	assert(dialog.m_current_directory == initial_directory);

	TreeItem* parent_item = nullptr;
	for (uint32_t entry_index = 0; entry_index < dialog.m_file_entries.size() && !parent_item; entry_index++)
	{
		const FileEntry& entry = dialog.m_file_entries[(int32_t)entry_index];
		if (entry.directory && entry.path == parent_directory)
		{
			Vector<TreeItem*> items = dialog.m_file_grid->visible_items();
			for (uint32_t item_index = 0; item_index < items.size() && !parent_item; item_index++)
			{
				if (items[(int32_t)item_index]->node_id() == entry.node_id)
				{
					parent_item = items[(int32_t)item_index];
				}
			}
		}
	}
	assert(parent_item != nullptr);
	dialog.m_file_grid->select(parent_item);
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == parent_directory);
	dialog.close();
}

// Cover the dialog's path, filter, selection, serialization, and keyboard actions.
void FileDialog::test5()
{
	MemoryLeakLog
	FileDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	owner.bind(&receiver, &FileDialogTestReceiver::on_result);
	FileDialog dialog(&owner);
	String fixture_directory = FileTools::home_directory();
	String fixture_filename = "berialdraw_file_dialog_accept_test.tmp";
	String fixture_path = FileTools::join_path(fixture_directory, fixture_filename);
	uint32_t suffix = 0;
	while (File::exists(fixture_path.c_str()))
	{
		fixture_filename.print("berialdraw_file_dialog_accept_test_%u.tmp", (unsigned int)++suffix);
		fixture_path = FileTools::join_path(fixture_directory, fixture_filename);
	}
	File fixture;
	assert(fixture.open(fixture_path.c_str(), "w") == 0);
	assert(fixture.close() == 0);
	assert(LocalDirectory::exists(fixture_directory.c_str()));
	assert(bd_file_exists(fixture_path.c_str()));
	dialog.initial_directory(fixture_directory);

	// Exercise the hidden-window layout before opening the dialog.
	dialog.place();
	assert(dialog.show());
	dialog.place();

	// Exercise the base window serialization wrappers.
	Json serialized;
	JsonIterator write_iterator(serialized);
	dialog.serialize(write_iterator);
	JsonIterator read_iterator(serialized);
	dialog.unserialize(read_iterator);

	// Enter a path and change the active filter through their event handlers.
	KeyEvent enter((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	dialog.on_path_key(dialog.m_path_edit, enter);
	dialog.add_filter("Text", "*.txt");
	dialog.m_filter_combo->select(1);
	Vector<int32_t> previous_indices;
	Vector<int32_t> selected_indices;
	SelectionEvent filter_event(previous_indices, selected_indices, dialog.m_filter_combo);
	dialog.on_filter_selection(dialog.m_filter_combo, filter_event);
	dialog.clear_filters();

	// Rebuild the listing through both hidden-file checkbox transitions.
	CheckEvent show_hidden(true, dialog.m_hidden_files_checkbox);
	dialog.on_hidden_files_check(dialog.m_hidden_files_checkbox, show_hidden);
	CheckEvent hide_hidden(false, dialog.m_hidden_files_checkbox);
	dialog.on_hidden_files_check(dialog.m_hidden_files_checkbox, hide_hidden);
	UIManager::notifier()->dispatch();

	// Selecting multiple entries updates the filename field with the selection count.
	dialog.multiple_selection(true);
	dialog.m_file_grid->clear();
	dialog.m_file_grid->selection_mode(ListSelectionMode::LIST_MULTI_SELECTION);
	dialog.m_file_entries.clear();
	TreeItem* first_item = dialog.m_file_grid->append("first.txt");
	TreeItem* second_item = dialog.m_file_grid->append("second.txt");
	FileEntry first_entry;
	first_entry.node_id = first_item->node_id();
	first_entry.path = FileTools::join_path(fixture_directory, "first.txt");
	first_entry.directory = false;
	dialog.m_file_entries.push_back(first_entry);
	FileEntry second_entry;
	second_entry.node_id = second_item->node_id();
	second_entry.path = FileTools::join_path(fixture_directory, "second.txt");
	second_entry.directory = false;
	dialog.m_file_entries.push_back(second_entry);
	dialog.m_file_grid->select(first_item);
	dialog.m_file_grid->select(second_item);
	UIManager::notifier()->dispatch();
	assert(dialog.m_file_grid->selected_items().size() == 2);
	dialog.refresh_selection();
	assert(dialog.m_selected_files.size() == 2);
	assert(dialog.m_filename_edit->input().size() > 0);
	KeyEvent filename_edit_key('x', KeyEvent::KEY_DOWN);
	dialog.on_filename_key(dialog.m_filename_edit, filename_edit_key);
	assert(dialog.m_filename_overrides_selection);
	assert(dialog.m_selected_files.empty());

	// Keyboard navigation selects files and enters directories.
	dialog.m_file_grid->clear_selection();
	UIManager::notifier()->dispatch();
	dialog.m_file_grid->clear();
	dialog.m_file_entries.clear();
	dialog.m_selected_files.clear();
	dialog.m_file_grid->selection_mode(ListSelectionMode::LIST_MULTI_SELECTION);
	TreeItem* keyboard_file_item = dialog.m_file_grid->append("keyboard-file.tmp");
	TreeItem* keyboard_directory_item = dialog.m_file_grid->append("parent");
	FileEntry keyboard_file_entry;
	keyboard_file_entry.node_id = keyboard_file_item->node_id();
	keyboard_file_entry.path = fixture_path;
	keyboard_file_entry.directory = false;
	dialog.m_file_entries.push_back(keyboard_file_entry);
	String parent_directory = FileTools::parent_path(fixture_directory);
	FileEntry keyboard_directory_entry;
	keyboard_directory_entry.node_id = keyboard_directory_item->node_id();
	keyboard_directory_entry.path = parent_directory;
	keyboard_directory_entry.directory = true;
	dialog.m_file_entries.push_back(keyboard_directory_entry);
	dialog.focus_to(dialog.m_file_grid);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(dialog.m_file_grid->focused_item() == keyboard_file_item);
	assert(keyboard_file_item->selected());
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(dialog.m_file_grid->focused_item() == keyboard_directory_item);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == parent_directory);

	// Pressing Enter on a focused file accepts its path.
	dialog.initial_directory(fixture_directory);
	dialog.m_file_grid->clear();
	dialog.m_file_entries.clear();
	keyboard_file_item = dialog.m_file_grid->append(fixture_filename);
	keyboard_file_entry.node_id = keyboard_file_item->node_id();
	keyboard_file_entry.path = fixture_path;
	dialog.m_file_entries.push_back(keyboard_file_entry);
	dialog.focus_to(dialog.m_file_grid);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(receiver.received());
	assert(receiver.accepted());
	assert(receiver.first_path() == fixture_path);

	// A manually entered filename also enables Open and accepts the same file.
	assert(dialog.show());
	dialog.m_filename_edit->text(fixture_filename);
	dialog.m_filename_overrides_selection = true;
	dialog.update_open_button();
	ClickEvent open_click(Point(0, 0), dialog.m_open_button);
	dialog.on_open_click(dialog.m_open_button, open_click);
	UIManager::notifier()->dispatch();
	assert(receiver.received());
	assert(receiver.accepted());
	assert(receiver.path_count() == 1);
	assert(receiver.first_path() == fixture_path);
	std::remove(fixture_path.c_str());

	// Escape and the Cancel button both publish cancellation.
	assert(dialog.show());
	KeyEvent escape((wchar_t)ReservedKey::KEY_ESCAPE, KeyEvent::KEY_DOWN);
	dialog.on_key(&dialog, escape);
	UIManager::notifier()->dispatch();
	assert(receiver.accepted() == false);

	assert(dialog.show());
	ClickEvent click(Point(0, 0), dialog.m_cancel_button);
	dialog.on_cancel_click(dialog.m_cancel_button, click);
	UIManager::notifier()->dispatch();
	assert(receiver.accepted() == false);
}

// Run all FileDialog tests once.
void FileDialog::test()
{
	static bool done = false;
	if (!done)
	{
		MemoryLeakLog
		done = true;
		test2();
		test3();
		test5();
		test4();
		test1();
	}
}
