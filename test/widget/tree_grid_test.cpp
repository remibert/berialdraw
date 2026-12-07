#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
void TreeGrid::test()
{
	TreeGrid* tree = new TreeGrid((berialdraw::Widget*)0);
	assert(tree->row_height() == 24);
	assert(tree->header_height() == 28);
	assert(tree->indentation() == 16);
	uint64_t id_column = tree->add_column("ID", 60, 40, 100);
	uint64_t type_column = tree->add_column("Type", 90, 60, 150);
	uint64_t hierarchy_column_id = tree->add_column("Name", 180, 100, 300);
	assert(tree->hierarchy_column(hierarchy_column_id));
	assert(tree->hierarchy_column() == hierarchy_column_id);
	assert(!tree->hierarchy_column(id_column));

	TreeItem* root = tree->append("root");
	TreeItem* child = root->append_child("child");
	child->cell(id_column, "1");
	child->cell(type_column, "file");
	TreeItem* leaf = child->append_child("leaf");
	leaf->cell(type_column, "leaf");
	assert(tree->root_count() == 1);
	assert(root->child_count() == 1);
	assert(tree->visible_items().size() == 3);
	tree->selection_mode(ListSelectionMode::LIST_MULTI_SELECTION);
	tree->select(child);
	assert(tree->selected_items().size() == 1);

	root->expanded(false);
	assert(tree->visible_items().size() == 1);
	assert(tree->selected_items().size() == 0);
	root->expanded(true);
	assert(tree->visible_items().size() == 3);
	assert(tree->column_width(hierarchy_column_id) == 180);
	tree->column_width(hierarchy_column_id, 500);
	assert(tree->column_width(hierarchy_column_id) == 300);
	assert(tree->insert(nullptr, 4, "invalid") == nullptr);

	tree->remove(child);
	assert(root->child_count() == 0);
	assert(tree->visible_items().size() == 1);
	(void)leaf;
	delete tree;
}
#endif
