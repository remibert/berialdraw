#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
// Test date format validation, formatting, and leap-day handling.
void DateEntry::test1()
{
	Window window;
	DateEntry * entry = new DateEntry(&window);
	assert(entry->format() == "YYYY-MM-DD");
	assert(entry->format("YYYY/MM/DD"));
	assert(entry->mask() == "%04[0..9999]d/%02[0..12]d/%02[0..31]d");
	assert((entry->date(CalendarDate{2024, 2, 29})));
	assert(entry->input() == "2024/02/29");
	assert(entry->format("DD.MM.YYYY"));
	assert((entry->date(CalendarDate{1893, 2, 28})));
	assert(entry->input() == "28.02.1893");
	assert(entry->is_valid());
	assert((entry->date() == CalendarDate{1893, 2, 28}));
	assert(entry->format("DD.MM.YY"));
	assert(entry->mask() == "%02[0..31]d.%02[0..12]d.%02[0..99]d");
	assert(entry->input() == "28.02.93");
	assert(entry->is_valid());
	assert((entry->date(CalendarDate{1950, 1, 2})));
	assert(entry->input() == "02.01.50");
	assert(entry->format("YYYYY-MM-DD") == false);
	assert(entry->format() == "DD.MM.YY");
	assert((entry->date(CalendarDate{2023, 2, 29}) == false));
	CalendarDate previous_date = entry->date();
	entry->text("31.02.24");
	assert(entry->is_valid() == false);
	assert(entry->date() == previous_date);
	entry->text("28.02.24");
	assert((entry->date() == CalendarDate{2024, 2, 28}));

	String input_mask = entry->mask();
	MaskValidator validator(input_mask);
	assert(validator.validate("31.12.24") == Validator::ValidResult::ACCEPTED);
	assert(validator.validate("32.12.24") == Validator::ValidResult::REFUSED);
	assert(validator.validate("31.13.24") == Validator::ValidResult::REFUSED);
	entry->clear();
	const char * typed_date = "280224";
	for (uint32_t index = 0; typed_date[index] != '\0'; index++)
	{
		entry->apply_edit_action((wchar_t)typed_date[index]);
	}
	assert(entry->input() == "28.02.24");
	assert((entry->date() == CalendarDate{2024, 2, 28}));
}

// Test calendar popup creation and open/close state.
void DateEntry::test2()
{
	Window window;
	DateEntry * entry = new DateEntry(&window);
	entry->size(500, 44);
	UIManager::desktop()->dispatch();
	assert(entry->m_button != nullptr);
	assert(entry->m_calendar != nullptr);
	assert(entry->open());
	UIManager::desktop()->dispatch();
	assert(entry->is_open());
	assert(entry->m_popup->foreclip().width_q6() < entry->foreclip().width_q6());
	Combo * month = dynamic_cast<Combo*>(entry->m_calendar->search(103));
	assert(month != nullptr);
	assert(month->open());
	UIManager::desktop()->dispatch();
	assert(month->is_open());
	assert(entry->is_open());
	month->close();
	assert(entry->is_open());
	CalendarDate committed_date = entry->date();
	entry->m_calendar->next_month();
	UIManager::notifier()->dispatch();
	assert(entry->date() == committed_date);
	assert(entry->is_open());
	int next_month_index = (month->selected_index() + 1) % (int)month->count();
	ListItem * next_month_item = month->at(next_month_index);
	assert(next_month_item != nullptr);
	assert(month->open());
	UIManager::notifier()->click(0, 0, next_month_item);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->dispatch();
	assert(entry->m_calendar->month() == (uint8_t)(next_month_index + 1));
	assert(entry->date() == committed_date);
	assert(entry->is_open());
	Combo * year = dynamic_cast<Combo*>(entry->m_calendar->search(104));
	assert(year != nullptr);
	year->text("1965");
	Button * day_button = nullptr;
	for (Dim id = 300; id < 349 && day_button == nullptr; id++)
	{
		Button * candidate = dynamic_cast<Button*>(entry->m_calendar->search(id));
		if (candidate && candidate->hidden() == false && candidate->text() == "10")
		{
			day_button = candidate;
		}
	}
	assert(day_button != nullptr);
	UIManager::notifier()->click(0, 0, day_button);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->dispatch();
	assert(entry->date().year == 1965);
	assert(entry->date().day == 10);
	assert(entry->input().find("1965") != INT32_MAX);
	assert(entry->is_open() == false);

	assert(entry->open());
	UIManager::desktop()->dispatch();
	CalendarDate candidate_date = entry->m_calendar->date();
	day_button = nullptr;
	for (Dim id = 300; id < 349 && day_button == nullptr; id++)
	{
		Button * candidate = dynamic_cast<Button*>(entry->m_calendar->search(id));
		if (candidate && candidate->hidden() == false && candidate->text() == "15")
		{
			day_button = candidate;
		}
	}
	assert(day_button != nullptr);
	candidate_date.day = 15;
	window.focus_to(day_button);
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(entry->date() == candidate_date);
	assert(entry->is_open() == false);
}

// Test empty-date format changes, serialization, invalid restoration, and popup toggles.
void DateEntry::test3()
{
	Window window;
	DateEntry * entry = new DateEntry(&window);
	entry->clear();
	assert(entry->format("DD.MM.YYYY"));
	assert(entry->input().size() == 0);
	assert(entry->cursor_position() == 0);
	assert(entry->date().is_valid() == false);

	assert((entry->date(CalendarDate{1893, 2, 28})));
	Json serialized;
	JsonIterator serialized_iterator(serialized);
	entry->serialize(serialized_iterator);
	assert(serialized[StyleNames::DATE_ENTRY_FORMAT].exist());

	assert(entry->format("YYYY/MM/DD"));
	assert((entry->date(CalendarDate{2024, 2, 29})));
	entry->unserialize(serialized_iterator);
	assert(entry->format() == "DD.MM.YYYY");
	assert((entry->date() == CalendarDate{1893, 2, 28}));
	assert(entry->input() == "28.02.1893");
	assert((entry->m_calendar->date() == CalendarDate{1893, 2, 28}));

	Json invalid_date_json("{'date_format':'DD.MM.YYYY','text':'31.02.1893'}");
	JsonIterator invalid_date_iterator(invalid_date_json);
	entry->unserialize(invalid_date_iterator);
	assert(entry->date().is_valid() == false);
	assert(entry->is_valid() == false);

	Json invalid_format_json("{'date_format':'YYYYY-MM-DD','text':'2024-02-29'}");
	JsonIterator invalid_format_iterator(invalid_format_json);
	entry->unserialize(invalid_format_iterator);
	assert(entry->format() == "DD.MM.YYYY");
	assert(entry->mask() == "%02[0..31]d.%02[0..12]d.%04[0..9999]d");

	ClickEvent click(Point(), entry);
	entry->on_button_click(entry, click);
	assert(entry->is_open());
	assert(entry->focused());
	entry->on_button_click(entry, click);
	assert(entry->is_open() == false);

	window.focus_to(entry);
	KeyEvent alt_down((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN, KeyEvent::MODIFIER_ALT);
	entry->on_key(entry, alt_down);
	assert(entry->is_open());
	entry->on_key(entry, alt_down);
	assert(entry->is_open() == false);
	UIManager::notifier()->dispatch();
}

// Test placement clamps, hit testing, and popup cleanup when its layout is unavailable.
void DateEntry::test4()
{
	String original_style = UIManager::styles()->style();
	UIManager::styles()->style("date_entry_missing_test");
	{
		Window missing_layout_window;
		DateEntry * missing_layout_entry = new DateEntry(&missing_layout_window);
		assert(missing_layout_entry->m_button == nullptr);
		assert(missing_layout_entry->m_popup == nullptr);
	}
	UIManager::styles()->style(original_style);

	Window window;
	DateEntry * entry = new DateEntry(&window);
	entry->extend(Extend::EXTEND_NONE);
	entry->max_columns(1);
	entry->size(500, 200);
	UIManager::desktop()->dispatch();
	entry->place(Area(10, 20, 600, 300), false);
	assert(entry->foreclip().width_q6() > entry->m_text_size.width_q6() + (28 << 6));
	assert(entry->foreclip().height_q6() > entry->m_text_size.height_q6());
	assert(entry->m_contentclip.width_q6() == entry->m_text_size.width_q6());
	assert(entry->m_contentclip.height_q6() == entry->m_text_size.height_q6());

	Region parent_region(entry->backclip());
	Point button_position;
	button_position.set_q6(
		entry->m_button->foreclip().x_q6() + (Coord)(entry->m_button->foreclip().width_q6() / 2),
		entry->m_button->foreclip().y_q6() + (Coord)(entry->m_button->foreclip().height_q6() / 2));
	assert(entry->hovered(parent_region, button_position) == entry->m_button);

	Point edit_position;
	edit_position.set_q6(
		entry->foreclip().x_q6() + 64,
		entry->foreclip().y_q6() + (Coord)(entry->foreclip().height_q6() / 2));
	assert(entry->hovered(parent_region, edit_position) == entry);

	entry->size(10, 10);
	entry->place(Area(0, 0, 100, 100), false);
	assert(entry->foreclip().width_q6() < (28 << 6));
	assert(entry->m_button->foreclip().width_q6() == entry->foreclip().width_q6());

	Popup * previous_popup = entry->m_popup;
	entry->m_popup = nullptr;
	entry->m_calendar = nullptr;
	entry->m_classname = StyleNames::TYPE_COMBO;
	delete previous_popup;
	assert(entry->ensure_popup() == false);
	assert(entry->m_popup == nullptr);
	entry->m_classname = StyleNames::TYPE_DATE_ENTRY;
}

// Run date entry tests once.
void DateEntry::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test4();
		test3();
		test2();
		test1();
	}
}
#endif