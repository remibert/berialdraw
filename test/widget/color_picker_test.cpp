#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
// Verify the combo-like picker manages its anchored reusable selector popup.
void ColorPicker::test1()
{
	MemoryLeakLog
	Window owner;
	owner.size(480, 480);
	ColorPicker picker(&owner);
	assert(picker.mask() == "%06X");
	assert(picker.m_preview != nullptr);
	assert(picker.m_preview->color() == Color::WHITE);
	picker.text("123456");
	assert(picker.color() == 0xFF123456);
	assert(picker.m_preview->color() == 0xFF123456);
	picker.text("12345");
	assert(picker.color() == 0xFF123456);
	picker.text("12G456");
	assert(picker.color() == 0xFF123456);
	picker.text("G23456");
	assert(picker.color() == 0xFF123456);
	picker.text("123456");
	picker.color(0xFF123456);
	assert(picker.color() == 0xFF123456);
	picker.color(0x7FABCDEF);
	assert(picker.m_preview->color() == 0x7FABCDEF);
	picker.color(0xFF123456);
	Size edit_size = picker.Edit::content_size();
	Size picker_size = picker.content_size();
	assert(picker_size.width_q6() == edit_size.width_q6() + ((28 + 16 + 4) << 6));
	Area placement_area(0, 0, 480, 480);
	picker.position(10, 10);
	picker.size(200, 200);
	picker.place(placement_area, false);
	assert(picker.m_contentclip.width_q6() == picker.m_text_size.width_q6());
	assert(picker.m_contentclip.height_q6() == picker.m_text_size.height_q6());
	Region picker_region(picker.foreclip());
	Point button_position;
	button_position.set_q6(picker.m_button->foreclip().x_q6() +
		(Coord)(picker.m_button->foreclip().width_q6() / 2),
		picker.m_button->foreclip().y_q6() +
		(Coord)(picker.m_button->foreclip().height_q6() / 2));
	assert(picker.hovered(picker_region, button_position) == picker.m_button);
	Point text_position;
	text_position.set_q6(picker.foreclip().x_q6() + (5 << 6),
		picker.foreclip().y_q6() + (picker.foreclip().height_q6() / 2));
	assert(picker.hovered(picker_region, text_position) == &picker);
	picker.size(20, 20);
	picker.place(placement_area, false);
	assert(picker.m_button->foreclip().width_q6() == picker.foreclip().width_q6());
	Json restore_json("{'selected_color':0x7F123456}");
	JsonIterator restore_iterator(restore_json);
	picker.unserialize(restore_iterator);
	assert(picker.color() == 0x7F123456);
	picker.color(0xFF123456);
	Json saved_json;
	JsonIterator saved_iterator(saved_json);
	picker.serialize(saved_iterator);
	assert((uint32_t)(int)(saved_iterator["selected_color"] | 0) == 0xFF123456);
	picker.focused(true);
	assert(picker.open());
	assert(picker.is_open());
	assert(picker.open());
	picker.m_selector->hue(210);
	picker.m_selector->saturation(80);
	picker.m_selector->lightness(0);
	UIManager::notifier()->dispatch();
	assert(picker.color() != 0xFF123456);
	assert(picker.m_preview->color() == picker.color());
	assert(picker.m_selector->hue() == 210);
	assert(picker.m_selector->saturation() == 80);
	assert(picker.m_selector->lightness() == 0);
	picker.m_selector->lightness(42);
	UIManager::notifier()->dispatch();
	assert(picker.m_selector->hue() == 210);
	assert(picker.m_selector->saturation() == 80);
	assert(picker.m_selector->lightness() == 42);
	picker.color(0xFFABCDEF);
	assert(picker.m_selector->color() == 0xFFABCDEF);
	picker.color(0xFF123456);
	picker.m_selector->accept();
	UIManager::notifier()->dispatch();
	assert(picker.is_open() == false);
	ClickEvent button_click(Point(), picker.m_button);
	picker.on_button_click(picker.m_button, button_click);
	assert(picker.is_open());
	assert(picker.focused());
	picker.on_button_click(picker.m_button, button_click);
	assert(picker.is_open() == false);
	KeyEvent alt_down((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN, KeyEvent::MODIFIER_ALT);
	picker.focused(true);
	picker.on_key(&picker, alt_down);
	assert(picker.is_open());
	picker.focused(true);
	picker.on_key(&picker, alt_down);
	assert(picker.is_open() == false);
	assert(picker.open());
	picker.text("123456");
	KeyEvent picker_enter((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	picker.focused(true);
	picker.on_key(&picker, picker_enter);
	UIManager::notifier()->dispatch();
	assert(picker.color() == 0xFF123456);
	assert(picker.is_open() == false);
	picker.close();
	assert(picker.is_open() == false);
}

// Run ColorPicker tests once.
void ColorPicker::test()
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