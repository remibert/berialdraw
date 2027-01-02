#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
// Verify option management, selected value, and popup lifecycle.
void Roller::test1()
{
	MemoryLeakLog
	Window window;
	window.size(360, 240);
	Roller roller(&window);
	assert(roller.wheel_color() == Color::ROLLER_COLOR);
	assert(roller.text_color() == Color::ROLLER_TEXT_COLOR);
	assert(roller.selected_color() == Color::ROLLER_SELECTED_COLOR);
	assert(roller.selected_text_color() == Color::ROLLER_SELECTED_TEXT_COLOR);
	assert(roller.popup_close_delay() == 700);
	roller.append("Red");
	roller.append("Green");
	roller.append("Blue");

	assert(roller.count() == 3);
	assert(roller.selected_index() == 0);
	assert(roller.value() == "Red");
	assert(roller.at(-1) == "Blue");

	roller.select(2);
	assert(roller.selected_index() == 2);
	assert(roller.value() == "Blue");
	assert(roller.value("Green"));
	assert(roller.selected_index() == 1);
	assert(roller.value("Missing") == false);

	UIManager::desktop()->dispatch();
	assert(roller.foreclip().width_q6() > 0);
	assert(roller.open());
	assert(roller.is_open());
	UIManager::desktop()->dispatch();
	assert(roller.is_open());
	roller.close();
	assert(roller.is_open() == false);
	Button* field = dynamic_cast<Button*>(roller.children());
	assert(field != nullptr);
	UIManager::notifier()->click(0, 0, field);
	UIManager::notifier()->dispatch();
	assert(roller.is_open());
	UIManager::desktop()->dispatch();

	// Touch-down on the compact field opens immediately and hands the drag to the wheel.
	roller.close();
	roller.select(0);
	Point field_center(field->foreclip().x_q6() + (Coord)field->foreclip().width_q6() / 2,
		field->foreclip().y_q6() + (Coord)field->foreclip().height_q6() / 2);
	UIManager::notifier()->touch(field_center.x(), field_center.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	assert(roller.is_open());
	Point dragged_position(field_center.x(), field_center.y() - 20);
	UIManager::notifier()->touch(dragged_position.x(), dragged_position.y(), TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() > 0);
	UIManager::notifier()->touch(dragged_position.x(), dragged_position.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	assert(roller.is_open());
	roller.close();

	Point wheel_center;
	wheel_center.set_q6(roller.foreclip().x_q6() + (Coord)roller.foreclip().width_q6() / 2,
		roller.foreclip().y_q6() + (Coord)roller.foreclip().height_q6() / 2);
	UIManager::notifier()->wheel(1, wheel_center);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 2);
	roller.close();

	roller.select(0);
	assert(roller.open());
	UIManager::desktop()->dispatch();
	Area popup_area = roller.m_popup->foreclip();
	Point hover_position(popup_area.x() + popup_area.width() / 2,
		popup_area.y() + popup_area.height() / 2);
	UIManager::notifier()->touch(hover_position.x(), hover_position.y(), TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 0);
	Point drag_start(popup_area.x() + popup_area.width() / 2,
		popup_area.y() + popup_area.height() / 2);
	Point drag_outside(drag_start.x(), popup_area.y() - 20);
	UIManager::notifier()->touch(drag_start.x(), drag_start.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(drag_outside.x(), drag_outside.y(), TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() > 0);
	UIManager::notifier()->touch(drag_outside.x(), drag_outside.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() > 0);
	assert(roller.is_open());
	assert(roller.m_popup_close_timer->is_running());
	roller.close();
	assert(roller.m_popup_close_timer->is_running() == false);

	// Make collection mutation assertions independent of the drag's final row.
	roller.select(0);
	roller.insert(1, "Yellow");
	assert(roller.at(1) == "Yellow");
	assert(roller.selected_index() == 0);
	assert(roller.value() == "Red");
	roller.select(3);
	assert(roller.value() == "Blue");
	roller.remove(3);
	assert(roller.selected_index() == 2);
	assert(roller.value() == "Blue");

	roller.clear();
	assert(roller.count() == 0);
	assert(roller.selected_index() == -1);
	assert(roller.value().size() == 0);
}

// Run Roller tests once.
void Roller::test()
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
