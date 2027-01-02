#include "berialdraw_imp.hpp"

using namespace berialdraw;

namespace
{
	constexpr uint32_t ROLLER_VISIBLE_ROWS = 3;
}

class berialdraw::RollerWheel : public Widget, public TextStyle, public BorderStyle, public RollerStyle
{
public:
	// Create a dedicated wheel viewport whose row height follows the active font.
	RollerWheel(Popup* parent, Roller* owner) :
		Widget(StyleNames::TYPE_ROLLER, parent, sizeof(RollerWheel)),
		m_owner(owner)
	{
		UIManager::styles()->apply(this, (CommonStyle*)this);
		UIManager::styles()->apply(this, (WidgetStyle*)this);
		UIManager::styles()->apply(this, (TextStyle*)this);
		UIManager::styles()->apply(this, (BorderStyle*)this);
		UIManager::styles()->apply(this, (RollerStyle*)this);
		focusable(true);
		color(Color::TRANSPARENT);
		margin(0);
		padding(0);
		extend(Extend::EXTEND_WIDTH);
		bind(this, &RollerWheel::on_wheel);
		bind(this, &RollerWheel::on_touch);
		bind(this, &RollerWheel::on_key);
	}

	// Copy the options and position the selected option in the center band.
	void options(const Vector<String>& values, int selected_index)
	{
		m_options = values;
		m_offset_q6 = selected_index >= 0 ? (Coord)selected_index * (Coord)m_row_height_q6 : 0;
		for (int index = 0; index < ROLLER_TEXT_SLOTS; index++)
		{
			m_slot_indices[index] = -2;
		}
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}

	// Set the wheel width and derive three row pitches from the active font's vertical bar.
	void viewport_size(Dim width_q6)
	{
		select_font();
		if (m_font.get())
		{
			Dim glyph_height = m_font->char_size(L'|').height_q6();
			if (glyph_height == 0)
			{
				glyph_height = m_font->real_size().height_q6();
			}
			if (glyph_height > 0)
			{
				m_row_height_q6 = glyph_height;
			}
		}
		m_view_height_q6 = m_row_height_q6 * ROLLER_VISIBLE_ROWS;
		size_q6(width_q6, m_view_height_q6 + (2 << 6));
	}

	// Return the visible wheel height in Q6 units.
	Dim view_height_q6() const
	{
		return m_view_height_q6;
	}

	// Center a committed option in the fixed selection band.
	void set_selected_index(int index)
	{
		if (index >= 0 && index < (int)m_options.size())
		{
			m_offset_q6 = (Coord)index * (Coord)m_row_height_q6;
			invalidate_slots();
		}
	}

	// Start a captured pointer gesture, including one that began on the compact field.
	void begin_drag(const Point& position)
	{
		m_owner->cancel_popup_close();
		m_touch_active = true;
		m_touch_start_y = position.y_q6();
		m_scroll_start_y = m_offset_q6;
		m_dragging = false;
	}

	// Continue a captured drag even when the pointer leaves the popup viewport.
	void drag_to(const Point& position)
	{
		if (m_touch_active)
		{
			Coord delta = m_touch_start_y - position.y_q6();
			if (abs(delta) > (3 << 6))
			{
				m_dragging = true;
			}
			if (m_dragging)
			{
				clamp_offset(m_scroll_start_y + delta);
				m_owner->preview_select(centered_index());
			}
		}
	}

	// Commit the nearest value when the pointer is released.
	bool end_drag(bool close_popup)
	{
		bool was_dragging = false;
		if (m_touch_active)
		{
			was_dragging = m_dragging;
			m_touch_active = false;
			m_dragging = false;
			commit(centered_index(), close_popup && !was_dragging);
		}
		return was_dragging;
	}

	// Measure the fixed wheel viewport.
	Size content_size() override
	{
		return m_size;
	}

	// Place the wheel as a single viewport without laying out a scrolling child tree.
	void place(const Area& area, bool in_layout) override
	{
		compute_widget_placement(area, in_layout, thickness_q6());
	}

	// Paint a few moving rows, the fixed inverse-video band, and the clipped selected text.
	void paint(const Region& parent_region) override
	{
		Region viewport(parent_region);
		viewport.intersect(m_backclip);
		if (viewport.is_inside(m_backclip.position(), m_backclip.size()) != Overlap::OUT &&
			m_options.size() > 0)
		{
			select_font();
			if (m_font.get())
			{
				update_visible_slots();
				bool has_focus = focused();
				uint32_t background_color = stated_color(wheel_color(), has_focus ? 1 : 0);
				uint32_t current_border = stated_color(border_color(), has_focus ? 1 : 0);
				uint32_t current_focus = stated_color(focus_color(), has_focus ? 1 : 0);
				UIManager::renderer()->region(viewport);
				RectRenderer::paint_focused_round_rect(m_foreclip, (Borders)borders(),
					background_color, current_border, radius_q6(), thickness_q6(),
					focus_thickness(), focus_gap() << 6, current_focus, has_focus,
					linear_gradient_shared());
				draw_rows(viewport, false);

				Area band = selection_band();
				UIManager::renderer()->region(viewport);
				RectRenderer::paint_focused_round_rect(band, (Borders)borders(),
					stated_color(selected_color(), has_focus ? 1 : 0), current_border,
					radius_q6(), thickness_q6(), 0, 0, current_focus, false);

				Region selected_clip(viewport);
				Region band_clip(band);
				selected_clip.intersect(band_clip);
				UIManager::renderer()->region(selected_clip);
				draw_rows(selected_clip, true);
			}
		}
	}

	// Restore only the widget style bases; this internal widget has no children.
	void serialize(JsonIterator& it) override
	{
		it[StyleNames::WIDGET_TYPE] = m_classname;
		CommonStyle::serialize(it);
		WidgetStyle::serialize(it);
		TextStyle::serialize(it);
		BorderStyle::serialize(it);
		RollerStyle::serialize(it);
	}

	void unserialize(JsonIterator& it) override
	{
		CommonStyle::unserialize(it);
		WidgetStyle::unserialize(it);
		TextStyle::unserialize(it);
		BorderStyle::unserialize(it);
		RollerStyle::unserialize(it);
	}

	StyleCascadeMode style_cascade_mode() const override
	{
		return StyleCascadeMode::NONE;
	}

private:
	static constexpr int ROLLER_TEXT_SLOTS = 4;

	// Invalidate the cached four visible labels after the offset or options change.
	void invalidate_slots()
	{
		for (int index = 0; index < ROLLER_TEXT_SLOTS; index++)
		{
			m_slot_indices[index] = -2;
		}
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}

	// Build the fixed highlight band in viewport coordinates.
	Area selection_band() const
	{
		Area result;
		Coord top = m_contentclip.y_q6() + (Coord)m_contentclip.height_q6() / 2 -
			(Coord)m_row_height_q6 / 2;
		result.position().set_q6(m_contentclip.x_q6(), top);
		result.size().set_q6(m_contentclip.width_q6(), m_row_height_q6);
		return result;
	}

	// Compute each visible option's row from the continuous Q6 wheel offset.
	Area row_area(int slot) const
	{
		Area result;
		int option_index = m_slot_indices[slot];
		Coord center_y = m_contentclip.y_q6() + (Coord)m_contentclip.height_q6() / 2;
		Coord top = center_y - (Coord)m_row_height_q6 / 2 +
			(Coord)option_index * (Coord)m_row_height_q6 - m_offset_q6;
		result.position().set_q6(m_contentclip.x_q6(), top);
		result.size().set_q6(m_contentclip.width_q6(), m_row_height_q6);
		return result;
	}

	// Parse only the four labels visible around the center while the wheel moves.
	void update_visible_slots()
	{
		int first_index = (int)(m_offset_q6 / (Coord)m_row_height_q6) - 1;
		Area text_area = m_contentclip;
		for (int slot = 0; slot < ROLLER_TEXT_SLOTS; slot++)
		{
			int option_index = first_index + slot;
			if (option_index != m_slot_indices[slot])
			{
				m_slot_indices[slot] = option_index;
				if (option_index >= 0 && option_index < (int)m_options.size())
				{
					m_slot_texts[slot] = m_options[option_index];
					m_text_boxes[slot].parse(text_area, *m_font.get(), m_slot_texts[slot],
						UINT32_MAX, UINT32_MAX, UINT32_MAX, Align::CENTER);
				}
				else
				{
					m_slot_texts[slot].clear();
				}
			}
		}
	}

	// Paint the cached row text in normal or focused colors through the active renderer clip.
	void draw_rows(Region& clip, bool selected)
	{
		bool has_focus = focused();
		uint32_t text = selected ?
			stated_color(selected_text_color(), has_focus ? 1 : 0) :
			stated_color(RollerStyle::text_color(), has_focus ? 1 : 0);
		for (int slot = 0; slot < ROLLER_TEXT_SLOTS; slot++)
		{
			int index = m_slot_indices[slot];
			if (index >= 0 && index < (int)m_options.size())
			{
				Area row = row_area(slot);
				Size text_size = m_text_boxes[slot].content_size();
				Point text_position = row.position();
				text_position.y_q6(text_position.y_q6() +
					((Coord)row.height_q6() - (Coord)text_size.height_q6()) / 2);
				UIManager::renderer()->region(clip);
				m_text_boxes[slot].paint(*m_font.get(), m_slot_texts[slot], text_position, row, text);
			}
		}
	}

	// Keep continuous wheel movement inside the available option range.
	void clamp_offset(Coord value)
	{
		Coord maximum = m_options.size() > 0 ?
			(Coord)(m_options.size() - 1) * (Coord)m_row_height_q6 : 0;
		if (value < 0)
		{
			value = 0;
		}
		if (value > maximum)
		{
			value = maximum;
		}
		m_offset_q6 = value;
		invalidate_slots();
	}

	// Round a viewport point to the nearest option row.
	int index_at(const Point& position) const
	{
		int index = -1;
		if (m_options.size() > 0)
		{
			Coord center_y = m_contentclip.y_q6() + (Coord)m_contentclip.height_q6() / 2;
			Coord relative = m_offset_q6 + position.y_q6() - center_y;
			index = (relative + (Coord)m_row_height_q6 / 2) / (Coord)m_row_height_q6;
			if (index < 0)
			{
				index = 0;
			}
			if (index >= (int)m_options.size())
			{
				index = (int)m_options.size() - 1;
			}
		}
		return index;
	}

	// Return the nearest value under the center band.
	int centered_index() const
	{
		Point center;
		center.set_q6(m_contentclip.x_q6() + (Coord)m_contentclip.width_q6() / 2,
			m_contentclip.y_q6() + (Coord)m_contentclip.height_q6() / 2);
		return index_at(center);
	}

	// Commit a value and snap the continuously moved rows into place.
	void commit(int index, bool close_popup)
	{
		if (index >= 0 && index < (int)m_options.size())
		{
			m_offset_q6 = (Coord)index * (Coord)m_row_height_q6;
			invalidate_slots();
			m_owner->select(index);
			if (close_popup)
			{
				m_owner->close();
			}
		}
	}

	// Drag continuously, then select the nearest row when the pointer is released.
	void on_touch(Widget* widget, const TouchEvent& event)
	{
		if (event.state() == TouchEvent::TOUCH_DOWN)
		{
			begin_drag(event.position());
			UIManager::notifier()->capture_touch(widget);
		}
		else if (event.state() == TouchEvent::TOUCH_MOVE && m_touch_active)
		{
			drag_to(event.position());
		}
		else if (event.state() == TouchEvent::TOUCH_MOVE && m_owner->point_inside_popup(event.position()))
		{
			m_owner->cancel_popup_close();
		}
		else if (event.state() == TouchEvent::TOUCH_UP && m_touch_active)
		{
			UIManager::notifier()->release_touch(widget);
			drag_to(event.position());
			if (!m_dragging)
			{
				m_touch_active = false;
				m_dragging = false;
				commit(index_at(event.position()), true);
			}
			else
			{
				end_drag(false);
				if (!m_owner->point_inside_popup(event.position()))
				{
					m_owner->schedule_popup_close();
				}
			}
		}
	}

	// Move the wheel by one option for each mouse-wheel event.
	void on_wheel(Widget* widget, const ScrollEvent& event)
	{
		(void)widget;
		if (event.shift().y() != 0 && m_options.size() > 0)
		{
			m_owner->cancel_popup_close();
			int direction = event.shift().y() > 0 ? 1 : -1;
			int index = centered_index() + direction;
			if (index < 0)
			{
				index = 0;
			}
			if (index >= (int)m_options.size())
			{
				index = (int)m_options.size() - 1;
			}
			commit(index, false);
		}
	}

	// Support keyboard navigation and confirmation while the popup is open.
	void on_key(Widget* widget, const KeyEvent& event)
	{
		(void)widget;
		if (event.state() == KeyEvent::KEY_DOWN)
		{
			m_owner->cancel_popup_close();
			int index = centered_index();
			if (event.key() == (wchar_t)ReservedKey::KEY_UP && index > 0)
			{
				commit(index - 1, false);
			}
			else if (event.key() == (wchar_t)ReservedKey::KEY_DOWN && index + 1 < (int)m_options.size())
			{
				commit(index + 1, false);
			}
			else if (event.key() == (wchar_t)ReservedKey::KEY_ENTER)
			{
				m_owner->close();
			}
			else if (event.key() == (wchar_t)ReservedKey::KEY_ESCAPE)
			{
				m_owner->close();
			}
		}
	}

	Vector<String> m_options;
	String m_slot_texts[ROLLER_TEXT_SLOTS];
	TextBox m_text_boxes[ROLLER_TEXT_SLOTS];
	int m_slot_indices[ROLLER_TEXT_SLOTS] = {-2, -2, -2, -2};
	Roller* m_owner = nullptr;
	Coord m_offset_q6 = 0;
	Dim m_row_height_q6 = 28 << 6;
	Dim m_view_height_q6 = (28 * ROLLER_VISIBLE_ROWS) << 6;
	Coord m_touch_start_y = 0;
	Coord m_scroll_start_y = 0;
	bool m_touch_active = false;
	bool m_dragging = false;
};

// Create the compact value field and its styled button.
Roller::Roller(Widget* parent) :
	Widget(StyleNames::TYPE_ROLLER, parent, sizeof(Roller))
{
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply(this, (BorderStyle*)this);
	UIManager::styles()->apply(this, (RollerStyle*)this);
	UIManager::styles()->apply_widget_layout(this);
	bind(this, &Roller::on_key);
	bind(this, &Roller::on_touch);
	ensure_value_button();
	bind(this, &Roller::on_button_click);
}

// Find the layout button or create a default field when the layout has none.
void Roller::ensure_value_button()
{
	Widget* child = children();
	while (child && m_value_button == nullptr)
	{
		m_value_button = dynamic_cast<Button*>(child->search(BUTTON_ID));
		child = child->next();
	}
	if (m_value_button == nullptr)
	{
		child = children();
		while (child && m_value_button == nullptr)
		{
			m_value_button = dynamic_cast<Button*>(child);
			child = child->next();
		}
	}
	if (m_value_button)
	{
		m_value_button->bind(this, &Roller::on_button_click);
		m_value_button->bind(this, &Roller::on_touch);
	}
	else
	{
		m_value_button = new Button(this);
		m_value_button->extend(Extend::EXTEND_ALL);
		m_value_button->focusable(false);
		m_value_button->bind(this, &Roller::on_button_click);
		m_value_button->bind(this, &Roller::on_touch);
	}
}

// Close and destroy the transient popup owned by this roller.
Roller::~Roller()
{
	cancel_popup_close();
	if (m_popup)
	{
		m_popup->close();
		delete m_popup;
		m_popup = nullptr;
		m_wheel = nullptr;
	}
}

// Open the anchored wheel popup and focus its scrolling content.
bool Roller::open()
{
	cancel_popup_close();
	bool result = is_open();
	if (result == false && m_options.size() > 0)
	{
		Window* window = dynamic_cast<Window*>(root());
		if (window)
		{
			if (m_popup == nullptr)
			{
				m_popup = new Popup(window);
				m_wheel = new RollerWheel(m_popup, this);
				m_popup_close_timer = new Timer(m_popup);
				m_popup_close_timer->recurring(false);
				m_popup_close_timer->bind(this, &Roller::on_popup_close_timer);
			}
			if (m_popup && m_wheel)
			{
				m_wheel->options(m_options, m_selected_index);
				m_wheel->viewport_size(m_foreclip.width_q6());
				Size minimum_size;
				minimum_size.set_q6(m_foreclip.width_q6(), 0);
				m_popup->min_size(minimum_size);
				Size maximum_size = m_popup->max_size();
				uint32_t view_height = (m_wheel->view_height_q6() + 63) >> 6;
				maximum_size.height(view_height + 4);
				m_popup->max_size(maximum_size);
				Point popup_position;
				Coord popup_top = m_foreclip.y_q6() + (Coord)m_foreclip.height_q6() / 2 -
					(Coord)m_wheel->view_height_q6() / 2;
				popup_position.set_q6(m_foreclip.x_q6(), popup_top);
				result = m_popup->open_at(popup_position);
				if (result)
				{
					m_wheel->set_selected_index(m_selected_index);
					window->focus_to(m_wheel);
				}
			}
		}
	}
	return result;
}

// Close the wheel popup and restore focus to the compact field.
void Roller::close()
{
	cancel_popup_close();
	if (m_popup && m_popup->is_open())
	{
		Window* window = dynamic_cast<Window*>(root());
		if (window)
		{
			window->focus_to(this);
		}
		m_popup->close();
	}
}

// Return whether the wheel popup is currently open.
bool Roller::is_open() const
{
	return m_popup && m_popup->is_open();
}

// Append an option to the end of the wheel.
void Roller::append(const String& text)
{
	insert((int)m_options.size(), text);
}

// Insert an option and preserve the selected value when its index shifts.
void Roller::insert(int index, const String& text)
{
	int count = (int)m_options.size();
	int normalized = index;
	if (index == UNDEFINED_INDEX)
	{
		normalized = count;
	}
	else if (index < 0)
	{
		normalized = count + index + 1;
		if (normalized < 0)
		{
			normalized = 0;
		}
	}
	if (normalized > count)
	{
		normalized = count;
	}
	int previous_index = m_selected_index;
	m_options.insert(normalized, text);
	if (m_selected_index < 0)
	{
		m_selected_index = 0;
	}
	else if (normalized <= m_selected_index)
	{
		m_selected_index++;
	}
	set_button_text();
	rebuild_wheel();
	notify_selection_changed(previous_index);
}

// Remove an option and select a nearby value if the current one is removed.
void Roller::remove(int index)
{
	int count = (int)m_options.size();
	int normalized = index < 0 ? count + index : index;
	if (normalized >= 0 && normalized < count)
	{
		int previous_index = m_selected_index;
		m_options.remove(normalized);
		if (m_options.size() == 0)
		{
			m_selected_index = -1;
			close();
		}
		else if (normalized < m_selected_index)
		{
			m_selected_index--;
		}
		else if (normalized == m_selected_index && m_selected_index >= (int)m_options.size())
		{
			m_selected_index = (int)m_options.size() - 1;
		}
		set_button_text();
		rebuild_wheel();
		notify_selection_changed(previous_index);
	}
}

// Remove every option and clear the displayed selection.
void Roller::clear()
{
	int previous_index = m_selected_index;
	m_options.clear();
	m_selected_index = -1;
	close();
	set_button_text();
	rebuild_wheel();
	notify_selection_changed(previous_index);
}

// Return the number of available options.
size_t Roller::count() const
{
	return m_options.size();
}

// Return an option by index, or an empty string when the index is invalid.
const String& Roller::at(int index) const
{
	const String* result = &String::empty;
	int normalized = index < 0 ? (int)m_options.size() + index : index;
	if (normalized >= 0 && normalized < (int)m_options.size())
	{
		result = &m_options[normalized];
	}
	return *result;
}

// Return the selected option index.
int Roller::selected_index() const
{
	return m_selected_index;
}

// Select an option and notify listeners when the selection changes.
void Roller::select(int index)
{
	if (index >= 0 && index < (int)m_options.size() && index != m_selected_index)
	{
		int previous_index = m_selected_index;
		m_selected_index = index;
		set_button_text();
		if (m_wheel)
		{
			m_wheel->set_selected_index(index);
		}
		notify_selection_changed(previous_index);
	}
}

// Update the displayed value during a drag without snapping the continuous wheel offset.
void Roller::preview_select(int index)
{
	if (index >= 0 && index < (int)m_options.size() && index != m_selected_index)
	{
		int previous_index = m_selected_index;
		m_selected_index = index;
		set_button_text();
		notify_selection_changed(previous_index);
	}
}

// Return the displayed selected option text.
const String& Roller::value() const
{
	const String& result = m_selected_index >= 0 && m_selected_index < (int)m_options.size() ?
		m_options[m_selected_index] : String::empty;
	return result;
}

// Select the first option matching the specified text.
bool Roller::value(const String& text)
{
	bool result = false;
	for (uint32_t index = 0; index < m_options.size(); index++)
	{
		if (m_options[index] == text)
		{
			select((int)index);
			result = true;
			break;
		}
	}
	return result;
}

// Serialize the roller's widget styles and child field.
void Roller::serialize(JsonIterator& it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	BorderStyle::serialize(it);
	RollerStyle::serialize(it);
	Widget::serialize(it);
}

// Restore the roller's widget styles and refresh its visible value.
void Roller::unserialize(JsonIterator& it)
{
	CommonStyle::unserialize(it);
	WidgetStyle::unserialize(it);
	BorderStyle::unserialize(it);
	RollerStyle::unserialize(it);
	set_button_text();
	rebuild_wheel();
}

// Prevent style cascading through the internal value button.
StyleCascadeMode Roller::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

// Compute the Roller anchor geometry and place its compact value button.
void Roller::place(const Area& area, bool in_layout)
{
	compute_widget_placement(area, in_layout, 0);
	Widget::place_children(m_contentclip, in_layout);
}

// Draw a visible keyboard focus ring around the compact field after its button is painted.
void Roller::paint(const Region& parent_region)
{
	Widget::paint(parent_region);
	if (focused() && focus_thickness() > 0)
	{
		Region focus_region(parent_region);
		UIManager::renderer()->region(focus_region);
		RectRenderer::paint_focus(m_foreclip, (Borders)borders(), radius_q6(), thickness_q6(),
			focus_thickness(), focus_gap() << 6, stated_color(focus_color(), true));
	}
}

// Emit a SelectionEvent when the selected option index changes.
void Roller::notify_selection_changed(int previous_index)
{
	if (previous_index != m_selected_index)
	{
		Vector<int32_t> previous_indices;
		Vector<int32_t> indices;
		if (previous_index >= 0)
		{
			previous_indices.push_back(previous_index);
		}
		if (m_selected_index >= 0)
		{
			indices.push_back(m_selected_index);
		}
		UIManager::notifier()->push_event(new SelectionEvent(previous_indices, indices, this));
	}
}

// Refresh the popup's option rows when the option collection changes.
void Roller::rebuild_wheel()
{
	if (m_wheel)
	{
		m_wheel->options(m_options, m_selected_index);
	}
}

// Synchronize the compact field with the selected option.
void Roller::set_button_text()
{
	if (m_value_button)
	{
		m_value_button->text(value());
	}
}

// Navigate the selection while the compact field has focus.
void Roller::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (m_focused && event.state() == KeyEvent::KEY_DOWN)
	{
		if (event.key() == (wchar_t)ReservedKey::KEY_UP)
		{
			select(m_selected_index > 0 ? m_selected_index - 1 : 0);
		}
		else if (event.key() == (wchar_t)ReservedKey::KEY_DOWN)
		{
			select(m_selected_index < (int)m_options.size() - 1 ? m_selected_index + 1 : m_selected_index);
		}
		else if (event.key() == (wchar_t)ReservedKey::KEY_ENTER)
		{
			open();
		}
	}
}

// Toggle the selection wheel from the compact field button.
void Roller::on_button_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	cancel_popup_close();
	if (is_open())
	{
		close();
	}
	else
	{
		open();
	}
}

// Open the wheel immediately on pointer down and route the whole gesture to it.
void Roller::on_touch(Widget* widget, const TouchEvent& event)
{
	if (event.state() == TouchEvent::TOUCH_DOWN)
	{
		cancel_popup_close();
		m_touch_opened_popup = false;
		if (!is_open() && open())
		{
			m_touch_opened_popup = true;
			UIManager::notifier()->capture_touch(widget);
			m_wheel->begin_drag(event.position());
		}
	}
	else if (event.state() == TouchEvent::TOUCH_MOVE && m_touch_opened_popup)
	{
		m_wheel->drag_to(event.position());
	}
	else if (event.state() == TouchEvent::TOUCH_UP && m_touch_opened_popup)
	{
		UIManager::notifier()->release_touch(widget);
		m_wheel->drag_to(event.position());
		bool was_dragging = m_wheel->end_drag(false);
		if (was_dragging && !point_inside_popup(event.position()))
		{
			schedule_popup_close();
		}
		m_touch_opened_popup = false;
	}
}

// Schedule the configured close delay after a drag ends outside the popup.
void Roller::schedule_popup_close()
{
	if (m_popup && m_popup->is_open())
	{
		uint32_t delay = popup_close_delay();
		if (delay == 0)
		{
			close();
		}
		else if (m_popup_close_timer)
		{
			m_popup_close_pending = true;
			m_popup_close_timer->interval(delay);
			m_popup_close_timer->start();
		}
	}
}

// Cancel a pending delayed popup close when the pointer returns or the user interacts.
void Roller::cancel_popup_close()
{
	m_popup_close_pending = false;
	if (m_popup_close_timer && m_popup_close_timer->is_running())
	{
		m_popup_close_timer->stop();
	}
}

// Return whether a Q6 pointer position lies inside the popup's visible rectangle.
bool Roller::point_inside_popup(const Point& position) const
{
	bool result = false;
	if (m_popup && m_popup->is_open())
	{
		const Area& area = m_popup->foreclip();
		int64_t right = (int64_t)area.x_q6() + area.width_q6();
		int64_t bottom = (int64_t)area.y_q6() + area.height_q6();
		result = position.x_q6() >= area.x_q6() && position.x_q6() < right &&
			position.y_q6() >= area.y_q6() && position.y_q6() < bottom;
	}
	return result;
}

// Close the popup when its outside-release timer expires.
void Roller::on_popup_close_timer(Widget* widget, const TimerEvent& event)
{
	(void)widget;
	(void)event;
	if (m_popup_close_pending)
	{
		m_popup_close_pending = false;
		close();
	}
}

