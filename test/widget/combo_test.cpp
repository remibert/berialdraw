#include "berialdraw_imp.hpp"
using namespace berialdraw;

void Combo::test()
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

void Combo::test1()
{
	MemoryLeakLog
	Window window;
	window.size(320, 240);
	Combo * combo = new Combo(&window);
	combo->append("First");
	combo->append("Second");
	combo->append("Third");
	combo->append("Fourth");
	combo->append("Fifth");
	combo->append("Sixth");
	combo->append("Seventh");
	combo->append("Eighth");
	combo->append("Ninth");
	combo->append("Tenth");
	combo->append("Eleventh");
	combo->append("Twelfth");
	combo->append("Thirteenth");
	combo->append("Fourteenth");

	combo->select_font();
	String button_text = combo->m_button->text();
	RichText button_rich_text;
	button_rich_text.parse(button_text, *combo->m_font.get(), 0);
	assert(button_rich_text.clean_text().count() == 1);
	const TextSpan & button_icon = button_rich_text.span_at(0);
	assert(button_icon.image != 0);
	assert(button_icon.image->path_count() == 1);
	// assert(button_icon.image->image_size().width() == 16);
	// assert(button_icon.image->image_size().height() == 16);

	String custom_path_text("$<'path':'.0,0;.256,0;.256,256;.0,0;~;','size':{'width':8,'height':6},'color':0xFFFF0000,'align':'center'>");
	RichText custom_path_rich_text;
	custom_path_rich_text.parse(custom_path_text, *combo->m_font.get(), 0);
	const TextSpan & custom_path = custom_path_rich_text.span_at(0);
	assert(custom_path.image != 0);
	assert(custom_path.image->image_size().width() == 8);
	assert(custom_path.image->image_size().height() == 6);
	assert(custom_path.image->image_color() == 0xFFFF0000);
	assert(custom_path.image_center);

	// UIManager::desktop()->mainloop();

	UIManager::desktop()->dispatch("$(ui.tests)/out/combo1_1.svg");
	assert(combo->input() == String("First"));
	assert(combo->selected_item() == 0);
	assert(combo->selected_index() == -1);
	combo->editable(true);
	combo->typing_mode(Entry::TypingMode::READ_ONLY);

	assert(combo->cursor_position() == 0);
	assert(combo->selection_start() == 0);
	assert(combo->selection_end() == 0);

	assert(combo->count() == 14);
	combo->select(1);
	assert(combo->selected_index() == 1);
	assert(combo->input() == String("Second"));
	assert(combo->cursor_position() == 0);
	assert(combo->selection_start() == 0);
	assert(combo->selection_end() == 0);
	combo->select_text(0, 3);
	ClickEvent click_event(Point(), combo->at(0));
	combo->on_item_click(combo->at(0), click_event);
	assert(combo->input() == String("First"));
	assert(combo->cursor_position() == 0);
	assert(combo->selection_start() == 0);
	assert(combo->selection_end() == 0);
	window.focus_to(combo);
	KeyEvent key_down((wchar_t)ReservedKey::KEY_DOWN, KeyEvent::KEY_DOWN);
	combo->on_key(combo, key_down);
	assert(combo->selected_index() == 0);
	KeyEvent key_up((wchar_t)ReservedKey::KEY_UP, KeyEvent::KEY_DOWN);
	combo->on_key(combo, key_up);
	assert(combo->selected_index() == 0);

	combo->select(13);
	combo->on_key(combo, key_down);
	assert(combo->selected_index() == 13);
	combo->select(0);
	combo->on_key(combo, key_up);
	assert(combo->selected_index() == 0);

	combo->text("custom value");
	assert(combo->selected_item() == 0);
	combo->select(1);

	combo->editable(false);
	assert(combo->typing_mode() == Entry::TypingMode::READ_ONLY);
	ClickEvent field_click(Point(), combo);
	combo->on_combo_click(combo, field_click);
	assert(combo->is_open());
	combo->close();

	// A read-only combo with the cursor at the end must not scroll its text
	combo->cursor_position(-1, false);
	UIManager::desktop()->dispatch();
	assert(combo->m_cursor_shift.x() == 0);

	combo->editable(true);
	assert(combo->typing_mode() == Entry::TypingMode::INSERTION);

	combo->text("New option");
	KeyEvent key_enter((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	combo->on_key(combo, key_enter);
	assert(combo->count() == 15);
	assert(combo->at(14)->text() == String("New option"));
	assert(combo->selected_index() == 14);
	combo->on_key(combo, key_enter);
	assert(combo->count() == 15);

	ClickEvent button_click(Point(), combo->m_button);
	combo->on_button_click(combo->m_button, button_click);
	assert(combo->is_open());
	assert(combo->focused());
	combo->select(0);
	assert(combo->m_list->select_previous() == 0);
	assert(combo->selected_index() == 0);
	combo->select((int)combo->count() - 1);
	assert(combo->m_list->select_next() == 0);
	assert(combo->selected_index() == (int)combo->count() - 1);
	combo->close();
	assert(combo->is_open() == false);
}

void Combo::test2()
{
	MemoryLeakLog
	Window window;
	window.size(320, 240);
	Button * other = new Button(&window);
	other->focusable(true);

	Combo * combo = new Combo(&window);
	combo->position(24, 28);
	combo->size(260, 38);
	window.focus_to(other);
	assert(combo->is_empty());
	assert(combo->count() == 0);
	assert(combo->selected_item() == nullptr);
	assert(combo->selected_index() == -1);
	assert(combo->items().size() == 0);
	assert(combo->selected_items().size() == 0);
	assert(combo->select_first() == nullptr);
	assert(combo->select_last() == nullptr);
	assert(combo->select_next() == nullptr);
	assert(combo->select_previous() == nullptr);
	combo->text("Unfocused input");
	KeyEvent enter_down((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	combo->on_key(combo, enter_down);
	assert(combo->count() == 0);
	assert(combo->input() == String("Unfocused input"));

	bool append_configured = false;
	bool prepend_configured = false;
	bool insert_configured = false;
	combo->append("Bravo");
	combo->append([&append_configured](ListItem * item)
	{
		append_configured = true;
		item->text("Echo");
	});
	combo->prepend("Alpha");
	combo->prepend([&prepend_configured](ListItem * item)
	{
		prepend_configured = true;
		item->text("Aardvark");
	});
	combo->insert(3, "Charlie");
	combo->insert(4, [&insert_configured](ListItem * item)
	{
		insert_configured = true;
		item->text("Delta");
	});
	ListItem * item = combo->new_item();
	assert(item != nullptr);
	item->text("Foxtrot");
	assert(append_configured);
	assert(prepend_configured);
	assert(insert_configured);

	assert(combo->count() == 7);
	assert(combo->is_empty() == false);
	assert(combo->at(0)->text() == String("Aardvark"));
	assert(combo->at(1)->text() == String("Alpha"));
	assert(combo->at(2)->text() == String("Bravo"));
	assert(combo->at(3)->text() == String("Charlie"));
	assert(combo->at(4)->text() == String("Delta"));
	assert(combo->at(5)->text() == String("Echo"));
	assert(combo->at(6)->text() == String("Foxtrot"));
	assert(combo->at(-1) == combo->at(6));
	assert((*combo)[-2] == combo->at(5));
	assert(combo->items().size() == combo->count());

	UIManager::desktop()->dispatch("$(ui.tests)/out/combo2_1.svg");

	combo->unselect_all();
	assert(combo->selected_item() == nullptr);
	assert(combo->selected_index() == -1);
	combo->select_first();
	assert(combo->selected_item() == combo->at(0));
	assert(combo->input() == String("Aardvark"));
	assert(combo->selected_items().size() == 1);
	assert(combo->select_next() == combo->at(1));
	assert(combo->selected_index() == 1);
	assert(combo->input() == String("Alpha"));
	assert(combo->select_previous() == combo->at(0));
	assert(combo->selected_index() == 0);
	combo->unselect(-1);
	assert(combo->selected_item() == nullptr);
	assert(combo->selected_items().size() == 0);
	assert(combo->select_last() == combo->at(6));
	assert(combo->selected_item() == combo->at(6));
	assert(combo->input() == String("Foxtrot"));

	combo->remove(2);
	assert(combo->count() == 6);
	assert(combo->at(2)->text() == String("Charlie"));
	combo->remove(-1);
	assert(combo->count() == 5);
	assert(combo->at(-1)->text() == String("Echo"));
	assert(combo->selected_item() == nullptr);
	assert(combo->selected_index() == -1);
	assert(combo->input().size() == 0);
	combo->remove(-1);
	assert(combo->count() == 4);
	assert(combo->at(-1)->text() == String("Delta"));

	combo->clear();
	assert(combo->is_empty());
	assert(combo->count() == 0);
	assert(combo->selected_items().size() == 0);
	assert(combo->input().size() == 0);
	bool default_item_configured = false;
	ListItem * default_item = combo->insert(0, [&default_item_configured](ListItem * configured_item)
	{
		default_item_configured = true;
		configured_item->text("Configured default");
	});
	assert(default_item_configured);
	assert(default_item != nullptr);
	assert(combo->input() == String("Configured default"));
	assert(combo->count() == 1);
	combo->clear();

	window.focus_to(combo);
	combo->text("");
	combo->on_key(combo, enter_down);
	assert(combo->count() == 0);
	combo->append("Existing option");
	combo->editable(false);
	combo->text("Must not be added");
	combo->on_key(combo, enter_down);
	assert(combo->count() == 1);
	assert(combo->input() == String("Must not be added"));
	combo->editable(true);
	combo->text("Key release must be ignored");
	KeyEvent enter_up((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_UP);
	combo->on_key(combo, enter_up);
	assert(combo->count() == 1);
	assert(combo->input() == String("Key release must be ignored"));
	combo->select(99);
	assert(combo->selected_index() == -1);
	assert(combo->input() == String("Key release must be ignored"));

	combo->editable(true);
	combo->button_width(36);
	combo->max_popup_height(84);
	Json json;
	JsonIterator iterator(json);
	combo->serialize(iterator);
	combo->editable(false);
	combo->button_width(12);
	combo->max_popup_height(24);
	combo->unserialize(iterator);
	assert(combo->editable());
	assert(combo->button_width() == 36);
	assert(combo->max_popup_height() == 84);

	Combo detached(nullptr);
	assert(detached.open() == false);
	assert(detached.is_open() == false);
	assert(detached.new_item() == nullptr);
	assert(detached.append("No popup") == nullptr);
	assert(detached.insert(0, "No popup") == nullptr);
	detached.remove(0);
	detached.unselect(0);
	detached.unselect_all();
	detached.close();
	assert(detached.count() == 0);
}

void Combo::test3()
{
	struct TextEventCapture
	{
		uint32_t count = 0;
		String previous_text;
		String text;

		void on_text_changed(Widget * widget, const TextEvent & evt)
		{
			(void)widget;
			count++;
			previous_text = evt.previous_text();
			text = evt.text();
		}
	};

	struct SelectionEventCapture
	{
		uint32_t count = 0;
		Vector<int32_t> previous_indices;
		Vector<int32_t> indices;

		void on_selection_changed(Widget * widget, const SelectionEvent & evt)
		{
			(void)widget;
			count++;
			previous_indices = evt.previous_indices();
			indices = evt.indices();
		}
	};

	TextEventCapture text_event_capture;
	SelectionEventCapture selection_event_capture;
	MemoryLeakLog
	Window window;
	window.size(320, 240);
	window.color(Color::WHITE);

	Combo * combo = new Combo(&window);
	combo->position(30, 24);
	combo->size(250, 38);
	combo->button_width(32);
	combo->max_popup_height(96);
	combo->append("First option");
	combo->append("Second option");
	combo->append("Third option");
	combo->append("Fourth option");
	combo->append("Fifth option");
	combo->append("Sixth option");
	combo->append("Seventh option");

	UIManager::desktop()->dispatch("$(ui.tests)/out/combo3_1.svg");
	assert(combo->is_open() == false);
	assert(combo->button_width() == 32);
	assert(combo->max_popup_height() == 96);

	assert(combo->open());
	assert(combo->is_open());
	UIManager::desktop()->dispatch("$(ui.tests)/out/combo3_2.svg");

	combo->select(3);
	assert(combo->selected_index() == 3);
	assert(combo->input() == String("Fourth option"));
	UIManager::notifier()->dispatch();
	combo->bind(&text_event_capture, &TextEventCapture::on_text_changed);
	combo->bind(&selection_event_capture, &SelectionEventCapture::on_selection_changed);
	UIManager::desktop()->dispatch("$(ui.tests)/out/combo3_3.svg");

	ListItem * clicked_item = combo->at(4);
	const Area & clicked_area = clicked_item->foreclip();
	UIManager::notifier()->click(
		clicked_area.x() + (Coord)(clicked_area.width() / 2),
		clicked_area.y() + (Coord)(clicked_area.height() / 2),
		clicked_item);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->dispatch();
	assert(combo->is_open() == false);
	assert(combo->selected_index() == 4);
	assert(combo->input() == String("Fifth option"));
	assert(text_event_capture.count == 1);
	assert(text_event_capture.previous_text == "Fourth option");
	assert(text_event_capture.text == "Fifth option");
	assert(selection_event_capture.count == 1);
	assert(selection_event_capture.previous_indices.size() == 1);
	assert(selection_event_capture.previous_indices[0] == 3);
	assert(selection_event_capture.indices.size() == 1);
	assert(selection_event_capture.indices[0] == 4);
	UIManager::desktop()->dispatch("$(ui.tests)/out/combo3_4.svg");

	ClickEvent invalid_item_click(Point(), combo->m_button);
	combo->on_item_click(combo->m_button, invalid_item_click);
	assert(combo->selected_index() == 4);
	assert(combo->input() == String("Fifth option"));

	combo->select(2);
	combo->text("Custom unmatched value");
	assert(combo->selected_item() == nullptr);
	assert(combo->open());
	assert(combo->m_list->selected_item() == nullptr);
	combo->close();

	combo->select(6);
	combo->m_list->scroll_position(0, 0);
	assert(combo->open());
	UIManager::desktop()->dispatch();
	assert(combo->m_list->scroll_position().y_q6() != 0);
	combo->close();
	UIManager::desktop()->dispatch();

	Point button_click_position(
		combo->m_button->foreclip().x() + (Coord)(combo->m_button->foreclip().width() / 2),
		combo->m_button->foreclip().y() + (Coord)(combo->m_button->foreclip().height() / 2));
	UIManager::notifier()->click(button_click_position.x(), button_click_position.y());
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(combo->is_open());
	UIManager::notifier()->click(button_click_position.x(), button_click_position.y());
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(combo->is_open() == false);

	combo->size(300, 200);
	combo->button_width(32);
	combo->max_columns(1);
	combo->max_lines(1);
	combo->text("X");
	combo->content_size();
	Area placement_area(0, 0, 640, 480);
	bool in_layout = false;
	combo->place(placement_area, in_layout);
	assert(combo->m_contentclip.width_q6() == combo->m_text_size.width_q6());
	assert(combo->m_contentclip.height_q6() == combo->m_text_size.height_q6());
	UIManager::desktop()->dispatch("$(ui.tests)/out/combo3_5.svg");

	Region parent_region(window.foreclip());
	const Area & button_area = combo->m_button->foreclip();
	Point button_position(
		button_area.x() + (Coord)(button_area.width() / 2),
		button_area.y() + (Coord)(button_area.height() / 2));
	assert(combo->hovered(parent_region, button_position) == combo->m_button);

	Point text_position(
		combo->foreclip().x() + 2,
		combo->foreclip().y() + (Coord)(combo->foreclip().height() / 2));
	assert(combo->hovered(parent_region, text_position) == combo);
	Point outside_position(combo->foreclip().x() + combo->foreclip().width() + 1, text_position.y());
	assert(combo->hovered(parent_region, outside_position) == nullptr);

	combo->m_button->hidden(true);
	assert(combo->hovered(parent_region, button_position) == combo);
	combo->m_button->hidden(false);

	combo->size(8, 8);
	combo->button_width(40);
	UIManager::desktop()->dispatch("$(ui.tests)/out/combo3_6.svg");
	assert(combo->m_contentclip.width_q6() == 0);
	assert(combo->m_button->foreclip().width_q6() <= combo->m_foreclip.width_q6());
}

void Combo::test4()
{
	Window window;
	window.size(480, 240);
	Combo * first = new Combo(&window);
	first->position(20, 20);
	first->size(200, 50);
	Combo * second = new Combo(&window);
	second->position(20, 100);
	second->size(200, 50);

	assert(first->m_button != nullptr);
	assert(second->m_button != nullptr);
	assert(first->m_button != second->m_button);
	assert(first->m_button->id() == BUTTON_ID);
	assert(second->m_button->id() == BUTTON_ID);
	Margin zero_margin;
	assert(first->m_button->padding() == zero_margin);
	assert(second->m_button->padding() == zero_margin);
	assert(first->m_popup != nullptr);
	assert(second->m_popup != nullptr);
	assert(first->m_list != nullptr);
	assert(second->m_list != nullptr);
	assert(first->m_list != second->m_list);
	assert(first->m_list->parent() == first->m_popup);
	assert(second->m_list->parent() == second->m_popup);
	assert(first->m_list->id() == LIST_ID);
	assert(second->m_list->id() == LIST_ID);
	assert(first->m_list->extend() == Extend::EXTEND_ALL);
	assert(second->m_list->extend() == Extend::EXTEND_ALL);
	assert(first->m_list->margin() == zero_margin);
	assert(second->m_list->margin() == zero_margin);
	assert(first->m_list->thickness() == 0);
	assert(second->m_list->thickness() == 0);
	assert(first->m_list->scroll_direction() == SCROLL_VERTICAL);
	assert(second->m_list->scroll_direction() == SCROLL_VERTICAL);
	assert(first->m_list->selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION);
	assert(second->m_list->selection_mode() == ListSelectionMode::LIST_SINGLE_SELECTION);
	assert(first->m_list->focusable());
	assert(second->m_list->focusable());

	uint32_t second_button_color = second->m_button->color();
	first->m_button->color(Color::RED);
	assert(second->m_button->color() == second_button_color);

	UIManager::desktop()->dispatch("$(ui.tests)/out/combo_4.svg");
}

void Combo::test5()
{
	Window window;
	window.size(240,160);
	ScrollView * scroll_view = new ScrollView(&window);
	scroll_view->position(0,0);
	scroll_view->size(220,100);
	scroll_view->scroll_size(220,320);
	scroll_view->scroll_direction(SCROLL_VERTICAL);

	Combo * combo = new Combo(scroll_view);
	combo->position(10,10);
	combo->size(180,40);
	combo->append("First");
	combo->append("Second");
	combo->editable(false);
	UIManager::desktop()->dispatch();

	Button * focus_button = new Button(&window);
	focus_button->position(10,120);
	focus_button->size(100,30);
	UIManager::desktop()->dispatch();
	window.focus_to(focus_button);
	UIManager::desktop()->dispatch();
	assert(focus_button->focused());
	assert(combo->focused() == false);
	assert(combo->selected_index() == -1);
	assert(combo->input() == String("First"));
	Point wheel_position(combo->foreclip().position());
	wheel_position.move_q6(combo->foreclip().size().width_q6() / 2,
		combo->foreclip().size().height_q6() / 2);

	UIManager::notifier()->wheel(1, wheel_position);
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(combo->is_open() == false);
	assert(combo->selected_index() == 1);
	assert(scroll_view->scroll_position().y_q6() == 0);

	UIManager::notifier()->wheel(-1, wheel_position);
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(combo->selected_index() == 0);
	assert(scroll_view->scroll_position().y_q6() == 0);

	combo->select(1);
	UIManager::notifier()->wheel(1, wheel_position);
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(combo->selected_index() == 1);
	assert(scroll_view->scroll_position().y_q6() > 0);
}