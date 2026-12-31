#include "berialdraw_imp.hpp"

using namespace berialdraw;

namespace
{
	static bool parse_color_value(const String& text, uint32_t current, uint32_t& result)
	{
		uint32_t digit_count = text.size();
		bool valid = digit_count == 6;
		int64_t value = 0;
		char* end = nullptr;
		if (valid)
		{
			char first = text.c_str()[0];
			bool first_is_hex = (first >= '0' && first <= '9') ||
				(first >= 'A' && first <= 'F') || (first >= 'a' && first <= 'f');
			value = strtolong(text.c_str(), &end, 16);
			valid = first_is_hex && end == text.c_str() + digit_count;
		}
		if (valid)
		{
			result = (current & 0xFF000000) | (uint32_t)value;
		}
		return valid;
	}
}

// Create the editable color field and its independent dropdown button.
ColorPicker::ColorPicker(Widget* parent) :
	Edit(parent)
{
	m_classname = StyleNames::TYPE_COLOR_PICKER;
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply(this, (BorderStyle*)this);
	UIManager::styles()->apply(this, (TextStyle*)this);
	UIManager::styles()->apply(this, (EditStyle*)this);
	UIManager::styles()->apply(this, (PaddingStyle*)this);
	bind(this, &ColorPicker::on_key);
	UIManager::styles()->apply_widget_layout(this);
	m_preview = dynamic_cast<Pane*>(search(PREVIEW_ID));
	Widget* child = children();
	while (child && m_button == nullptr)
	{
		m_button = dynamic_cast<Button*>(child->search(BUTTON_ID));
		child = child->next();
	}
	if (m_button)
	{
		m_button->bind(this, &ColorPicker::on_button_click);
	}
	else
	{
		bd_printf_release("ColorPicker: color_picker.sty must define a button with id %u\n",
			(unsigned int)BUTTON_ID);
	}
	max_columns(6);
	max_length(6);
	mask("%06X");
	update_display();
}

// Close and destroy the popup owned by the root window.
ColorPicker::~ColorPicker()
{
	if (m_popup)
	{
		m_popup->close();
		delete m_popup;
		m_popup = nullptr;
		m_selector = nullptr;
	}
}

// Return the selected ARGB color.
uint32_t ColorPicker::color() const
{
	return m_color;
}

// Set the selected ARGB color.
void ColorPicker::color(uint32_t value)
{
	m_color = value;
	update_display();
	if (m_selector)
	{
		m_selector->color(m_color);
	}
}

// Open the selector popup and focus its reusable color-selection surface.
bool ColorPicker::open()
{
	bool result = is_open() || ensure_popup();
	if (result)
	{
		if (!is_open())
		{
			result = m_popup->open(this);
			if (result)
			{
				Window* window = dynamic_cast<Window*>(root());
				if (window)
				{
					window->focus_to(m_selector);
				}
			}
		}
	}
	return result;
}

// Close the popup and restore focus to the color field.
void ColorPicker::close()
{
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

// Return whether the selector popup is visible.
bool ColorPicker::is_open() const
{
	return m_popup && m_popup->is_open();
}

// Serialize the button styles and selected ARGB value.
void ColorPicker::serialize(JsonIterator& it)
{
	Edit::serialize(it);
	it["selected_color"] = (int)m_color;
}

// Restore the edit styles and selected ARGB value.
void ColorPicker::unserialize(JsonIterator& it)
{
	Edit::unserialize(it);
	uint32_t restored = (uint32_t)(int)(it["selected_color"] | (int)m_color);
	color(restored);
}

// Create the popup and reusable selector the first time they are needed.
bool ColorPicker::ensure_popup()
{
	bool result = m_popup && m_selector;
	if (!result)
	{
		Window* window = dynamic_cast<Window*>(root());
		if (window)
		{
			Popup* popup = new Popup(window);
			if (UIManager::styles()->apply_widget_layout(this, popup, StyleNames::WIDGET_POPUP_LAYOUT))
			{
				ColorSelector* selector = dynamic_cast<ColorSelector*>(popup->search(SELECTOR_ID));
				if (selector)
				{
					selector->color(m_color);
					selector->bind(this, &ColorPicker::on_selector_changed);
					m_popup = popup;
					m_selector = selector;
					result = true;
				}
				else
				{
					delete popup;
					bd_printf_release("ColorPicker: popup_layout must define a color selector with id %u\n",
						(unsigned int)SELECTOR_ID);
				}
			}
			else
			{
				delete popup;
				bd_printf_release("ColorPicker: unable to load popup_layout from color_picker.sty\n");
			}
		}
	}
	return result;
}

// Display exactly six RGB digits without tinting the dropdown icon button.
void ColorPicker::update_display()
{
	String hex;
	hex.print("%06X", (unsigned int)(m_color & 0x00FFFFFF));
	text(hex);
	if (m_preview)
	{
		m_preview->color(m_color);
	}
}

// Reserve space for the separate dropdown icon button.
Size ColorPicker::content_size()
{
	Size result = Edit::content_size();
	result.width_q6(result.width_q6() + (BUTTON_WIDTH << 6));
	if (m_preview)
	{
		result.width_q6(result.width_q6() + ((PREVIEW_SIZE + PREVIEW_GAP) << 6));
	}
	return result;
}

// Place the editable text and dropdown icon without overlapping either control.
void ColorPicker::place(const Area& area, bool in_layout)
{
	compute_widget_placement(area, in_layout, m_thickness);
	Dim button_width_q6 = BUTTON_WIDTH << 6;
	if (button_width_q6 > m_contentclip.width_q6())
	{
		button_width_q6 = m_contentclip.width_q6();
	}
	m_contentclip.width_q6(m_contentclip.width_q6() - button_width_q6);
	if (m_preview)
	{
		Dim preview_slot_q6 = (PREVIEW_SIZE + PREVIEW_GAP) << 6;
		if (preview_slot_q6 > m_contentclip.width_q6())
		{
			preview_slot_q6 = m_contentclip.width_q6();
		}
		Dim preview_width_q6 = PREVIEW_SIZE << 6;
		if (preview_width_q6 > preview_slot_q6)
		{
			preview_width_q6 = preview_slot_q6;
		}
		Dim preview_height_q6 = PREVIEW_SIZE << 6;
		if (preview_height_q6 > m_contentclip.height_q6())
		{
			preview_height_q6 = m_contentclip.height_q6();
		}
		if (preview_height_q6 > m_foreclip.height_q6())
		{
			preview_height_q6 = m_foreclip.height_q6();
		}
		Coord preview_x = m_contentclip.x_q6() - m_foreclip.x_q6();
		Coord preview_y = (Coord)((m_foreclip.height_q6() - preview_height_q6) / 2);
		m_preview->position_q6(preview_x, preview_y);
		m_preview->size_q6(preview_width_q6, preview_height_q6);
		m_contentclip.x_q6(m_contentclip.x_q6() + (Coord)preview_slot_q6);
		m_contentclip.width_q6(m_contentclip.width_q6() - preview_slot_q6);
	}
	if (m_contentclip.width_q6() > m_text_size.width_q6())
	{
		m_contentclip.width_q6(m_text_size.width_q6());
	}
	if (m_contentclip.height_q6() > m_text_size.height_q6())
	{
		m_contentclip.height_q6(m_text_size.height_q6());
	}
	Margin margin;
	place_in_layout(m_contentclip, m_text_size, margin, EXTEND_NONE, m_text_foreclip, m_text_align);

	if (m_button)
	{
		Dim actual_button_width = BUTTON_WIDTH << 6;
		if (actual_button_width > m_foreclip.width_q6())
		{
			actual_button_width = m_foreclip.width_q6();
		}
		m_button->position_q6((Coord)(m_foreclip.width_q6() - actual_button_width), 0);
		m_button->size_q6(actual_button_width, m_foreclip.height_q6());
		Widget::place_children(m_foreclip, false);
	}
}

// Route pointer hit testing to the icon button before the editable text area.
Widget* ColorPicker::hovered(const Region& parent_region, const Point& position)
{
	Widget* result = nullptr;
	if (m_button && m_button->hidden() == false)
	{
		Region button_region(parent_region);
		button_region.intersect(m_button->foreclip());
		if (button_region.is_inside(position) != Overlap::OUT)
		{
			result = m_button;
		}
	}
	if (result == nullptr)
	{
		result = Edit::hovered(parent_region, position);
	}
	return result;
}

// Toggle the selector popup from the dedicated dropdown button.
void ColorPicker::on_button_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	if (is_open())
	{
		close();
	}
	else
	{
		if (open())
		{
			Window* window = dynamic_cast<Window*>(root());
			if (window)
			{
				window->focus_to(this);
			}
		}
	}
}

// Update the selected color only after a complete hexadecimal value is entered.
void ColorPicker::on_text_changed(const String& previous_text)
{
	Edit::on_text_changed(previous_text);
	uint32_t parsed = m_color;
	if (parse_color_value(input(), m_color, parsed) && parsed != m_color)
	{
		m_color = parsed;
		if (m_preview)
		{
			m_preview->color(m_color);
		}
		if (m_selector)
		{
			m_selector->color(m_color);
		}
		UIManager::notifier()->push_event(new ColorEvent(m_color, this, false));
	}
}

// Toggle the selector popup with Alt+Down when the picker has keyboard focus.
void ColorPicker::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (focused() && event.state() == KeyEvent::KEY_DOWN &&
		event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		uint32_t parsed = m_color;
		if (parse_color_value(input(), m_color, parsed))
		{
			m_color = parsed;
			update_display();
			UIManager::notifier()->push_event(new ColorEvent(m_color, this, true));
			close();
		}
	}
	else if (focused() && event.state() == KeyEvent::KEY_DOWN &&
		event.key() == (wchar_t)ReservedKey::KEY_DOWN &&
		(event.modifier() & KeyEvent::MODIFIER_ALT) != 0)
	{
		if (is_open())
		{
			close();
		}
		else
		{
			open();
		}
	}
}

// Forward live color previews and close the popup after explicit acceptance.
void ColorPicker::on_selector_changed(Widget* widget, const ColorEvent& event)
{
	(void)widget;
	// Update the picker display without pushing the RGB value back into the selector.
	m_color = event.color();
	update_display();
	UIManager::notifier()->push_event(new ColorEvent(m_color, this, event.selection()));
	if (event.selection())
	{
		close();
	}
}