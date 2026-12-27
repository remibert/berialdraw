#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
// Verify gradient validation, shared CommonStyle storage, serialization, raster rendering, and SVG export.
void LinearGradient::test1()
{
	LinearGradient gradient;
	assert(gradient.valid() == false);
	gradient.endpoints(0, 0, LinearGradient::MAX_VALUE, 0);
	assert(gradient.add_stop(0, 0xFFFF0000));
	assert(gradient.add_stop(LinearGradient::MAX_VALUE, 0xFF0000FF));
	assert(gradient.valid());
	assert(gradient.add_stop(0, 0xFF000000) == false);
	CommonStyle empty_style;
	CommonStyle empty_style_copy(empty_style);
	assert(empty_style_copy.linear_gradient() == nullptr);

	CommonStyle style;
	style.linear_gradient(gradient);
	assert(style.linear_gradient() != nullptr);
	CommonStyle copied_style;
	copied_style = style;
	assert(copied_style.linear_gradient() == style.linear_gradient());
	copied_style.clear_linear_gradient();
	assert(copied_style.linear_gradient() == nullptr);
	assert(style.linear_gradient() != nullptr);

	Json serialized;
	JsonIterator serialized_iterator(serialized);
	style.serialize(serialized_iterator);
	CommonStyle restored_style;
	restored_style.unserialize(serialized_iterator);
	assert(restored_style.linear_gradient() != nullptr);
	assert(restored_style.linear_gradient()->stop_count() == 2);
	assert(restored_style.linear_gradient()->start().x == 0);
	assert(restored_style.linear_gradient()->end().x == LinearGradient::MAX_VALUE);
	assert(restored_style.linear_gradient()->stop(1).color == 0xFF0000FF);

	{
		Window window;
		window.position(0, 0);
		window.size(240, 100);
		window.color(Color::WHITE);
		Pane* pane = new Pane(&window);
		pane->position(20, 20);
		pane->size(180, 50);
		pane->radius(0);
		pane->thickness(0);
		pane->color(Color::TRANSPARENT);
		pane->border_color(Color::TRANSPARENT);
		pane->linear_gradient(gradient);

		UIManager::desktop()->dispatch("$(ui.tests)/out/linear_gradient1.svg");
		Area area = pane->foreclip();
		Dim scale = UIManager::renderer()->scale_q6();
		int32_t left_x = (int32_t)(((int64_t)(area.x_q6() + (12 << 6)) * scale) >> 12);
		int32_t right_x = (int32_t)(((int64_t)(area.x_q6() + area.width_q6() - (12 << 6)) * scale) >> 12);
		int32_t middle_y = (int32_t)(((int64_t)(area.y_q6() + area.height_q6() / 2) * scale) >> 12);
		uint32_t left_pixel = UIManager::framebuf()->pixel(left_x, middle_y);
		uint32_t right_pixel = UIManager::framebuf()->pixel(right_x, middle_y);
		assert(((left_pixel >> 16) & 0xFF) > (left_pixel & 0xFF));
		assert((right_pixel & 0xFF) > ((right_pixel >> 16) & 0xFF));

		LinearGradient transparent_gradient;
		transparent_gradient.endpoints(0, 0, LinearGradient::MAX_VALUE, 0);
		assert(transparent_gradient.add_stop(0, 0xFFFF0000));
		assert(transparent_gradient.add_stop(LinearGradient::MAX_VALUE, 0x000000FF));
		pane->linear_gradient(transparent_gradient);
		UIManager::desktop()->dispatch("$(ui.tests)/out/linear_gradient2.svg");
		uint32_t blended_pixel = UIManager::framebuf()->pixel(left_x + (right_x - left_x) / 2, middle_y);
		assert((blended_pixel >> 24) == 0xFF);
		assert(((blended_pixel >> 16) & 0xFF) > (blended_pixel & 0xFF));
	}
}

// Run linear gradient tests once.
void LinearGradient::test()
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
