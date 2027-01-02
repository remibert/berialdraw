#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	// Dispatch a scroll event directly to a widget's registered scroll callback.
	void dispatch_scroll_event(Widget* widget, Coord lines)
	{
		Point shift(0, lines);
		UIManager::notifier()->push_event(new ScrollEvent(shift, widget));
		UIManager::notifier()->dispatch();
	}
}

// Verify Roller defaults, option access, fallback field creation, and click toggling.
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
	assert(roller.style_cascade_mode() == StyleCascadeMode::NONE);
	roller.append("Red");
	roller.append("Green");
	roller.append("Blue");
	assert(roller.count() == 3);
	assert(roller.selected_index() == 0);
	assert(roller.value() == "Red");
	assert(roller.at(-1) == "Blue");
	roller.select(2);
	assert(roller.value() == "Blue");
	assert(roller.value("Green"));
	assert(roller.selected_index() == 1);
	assert(roller.value("Missing") == false);

	UIManager::desktop()->dispatch();
	assert(roller.foreclip().width_q6() > 0);
	UIManager::desktop()->dispatch("$(ui.tests)/out/roller1.svg");
	assert(roller.open());
	assert(roller.is_open());
	UIManager::desktop()->dispatch();
	roller.close();
	assert(roller.is_open() == false);

	Button* field = dynamic_cast<Button*>(roller.children());
	assert(field != nullptr);
	Roller fallback(&window);
	fallback.Widget::clear();
	fallback.m_value_button = nullptr;
	Label* placeholder = new Label(&fallback);
	assert(fallback.children() == placeholder);
	fallback.ensure_value_button();
	assert(fallback.m_value_button != nullptr);
	assert(fallback.m_value_button->extend() == Extend::EXTEND_ALL);

	ClickEvent field_click(Point(), field);
	roller.on_button_click(field, field_click);
	assert(roller.is_open());
	roller.on_button_click(field, field_click);
	assert(roller.is_open() == false);
}

// Verify popup keyboard navigation and compact-field keyboard controls.
void Roller::test2()
{
	MemoryLeakLog
	Window window;
	window.size(240, 160);
	Roller roller(&window);
	roller.append("One");
	roller.append("Two");
	roller.append("Three");
	UIManager::desktop()->dispatch();

	assert(roller.open());
	UIManager::desktop()->dispatch();
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_UP, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 0);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 1);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(roller.is_open() == false);

	roller.focused(true);
	KeyEvent field_up((wchar_t)ReservedKey::KEY_UP, KeyEvent::KEY_DOWN);
	roller.on_key(&roller, field_up);
	assert(roller.selected_index() == 0);
	KeyEvent field_down((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
	roller.on_key(&roller, field_down);
	assert(roller.selected_index() == 1);
	KeyEvent field_enter((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	roller.on_key(&roller, field_enter);
	assert(roller.is_open());
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_ESCAPE, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(roller.is_open() == false);
}

// Verify wheel scrolling is delivered to the wheel widget and clamped at both ends.
void Roller::test3()
{
	MemoryLeakLog
	Window window;
	window.size(240, 160);
	Roller roller(&window);
	roller.append("One");
	roller.append("Two");
	roller.append("Three");
	roller.select(1);
	UIManager::desktop()->dispatch();
	assert(roller.open());
	UIManager::desktop()->dispatch("$(ui.tests)/out/roller3_1.svg");

	Widget* wheel = roller.m_popup->children();
	assert(wheel != nullptr);

	// Dispatch directly to the wheel callback so coordinate hit-testing cannot mask coverage.
	dispatch_scroll_event(wheel, 1);
	assert(roller.selected_index() == 2);
	UIManager::desktop()->dispatch("$(ui.tests)/out/roller3_2.svg");
	dispatch_scroll_event(wheel, 1);
	assert(roller.selected_index() == 2);
	dispatch_scroll_event(wheel, -1);
	assert(roller.selected_index() == 1);
	dispatch_scroll_event(wheel, -1);
	assert(roller.selected_index() == 0);
	dispatch_scroll_event(wheel, -1);
	assert(roller.selected_index() == 0);

	dispatch_scroll_event(wheel, 0);
	assert(roller.selected_index() == 0);

	RollerStyle* wheel_style = dynamic_cast<RollerStyle*>(wheel);
	assert(wheel_style != nullptr);
	wheel_style->selected_color(Color::BLACK);
	wheel->focusable(true);
	Json wheel_serialized;
	JsonIterator wheel_iterator(wheel_serialized);
	wheel->serialize(wheel_iterator);
	wheel_style->selected_color(Color::WHITE);
	wheel->focusable(false);
	wheel->unserialize(wheel_iterator);
	assert(wheel_style->selected_color() == Color::BLACK);
	assert(wheel->focusable());

	roller.clear();
	dispatch_scroll_event(wheel, 1);
	assert(roller.selected_index() == -1);
}

// Verify opening the popup from the field and selecting its edge rows by touch.
void Roller::test4()
{
	MemoryLeakLog
	Window window;
	window.size(360, 240);
	Roller roller(&window);
	roller.append("Red");
	roller.append("Green");
	roller.append("Blue");
	UIManager::desktop()->dispatch();
	Button* field = dynamic_cast<Button*>(roller.children());
	assert(field != nullptr);

	Point field_center;
	field_center.set_q6(field->foreclip().x_q6() + (Coord)field->foreclip().width_q6() / 2,
		field->foreclip().y_q6() + (Coord)field->foreclip().height_q6() / 2);
	TouchEvent touch_down_event(field_center, TouchEvent::TOUCH_DOWN);
	roller.on_touch(field, touch_down_event);
	assert(roller.m_touch_opened_popup);
	TouchEvent touch_up_event(field_center, TouchEvent::TOUCH_UP);
	roller.on_touch(field, touch_up_event);
	assert(roller.m_touch_opened_popup == false);
	assert(roller.is_open());
	roller.close();

	UIManager::notifier()->touch(field_center.x(), field_center.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	assert(roller.is_open());
	UIManager::notifier()->touch(field_center.x(), field_center.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	assert(roller.is_open());
	roller.close();

	roller.select(0);
	assert(roller.open());
	UIManager::desktop()->dispatch();
	Area popup_area = roller.m_popup->foreclip();
	Point upper_tap(popup_area.x() + popup_area.width() / 2, popup_area.y() + 3);
	UIManager::notifier()->touch(upper_tap.x(), upper_tap.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(upper_tap.x(), upper_tap.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 0);
	assert(roller.is_open() == false);

	roller.select(2);
	assert(roller.open());
	UIManager::desktop()->dispatch();
	popup_area = roller.m_popup->foreclip();
	Point lower_tap(popup_area.x() + popup_area.width() / 2,
		popup_area.y() + popup_area.height() - 4);
	UIManager::notifier()->touch(lower_tap.x(), lower_tap.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(lower_tap.x(), lower_tap.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 2);
	assert(roller.is_open() == false);
	roller.close();
}


// Verify touch drags remain clamped at both ends of the wheel.
void Roller::test5()
{
	MemoryLeakLog
	Window window;
	window.size(360, 240);
	Roller roller(&window);
	roller.append("Red");
	roller.append("Green");
	roller.append("Blue");
	UIManager::desktop()->dispatch();

	roller.select(0);
	assert(roller.open());
	UIManager::desktop()->dispatch();
	Area popup_area = roller.m_popup->foreclip();
	Point top_start(popup_area.x() + popup_area.width() / 2,
		popup_area.y() + popup_area.height() / 2);
	Point below_minimum(top_start.x(), top_start.y() + 1000);
	UIManager::notifier()->touch(top_start.x(), top_start.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(below_minimum.x(), below_minimum.y(), TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 0);
	UIManager::notifier()->touch(below_minimum.x(), below_minimum.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	roller.close();

	roller.select(2);
	assert(roller.open());
	UIManager::desktop()->dispatch();
	popup_area = roller.m_popup->foreclip();
	Point bottom_start(popup_area.x() + popup_area.width() / 2,
		popup_area.y() + popup_area.height() / 2);
	Point above_maximum(bottom_start.x(), bottom_start.y() - 1000);
	UIManager::notifier()->touch(bottom_start.x(), bottom_start.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(above_maximum.x(), above_maximum.y(), TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	assert(roller.selected_index() == 2);
	UIManager::notifier()->touch(above_maximum.x(), above_maximum.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	roller.close();
}

// Verify delayed popup-close scheduling, cancellation, expiration, and zero delay.
void Roller::test6()
{
	MemoryLeakLog
	Window window;
	window.size(240, 160);
	Roller roller(&window);
	roller.append("One");
	roller.append("Two");
	roller.append("Three");
	UIManager::desktop()->dispatch();
	roller.select(0);
	assert(roller.open());
	UIManager::desktop()->dispatch();

	Area popup_area = roller.m_popup->foreclip();
	Point start(popup_area.x() + popup_area.width() / 2,
		popup_area.y() + popup_area.height() / 2);
	Point outside(start.x(), popup_area.y() - 20);
	UIManager::notifier()->touch(start.x(), start.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(outside.x(), outside.y(), TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(outside.x(), outside.y(), TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();
	assert(roller.m_popup_close_timer->is_running());

	Point reentered(popup_area.x() + popup_area.width() / 2,
		popup_area.y() + popup_area.height() / 2);
	UIManager::notifier()->touch(reentered.x(), reentered.y(), TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	assert(roller.m_popup_close_timer->is_running() == false);
	assert(roller.is_open());

	roller.schedule_popup_close();
	TimerEvent close_event(roller.m_popup_close_timer->timer_id(), 1, roller.m_popup_close_timer);
	roller.on_popup_close_timer(roller.m_popup_close_timer, close_event);
	assert(roller.is_open() == false);
	assert(roller.m_popup_close_timer->is_running() == false);
	roller.schedule_popup_close();
	assert(roller.m_popup_close_timer->is_running() == false);

	assert(roller.open());
	roller.popup_close_delay(0);
	roller.schedule_popup_close();
	assert(roller.is_open() == false);
}

// Verify option mutation, serialization, and clearing the Roller.
void Roller::test7()
{
	MemoryLeakLog
	Window window;
	window.size(360, 240);
	Roller roller(&window);
	roller.append("Red");
	roller.append("Green");
	roller.append("Blue");
	roller.insert(1, "Yellow");
	assert(roller.at(1) == "Yellow");
	assert(roller.selected_index() == 0);
	assert(roller.value() == "Red");
	roller.select(3);
	assert(roller.value() == "Blue");
	roller.remove(3);
	assert(roller.selected_index() == 2);
	assert(roller.value() == "Green");

	Roller removable(&window);
	removable.append("One");
	removable.append("Two");
	removable.append("Three");
	removable.select(2);
	removable.remove(0);
	assert(removable.selected_index() == 1);
	assert(removable.value() == "Three");
	removable.remove(1);
	assert(removable.selected_index() == 0);
	assert(removable.value() == "Two");
	removable.remove(0);
	assert(removable.count() == 0);
	assert(removable.selected_index() == -1);
	assert(removable.value().size() == 0);

	Roller insertions(&window);
	insertions.append("One");
	insertions.append("Two");
	insertions.insert(-100, "First");
	assert(insertions.at(0) == "First");
	assert(insertions.selected_index() == 1);
	assert(insertions.value() == "One");
	insertions.insert(100, "Last");
	assert(insertions.at(-1) == "Last");
	insertions.insert(UNDEFINED_INDEX, "Tail");
	assert(insertions.at(-1) == "Tail");

	roller.popup_close_delay(123);
	roller.wheel_color(Color::BLACK);
	Json serialized;
	JsonIterator iterator(serialized);
	roller.serialize(iterator);
	roller.popup_close_delay(456);
	roller.wheel_color(Color::WHITE);
	roller.unserialize(iterator);
	assert(roller.popup_close_delay() == 123);
	assert(roller.wheel_color() == Color::BLACK);
	roller.clear();
	assert(roller.count() == 0);
	assert(roller.selected_index() == -1);
	assert(roller.value().size() == 0);
}

// Run Roller test groups once in reverse order.
void Roller::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test7();
		test6();
		test5();
		test4();
		test3();
		test2();
		test1();
	}
}
#endif
