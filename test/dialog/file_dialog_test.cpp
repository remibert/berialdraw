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
	String fixture_directory = FileTools::home_directory();
	String fixture_filename = "berialdraw_file_dialog_selection_test.tmp";
	String fixture_path = FileTools::join_path(fixture_directory, fixture_filename);
	uint32_t suffix = 0;
	while (File::exists(fixture_path.c_str()) || LocalDirectory::exists(fixture_path.c_str()))
	{
		fixture_filename.print("berialdraw_file_dialog_selection_test_%u.tmp", (unsigned int)++suffix);
		fixture_path = FileTools::join_path(fixture_directory, fixture_filename);
	}
	File fixture;
	assert(fixture.open(fixture_path.c_str(), "w") == 0);
	assert(fixture.close() == 0);

	FileDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	FileDialog dialog(&owner);
	dialog.multiple_selection(true);
	dialog.initial_directory(fixture_directory);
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

	TreeItem* file_item = nullptr;
	Vector<TreeItem*> items = dialog.m_file_grid->visible_items();
	for (uint32_t index = 0; index < items.size() && !file_item; index++)
	{
		String path;
		bool is_directory = false;
		if (dialog.m_file_grid->entry(items[(int32_t)index]->node_id(), path, is_directory) &&
			!is_directory && path == fixture_path)
		{
			file_item = items[(int32_t)index];
		}
	}
	assert(file_item != nullptr);
	dialog.m_file_grid->select(file_item);
	UIManager::notifier()->dispatch();
	assert(dialog.selected_files().size() == 1);
	assert(dialog.selected_files()[0] == fixture_path);
	assert(filename_edit->input() == file_item->text());

	dialog.accept();
	UIManager::notifier()->dispatch();
	assert(receiver.received());
	assert(receiver.accepted());
	assert(receiver.path_count() == 1);
	assert(receiver.first_path() == fixture_path);
	assert(dialog.accepted());
	std::remove(fixture_path.c_str());
}

// Verify the parent-directory row navigates only when activated.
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
	UIManager::desktop()->dispatch("$(ui.tests)/out/file_dialog_1.svg");

	// Updating the initial directory while visible must navigate immediately.
	dialog.initial_directory(parent_directory);
	assert(dialog.m_current_directory == parent_directory);
	dialog.initial_directory(initial_directory);
	assert(dialog.m_current_directory == initial_directory);

	TreeItem* parent_item = nullptr;
	Vector<TreeItem*> items = dialog.m_file_grid->visible_items();
	for (uint32_t item_index = 0; item_index < items.size() && !parent_item; item_index++)
	{
		String path;
		bool is_directory = false;
		if (dialog.m_file_grid->entry(items[(int32_t)item_index]->node_id(), path, is_directory) &&
			is_directory && path == parent_directory)
		{
			parent_item = items[(int32_t)item_index];
		}
	}
	assert(parent_item != nullptr);
	dialog.m_file_grid->select(parent_item);
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == initial_directory);
	UIManager::notifier()->push_event(new TreeActivationEvent(parent_item->node_id(), dialog.m_file_grid));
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
	while (File::exists(fixture_path.c_str()) || LocalDirectory::exists(fixture_path.c_str()))
	{
		fixture_filename.print("berialdraw_file_dialog_accept_test_%u.tmp", (unsigned int)++suffix);
		fixture_path = FileTools::join_path(fixture_directory, fixture_filename);
	}
	String second_filename = "berialdraw_file_dialog_multi_test.tmp";
	String second_path = FileTools::join_path(fixture_directory, second_filename);
	suffix = 0;
	while (File::exists(second_path.c_str()) || LocalDirectory::exists(second_path.c_str()))
	{
		second_filename.print("berialdraw_file_dialog_multi_test_%u.tmp", (unsigned int)++suffix);
		second_path = FileTools::join_path(fixture_directory, second_filename);
	}
	File fixture;
	assert(fixture.open(fixture_path.c_str(), "w") == 0);
	assert(fixture.close() == 0);
	File second_fixture;
	assert(second_fixture.open(second_path.c_str(), "w") == 0);
	assert(second_fixture.close() == 0);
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

	auto find_file_item = [&dialog](const String& target_path)
	{
		TreeItem* result = nullptr;
		Vector<TreeItem*> items = dialog.m_file_grid->visible_items();
		for (uint32_t index = 0; index < items.size() && !result; index++)
		{
			String path;
			bool is_directory = false;
			if (dialog.m_file_grid->entry(items[(int32_t)index]->node_id(), path, is_directory) &&
				!is_directory && path == target_path)
			{
				result = items[(int32_t)index];
			}
		}
		return result;
	};

	// A programmatic multi-selection updates the filename field with the selection count.
	dialog.multiple_selection(true);
	dialog.rebuild_entries();
	TreeItem* first_item = find_file_item(fixture_path);
	TreeItem* second_item = find_file_item(second_path);
	assert(first_item != nullptr);
	assert(second_item != nullptr);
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
	dialog.multiple_selection(false);
	dialog.initial_directory(fixture_directory);
	String parent_directory = FileTools::parent_path(fixture_directory);
	TreeItem* keyboard_directory_item = nullptr;
	Vector<TreeItem*> visible_items = dialog.m_file_grid->visible_items();
	for (uint32_t index = 0; index < visible_items.size() && !keyboard_directory_item; index++)
	{
		String path;
		bool is_directory = false;
		if (dialog.m_file_grid->entry(visible_items[(int32_t)index]->node_id(), path, is_directory) &&
			is_directory && path == parent_directory)
		{
			keyboard_directory_item = visible_items[(int32_t)index];
		}
	}
	assert(keyboard_directory_item != nullptr);
	dialog.focus_to(dialog.m_file_grid);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_HOME, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(dialog.m_file_grid->focused_item() == keyboard_directory_item);
	assert(dialog.m_file_grid->selected_item() == keyboard_directory_item);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == parent_directory);

	// Pressing Enter on a focused file accepts its path.
	dialog.initial_directory(fixture_directory);
	TreeItem* keyboard_file_item = find_file_item(fixture_path);
	assert(keyboard_file_item != nullptr);
	visible_items = dialog.m_file_grid->visible_items();
	uint32_t keyboard_file_index = 0;
	while (keyboard_file_index < visible_items.size() &&
		visible_items[(int32_t)keyboard_file_index] != keyboard_file_item)
	{
		keyboard_file_index++;
	}
	assert(keyboard_file_index < visible_items.size());
	dialog.focus_to(dialog.m_file_grid);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_HOME, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	for (uint32_t index = 0; index < keyboard_file_index; index++)
	{
		UIManager::notifier()->key((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
		UIManager::notifier()->dispatch();
	}
	assert(dialog.m_file_grid->focused_item() == keyboard_file_item);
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
	std::remove(second_path.c_str());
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

// Verify folder contents are loaded one level at a time and activated by double-click.
void FileDialog::test6()
{
	MemoryLeakLog
	String home = FileTools::home_directory();
	String root_name = "berialdraw_file_dialog_lazy_tree_test";
	String root_path = FileTools::join_path(home, root_name);
	uint32_t suffix = 0;
	while (LocalDirectory::exists(root_path.c_str()))
	{
		root_name.print("berialdraw_file_dialog_lazy_tree_test_%u", (unsigned int)++suffix);
		root_path = FileTools::join_path(home, root_name);
	}

	String child_path = FileTools::join_path(root_path, "child");
	String grandchild_path = FileTools::join_path(child_path, "grandchild");
	String great_grandchild_path = FileTools::join_path(grandchild_path, "great-grandchild");
	assert(bd_create_directory(root_path.c_str()));
	assert(bd_create_directory(child_path.c_str()));
	assert(bd_create_directory(grandchild_path.c_str()));
	assert(bd_create_directory(great_grandchild_path.c_str()));

	Window owner;
	owner.size(480, 480);
	FileDialog dialog(&owner);
	dialog.initial_directory(root_path);
	assert(dialog.show());
	UIManager::desktop()->dispatch();

	TreeItem* child_item = nullptr;
	Vector<TreeItem*> visible_items = dialog.m_file_grid->visible_items();
	for (uint32_t index = 0; index < visible_items.size() && !child_item; index++)
	{
		if (visible_items[(int32_t)index]->text() == "child")
		{
			child_item = visible_items[(int32_t)index];
		}
	}
	assert(child_item != nullptr);
	assert(dialog.m_file_grid->entry_count() == 2);
	assert(!child_item->expanded());
	assert(child_item->child_count() == 1);
	assert(child_item->children()[0]->hidden());
	assert(dialog.m_file_grid->expanded_icon().size() > 0);
	assert(dialog.m_file_grid->collapsed_icon().size() > 0);
	String child_entry_path;
	bool child_is_directory = false;
	assert(dialog.m_file_grid->entry(child_item->node_id(), child_entry_path, child_is_directory));
	assert(child_entry_path == child_path && child_is_directory);

	dialog.m_file_grid->select(child_item);
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == root_path);
	assert(!child_item->expanded());
	assert(dialog.m_file_grid->entry_count() == 2);

	child_item->expanded(true);
	UIManager::notifier()->dispatch();
	assert(child_item->expanded());
	assert(dialog.m_file_grid->entry_count() == 3);

	TreeItem* grandchild_item = nullptr;
	visible_items = dialog.m_file_grid->visible_items();
	for (uint32_t index = 0; index < visible_items.size() && !grandchild_item; index++)
	{
		if (visible_items[(int32_t)index]->text() == "grandchild")
		{
			grandchild_item = visible_items[(int32_t)index];
		}
	}
	assert(grandchild_item != nullptr);
	String grandchild_entry_path;
	bool grandchild_is_directory = false;
	assert(dialog.m_file_grid->entry(grandchild_item->node_id(), grandchild_entry_path,
		grandchild_is_directory));
	assert(grandchild_entry_path == grandchild_path && grandchild_is_directory);
	assert(dialog.m_file_grid->entry_count() == 3);

	grandchild_item->expanded(true);
	UIManager::notifier()->dispatch();
	assert(dialog.m_file_grid->entry_count() == 4);
	bool great_grandchild_loaded = false;
	visible_items = dialog.m_file_grid->visible_items();
	for (uint32_t index = 0; index < visible_items.size(); index++)
	{
		String path;
		bool is_directory = false;
		if (dialog.m_file_grid->entry(visible_items[(int32_t)index]->node_id(), path, is_directory) &&
			is_directory && path == great_grandchild_path)
		{
			great_grandchild_loaded = true;
		}
	}
	assert(great_grandchild_loaded);

	UIManager::notifier()->push_event(new TreeActivationEvent(child_item->node_id(), dialog.m_file_grid));
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == child_path);
	dialog.close();

	assert(bd_remove_directory(great_grandchild_path.c_str()));
	assert(bd_remove_directory(grandchild_path.c_str()));
	assert(bd_remove_directory(child_path.c_str()));
	assert(bd_remove_directory(root_path.c_str()));
}

// Run all FileDialog tests once.
void FileDialog::test()
{
	static bool done = false;
	if (!done)
	{
		MemoryLeakLog
		done = true;
		test6();
		test2();
		test3();
		test5();
		test4();
		test1();
	}
}
