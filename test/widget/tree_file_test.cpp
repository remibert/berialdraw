#include "berialdraw_imp.hpp"
#include <cstdio>

using namespace berialdraw;

#ifdef _DEBUG
// Verify TreeFile filtering, one-level lazy loading, path lookup, and activation.
void TreeFile::test1()
{
	MemoryLeakLog
	String home = FileTools::home_directory();
	String root_name = "berialdraw_tree_file_test";
	String root_path = FileTools::join_path(home, root_name);
	uint32_t suffix = 0;
	while (LocalDirectory::exists(root_path.c_str()))
	{
		root_name.print("berialdraw_tree_file_test_%u", (unsigned int)++suffix);
		root_path = FileTools::join_path(home, root_name);
	}

	String child_path = FileTools::join_path(root_path, "child");
	String grandchild_path = FileTools::join_path(child_path, "grandchild");
	String great_grandchild_path = FileTools::join_path(grandchild_path, "great-grandchild");
	String root_text_path = FileTools::join_path(root_path, "root.txt");
	String root_binary_path = FileTools::join_path(root_path, "root.bin");
	String child_text_path = FileTools::join_path(child_path, "child.txt");
	assert(bd_create_directory(root_path.c_str()));
	assert(bd_create_directory(child_path.c_str()));
	assert(bd_create_directory(grandchild_path.c_str()));
	assert(bd_create_directory(great_grandchild_path.c_str()));

	File root_text;
	assert(root_text.open(root_text_path.c_str(), "w") == 0);
	assert(root_text.close() == 0);
	File root_binary;
	assert(root_binary.open(root_binary_path.c_str(), "w") == 0);
	assert(root_binary.close() == 0);
	File child_text;
	assert(child_text.open(child_text_path.c_str(), "w") == 0);
	assert(child_text.close() == 0);

	Window window;
	window.size(480, 480);
	TreeFile* tree = new TreeFile(&window);
	uint64_t name_column = tree->add_column("Name", 220, 140, 320);
	tree->add_column("Extension", 90, 60, 120);
	tree->add_column("Date", 140, 110, 180);
	tree->add_column("Size", 90, 70, 120);
	assert(tree->hierarchy_column(name_column));
	assert(tree->configure(root_path, true, false, "*.txt"));
	assert(tree->entry_count() == 3);

	TreeItem* child_item = nullptr;
	Vector<TreeItem*> visible_items = tree->visible_items();
	for (uint32_t index = 0; index < visible_items.size() && !child_item; index++)
	{
		String path;
		bool is_directory = false;
		if (tree->entry(visible_items[(int32_t)index]->node_id(), path, is_directory) &&
			is_directory && path == child_path)
		{
			child_item = visible_items[(int32_t)index];
		}
	}
	assert(child_item != nullptr);
	assert(!child_item->expanded());
	String path;
	bool is_directory = false;
	assert(tree->entry(child_item->node_id(), path, is_directory));
	assert(path == child_path && is_directory);

	child_item->expanded(true);
	UIManager::notifier()->dispatch();
	assert(tree->entry_count() == 5);
	TreeItem* grandchild_item = nullptr;
	visible_items = tree->visible_items();
	for (uint32_t index = 0; index < visible_items.size() && !grandchild_item; index++)
	{
		String item_path;
		bool item_is_directory = false;
		if (tree->entry(visible_items[(int32_t)index]->node_id(), item_path, item_is_directory) &&
			item_is_directory && item_path == grandchild_path)
		{
			grandchild_item = visible_items[(int32_t)index];
		}
	}
	assert(grandchild_item != nullptr);
	assert(!grandchild_item->expanded());
	assert(tree->entry_count() == 5);

	grandchild_item->expanded(true);
	UIManager::notifier()->dispatch();
	assert(tree->entry_count() == 6);

	UIManager::notifier()->push_event(new TreeActivationEvent(child_item->node_id(), tree));
	UIManager::notifier()->dispatch();
	assert(tree->directory() == child_path);
	assert(tree->entry_count() == 3);

	tree->show_files(false);
	assert(tree->entry_count() == 2);

	std::remove(child_text_path.c_str());
	std::remove(root_binary_path.c_str());
	std::remove(root_text_path.c_str());
	assert(bd_remove_directory(great_grandchild_path.c_str()));
	assert(bd_remove_directory(grandchild_path.c_str()));
	assert(bd_remove_directory(child_path.c_str()));
	assert(bd_remove_directory(root_path.c_str()));
}

// Run TreeFile tests once.
void TreeFile::test()
{
	static bool done = false;
	if (!done)
	{
		MemoryLeakLog
		done = true;
		test1();
	}
}
#endif
