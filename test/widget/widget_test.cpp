#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
void Widget::test1()
{
	Window window;
	window.position(0, 0);
	window.size(480, 300);
	Column * widget_tree = new Column(&window);
	widget_tree->position(20, 20);
	widget_tree->size(440, 260);

	Json serialized_widget(
		"{'children':["
			"{'type':'label','id':101,'text':'Label from JSON'},"
			"{'type':'edit','id':102,'place_holder':'Edit here'},"
			"{'type':'combo','id':103,'place_holder':'Choose an option'},"
			"{'type':'button','id':104,'text':'Button from JSON'}"
		"]}");
	JsonIterator iterator(serialized_widget);

	assert(widget_tree->unserialize_children(iterator));
	assert(dynamic_cast<Label*>(widget_tree->search(101)) != nullptr);
	assert(dynamic_cast<Edit*>(widget_tree->search(102)) != nullptr);
	assert(dynamic_cast<Combo*>(widget_tree->search(103)) != nullptr);
	assert(dynamic_cast<Button*>(widget_tree->search(104)) != nullptr);
	UIManager::desktop()->dispatch("$(ui.tests)/out/widget1.svg");

	Window layout_window;
	Column* layout_root = new Column(&layout_window);
	Label* first_label = new Label(layout_root);
	Label* optional_label = new Label(layout_root);
	Label* last_label = new Label(layout_root);
	first_label->text("First");
	optional_label->text("Optional");
	last_label->text("Last");
	UIManager::desktop()->dispatch();
	assert(last_label->row() == 2);
	optional_label->hidden(true);
	UIManager::desktop()->dispatch();
	assert(last_label->row() == 2);
	optional_label->hidden(false);
	optional_label->collapsed(true);
	UIManager::desktop()->dispatch();
	assert(last_label->row() == 1);
	optional_label->collapsed(false);
	UIManager::desktop()->dispatch();
	assert(last_label->row() == 2);

	Grid explicit_grid(nullptr);
	Label* collapsed_cell = new Label(&explicit_grid);
	Label* active_cell = new Label(&explicit_grid);
	collapsed_cell->text("Removed row");
	active_cell->text("Remaining row");
	collapsed_cell->cell(0, 0);
	active_cell->cell(1, 0);
	explicit_grid.layout(Area(0, 0, 100, 100), true);
	assert(explicit_grid.row_count() == 2);
	collapsed_cell->collapsed(true);
	explicit_grid.layout(Area(0, 0, 100, 100), true);
	assert(explicit_grid.row_count() == 1);

	Column calendar_tree_root(nullptr);
	Json calendar_tree("{'children':[{'type':'calendar','id':105,'year':2026,'month':11,'day':19}]}");
	JsonIterator calendar_tree_iterator(calendar_tree);
	assert(calendar_tree_root.unserialize_children(calendar_tree_iterator));
	Calendar * calendar = dynamic_cast<Calendar*>(calendar_tree_root.search(105));
	assert(calendar != nullptr);
	assert((calendar->date() == CalendarDate{2026, 11, 19}));
	assert(dynamic_cast<Column*>(calendar->children()) != nullptr);
	Widget * calendar_child = calendar->children()->children();
	TableView * calendar_table = nullptr;
	while (calendar_child && calendar_table == nullptr)
	{
		calendar_table = dynamic_cast<TableView*>(calendar_child);
		calendar_child = calendar_child->next();
	}
	assert(calendar_table != nullptr);
	//assert(calendar_table->row_count() == 7);

	Json unsupported_widget("{'children':[{'type':'unsupported_widget'}]}");
	JsonIterator unsupported_iterator(unsupported_widget);
	Column unsupported_root(nullptr);
	assert(unsupported_root.unserialize_children(unsupported_iterator) == false);
	assert(unsupported_root.children() == nullptr);
}

void Widget::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test1();
	}
}
#endif
