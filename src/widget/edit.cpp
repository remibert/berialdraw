#include "berialdraw_imp.hpp"

using namespace berialdraw;

Edit::Edit(Widget * parent):
	Widget(StyleNames::TYPE_EDIT, parent, sizeof(Edit)),
	Entry(&m_text, this),
	m_text_box()
{
	m_position = m_position;
	m_text_box.ignore_tags(true);
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply(this, (BorderStyle*)this);
	UIManager::styles()->apply(this, (TextStyle*)this);
	UIManager::styles()->apply(this, (EditStyle*)this);
	UIManager::styles()->apply(this, (PaddingStyle*)this);
	bind(this, &Edit::on_key);
	bind(this, &Edit::on_select);
	bind(this, &Edit::on_click);
	bind(this, &Edit::on_touch);
	bind(this, &Edit::on_wheel);
	m_edited = 1;
	m_edit_modified = 1;
}

Edit::~Edit()
{
	if (m_context_menu)
	{
		m_context_menu->close();
	}
	if (m_context_menu_list && UIManager::notifier())
	{
		for (int index = 0; index < (int)m_context_menu_list->count(); index++)
		{
			UIManager::notifier()->remove(m_context_menu_list->at(index));
		}
	}
}

/** Copy all styles of the edit */
void Edit::copy(const Edit & obj)
{
	*((CommonStyle*)this) = *(CommonStyle*)(&obj);
	*((WidgetStyle*)this) = *(WidgetStyle*)(&obj);
	*((BorderStyle*)this) = *(BorderStyle*)(&obj);
	*((TextStyle*)this)   = *(TextStyle*)(&obj);
	*((EditStyle*)this)   = *(EditStyle*)(&obj);
	*((PaddingStyle*)this) = *(PaddingStyle*)(&obj);
}

/** Copy all styles of the edit */
void Edit::copy(const Edit * edit)
{
	if(edit)
	{
		copy(*edit);
	}
}
/** Serialize the content of widget into json */
void Edit::serialize(JsonIterator& it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	TextStyle::serialize(it);
	BorderStyle::serialize(it);
	EditStyle::serialize(it);
	PaddingStyle::serialize(it);

	if (m_mask)
	{
		it[StyleNames::EDIT_MASK] = *m_mask;
	}
}

/** Unserialize the content of widget from json */
void Edit::unserialize(JsonIterator& it)
{
	CommonStyle::unserialize(it);
	WidgetStyle::unserialize(it);
	TextStyle::unserialize(it);
	BorderStyle::unserialize(it);
	EditStyle::unserialize(it);
	PaddingStyle::unserialize(it);

	String mask;
	mask = (String)it[StyleNames::TEXT_CONTENT];
	if (mask.size())
	{
		if (m_mask)
		{
			delete m_mask;
		}
		m_mask = new String(mask);
	}
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

StyleCascadeMode Edit::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

Size Edit::content_size()
{
	Size result;
	int font_modified = m_font_modified;
	if (m_text_modified || m_font_modified)
	{
		select_font();
	}
	m_font_modified = font_modified;

	if (m_edited == 0 && m_text_modified == 1)
	{
		update_positions();
	}

	if (m_edited)
	{
		m_edited = 0;
		select_all();
		entry_align(m_text_align);
	}

	if(m_text_modified || m_font_modified)
	{
		Size char_size = m_font->text_size(" ");

		// Adapt the size of text according to its size specified
		Dim text_width = char_size.width_q6() * m_max_columns;
		if (typing_mode() == Entry::TypingMode::INSERTION)
		{
			text_width += TextBox::INSERTION_CURSOR_WIDTH << 6;
		}
		m_text_size.set_q6(text_width, char_size.height_q6() * m_max_lines);
	}

	result = m_text_size;

	// Add padding and thickness in size
	result.increase(padding());
	result.increase_q6(m_thickness << 1, m_thickness << 1);
	return result;
}

void Edit::place(const Area & area, bool in_layout)
{
	compute_widget_placement(area, in_layout, m_thickness);
	Area previous_text_foreclip(m_text_foreclip);

	// If text area greater than the max columns authorised
	if (m_contentclip.width_q6() > m_text_size.width_q6())
	{
		Dim delta = m_contentclip.width_q6() - m_text_size.width_q6();

		// Reduce size to the max columns
		m_contentclip.size().decrease_q6(delta, 0);
		m_backclip.size().decrease_q6(delta, 0);
		m_foreclip.size().decrease_q6(delta, 0);
	}
	
	// If text area greater than the max lines authorised
	if (m_contentclip.height_q6() > m_text_size.height_q6())
	{
		Dim delta = m_contentclip.height_q6() - m_text_size.height_q6();

		// Reduce size to the max lines
		m_contentclip.size().decrease_q6(0, delta);
		m_backclip.size().decrease_q6(0, delta);
		m_foreclip.size().decrease_q6(0, delta);
	}

	Margin marg;

	// Place the text and compute the size of text
	place_in_layout(m_contentclip, m_text_size, marg, EXTEND_NONE, m_text_foreclip, m_text_align);

	if (previous_text_foreclip.width_q6() != m_text_foreclip.width_q6() ||
		previous_text_foreclip.height_q6() != m_text_foreclip.height_q6())
	{
		m_cursor_shift.set(0, 0);
		m_manual_scroll = false;
	}
}

void Edit::paint(const Region & parent_region)
{
	Region region(parent_region);

	// Clipping background
	region.intersect(m_backclip);

	// If widget visible
	if (region.is_inside(m_backclip.position(), m_backclip.size()) != Overlap::OUT)
	{
		UIManager::renderer()->region(region);

		String display;
		uint32_t txt_col = stated_color(m_text_color);
		
		if (m_input->size() == 0 && m_place_holder != 0)
		{
			display = *m_place_holder;
			txt_col = stated_color(m_place_holder_color);
		}
		else
		{
			display = *m_input;
		}

		// If mask selected
		if (m_mask)
		{
			MaskValidator validator(*m_mask);
			validator.display(m_text, display);
		}

		// If it is a password
		if (m_password && m_text.size() != 0)
		{
			// Hide all characters
			for (uint32_t i = 0; i < display.count(); i++)
			{
				if (display.get(i) != '\n')
				{
					display.replace('*',i);
				}
			}
		}

		if (m_font.get())
		{
			if (m_text_modified)
			{
				m_cursor_shift.set(0, 0);
				m_manual_scroll = false;
			}
			m_text_box.parse(m_text_foreclip, *m_font, display, m_cursor_position, m_selection_start, m_selection_end, m_text_align, m_edit_modified | m_text_modified | m_font_modified);

			// Reset text modified flag after layout is computed
			m_edit_modified = 0;
			m_text_modified = 0;
			m_font_modified = 0;
		}
		
		paint_background(m_foreclip, *(CommonStyle*)this, *(BorderStyle*)this);

		Widget::paint(region);

		// Get clipping text area
		Area text_clip(m_contentclip);

		// Add cursor width and height
		Margin cursor_margin(1,1,1,1);
		text_clip.increase(cursor_margin);

		// Clipping text area
		region.intersect(text_clip);
		UIManager::renderer()->region(region);

		// Keep the text position synchronized with the cursor, even when it is hidden.
		bool insertion_cursor = (TypingMode)m_typing_mode == TypingMode::INSERTION;
		bool cursor_visible = (TypingMode)m_typing_mode != TypingMode::READ_ONLY;
		if (m_manual_scroll == false)
		{
			m_text_box.text_shift(m_cursor_shift, m_text_foreclip, insertion_cursor, cursor_visible);
		}

		// Move to text to display cursor location
		Point text_shift(m_text_foreclip.position());
		text_shift.move(m_cursor_shift);

		bool show_cursor = focused() && typing_mode() != Entry::TypingMode::READ_ONLY;
		m_text_box.paint(m_cursor_shift, *m_font.get(), display, m_text_foreclip.position(), m_contentclip, txt_col,
			show_cursor ? stated_color(m_cursor_color) : Color::TRANSPARENT,
			focused() ? stated_color(m_select_color) : Color::TRANSPARENT,
			(TypingMode)m_typing_mode == TypingMode::INSERTION);
	}
}

/** Get the widget hovered */
Widget * Edit::hovered(const Region & parent_region, const Point & position)
{
	Region region(parent_region);
	region.intersect(m_foreclip);

	// If the widget hovered
	if(region.is_inside(position) != Overlap::OUT)
	{
		return this;
	}
	return 0;
}

/** Call back on key */
void Edit::on_key(Widget * widget, const KeyEvent & evt)
{
	if (m_focused)
	{
		if (evt.state() == KeyEvent::KEY_DOWN)
		{
			if (!(evt.key() == (wchar_t)ReservedKey::KEY_ENTER && m_max_lines <= 1))
			{
				apply_edit_action(evt.key(), evt.modifier());
				//UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
			}
		}
	}
}

// Show the default edit context menu at a position.
bool Edit::show_context_menu(const Point & position)
{
	bool result = false;
	Window * window = dynamic_cast<Window*>(root());
	if (no_context_menu() == false && window)
	{
		if (m_context_menu && m_context_menu->is_open())
		{
			m_context_menu->close();
		}

		if (m_context_menu == nullptr)
		{
			m_context_menu = new Popup(window);
			m_context_menu_list = new List(m_context_menu);
			m_context_menu_list->extend(Extend::EXTEND_ALL);
			m_context_menu_list->margin(0);
			m_context_menu_list->thickness(0);
			m_context_menu_list->selection_mode(ListSelectionMode::LIST_NO_SELECTION);
		}

		m_context_menu_list->clear();

		Language * language = UIManager::language();
		const char * message_ids[] = { "edit_cut", "edit_copy", "edit_copy_all", "edit_paste", "edit_delete" };
		const Dim action_ids[] =
		{
			CONTEXT_MENU_CUT_ID,
			CONTEXT_MENU_COPY_ID,
			CONTEXT_MENU_COPY_ALL_ID,
			CONTEXT_MENU_PASTE_ID,
			CONTEXT_MENU_DELETE_ID
		};
		bool read_only = typing_mode() == Entry::TypingMode::READ_ONLY;
		Dim action_count = read_only ? 2 : 5;
		for (Dim index = 0; index < action_count; index++)
		{
			Dim action_index = read_only ? index + 1 : index;
			String label = language ? language->translate(message_ids[action_index]) : String(message_ids[action_index]);
			ListItem * item = m_context_menu_list->append(label);
			item->id(action_ids[action_index]);
			item->bind(this, &Edit::on_context_menu_item_click);
		}
		ListItem * last_item = m_context_menu_list->at((int)action_count - 1);
		last_item->borders((uint16_t)(last_item->borders() & ~(uint16_t)Borders::BOTTOM_BORDER));

		window->focus_to(this);
		result = m_context_menu->open_at(position);
	}
	return result;
}

// Handle a context-menu request.
void Edit::on_touch(Widget * widget, const TouchEvent & evt)
{
	(void)widget;
	if (evt.state() == TouchEvent::TOUCH_CONTEXT_MENU)
	{
		show_context_menu(evt.position());
	}
}

// Apply the selected context-menu action.
void Edit::on_context_menu_item_click(Widget * widget, const ClickEvent & evt)
{
	(void)evt;
	ListItem * item = dynamic_cast<ListItem*>(widget);
	wchar_t key = 0;
	bool copy_all = false;
	if (item)
	{
		switch (item->id())
		{
		case CONTEXT_MENU_CUT_ID:
			key = (wchar_t)ReservedKey::KEY_CUT;
			break;
		case CONTEXT_MENU_COPY_ID:
			key = (wchar_t)ReservedKey::KEY_COPY;
			break;
		case CONTEXT_MENU_COPY_ALL_ID:
			copy_all = true;
			break;
		case CONTEXT_MENU_PASTE_ID:
			key = (wchar_t)ReservedKey::KEY_PASTE;
			break;
		case CONTEXT_MENU_DELETE_ID:
			key = (wchar_t)ReservedKey::KEY_DELETE;
			break;
		default:
			break;
		}
	}

	if (m_context_menu)
	{
		m_context_menu->close();
	}
	Window * window = dynamic_cast<Window*>(root());
	if (window)
	{
		window->focus_to(this);
	}
	if (copy_all && UIManager::is_initialized() && UIManager::clipboard())
	{
		UIManager::clipboard()->copy_text(input());
	}
	else if (key != 0 && (typing_mode() != Entry::TypingMode::READ_ONLY ||
		key == (wchar_t)ReservedKey::KEY_COPY))
	{
		apply_edit_action(key);
	}
}

// Apply an edit key action and notify listeners about text changes.
void Edit::apply_edit_action(wchar_t key, KeyEvent::Modifier modifier)
{
	m_manual_scroll = false;
	String previous_text = input();
	m_edit_modified = on_key_down(key, modifier) ? 1 : 0;
	on_text_changed(previous_text);
}

// Notify listeners when the text value changes.
void Edit::on_text_changed(const String & previous_text)
{
	if (text() != previous_text)
	{
		UIManager::notifier()->push_event(new TextEvent(previous_text, text(), this));
	}
}

/** Treat the click on widget, used to change the focus */
void Edit::on_select(Widget * widget, const SelectEvent & evt)
{
	if (evt.status() == SelectEvent::SELECT_START)
	{
		m_click_count = 0;
	}
	if (m_text.size() > 0)
	{
		uint32_t to  =UINT32_MAX;

		select_font();

		if (evt.status() == SelectEvent::SELECT_START)
		{
			m_select_from = m_text_box.cursor_position(evt.position(), m_text_foreclip, m_cursor_shift, *m_font.get(), m_text, m_text_align);
		}
		else if (evt.status() == SelectEvent::SELECT_PROGRESS || evt.status() == SelectEvent::SELECT_END)
		{
			to   = m_text_box.cursor_position(evt.position(),   m_text_foreclip, m_cursor_shift, *m_font.get(), m_text, m_text_align);
		}
	
		if (to != UINT32_MAX && m_select_from != UINT32_MAX)
		{
			select_text(m_select_from,to);
		}

		if (evt.status() == SelectEvent::SELECT_END)
		{
			m_select_from = UINT32_MAX;
			m_manual_scroll = false;
		}
		//UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

/** Select the word at a text position. */
void Edit::select_word(uint32_t position)
{
	uint32_t count = m_text.count();
	if (count > 0)
	{
		if (position >= count)
		{
			position = count - 1;
		}
		if (iswspace(m_text.get((int32_t)position)) && position > 0 && !iswspace(m_text.get((int32_t)position - 1)))
		{
			position--;
		}
		else if (iswspace(m_text.get((int32_t)position)))
		{
			while (position < count && iswspace(m_text.get((int32_t)position)))
			{
				position++;
			}
			if (position >= count)
			{
				position = count - 1;
			}
		}

		wchar_t character = m_text.get((int32_t)position);
		int character_type = iswspace(character) ? 0 : (iswpunct(character) ? 1 : 2);
		uint32_t start = position;
		uint32_t end = position + 1;
		while (start > 0)
		{
			wchar_t previous = m_text.get((int32_t)start - 1);
			int previous_type = iswspace(previous) ? 0 : (iswpunct(previous) ? 1 : 2);
			if (previous_type != character_type)
			{
				break;
			}
			start--;
		}
		while (end < count)
		{
			wchar_t next = m_text.get((int32_t)end);
			int next_type = iswspace(next) ? 0 : (iswpunct(next) ? 1 : 2);
			if (next_type != character_type)
			{
				break;
			}
			end++;
		}
		select_text(start, end);
	}
}

/** Call back on click */
void Edit::on_click(Widget * widget, const ClickEvent & evt)
{
	(void)widget;
	uint64_t click_time = SystemTime::get_time_ms();
	int64_t delta_x = (int64_t)evt.position().x_q6() - m_last_click_position.x_q6();
	int64_t delta_y = (int64_t)evt.position().y_q6() - m_last_click_position.y_q6();
	bool same_click_sequence = m_click_count > 0 && click_time >= m_last_click_time &&
		click_time - m_last_click_time <= MULTI_CLICK_TIME_MS &&
		delta_x >= -MULTI_CLICK_DISTANCE && delta_x <= MULTI_CLICK_DISTANCE &&
		delta_y >= -MULTI_CLICK_DISTANCE && delta_y <= MULTI_CLICK_DISTANCE;
	if (same_click_sequence)
	{
		m_click_count = m_click_count >= 3 ? 1 : (uint8_t)(m_click_count + 1);
	}
	else
	{
		m_click_count = 1;
	}
	m_last_click_time = click_time;
	m_last_click_position = evt.position();

	if (m_text.size() > 0)
	{
		uint32_t position  =UINT32_MAX;

		select_font();
		position = m_text_box.cursor_position(evt.position(), m_text_foreclip, m_cursor_shift, *m_font.get(), m_text, m_text_align);
	
		if (position != UINT32_MAX)
		{
			if (m_click_count == 2)
			{
				select_word(position);
			}
			else if (m_click_count == 3)
			{
				select_all();
			}
			else
			{
				select_text(position,position);
			}
			m_manual_scroll = false;
		}
		//UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

/** Call back on mouse wheel */
void Edit::on_wheel(Widget * widget, const ScrollEvent & evt)
{
	(void)widget;
	Coord target_shift = m_cursor_shift.y_q6();
	if (dynamic_cast<Combo *>(this) == 0 && wheel_scroll_target(evt.shift().y(), target_shift))
	{
		m_cursor_shift.y_q6(target_shift);
		m_manual_scroll = true;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}

/** Compute the vertical text shift for a wheel step if the edit can scroll */
bool Edit::wheel_scroll_target(Coord lines, Coord & target_shift)
{
	bool result = false;
	if (lines != 0 && m_max_lines > 1 && m_font.get())
	{
		int64_t content_height = (int64_t)m_text_box.content_size().height_q6();
		int64_t viewport_height = (int64_t)m_text_foreclip.size().height_q6();
		int64_t line_height = (int64_t)m_font->real_size().height_q6();
		int64_t max_scroll = content_height - viewport_height;
		if (max_scroll < 0)
		{
			max_scroll = 0;
		}

		if (line_height > 0 && max_scroll > 0)
		{
			int64_t new_shift = (int64_t)m_cursor_shift.y_q6() - ((int64_t)lines * line_height);
			if (new_shift < -max_scroll)
			{
				new_shift = -max_scroll;
			}
			else if (new_shift > 0)
			{
				new_shift = 0;
			}

			if (new_shift != m_cursor_shift.y_q6())
			{
				target_shift = (Coord)new_shift;
				result = true;
			}
		}
	}
	return result;
}
