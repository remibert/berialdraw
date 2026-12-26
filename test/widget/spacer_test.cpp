#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
void Spacer::test1()
{
	{
		Window window;
		window.position(0, 0);
		window.size(320, 100);

		Row* row = new Row(&window);
		Button* first = new Button(row);
		first->text("First");
		Spacer* spacer = new Spacer(row, SpacerDirection::HORIZONTAL);
		Button* second = new Button(row);
		second->text("Second");

		UIManager::desktop()->dispatch("$(ui.tests)/out/spacer1.svg");
		assert(spacer->direction() == SpacerDirection::HORIZONTAL);
		assert(spacer->style_cascade_mode() == StyleCascadeMode::NONE);
		Area first_area = first->area();
		Area second_area = second->area();
		Area spacer_area = spacer->area();
		assert(first_area.x() < second_area.x());
		assert(second_area.x() > first_area.x() + (Coord)first_area.width());
		assert(second_area.width() > 0);
		assert(spacer_area.height() == 0);

		Json serialized;
		JsonIterator iterator(serialized);
		spacer->serialize(iterator);
		assert(iterator[StyleNames::SPACER_DIRECTION] == "horizontal");
	}

	Json spacer_tree("{'children':["
		"{'type':'spacer','direction':'vertical','id':51},"
		"{'type':'spacer','direction':'both','id':52},"
		"{'type':'spacer','direction':'horizontal','id':53}"
	"]}");
	JsonIterator tree_iterator(spacer_tree);
	Column container(nullptr);
	assert(container.unserialize_children(tree_iterator));
	Spacer* restored = dynamic_cast<Spacer*>(container.search(51));
	Spacer* restored_both = dynamic_cast<Spacer*>(container.search(52));
	Spacer* restored_horizontal = dynamic_cast<Spacer*>(container.search(53));
	assert(restored != nullptr);
	assert(restored_both != nullptr);
	assert(restored_horizontal != nullptr);
	assert(restored->direction() == SpacerDirection::VERTICAL);
	assert(restored_both->direction() == SpacerDirection::BOTH);
	assert(restored_horizontal->direction() == SpacerDirection::HORIZONTAL);
	Json restored_json;
	JsonIterator restored_iterator(restored_json);
	restored->serialize(restored_iterator);
	assert(restored_iterator[StyleNames::SPACER_DIRECTION] == "vertical");
	Json restored_both_json;
	JsonIterator restored_both_iterator(restored_both_json);
	restored_both->serialize(restored_both_iterator);
	assert(restored_both_iterator[StyleNames::SPACER_DIRECTION] == "both");

	{
		Window vertical_window;
		vertical_window.position(0, 0);
		vertical_window.size(120, 300);
		Column* column = new Column(&vertical_window);
		Button* top = new Button(column);
		top->text("Top");
		Spacer* vertical_spacer = new Spacer(column, SpacerDirection::VERTICAL);
		Button* bottom = new Button(column);
		bottom->text("Bottom");
		UIManager::desktop()->dispatch("$(ui.tests)/out/spacer2.svg");
		Area top_area = top->area();
		Area bottom_area = bottom->area();
		Area vertical_spacer_area = vertical_spacer->area();
		assert(bottom_area.y() > top_area.y() + (Coord)top_area.height());
		assert(vertical_spacer_area.width() == 0);
	}

	{
		Window both_window;
		both_window.position(0, 0);
		both_window.size(120, 80);
		Spacer* both_spacer = new Spacer(&both_window, SpacerDirection::BOTH);
		both_spacer->direction(SpacerDirection::HORIZONTAL);
		both_spacer->direction(SpacerDirection::VERTICAL);
		both_spacer->direction(SpacerDirection::BOTH);
		UIManager::desktop()->dispatch("$(ui.tests)/out/spacer3.svg");
		Area both_spacer_area = both_spacer->area();
		assert(both_spacer_area.width() > 0);
		assert(both_spacer_area.height() > 0);
	}

	{
		Window narrow_window;
		narrow_window.position(0, 0);
		narrow_window.size(40, 100);
		Row* narrow_row = new Row(&narrow_window);
		Button* narrow_first = new Button(narrow_row);
		narrow_first->text("First");
		Spacer* collapsed_spacer = new Spacer(narrow_row);
		Button* narrow_second = new Button(narrow_row);
		narrow_second->text("Second");
		UIManager::desktop()->dispatch("$(ui.tests)/out/spacer4.svg");
		Area collapsed_spacer_area = collapsed_spacer->area();
		assert(collapsed_spacer_area.width() == 0);
	}
}

void Spacer::test()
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
