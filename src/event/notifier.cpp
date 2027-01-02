#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Mark the pointer to indicate that they should be destroyed as soon as possible.*/
inline Event* mark_destroy(Event * ptr) 
{
	return (Event*)((uintptr_t)ptr | 1);
}

/** Mark the pointer to indicate that it used.*/
inline Event* mark_used(Event* ptr) 
{
	return (Event*)((uintptr_t)ptr | 2);
}

/** Mark the pointer to indicate that it not used.*/
inline Event* unmark_used(Event* ptr) 
{
	return (Event*)((uintptr_t)ptr & (~(uintptr_t)2));
}

/** Indicates whether the pointer is marked for destruction and is not null */
inline bool is_marked_destroy(void* ptr) 
{
	return ((uintptr_t)ptr & 1) && (ptr != nullptr);
}

/** Indicates whether the pointer is used */
inline bool is_used(void* ptr) 
{
	return ((uintptr_t)ptr & 2) && (ptr != nullptr);
}

/** Indicates whether the pointer is not used */
inline bool is_not_used(void* ptr) 
{
	return (((uintptr_t)ptr & 2) == 0) && (ptr != nullptr);
}

/** Indicates whether the pointer is not marked for destruction and is not null */
inline bool is_not_marked_destroy(void* ptr) 
{
	return (((uintptr_t)ptr & 1) == 0) && (ptr != nullptr);
}

/** returns the value of the pointer without the mark for destruction */
inline void* remove_mark(void* ptr) 
{
	return (void*)((uintptr_t)ptr & (~(uintptr_t)3));
}

// Find a focusable text widget by its exact label.
static Widget * find_focusable_widget_by_text(Widget * parent, const String & text)
{
	Widget * result = nullptr;
	if (parent && parent->hidden() == false && parent->collapsed() == false)
	{
		TextStyle * text_style = dynamic_cast<TextStyle *>(parent);
		if (parent->focusable() && text_style && text_style->text() == text)
		{
			result = parent;
		}
		Widget * child = parent->children();
		while (child && result == nullptr)
		{
			result = find_focusable_widget_by_text(child, text);
			child = child->next();
		}
	}
	return result;
}

static bool is_enabled_in_widget_tree(Widget * widget)
{
	bool result = true;
	while (widget && result)
	{
		if (widget->enabled() == false || widget->collapsed())
		{
			result = false;
		}
		widget = widget->parent();
	}
	return result;
}

static bool is_not_collapsed_in_widget_tree(Widget* widget)
{
	bool result = true;
	while (widget && result)
	{
		if (widget->collapsed())
		{
			result = false;
		}
		widget = widget->parent();
	}
	return result;
}

/** Constructor */
Notifier::Notifier()
{
	m_touch_down = 0;
	m_slider_handle_pressed = 0;
	m_playing_script = 0;
	m_log = LogEvent::LOG_NONE;
}

/** Destructor */
Notifier::~Notifier()
{
	delete m_snapshot_name;
	delete m_snapshot_current;
	for (uint32_t i = 0; i < m_callbacks.size(); i++)
	{
		delete m_callbacks[i];
	}
	m_callbacks.clear();
	for (uint32_t i = 0; i < m_events.size(); i++)
	{
		delete (Event*)remove_mark(m_events[i]);
	}
	delete m_json_script;
	m_events.clear();
}

/** Notify event */
void Notifier::notify(Event & evt)
{
	Widget * widget = evt.widget();
	if (widget && (evt.type() == ClickEvent::type_id() ?
		is_enabled_in_widget_tree(widget) : is_not_collapsed_in_widget_tree(widget)))
	{
		Widget * window = widget->root();

		// Search callback registered for this event
		for(uint32_t i = 0; i < m_callbacks.size(); i++)
		{
			Callable * callback = m_callbacks[i];
			if (callback)
			{
				// If event is touch or click
				if (callback->type() == evt.type())
				{
					// If the widget hovered have a callback registered
					if (widget == callback->widget() || window == callback->widget())
					{
						// Call callback
						callback->call(widget, &evt);
					}
				}
			}
		}
	}
}

/** Notify desktop with a key event */
void Notifier::notify(KeyEvent & evt)
{
	Widget * front_window = UIManager::desktop()->front();

	if (front_window)
	{
		// Search the callback registered for this event
		for(uint32_t i = 0; i < m_callbacks.size(); i++)
		{
			Callable * callback = m_callbacks[i];
			if (callback)
			{
				Widget * widget = callback->widget();
				bool visible = true;
				Widget * parent = widget;
				while (parent && visible)
				{
					if (parent->hidden() || parent->collapsed() || parent->enabled() == false)
					{
						visible = false;
					}
					parent = parent->parent();
				}

				// If callback is for this event type
				if(callback->type() == evt.type() && widget && visible)
				{
					// If the widget or window is equal
					if(widget == front_window || widget->root() == front_window)
					{
						// Call callback
						callback->call(widget, &evt);
					}
				}
			}
		}
	}
}

/** Notify desktop with a touch down event */
void Notifier::treat_touch_down(TouchEvent & evt)
{
	m_slider_handle_pressed = 0;

	if(m_clicked)
	{
		m_clicked->pressed(false);
		m_clicked = 0;
		m_selected = 0;
	}

	// If hovered widget detected
	if(m_hovered)
	{
		// Select new pressed widget
		m_clicked = m_hovered;
		m_clicked->pressed(true);
		m_down_position = evt.position();
		m_move_position = evt.position();
		m_scrolled = 0;
		m_selected = 0;

		Slider * slider = dynamic_cast<Slider *>(m_clicked);
		if (slider && slider->handle_contains(evt.position()))
		{
			m_slider_handle_pressed = 1;
		}
	}

	m_move_count = 0;
	m_touch_down = 1;
}

/** Notify desktop with a touch down event */
void Notifier::treat_touch_move(TouchEvent & evt)
{
	Edit * edit = dynamic_cast<Edit *>(m_clicked);
	bool multiline_selectable_edit = edit && edit->max_lines() > 1 && m_clicked->selectable();

	// A press on the slider handle captures the drag regardless of direction.
	if (m_slider_handle_pressed && m_clicked)
	{
		push_event(new SelectEvent(SelectEvent::SELECT_START, evt.position(), m_clicked));
		m_selected = m_clicked;
		m_clicked->pressed(false);
		m_clicked = 0;
		m_slider_handle_pressed = 0;
	}
	// Move on same widget
	else if (m_clicked && (m_hovered == m_clicked || multiline_selectable_edit))
	{
		if (multiline_selectable_edit)
		{
			Coord move_x = abs(m_down_position.x_q6() - evt.position().x_q6());
			Coord move_y = abs(m_down_position.y_q6() - evt.position().y_q6());
			Coord drag_threshold = 3 << 6;

			// Use a pixel-distance threshold instead of classifying vertical drags as scrolling.
			if (move_x > drag_threshold || move_y > drag_threshold)
			{
				Widget * selected = m_clicked;
				m_selected = selected;
				selected->pressed(false);
				m_clicked = 0;
				push_event(new SelectEvent(SelectEvent::SELECT_START, m_down_position, selected));
				push_event(new SelectEvent(SelectEvent::SELECT_PROGRESS, evt.position(), selected));
			}
		}
		else if (m_move_count <= 2)
		{
			m_move_count ++;
		}
		else
		{
			bool scroll = true;
		
			if (m_clicked->selectable())
			{
				Coord move_x = abs(m_down_position.x_q6() - evt.position().x_q6());
				Coord move_y = abs(m_down_position.y_q6() - evt.position().y_q6());

				// Only a press on the slider handle captures a slider drag.
				Slider * slider = dynamic_cast<Slider *>(m_clicked);
				if (slider == 0 && move_y < move_x*2)
				{
					scroll = false;
				}
			}

			if (scroll)
			{
				m_scrolled = m_clicked;
				m_clicked->pressed(false);
				m_clicked = 0;
			}
			else
			{
				push_event(new SelectEvent(SelectEvent::SELECT_START, m_down_position,m_clicked));
				m_selected = m_clicked;
				m_clicked->pressed(false);
				m_clicked = 0;
			}
		}
	}
	else
	{
		Widget * scrolled = 0;

		if (m_selected)
		{
			push_event(new SelectEvent(SelectEvent::SELECT_PROGRESS, evt.position(), m_selected));
		}
		else if (m_clicked)
		{
			scrolled = m_clicked;
			m_clicked->pressed(false);
			m_scrolled = m_clicked;
			m_clicked = 0;
		}
		else if (m_scrolled)
		{
			scrolled = m_scrolled;
		}

		if (scrolled)
		{
			Point shift;
			shift.set(m_move_position.x()-evt.position().x(), m_move_position.y()-evt.position().y());
			scroll(shift.x(), shift.y(), scrolled);
			m_move_position = evt.position();
		}
	}
}

/** Notify desktop with a touch up event */
Widget * Notifier::treat_touch_up(TouchEvent & evt)
{
	Widget * clicked = 0;

	if (m_selected)
	{
		push_event(new SelectEvent(SelectEvent::SELECT_END, evt.position(), m_selected));
	}

	if (m_clicked)
	{
		// If the widget is the same that the widget which reveive the touch down
		if(m_clicked == m_hovered)
		{
			clicked = m_clicked;
			m_clicked->pressed(false);
		}
		if(m_clicked)
		{
			m_clicked->pressed(false);
			m_clicked = 0;
		}
	}
	m_scrolled = 0;
	m_clicked = 0;
	m_selected = 0;
	m_slider_handle_pressed = 0;
	m_touch_down = 0;
	return clicked;
}

/** Call callback touch event */
void Notifier::notify_touch_callback(TouchEvent & evt)
{
	Widget* target = m_touch_capture ? m_touch_capture : m_hovered;
	// Search callback registered for this event
	for(uint32_t i = 0; i < m_callbacks.size() && target; i++)
	{
		Callable * callback = m_callbacks[i];
		if (callback)
		{
			// If the widget hovered have a callback registered
			if (target == callback->widget())
			{
				// If event is touch or click
				if (callback->type() == evt.type())
				{
					// Call callback
					callback->call(target, &evt);
				}
			}
		}
	}
}

/** Notify desktop with a touch event */
Widget * Notifier::notify(TouchEvent & evt)
{
	Widget * clicked = 0;

	m_hovered = UIManager::desktop()->hovered(evt.position());
	if (is_enabled_in_widget_tree(m_hovered) == false)
	{
		m_hovered = nullptr;
	}

	// If touch down detected
	if(evt.state() == TouchEvent::TOUCH_DOWN)
	{
		treat_touch_down(evt);
	}
	// If touch up detected
	else if(evt.state() == TouchEvent::TOUCH_UP)
	{
		clicked = treat_touch_up(evt);
		if (m_touch_capture)
		{
			clicked = nullptr;
		}
	}
	// If touch move detected
	else if (evt.state() == TouchEvent::TOUCH_MOVE)
	{
		if (!m_touch_capture)
		{
			treat_touch_move(evt);
		}
	}
	notify_touch_callback(evt);
	if (evt.state() == TouchEvent::TOUCH_UP)
	{
		m_touch_capture = nullptr;
	}
	return clicked;
}

void Notifier::capture_touch(Widget* widget)
{
	m_touch_capture = widget;
}

void Notifier::release_touch(Widget* widget)
{
	if (m_touch_capture == widget)
	{
		m_touch_capture = nullptr;
	}
}

/** Find scrollable content in widget (ScrollView or TableView) */
Widget * Notifier::find_scrollable(Widget * widget)
{
	Widget * scrollable = nullptr;
	
	if (widget)
	{
		// Try ScrollView first
		scrollable = dynamic_cast<ScrollView*>(widget);
		if (!scrollable)
		{
			scrollable = dynamic_cast<ScrollView*>(widget->scrollable_content());
		}

		
		// Try TableView if ScrollView not found
		if (!scrollable)
		{
			scrollable = dynamic_cast<TableView*>(widget);
			if (!scrollable)
			{
				scrollable = dynamic_cast<TableView*>(widget->scrollable_content());
			}
		}
		if (!scrollable)
		{
			scrollable = dynamic_cast<TreeGrid*>(widget);
			if (!scrollable)
			{
				scrollable = dynamic_cast<TreeGrid*>(widget->scrollable_content());
			}
		}

		// Try other not found
		if (!scrollable)
		{
			scrollable = dynamic_cast<List*>(widget);
			if (!scrollable)
			{
				scrollable = dynamic_cast<List*>(widget->scrollable_content());
			}
		}
	}
	
	return scrollable;
}

/** Scroll widget if scroll possible */
void Notifier::scroll(Coord x, Coord y, Widget * widget)
{
	Widget * scrollable = find_scrollable(widget);
	if (scrollable)
	{
		const Point shift(x, y);
		push_event(new ScrollEvent(shift, scrollable));
	}
}

/** Send a mouse-wheel event to the widget at the specified position */
void Notifier::wheel(Coord lines, const Point & position)
{
	if (lines != 0)
	{
		Widget * hovered = UIManager::desktop()->hovered(position);

		Combo * combo = nullptr;
		Widget * ancestor = hovered;
		while (ancestor && combo == nullptr)
		{
			combo = dynamic_cast<Combo *>(ancestor);
			ancestor = ancestor->parent();
		}

		bool handled = false;
		if (combo && combo->is_open() == false && combo->count() > 0)
		{
			int selected_index = combo->wheel_selection_index();
			bool can_select = lines > 0 ?
				(selected_index < (int)combo->count() - 1) :
				(selected_index != 0);
			if (can_select)
			{
				Point shift(0, lines);
				push_event(new ScrollEvent(shift, combo));
				handled = true;
			}
		}

		Edit * edit = dynamic_cast<Edit *>(hovered);
		if (handled == false && edit && dynamic_cast<Combo *>(edit) == 0)
		{
			Coord target_shift = 0;
			if (edit->wheel_scroll_target(lines, target_shift))
			{
				Point shift(0, lines);
				push_event(new ScrollEvent(shift, edit));
				handled = true;
			}
		}

		ancestor = hovered;
		while (ancestor && handled == false)
		{
			ScrollableContent * scrollable = dynamic_cast<ScrollableContent *>(ancestor);
			if (scrollable && scrollable->can_scroll_vertically(lines))
			{
				Point shift(0, lines * 48);
				shift.adapt_scale();
				push_event(new ScrollEvent(shift, scrollable));
				handled = true;
			}
			ancestor = ancestor->parent();
		}

		// Deliver wheel input to explicit custom scroll handlers when no container claimed it.
		if (handled == false && hovered)
		{
			for (uint32_t index = 0; index < m_callbacks.size(); index++)
			{
				Callable* callback = m_callbacks[index];
				if (callback && callback->type() == ScrollEvent::type_id() && callback->widget() == hovered)
				{
					Point shift(0, lines);
					push_event(new ScrollEvent(shift, hovered));
					handled = true;
					break;
				}
			}
		}
	}
}

/** Click on check */
void Notifier::check(bool state, Widget * widget)
{
	if (widget)
	{
		push_event(new CheckEvent(state, widget));
	}
}

/** Slide the slider */
void Notifier::slide(int32_t value, Widget *widget)
{
	if (widget)
	{
		push_event(new SlideEvent(value, widget));
	}
}

/** Click on widget */
void Notifier::click(Coord x, Coord y, Widget * widget, KeyEvent::Modifier modifier)
{
	Point position(x,y);
	Widget * clicked = widget;
	if (clicked == 0)
	{
		clicked = UIManager::desktop()->hovered(position);
	}
	if (clicked)
	{
		push_event(new ClickEvent(position, clicked, modifier));
	}
}

/** Notify desktop with an event */
void Notifier::notify(Event * evt)
{
	if(is_not_marked_destroy(evt))
	{
		// If touch pressed
		if(evt->type() == TouchEvent::type_id())
		{
			TouchEvent * touch_event = dynamic_cast<TouchEvent*>(evt);
			if (touch_event)
			{
				Widget * clicked = notify(*touch_event);
				if (clicked)
				{
					click(touch_event->position().x(), touch_event->position().y(), clicked,
						touch_event->modifier());
				}
			}
		}
		// If key pressed
		else if(evt->type() == KeyEvent::type_id())
		{
			KeyEvent * key_event = dynamic_cast<KeyEvent*>(evt);
			if (key_event)
			{
				notify(*key_event);
			}
		}
		else
		{
			notify(*evt);
		}
	}
}

/** Clean up call back according to widget handle */
void Notifier::clean_up_callback(Widget *widget)
{
	for (uint32_t i = 0; i < m_callbacks.size(); i++)
	{
		Callable * callback = m_callbacks[i];
		if (callback)
		{
			if (callback->widget() == widget)
			{
				delete callback;
				m_callbacks[i] = 0;
			}
		}
	}
}


/** Clean up event according to widget handle */
void Notifier::clean_up_event(Widget *widget)
{
	for (uint32_t i = 0; i < m_events.size(); i++)
	{
		Event * evt = m_events[i];
		if (is_not_used(evt) && is_not_marked_destroy(evt))
		{
			if (evt->widget() == widget)
			{
				delete evt;
				m_events[i] = 0;
			}
		}
	}
}


/** Remove and destroy selected widget */
void Notifier::remove(Widget * widget)
{
	clean_up_callback(widget);
	clean_up_event(widget);
	if (m_hovered == widget)
	{
		m_hovered = 0;
	}
	if (m_clicked == widget)
	{
		m_clicked = 0;
		m_slider_handle_pressed = 0;
	}
	if (m_selected == widget)
	{
		m_selected = 0;
	}
	if (m_touch_capture == widget)
	{
		m_touch_capture = 0;
	}
}

/** Registers method call back 
@param bind callback class */
void Notifier::bind(Callable * bind)
{
	m_callbacks.push_or_reuse(bind);
}

/** Send touch notification */
void Notifier::touch(Coord x, Coord y, TouchEvent::TouchState state, KeyEvent::Modifier modifier)
{
	Point position(x, y);
	push_event(new TouchEvent(position, state, modifier));
}

/** Request a context menu at the specified position. */
void Notifier::context_menu(const Point & position)
{
	push_event(new TouchEvent(position, TouchEvent::TOUCH_CONTEXT_MENU));
}

/** Send key notification */
void Notifier::key(wchar_t key, KeyEvent::KeyState state, KeyEvent::Modifier modifier)
{
	push_event(new KeyEvent(key, state, modifier));
}

/** Indicate if the event is a touch move */
bool Notifier::is_touch_move(Event * evt)
{
	bool result = false;

	if (evt)
	{
		if (evt->type() == TouchEvent::type_id())
		{
			TouchEvent * touch_event = dynamic_cast<TouchEvent*>(evt);
			if (touch_event->state() == TouchEvent::TOUCH_MOVE)
			{
				result = true;
			}
		}
	}
	return result;
}

/** Log event */
void Notifier::log(Event * evt)
{
	if (m_log != LOG_NONE)
	{
 		String str;
		bool display = true;
		evt->to_string(str);
		if (evt->type() == TouchEvent::type_id())
		{
			TouchEvent * touch_event = dynamic_cast<TouchEvent*>(evt);
			if (touch_event->state() == TouchEvent::TOUCH_MOVE)
			{
				static int move_counter = 0;
				if ((move_counter ++) % 4 == 0)
				{
					display = true;
				}
				else
				{
					display = false;
				}
			}
		}

		if (evt->type() == TouchEvent::type_id())
		{
			TouchEvent * touch_event = dynamic_cast<TouchEvent*>(evt);
			if (touch_event->state() == TouchEvent::TOUCH_MOVE)
			{
				if ((m_log & LOG_SCROLL))
				{
					if (m_touch_down == 0)
					{
						display = false;
					}
				}
				else if ((m_log & LOG_MOVE) == 0)
				{
					display = false;
				}
			}
			else
			{
				if ((m_log & LOG_CLICK) == 0)
				{
					display = false;
				}
			}
		}
		if (evt->type() == KeyEvent::type_id())
		{
			if ((m_log & LOG_KEY) == 0)
			{
				display = false;
			}
		}

		if (evt->type() == TouchEvent::type_id() || evt->type() == KeyEvent::type_id())
		{
			if (display)
			{
				bd_printf_debug("\"%s\"\n",str.c_str());
			}
		}
	}
}

/** Adds an event to the list of events that will be processed later */
void Notifier::push_event(Event * evt)
{
	if (evt)
	{
		log(evt);
		// Keep only the newest queued pointer position within the current touch gesture.
		if (m_proof == 0 && is_touch_move(evt))
		{
			for (uint32_t index = m_events.size(); index > 0; index--)
			{
				Event* queued = m_events[(int32_t)index - 1];
				if (queued && queued->type() == TouchEvent::type_id())
				{
					TouchEvent* queued_touch = dynamic_cast<TouchEvent*>(queued);
					if (queued_touch && queued_touch->state() == TouchEvent::TOUCH_MOVE)
					{
						delete queued_touch;
						m_events[(int32_t)index - 1] = evt;
						return;
					}
					// Do not coalesce across the start or end of a gesture.
					break;
				}
			}
		}

		// If a space in events list
		if (m_events.size() < 128)
		{
			// Keep events raised during dispatch after the active cursor.
			if (m_proof != 0)
			{
				m_events.push_back(evt);
			}
			else
			{
				m_events.push_or_reuse(evt);
			}
		}
		// If the space not saturated
		else if (m_events.size() < 256)
		{
			// If the event can be ignored
			if (is_touch_move(evt) == false)
			{
				// Keep events raised during dispatch after the active cursor.
				if (m_proof != 0)
				{
					m_events.push_back(evt);
				}
				else
				{
					m_events.push_or_reuse(evt);
				}
			}
			else
			{
				// List full all new events ignored
				delete evt;
			}
		}
		else
		{
			// List full all new events ignored
			delete evt;
		}
	}
}


/** Dispatch all events stored */
void Notifier::dispatch()
{
	Event * evt;
	m_proof ++;
	for (uint32_t i = 0; i < m_events.size(); i++)
	{
		evt = m_events[i];
		if (evt)
		{
			bool not_used = is_not_used(evt);
			if (not_used)
			{
				m_events[i] = mark_used(m_events[i]);
			}
			m_events[i] = mark_destroy(m_events[i]);
			notify(evt);
			if (not_used)
			{
				m_events[i] = unmark_used(m_events[i]);
			}
		}
	}

	for (uint32_t i = 0; i < m_events.size(); i++)
	{
		Event * evt = m_events[i];
		if (is_marked_destroy(evt) && is_not_used(evt))
		{
			delete (Event*)remove_mark(evt);
			m_events[i] = 0;
		}
	}

	// Trim consumed tail slots: nested dispatch loops never reach clear() and would saturate the queue
	while (m_events.size() > 0 && m_events[(int32_t)m_events.size() - 1] == 0)
	{
		m_events.remove((int32_t)m_events.size() - 1);
	}

	m_proof --;
	if (m_proof == 0)
	{
		m_events.clear();
	}
}

/** Log all events to the output console */
void Notifier::log(Notifier::LogEvent value)
{
	m_log = (Notifier::LogEvent)value;
}

/** Set the snapshot filename when the pause is pressed, the file will be saved */
void Notifier::snapshot(const String & snapshot_name)
{
	if (m_snapshot_current == 0)
	{
		m_snapshot_current = new String;
	}
	if (m_snapshot_name == 0)
	{
		m_snapshot_name = new String;
	}
	*m_snapshot_name = snapshot_name;
	
	m_snapshot_id = 0;
}

/** Open a file containing events, and takes a picture when the Pause key is pressed. */
bool Notifier::start_script(TextStream & script, const String & snapshot_name)
{
	bool result = false;
	if (m_json_script)
	{
		delete m_json_script;
	}
	m_json_script = new Json;
	m_json_index = 0;
	
	try
	{
		m_json_script->unserialize(script);
		result = true;
		
	}
	catch(JsonUnserializeError err)
	{
		bd_printf_release("Error parsing event script at line %d column %d",err.m_line,err.m_column);
	}

	snapshot(snapshot_name);
	return result;
}

/** Indicate script started */
bool Notifier::is_script_started()
{
	return m_json_script != 0 && m_playing_script != 1;
}


const char * Notifier::next_step_script()
{
	const char * result = 0;
	if (m_json_script && m_snapshot_current && m_snapshot_name)
	{
		JsonIterator arr(*m_json_script);
		m_snapshot_current->clear();
		bool take_snapshot = false;

		if (m_json_index < arr.count())
		{
			JsonIterator evt(arr[m_json_index++]);

			// String s = evt.serialize();
			// bd_printf("%s\n",s.c_str()); // BERTHO
			if (evt["type"] == "snapshot")
			{
				snapshot(evt["filename"]);
			}
			else if (evt["type"] == "key")
			{
				wchar_t key_ = evt["key"] | 0;
				KeyEvent::Modifier modifier = KeyEvent::Modifier::MODIFIER_NONE;
				
				if (key_)
				{
					if (evt["modifier"] == "alt")
					{
						modifier = KeyEvent::Modifier::MODIFIER_ALT;
					}
					else if (evt["modifier"] == "ctrl")
					{
						modifier = KeyEvent::Modifier::MODIFIER_CONTROL;
					}
					else if (evt["modifier"] == "shift")
					{
						modifier = KeyEvent::Modifier::MODIFIER_SHIFT;
					}

					String state_str = evt["state"] | "";
					
					if (state_str == "up")
					{
						key(key_, KeyEvent::KeyState::KEY_UP, modifier);
					}
					else if (state_str == "down")
					{
						if (key_ == (wchar_t)ReservedKey::KEY_SNAPSHOT)
						{
							take_snapshot = true;
						}
						key(key_, KeyEvent::KeyState::KEY_DOWN, modifier);
					}
					else
					{
						// Default to "press": both down and up
						if (key_ == (wchar_t)ReservedKey::KEY_SNAPSHOT)
						{
							take_snapshot = true;
						}
						key(key_, KeyEvent::KeyState::KEY_DOWN, modifier);
						key(key_, KeyEvent::KeyState::KEY_UP, modifier);
					}
				}
			}
			else if (evt["type"] == "touch")
			{
				Coord x = evt["x"] | Size::MAX_SIZE;
				Coord y = evt["y"] | Size::MAX_SIZE;

				if (x != Size::MAX_SIZE && y != Size::MAX_SIZE)
				{
					String state_str = evt["state"] | "";
					
					if (state_str == "up")
					{
						touch(x, y, TouchEvent::TouchState::TOUCH_UP);
					}
					else if (state_str == "down")
					{
						touch(x, y, TouchEvent::TouchState::TOUCH_DOWN);
					}
					else if (state_str == "move")
					{
						touch(x, y, TouchEvent::TouchState::TOUCH_MOVE);
					}
					else if (state_str == "context-menu")
					{
						Point position(x, y);
						context_menu(position);
					}
					else if (state_str == "click")
					{
						// Default to "click": generates both down and up
						touch(x, y, TouchEvent::TouchState::TOUCH_DOWN);
						touch(x, y, TouchEvent::TouchState::TOUCH_UP);
					}
				}
			}
			else if (evt["type"] == "focus-on")
			{
				String text = evt["text"] | "";
				Window * window = UIManager::desktop()->front();
				Widget * widget = find_focusable_widget_by_text(window, text);
				if (widget)
				{
					widget->focus_to(widget);
				}
			}
			
			if (take_snapshot)
			{
				m_snapshot_current->print(m_snapshot_name->c_str(), ++m_snapshot_id);
			}
			
			if (m_snapshot_current->size() > 0)
			{
				result = m_snapshot_current->c_str();
			}
		}
		else
		{
			delete m_json_script;
			delete m_snapshot_current;
			m_snapshot_current = 0;
			delete m_snapshot_name;
			m_snapshot_name = 0;
			m_json_script = 0;
			m_json_index = 0;
		}
	}
	return result;
}


/** Plays a file containing events, and takes a picture when the Pause key is pressed. */
void Notifier::play_script_impl(TextStream & script, const String & snapshot_name)
{
	if (start_script(script, snapshot_name))
	{
		const char * snapshot;
		m_playing_script = 1;
		while (m_json_script != 0)
		{
			snapshot = next_step_script();
			UIManager::desktop()->dispatch(snapshot);
		}
		m_playing_script = 0;
	}
}

void Notifier::play_script(TextStream & script, const String & snapshot_name)
{
	play_script_impl(script, snapshot_name);
}

void Notifier::play_script(const String & script, const String & snapshot_name)
{
	String temp(script);
	play_script_impl(temp, snapshot_name);
}

