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

	Json spacer_tree("{'children':[{'type':'spacer','direction':'vertical','id':51}]}");
	JsonIterator tree_iterator(spacer_tree);
	Column container(nullptr);
	assert(container.unserialize_children(tree_iterator));
	Spacer* restored = dynamic_cast<Spacer*>(container.search(51));
	assert(restored != nullptr);
	assert(restored->direction() == SpacerDirection::VERTICAL);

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
