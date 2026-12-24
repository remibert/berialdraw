#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class TreeActivationTestReceiver
	{
	public:
		void on_activation(Widget* widget, const TreeActivationEvent& event)
		{
			(void)widget;
			m_received = true;
			m_node_id = event.node_id();
		}

		bool received() const { return m_received; }
		uint64_t node_id() const { return m_node_id; }

	private:
		bool m_received = false;
		uint64_t m_node_id = 0;
	};
}

// Test 1
void TreeGrid::test1()
{
	Window window;
	window.position(0, 0);
	window.size(500, 280);
	window.color(Color::WHITE);

	TreeGrid* tree = new TreeGrid(&window);
	tree->position(10, 10);
	tree->size(470, 250);
	assert(tree->row_height() == 24);
	assert(tree->header_height() == 28);
	assert(tree->indentation() == 16);

	uint64_t id_column = tree->add_column("ID", 60, 40, 100);
	uint64_t hierarchy_column_id = tree->add_column("Name", 180, 100, 300);
	assert(tree->hierarchy_column(hierarchy_column_id));
	assert(tree->hierarchy_column() == hierarchy_column_id);
	assert(!tree->hierarchy_column(id_column));
	assert(tree->column_id(0) == id_column);
	assert(tree->column_id(20) == 0);
	assert(tree->add_column("Bounded", 20, 50, 10) != 0);
	uint64_t bounded_column = tree->column_id(tree->column_count() - 1);
	assert(tree->column_width(bounded_column) == 50);

	TreeItem* root = tree->insert(nullptr, 0, "root");
	TreeItem* other_root = tree->append("other");
	TreeItem* first_child = root->insert_child(0, "first");
	TreeItem* second_child = root->insert_child(1, "second");
	TreeItem* child = root->insert_child(1, "child");
	assert(root->child_count() == 3);
	assert(root->children()[0] == first_child);
	assert(root->children()[1] == child);
	assert(tree->root_at(0) == root);
	assert(tree->root_at(1) == other_root);
	assert(tree->root_at(-1) == nullptr);
	assert(tree->root_at(2) == nullptr);

	child->cell(id_column, "1");
	uint64_t type_column = tree->add_column("Type", 90, 60, 150);
	child->cell(type_column, "file");
	assert(child->cell(type_column) == "file");
	assert(child->cell(hierarchy_column_id).size() == 0);
	assert(tree->visible_items().size() == 5);
	child->hidden(true);
	assert(tree->visible_items().size() == 4);
	child->hidden(false);
	assert(tree->visible_items().size() == 5);
	tree->show_icons(true);
	assert(tree->m_projection_dirty);
	tree->show_icons(false);
	tree->visible_items();

	assert(tree->move_column(type_column, 0));
	assert(tree->column_id(0) == type_column);
	assert(tree->column_id(1) == id_column);
	assert(tree->hierarchy_column() == hierarchy_column_id);
	assert(child->cell(type_column) == "file");
	assert(child->cell(id_column) == "1");
	assert(tree->move_column(type_column, 3));
	assert(tree->column_id(3) == type_column);
	assert(!tree->move_column(type_column, (int32_t)tree->column_count()));
	assert(tree->root_count() == 2);
	assert(tree->visible_items().size() == 5);

	root->cell(id_column, "2");
	other_root->cell(id_column, "10");
	tree->toggle_sort(id_column);
	Vector<TreeItem*> sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);
	root->cell(id_column, "20");
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == other_root);
	root->cell(id_column, "2");
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == other_root);
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);

	assert(tree->sort_mode(id_column, TreeGrid::SortMode::NUMBER_COMMA));
	root->cell(id_column, "1,5");
	other_root->cell(id_column, "10,5");
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);
	tree->toggle_sort(id_column);
	tree->toggle_sort(id_column);

	assert(tree->sort_mode(id_column, TreeGrid::SortMode::NUMBER_DOT));
	root->cell(id_column, "1.5");
	other_root->cell(id_column, "10.5");
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);
	tree->toggle_sort(id_column);
	tree->toggle_sort(id_column);

	assert(tree->sort_mode(id_column, TreeGrid::SortMode::AUTO));
	root->cell(id_column, "1,5 KB");
	other_root->cell(id_column, "900 B");
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == other_root);
	tree->toggle_sort(id_column);
	tree->toggle_sort(id_column);

	root->cell(id_column, "2 widgets");
	other_root->cell(id_column, "10 widgets");
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);
	tree->toggle_sort(id_column);
	tree->toggle_sort(id_column);

	assert(tree->sort_mode(id_column, TreeGrid::SortMode::TEXT));
	root->cell(id_column, "2");
	other_root->cell(id_column, "10");
	assert(tree->sort_function(id_column,
		[id_column](uint64_t sorted_column, const String& left, const String& right)
		{
			assert(sorted_column == id_column);
			if (left == right)
			{
				return 0;
			}
			if (left == "2")
			{
				return -1;
			}
			if (right == "2")
			{
				return 1;
			}
			return strcmp(left.c_str(), right.c_str()) < 0 ? -1 : 1;
		}));
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);
	tree->toggle_sort(id_column);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == other_root);
	tree->toggle_sort(id_column);
	assert(tree->sort_function(id_column, TreeGrid::SortFunction()));
	assert(tree->sort_mode(id_column, TreeGrid::SortMode::AUTO));

	tree->toggle_sort(hierarchy_column_id);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == other_root);
	assert(sorted_items[1] == root);
	assert(sorted_items[2] == child);
	assert(sorted_items[3] == first_child);
	child->text("zulu");
	sorted_items = tree->visible_items();
	assert(sorted_items[4] == child);
	child->text("child");
	tree->toggle_sort(hierarchy_column_id);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);
	assert(sorted_items[1] == second_child);
	tree->toggle_sort(hierarchy_column_id);
	sorted_items = tree->visible_items();
	assert(sorted_items[0] == root);
	assert(sorted_items[1] == first_child);
	assert(sorted_items[2] == child);
	assert(sorted_items[3] == second_child);
	assert(sorted_items[4] == other_root);

	tree->selection_mode(ListSelectionMode::LIST_SINGLE_SELECTION);
	tree->select(root);
	tree->select(other_root);
	assert(!root->selected());
	assert(other_root->selected());
	assert(tree->selected_item() == other_root);
	tree->select(root);
	assert(tree->selected_item() == root);

	tree->remove(other_root);
	assert(tree->root_count() == 1);
	tree->unselect(root);
	assert(tree->selected_items().empty());
	tree->select(child);
	assert(tree->selected_items().size() == 1);
	root->expanded(false);
	assert(tree->visible_items().size() == 1);
	assert(tree->selected_items().size() == 0);
	tree->select(child);
	assert(!child->selected());
	root->expanded(true);
	assert(tree->visible_items().size() == 4);
	tree->select(root);
	tree->clear_selection();
	assert(tree->selected_items().empty());

	assert(tree->column_width(hierarchy_column_id) == 180);
	tree->column_width(hierarchy_column_id, 500);
	assert(tree->column_width(hierarchy_column_id) == 300);
	assert(tree->insert(nullptr, 4, "invalid") == nullptr);

	Vector<uint32_t> original_widths;
	for (size_t index = 0; index < tree->column_count(); index++)
	{
		original_widths.push_back(tree->column_width(tree->column_id(index)));
	}
	tree->auto_size_columns();
	assert(tree->column_width(hierarchy_column_id) < 300);
	for (size_t index = 0; index < tree->column_count(); index++)
	{
		tree->column_width(tree->column_id(index), original_widths[(int32_t)index]);
	}
	root->cell(id_column, "");
	UIManager::desktop()->dispatch("$(ui.tests)/out/tree_grid1.svg");
}

// Test 2
void TreeGrid::test2()
{
	Window window;
	window.position(0, 0);
	window.size(460, 300);
	window.color(Color::WHITE);

	TreeGrid* tree = new TreeGrid(&window);
	tree->position(10, 10);
	uint64_t name_column = tree->add_column("Name", 220, 100, 320);
	uint64_t kind_column = tree->add_column("Type", 120, 80, 180);
	tree->hierarchy_column(name_column);

	TreeItem* root = tree->append("root");
	TreeItem* child = root->append_child("child");
	TreeItem* leaf = child->append_child("leaf");
	child->cell(kind_column, "folder");
	leaf->cell(kind_column, "file");

	Size intrinsic_size = tree->content_size();
	assert(intrinsic_size.width() >= 340);
	assert(intrinsic_size.height() >= tree->header_height() + tree->row_height() * 3);
	assert(tree->style_cascade_mode() == StyleCascadeMode::NONE);
	assert(tree->scroll_viewport_inset_top_q6() == (tree->header_height() << 6) +
		tree->header_text_padding().top_q6() + tree->header_text_padding().bottom_q6());
	tree->size(430, 270);

	child->expanded(false);
	tree->collapse_all();
	assert(!root->expanded());
	assert(!child->expanded());
	tree->expand_all();
	assert(root->expanded());
	assert(child->expanded());
	assert(tree->visible_items().size() == 3);
	tree->scroll_to(leaf);

	tree->m_focused_item = leaf;
	tree->m_hovered_item = child;
	tree->m_pending_scroll_item = leaf;
	tree->remove(child);
	assert(tree->m_focused_item == root);
	assert(tree->m_hovered_item == nullptr);
	assert(tree->m_pending_scroll_item == nullptr);
	assert(root->child_count() == 0);

	UIManager::desktop()->dispatch("$(ui.tests)/out/tree_grid2.svg");
	tree->clear();
	assert(tree->root_count() == 0);
	assert(tree->visible_items().empty());
}

// Test 3
void TreeGrid::test3()
{
	TreeGrid source(nullptr);
	uint64_t id_column = source.add_column("ID", 60, 40, 100);
	uint64_t name_column = source.add_column("Name", 180, 100, 300);
	source.hierarchy_column(name_column);

	TreeItem* root = source.append("root");
	root->cell(id_column, "1");
	TreeItem* child = root->append_child("child");
	child->cell(id_column, "2");
	assert(source.sort_mode(id_column, TreeGrid::SortMode::NUMBER_COMMA));
	assert(source.move_column(id_column, 1));
	source.toggle_sort(id_column);
	source.selection_mode(ListSelectionMode::LIST_SINGLE_SELECTION);
	source.select(root);
	assert(root->selected());

	Json json;
	JsonIterator iterator(json);
	source.serialize(iterator);
	JsonIterator serialized_roots = iterator[StyleNames::TREEGRID_ROOTS];
	JsonIterator serialized_root = serialized_roots[0];
	serialized_root[StyleNames::TREEITEM_NODE_ID] = (int64_t)100;

	Window window;
	window.position(0, 0);
	window.size(420, 220);
	window.color(Color::WHITE);
	TreeGrid* restored = new TreeGrid(&window);
	restored->position(10, 10);
	restored->size(400, 200);
	restored->unserialize(iterator);

	assert(restored->column_count() == 2);
	assert(restored->column_id(0) == name_column);
	assert(restored->column_id(1) == id_column);
	assert(restored->column_width(id_column) == 60);
	assert(restored->sort_mode(id_column) == SortMode::NUMBER_COMMA);
	assert(restored->hierarchy_column() == name_column);
	assert(restored->m_sort_column_id == id_column);
	assert(restored->m_sort_direction == SortDirection::ASCENDING);
	assert(restored->root_count() == 1);
	assert(restored->root_at(0)->cell(id_column) == "1");
	assert(restored->root_at(0)->node_id() == 100);
	assert(restored->root_at(0)->child_count() == 1);
	assert(restored->root_at(0)->children()[0]->cell(id_column) == "2");
	assert(restored->root_at(0)->children()[0]->expanded());
	TreeItem* next = restored->append("next");
	assert(next->node_id() > restored->root_at(0)->node_id());
	assert(restored->move_column(id_column, 0));
	restored->toggle_sort(id_column);
	restored->toggle_sort(id_column);

	UIManager::desktop()->dispatch("$(ui.tests)/out/tree_grid3.svg");
}

// Test 4
void TreeGrid::test4()
{
	Window window;
	window.position(0, 0);
	window.size(500, 340);
	window.color(Color::WHITE);

	TreeGrid* tree = new TreeGrid(&window);
	tree->position(10, 10);
	tree->size(460, 300);
	uint64_t name_column = tree->add_column("Name", 100, 80, 140);
	tree->add_column("Type", 120, 0, 180);
	tree->hierarchy_column(name_column);
	tree->font_size(30);
	tree->collapsed_icon("MMMMMMMMMMMMMMMM");

	TreeItem* root = tree->append("root");
	TreeItem* disabled_parent = root->append_child("disabled");
	disabled_parent->enabled(false);
	TreeItem* enabled_child = root->append_child("enabled");
	TreeItem* leaf = enabled_child->append_child("leaf");
	TreeItem* last = nullptr;
	for (int index = 0; index < 12; index++)
	{
		last = tree->append("row");
	}

	UIManager::desktop()->dispatch("$(ui.tests)/out/tree_grid4_1.svg");
	assert(tree->m_placed_items.size() < tree->visible_items().size());
	assert(tree->expander_slot_width_q6() > (100 << 6));
	assert(tree->expander_slot_width_q6(root) < (100 << 6));

	Point min_position;
	Point max_position;
	tree->space_occupied(min_position, max_position);
	assert(max_position.x_q6() > 0);
	assert(max_position.y_q6() > 0);

	Region region(tree->foreclip());
	Point root_position;
	Area root_area = tree->item_area(root);
	root_position.set_q6(root_area.x_q6() + (20 << 6),
		root_area.y_q6() + (root_area.height_q6() >> 1));
	Point child_position;
	Area child_area = tree->item_area(enabled_child);
	child_position.set_q6(child_area.x_q6() + (20 << 6),
		child_area.y_q6() + (child_area.height_q6() >> 1));
	assert(tree->hovered(region, root_position) == tree);
	assert(tree->item_at(root_position) == root);
	assert(tree->hovered(region, child_position) == tree);
	assert(tree->item_at(child_position) == enabled_child);

	Point indicator_position;
	indicator_position.set_q6(root_area.x_q6() + (5 << 6),
		root_area.y_q6() + (root_area.height_q6() >> 1));
	ClickEvent indicator_click(indicator_position, tree);
	tree->on_click(tree, indicator_click);
	assert(!root->expanded());
	tree->on_click(tree, indicator_click);
	assert(root->expanded());

	Point item_position;
	Area leaf_area = tree->item_area(leaf);
	item_position.set_q6(leaf_area.x_q6() + (60 << 6),
		leaf_area.y_q6() + (leaf_area.height_q6() >> 1));
	ClickEvent item_click(item_position, tree);
	tree->selection_mode(ListSelectionMode::LIST_MULTI_SELECTION);
	tree->on_click(tree, item_click);
	assert(leaf->selected());
	ClickEvent other_item_click(item_position, tree);
	tree->on_item_click(last, other_item_click);
	assert(!leaf->selected());
	assert(last->selected());
	ClickEvent control_leaf_click(item_position, tree, KeyEvent::MODIFIER_CONTROL);
	tree->on_item_click(leaf, control_leaf_click);
	assert(leaf->selected());
	assert(last->selected());
	ClickEvent control_last_click(item_position, tree, KeyEvent::MODIFIER_CONTROL);
	tree->on_item_click(last, control_last_click);
	assert(leaf->selected());
	assert(!last->selected());
	tree->clear_selection();
	tree->selection_mode(ListSelectionMode::LIST_SINGLE_SELECTION);
	tree->on_click(tree, item_click);
	assert(tree->selected_item() == leaf);

	Coord header_x = tree->m_foreclip.x_q6() + (Coord)tree->padding().left_q6() +
		(Coord)tree->thickness_q6();
	Coord header_y = tree->m_foreclip.y_q6() + (Coord)(tree->header_height() << 5);
	Point click_position;
	click_position.set_q6(header_x + (20 << 6), header_y);
	ClickEvent click(click_position, tree);
	tree->on_click(tree, click);
	assert(tree->m_sort_column_id == name_column);
	assert(tree->m_sort_direction == SortDirection::ASCENDING);
	tree->toggle_sort(name_column);
	tree->toggle_sort(name_column);
	assert(tree->m_sort_direction == SortDirection::NONE);
	TouchEvent header_tap_down(click_position, TouchEvent::TOUCH_DOWN);
	tree->on_touch(tree, header_tap_down);
	TouchEvent header_tap_up(click_position, TouchEvent::TOUCH_UP);
	tree->on_touch(tree, header_tap_up);
	assert(tree->m_sort_column_id == name_column);
	assert(tree->m_sort_direction == SortDirection::ASCENDING);
	tree->toggle_sort(name_column);
	tree->toggle_sort(name_column);

	Point resize_position;
	resize_position.set_q6(header_x + (100 << 6), header_y);
	TouchEvent touch_down(resize_position, TouchEvent::TOUCH_DOWN);
	tree->on_touch(tree, touch_down);
	Point moved_position;
	moved_position.set_q6(resize_position.x_q6() + (20 << 6), resize_position.y_q6());
	TouchEvent touch_move(moved_position, TouchEvent::TOUCH_MOVE);
	tree->on_touch(tree, touch_move);
	TouchEvent touch_up(moved_position, TouchEvent::TOUCH_UP);
	tree->on_touch(tree, touch_up);
	assert(tree->column_width(name_column) == 120);

	UIManager::desktop()->dispatch("$(ui.tests)/out/tree_grid4_2.svg");

	window.focus_to(tree);
	assert(tree->focused());
	tree->selection_mode(ListSelectionMode::LIST_SINGLE_SELECTION);
	tree->m_focused_item = root;
	KeyEvent down((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
	tree->on_key(tree, down);
	assert(tree->m_focused_item == enabled_child);

	auto focused_index = [tree]()
	{
		Vector<TreeItem*> visible = tree->visible_items();
		int32_t result = -1;
		for (uint32_t index = 0; index < visible.size(); index++)
		{
			if (visible[(int32_t)index] == tree->m_focused_item)
			{
				result = (int32_t)index;
				break;
			}
		}
		return result;
	};
	int32_t page_start_index = focused_index();
	KeyEvent page_down((wchar_t)ReservedKey::KEY_PAGE_DOWN, KeyEvent::KEY_DOWN);
	tree->on_key(tree, page_down);
	assert(focused_index() > page_start_index);
	int32_t page_down_index = focused_index();
	KeyEvent page_up((wchar_t)ReservedKey::KEY_PAGE_UP, KeyEvent::KEY_DOWN);
	tree->on_key(tree, page_up);
	assert(focused_index() < page_down_index);

	KeyEvent home((wchar_t)ReservedKey::KEY_HOME, KeyEvent::KEY_DOWN);
	tree->on_key(tree, home);
	assert(tree->m_focused_item == root);
	KeyEvent end((wchar_t)ReservedKey::KEY_END, KeyEvent::KEY_DOWN);
	tree->on_key(tree, end);
	assert(tree->m_focused_item == last);
	assert(tree->selected_item() == last);
	int32_t end_index = focused_index();
	tree->on_key(tree, page_up);
	int32_t page_up_from_end_index = focused_index();
	assert(page_up_from_end_index < end_index);
	tree->on_key(tree, page_down);
	assert(focused_index() > page_up_from_end_index);

	root->expanded(false);
	tree->m_focused_item = root;
	KeyEvent right((wchar_t)ReservedKey::KEY_RIGHT, KeyEvent::KEY_DOWN);
	tree->on_key(tree, right);
	assert(root->expanded());
	tree->on_key(tree, right);
	assert(tree->m_focused_item == enabled_child);

	KeyEvent left((wchar_t)ReservedKey::KEY_LEFT, KeyEvent::KEY_DOWN);
	tree->on_key(tree, left);
	assert(!enabled_child->expanded());
	enabled_child->enabled(false);
	enabled_child->expanded(true);
	tree->m_focused_item = leaf;
	tree->on_key(tree, left);
	assert(tree->m_focused_item == root);

	tree->clear_selection();
	tree->m_focused_item = root;
	KeyEvent single_space((wchar_t)ReservedKey::KEY_SPACE, KeyEvent::KEY_DOWN);
	tree->on_key(tree, single_space);
	assert(root->selected());

	tree->selection_mode(ListSelectionMode::LIST_MULTI_SELECTION);
	tree->clear_selection();
	tree->m_focused_item = root;
	KeyEvent space((wchar_t)ReservedKey::KEY_SPACE, KeyEvent::KEY_DOWN);
	tree->on_key(tree, space);
	assert(root->selected());

	root->expanded(true);
	KeyEvent enter((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	tree->on_key(tree, enter);
	assert(!root->expanded());

	UIManager::desktop()->dispatch("$(ui.tests)/out/tree_grid4.svg");

	tree->show_icons(true);
	tree->folder_open_icon("$<'path':'.0,0;.256,0;.256,256;.0,0;~;','size':{'width':50,'height':50},'align':'center'>");
	assert(tree->icon_slot_width_q6(root) < (50 << 6));
	root->expanded(true);
	assert(tree->icon_slot_width_q6(root) == (50 << 6));
	assert(tree->row_height_q6(root) >= (50 << 6));
	root->expanded(false);

	uint64_t last_column_id = tree->column_id(tree->column_count() - 1);
	Coord last_boundary = header_x;
	for (size_t index = 0; index < tree->column_count(); index++)
	{
		last_boundary += (Coord)(tree->column_width(tree->column_id(index)) << 6);
	}
	Point last_resize_position;
	last_resize_position.set_q6(last_boundary, header_y);
	TouchEvent last_resize_down(last_resize_position, TouchEvent::TOUCH_DOWN);
	tree->on_touch(tree, last_resize_down);
	Point last_resize_moved;
	last_resize_moved.set_q6(last_boundary + (10 << 6), header_y);
	TouchEvent last_resize_move(last_resize_moved, TouchEvent::TOUCH_MOVE);
	tree->on_touch(tree, last_resize_move);
	TouchEvent last_resize_up(last_resize_moved, TouchEvent::TOUCH_UP);
	tree->on_touch(tree, last_resize_up);
	assert(tree->column_width(last_column_id) == 130);

	last_boundary = header_x;
	for (size_t index = 0; index < tree->column_count(); index++)
	{
		last_boundary += (Coord)(tree->column_width(tree->column_id(index)) << 6);
	}
	last_resize_position.set_q6(last_boundary, header_y);
	TouchEvent last_shrink_down(last_resize_position, TouchEvent::TOUCH_DOWN);
	tree->on_touch(tree, last_shrink_down);
	last_resize_moved.set_q6(last_boundary - (10 << 6), header_y);
	TouchEvent last_shrink_move(last_resize_moved, TouchEvent::TOUCH_MOVE);
	tree->on_touch(tree, last_shrink_move);
	TouchEvent last_shrink_up(last_resize_moved, TouchEvent::TOUCH_UP);
	tree->on_touch(tree, last_shrink_up);
	assert(tree->column_width(last_column_id) == 120);

	root->cell(last_column_id, "details");
	Point drag_start;
	drag_start.set_q6(header_x + (150 << 6), header_y);
	TouchEvent drag_down(drag_start, TouchEvent::TOUCH_DOWN);
	tree->on_touch(tree, drag_down);
	Point drag_move_position;
	drag_move_position.set_q6(header_x + (40 << 6), header_y);
	TouchEvent drag_move(drag_move_position, TouchEvent::TOUCH_MOVE);
	tree->on_touch(tree, drag_move);
	assert(tree->column_id(0) == last_column_id);
	assert(tree->column_id(1) == name_column);
	assert(root->cell(last_column_id) == "details");
	TouchEvent drag_up(drag_move_position, TouchEvent::TOUCH_UP);
	tree->on_touch(tree, drag_up);
	assert(tree->move_column(last_column_id, 1));
	assert(tree->column_id(0) == name_column);

	tree->column_width(last_column_id, 0);
	Coord column_boundary = header_x + (Coord)(tree->column_width(name_column) << 6);
	Point collapsed_column_position;
	collapsed_column_position.set_q6(column_boundary, header_y);
	TouchEvent collapsed_column_down(collapsed_column_position, TouchEvent::TOUCH_DOWN);
	tree->on_touch(tree, collapsed_column_down);
	Point expanded_column_position;
	expanded_column_position.set_q6(column_boundary + (10 << 6), header_y);
	TouchEvent expanded_column_move(expanded_column_position, TouchEvent::TOUCH_MOVE);
	tree->on_touch(tree, expanded_column_move);
	TouchEvent expanded_column_up(expanded_column_position, TouchEvent::TOUCH_UP);
	tree->on_touch(tree, expanded_column_up);
	assert(tree->column_width(name_column) == 120);
	assert(tree->column_width(last_column_id) == 10);

	Point previous_column_position;
	previous_column_position.set_q6(column_boundary - (1 << 6), header_y);
	TouchEvent previous_column_down(previous_column_position, TouchEvent::TOUCH_DOWN);
	tree->on_touch(tree, previous_column_down);
	Point widened_previous_column_position;
	widened_previous_column_position.set_q6(previous_column_position.x_q6() + (10 << 6), header_y);
	TouchEvent widened_previous_column_move(widened_previous_column_position, TouchEvent::TOUCH_MOVE);
	tree->on_touch(tree, widened_previous_column_move);
	TouchEvent widened_previous_column_up(widened_previous_column_position, TouchEvent::TOUCH_UP);
	tree->on_touch(tree, widened_previous_column_up);
	assert(tree->column_width(name_column) == 130);
	assert(tree->column_width(last_column_id) == 10);

	tree->scroll_position(0, 0);
	tree->scroll_to(last);
	Area layout_area(tree->backclip());
	bool in_layout = false;
	tree->place(layout_area, in_layout);
	assert(tree->m_pending_scroll_item == nullptr);
	bool last_item_placed = false;
	for (uint32_t index = 0; index < tree->m_placed_items.size(); index++)
	{
		if (tree->m_placed_items[(int32_t)index].item == last)
		{
			last_item_placed = true;
		}
	}
	assert(last_item_placed);
	UIManager::notifier()->dispatch();
	assert(tree->scroll_position().y_q6() > 0);
}

// Test 5
void TreeGrid::test5()
{
	MemoryLeakLog
	TreeActivationTestReceiver receiver;
	Window window;
	window.size(320, 200);
	TreeGrid* tree = new TreeGrid(&window);
	uint64_t name_column = tree->add_column("Name", 180, 100, 240);
	tree->hierarchy_column(name_column);
	TreeItem* item = tree->append("item");
	tree->bind(&receiver, &TreeActivationTestReceiver::on_activation);

	Point position(120, 40);
	ClickEvent first_click(position, tree);
	ClickEvent second_click(position, tree);
	tree->on_item_click(item, first_click);
	tree->on_item_click(item, second_click);
	UIManager::notifier()->dispatch();

	assert(receiver.received());
	assert(receiver.node_id() == item->node_id());
}

void TreeGrid::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test5();
		test4();
		test3();
		test2();
		test1();
	}
}
#endif
