#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class DirectoryDialogTestReceiver
	{
	public:
		void on_result(Widget* widget, const DirectoryDialogEvent& event)
		{
			(void)widget;
			m_received = true;
			m_accepted = event.accepted();
			m_path = event.path();
		}

		bool received() const { return m_received; }
		bool accepted() const { return m_accepted; }
		const String& path() const { return m_path; }

	private:
		bool m_received = false;
		bool m_accepted = false;
		String m_path;
	};
}

// Verify the directory dialog configuration API.
void DirectoryDialog::test1()
{
	MemoryLeakLog
	Window owner;
	DirectoryDialog dialog(&owner);

	assert(dialog.initial_directory().size() == 0);
	assert(dialog.show_hidden_files() == false);
	assert(dialog.create_directory() == false);
	assert(dialog.allow_create_directory() == false);

	String home = FileTools::home_directory();
	dialog.initial_directory(home);
	assert(dialog.initial_directory() == home);
	dialog.show_hidden_files(true);
	assert(dialog.show_hidden_files());
	dialog.show_hidden_files(false);
	assert(dialog.show_hidden_files() == false);
	dialog.allow_create_directory(true);
	assert(dialog.allow_create_directory());
	dialog.allow_create_directory(false);
	assert(dialog.allow_create_directory() == false);
}

// Verify acceptance, optional folder creation, and cancellation results.
void DirectoryDialog::test2()
{
	MemoryLeakLog
	DirectoryDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	owner.bind(&receiver, &DirectoryDialogTestReceiver::on_result);
	DirectoryDialog dialog(&owner);
	String home = FileTools::home_directory();
	String missing_directory = FileTools::join_path(home, "berialdraw_missing_directory_dialog_start");
	assert(!LocalDirectory::exists(missing_directory.c_str()));
	dialog.initial_directory(missing_directory);

	assert(dialog.show());
	assert(dialog.m_current_directory == home);
	dialog.accept();
	UIManager::notifier()->dispatch();
	assert(receiver.received());
	assert(receiver.accepted());
	assert(receiver.path() == home);
	assert(dialog.selected_directory() == home);
	dialog.initial_directory(home);

	String created_name = "berialdraw_directory_dialog_test";
	String created_path = FileTools::join_path(home, created_name);
	uint32_t suffix = 0;
	while (LocalDirectory::exists(created_path.c_str()) || File::exists(created_path.c_str()))
	{
		created_name.print("berialdraw_directory_dialog_test_%u", (unsigned int)++suffix);
		created_path = FileTools::join_path(home, created_name);
	}

	assert(dialog.show());
	dialog.allow_create_directory(true);
	ClickEvent create_prompt_click(Point(0, 0), dialog.m_other_button);
	dialog.on_other_click(dialog.m_other_button, create_prompt_click);
	assert(dialog.m_create_directory_dialog != nullptr);
	dialog.m_create_directory_dialog->text(created_name);
	dialog.m_create_directory_dialog->accept();
	UIManager::notifier()->dispatch();
	assert(LocalDirectory::exists(created_path.c_str()));
	dialog.other();
	assert(dialog.m_create_directory_dialog != nullptr);
	dialog.m_create_directory_dialog->text(created_name);
	dialog.m_create_directory_dialog->accept();
	UIManager::notifier()->dispatch();
	assert(!LocalDirectory::exists(FileTools::join_path(created_path, created_name).c_str()));
	String cancelled_name = "berialdraw_cancelled_directory_dialog_test";
	String cancelled_path = FileTools::join_path(home, cancelled_name);
	uint32_t cancelled_suffix = 0;
	while (LocalDirectory::exists(cancelled_path.c_str()) || File::exists(cancelled_path.c_str()))
	{
		cancelled_name.print("berialdraw_cancelled_directory_dialog_test_%u", (unsigned int)++cancelled_suffix);
		cancelled_path = FileTools::join_path(home, cancelled_name);
	}
	dialog.other();
	assert(dialog.m_create_directory_dialog != nullptr);
	dialog.m_create_directory_dialog->text(cancelled_name);
	dialog.m_create_directory_dialog->cancel();
	UIManager::notifier()->dispatch();
	assert(!LocalDirectory::exists(cancelled_path.c_str()));
	TreeItem* created_item = nullptr;
	Vector<TreeItem*> visible_items = dialog.m_file_grid->visible_items();
	for (uint32_t item_index = 0; item_index < visible_items.size() && !created_item; item_index++)
	{
		if (visible_items[(int32_t)item_index]->text() == created_name)
		{
			created_item = visible_items[(int32_t)item_index];
		}
	}
	assert(created_item != nullptr);
	dialog.m_file_grid->select(created_item);
	dialog.accept();
	UIManager::notifier()->dispatch();
	assert(receiver.accepted());
	assert(receiver.path() == created_path);
	assert(dialog.m_selection_directory == created_path);
	assert(dialog.show());
	assert(dialog.m_current_directory == home);
	TreeItem* reopened_created_item = nullptr;
	visible_items = dialog.m_file_grid->visible_items();
	for (uint32_t item_index = 0; item_index < visible_items.size() && !reopened_created_item; item_index++)
	{
		if (visible_items[(int32_t)item_index]->text() == created_name)
		{
			reopened_created_item = visible_items[(int32_t)item_index];
		}
	}
	assert(reopened_created_item != nullptr);

	auto focus_directory_item = [&dialog](TreeItem* target)
	{
		Vector<TreeItem*> items = dialog.m_file_grid->visible_items();
		uint32_t target_index = 0;
		while (target_index < items.size() && items[(int32_t)target_index] != target)
		{
			target_index++;
		}
		assert(target_index < items.size());
		dialog.focus_to(dialog.m_file_grid);
		UIManager::notifier()->key((wchar_t)ReservedKey::KEY_HOME, KeyEvent::KEY_DOWN);
		UIManager::notifier()->dispatch();
		for (uint32_t index = 0; index < target_index; index++)
		{
			UIManager::notifier()->key((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
			UIManager::notifier()->dispatch();
		}
		assert(dialog.m_file_grid->focused_item() == target);
	};

	focus_directory_item(reopened_created_item);
	assert(dialog.m_current_directory == home);
	UIManager::notifier()->push_event(new TreeActivationEvent(reopened_created_item->node_id(), dialog.m_file_grid));
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == created_path);

	// Restore the parent and verify Enter navigates into the selected folder.
	dialog.initial_directory(home);
	TreeItem* recreated_item = nullptr;
	visible_items = dialog.m_file_grid->visible_items();
	for (uint32_t item_index = 0; item_index < visible_items.size() && !recreated_item; item_index++)
	{
		if (visible_items[(int32_t)item_index]->text() == created_name)
		{
			recreated_item = visible_items[(int32_t)item_index];
		}
	}
	assert(recreated_item != nullptr);
	focus_directory_item(recreated_item);
	KeyEvent enter_directory((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	dialog.on_directory_key(dialog.m_file_grid, enter_directory);
	assert(dialog.m_current_directory == created_path);

	ClickEvent select_click(Point(0, 0), dialog.m_select_button);
	dialog.on_select_click(dialog.m_select_button, select_click);
	UIManager::notifier()->dispatch();
	assert(receiver.received());
	assert(receiver.accepted());
	assert(receiver.path() == created_path);
	assert(bd_remove_directory(created_path.c_str()));

	assert(dialog.show());
	dialog.cancel();
	UIManager::notifier()->dispatch();
	assert(receiver.received());
	assert(receiver.accepted() == false);
	assert(receiver.path().size() == 0);
	assert(dialog.selected_directory().size() == 0);
}

// Verify folder contents are loaded one level at a time and activated by double-click.
void DirectoryDialog::test3()
{
	MemoryLeakLog
	String home = FileTools::home_directory();
	String root_name = "berialdraw_folder_dialog_lazy_tree_test";
	String root_path = FileTools::join_path(home, root_name);
	uint32_t suffix = 0;
	while (LocalDirectory::exists(root_path.c_str()))
	{
		root_name.print("berialdraw_folder_dialog_lazy_tree_test_%u", (unsigned int)++suffix);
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
	DirectoryDialog dialog(&owner);
	dialog.initial_directory(root_path);
	assert(dialog.show());
	UIManager::desktop()->dispatch("$(ui.tests)/out/directory_dialog_1.svg");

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
	assert(child_item->children().size() == 1);
	assert(child_item->children()[0]->hidden());
	assert(dialog.m_file_grid->expanded_icon().size() > 0);
	assert(dialog.m_file_grid->collapsed_icon().size() > 0);

	dialog.m_file_grid->select(child_item);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->dispatch();
	UIManager::notifier()->dispatch();
	UIManager::notifier()->dispatch();
	assert(dialog.m_current_directory == root_path);
	assert(dialog.m_selection_directory == child_path);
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
	assert(!grandchild_item->expanded());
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
	assert(dialog.m_selection_directory.size() == 0);
	dialog.close();

	assert(bd_remove_directory(great_grandchild_path.c_str()));
	assert(bd_remove_directory(grandchild_path.c_str()));
	assert(bd_remove_directory(child_path.c_str()));
	assert(bd_remove_directory(root_path.c_str()));
}

// Run all DirectoryDialog tests once.
void DirectoryDialog::test()
{
	static bool done = false;
	if (!done)
	{
		MemoryLeakLog
		done = true;
		test3();
		test2();
		test1();
	}
}
#endif
