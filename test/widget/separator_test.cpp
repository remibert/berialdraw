#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
// Verify horizontal and vertical separator sizing, rendering, and serialization.
void Separator::test1()
{
	{
		Window window;
		window.position(0, 0);
		window.size(320, 120);
		Row* row = new Row(&window);
		Button* first = new Button(row);
		first->text("Before");
		Separator* separator = new Separator(row, SeparatorDirection::VERTICAL);
		separator->direction(SeparatorDirection::HORIZONTAL);
		separator->direction(SeparatorDirection::VERTICAL);
		separator->thickness(3);
		separator->border_color(Color::RED);
		Button* second = new Button(row);
		second->text("After");

		UIManager::desktop()->dispatch("$(ui.tests)/out/separator1.svg");
		Area separator_area = separator->foreclip();
		assert(separator->direction() == SeparatorDirection::VERTICAL);
		assert(separator->style_cascade_mode() == StyleCascadeMode::NONE);
		assert(separator_area.width() == 3);
		assert(first->area().x() < separator_area.x());
		assert(separator_area.x() < second->area().x());
		Dim scale = UIManager::renderer()->scale_q6();
		int32_t pixel_x = (int32_t)(((int64_t)(separator_area.x() + (Coord)(separator_area.width() / 2)) * scale) >> 6);
		int32_t pixel_y = (int32_t)(((int64_t)(separator_area.y() + (Coord)(separator_area.height() / 2)) * scale) >> 6);
		assert(UIManager::framebuf()->pixel(pixel_x, pixel_y) ==
			separator->stated_color(separator->border_color()));
		Json serialized;
		JsonIterator serialized_iterator(serialized);
		separator->serialize(serialized_iterator);
		assert(serialized_iterator[StyleNames::SEPARATOR_DIRECTION] == "vertical");
	}

	{
		Window window;
		window.position(0, 0);
		window.size(180, 240);
		Column* column = new Column(&window);
		Button* first = new Button(column);
		first->text("Above");
		Separator* separator = new Separator(column);
		separator->thickness(2);
		Button* second = new Button(column);
		second->text("Below");

		UIManager::desktop()->dispatch("$(ui.tests)/out/separator2.svg");
		Area separator_area = separator->foreclip();
		assert(separator->direction() == SeparatorDirection::HORIZONTAL);
		assert(separator_area.height() == 2);
		assert(first->area().y() < separator_area.y());
		assert(separator_area.y() < second->area().y());
		Dim scale = UIManager::renderer()->scale_q6();
		int32_t pixel_x = (int32_t)(((int64_t)(separator_area.x() + (Coord)(separator_area.width() / 2)) * scale) >> 6);
		int32_t pixel_y = (int32_t)(((int64_t)(separator_area.y() + (Coord)(separator_area.height() / 2)) * scale) >> 6);
		assert(UIManager::framebuf()->pixel(pixel_x, pixel_y) ==
			separator->stated_color(separator->border_color()));

		Json serialized;
		JsonIterator serialized_iterator(serialized);
		separator->serialize(serialized_iterator);
		assert(serialized_iterator[StyleNames::SEPARATOR_DIRECTION] == "horizontal");
		assert((Dim)serialized_iterator[q6(StyleNames::BORDER_THICKNESS)] == (2u << 6));
	}

	Json separator_tree("{'children':["
		"{'type':'separator','direction':'vertical','thickness':192,'id':61},"
		"{'type':'separator','direction':'horizontal','thickness':128,'id':62}"
	"]}");
	JsonIterator tree_iterator(separator_tree);
	Column container(nullptr);
	assert(container.unserialize_children(tree_iterator));
	Separator* restored = dynamic_cast<Separator*>(container.search(61));
	Separator* restored_horizontal = dynamic_cast<Separator*>(container.search(62));
	assert(restored != nullptr);
	assert(restored_horizontal != nullptr);
	assert(restored->direction() == SeparatorDirection::VERTICAL);
	assert(restored->thickness_q6() == 192);
	assert(restored_horizontal->direction() == SeparatorDirection::HORIZONTAL);
	assert(restored_horizontal->thickness_q6() == 128);
}

// Run separator tests once.
void Separator::test()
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
