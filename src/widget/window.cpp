#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
static bool test_shadows_enabled = true;
#endif

Window::Window() : Widget(StyleNames::TYPE_WINDOW,0, sizeof(Window))
{
	m_allocated = false;
	UIManager::desktop()->add(this);

	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	WindowStyle window_style;
	UIManager::styles()->apply(classname(), &window_style);
	m_shadow_color = window_style.shadow_color();
	m_shadow_thickness = (uint8_t)window_style.shadow_thickness();

	bind(this, &Window::on_click_widget);
	bind(this, &Window::on_key_focus);
	bind(this, &Window::on_select_widget);
	m_refocus = true;
}

void* Window::operator new(size_t size)
{
	void* obj = ::operator new(size);
	static_cast<Window*>(obj)->m_allocated = true;
	return obj;
}

Window::~Window()
{
	if (m_popup)
	{
		close_popup_chain();
	}
	if (UIManager::is_initialized())
	{
		UIManager::desktop()->remove(this);
	}
}

/** Copy all styles of the window */
void Window::copy(const Window & window)
{
	*((CommonStyle*)this) = *(CommonStyle*)(&window);
	*((WidgetStyle*)this) = *(WidgetStyle*)(&window);
	m_shadow_color = window.m_shadow_color;
	m_shadow_thickness = window.m_shadow_thickness;
}

/** Set the window shadow color */
void Window::shadow_color(uint32_t color)
{
	if (m_shadow_color != color)
	{
		m_shadow_color = color;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}

// Set the window shadow thickness in pixels
void Window::shadow_thickness(uint32_t thickness)
{
	uint8_t bounded_thickness = (uint8_t)(thickness > 16 ? 16 : thickness);
	if (m_shadow_thickness != bounded_thickness)
	{
		m_shadow_thickness = bounded_thickness;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}

/** Copy all styles of the window */
void Window::copy(const Window * window)
{
	if (window)
	{
		copy(*window);
	}
}

/** Serialize the content of widget into json */
void Window::serialize(JsonIterator& it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	it[StyleNames::WINDOW_SHADOW_COLOR] = m_shadow_color;
	it[StyleNames::WINDOW_SHADOW_THICKNESS] = m_shadow_thickness;
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	Widget::serialize(it);
}

/** Unserialize the content of widget from json */
void Window::unserialize(JsonIterator& it)
{
	CommonStyle::unserialize(it);
	WidgetStyle::unserialize(it);
	m_shadow_color = (uint32_t)(it[StyleNames::WINDOW_SHADOW_COLOR] | (int)m_shadow_color);
	shadow_thickness((uint32_t)(it[StyleNames::WINDOW_SHADOW_THICKNESS] | (int)m_shadow_thickness));
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

StyleCascadeMode Window::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

bool Window::is_allocated()
{
	return m_allocated;
}

/** Return the size of content without marges */
Size Window::content_size()
{
	Size result;

	// If the width defined
	if (m_size.is_width_undefined() == false)
	{
		// Set the width specified
		result.width_q6(m_size.width_q6());
	}
	else
	{
		// Set the width of screen
		result.width(UIManager::renderer()->size().width());
	}

	// If the height defined
	if (m_size.is_height_undefined() == false)
	{
		// Set the height specified
		result.height_q6(m_size.height_q6());
	}
	else
	{
		// Set the height of screen
		result.height(UIManager::renderer()->size().height());
	}

	return result;
}


/** Remove the focus of the widget */
void Window::remove_focus(Widget * widget)
{
	if (m_with_focus == widget)
	{
		focus_next(m_with_focus);
		if (m_with_focus == widget)
		{
			m_with_focus = 0;
			m_refocus = 1;
		}
	}
}


void Window::place()
{
	if (m_refocus)
	{
		m_refocus = 0;
		focus_next(m_with_focus);
	}
	
	Area oldForeclip(m_foreclip);

	// If the position or size not specified
	if (m_position.is_x_undefined() && m_position.is_y_undefined() || 
		m_size.is_width_undefined() && m_size.is_height_undefined())
	{
		// Place into screen area
		Area screen_area;
		screen_area.position().set(0,0);
		screen_area.size().set(UIManager::renderer()->size().width(),UIManager::renderer()->size().height());
		place_in_layout(screen_area, content_size(), margin(), extend(), m_foreclip, align());
	}
	else
	{
		// Set fixed position and size
		m_foreclip.set(m_position,m_size);
	}
	
	Widget::place(m_foreclip, false);

	// If size of window changed
	if (m_foreclip.width() != oldForeclip.width() || m_foreclip.height() != oldForeclip.height())
	{
		if (m_flow_in_children)
		{
			// Force the flow placement
			m_flow_place = 1;
		}
	}
}

bool Window::flow_replacement()
{
	bool result = m_flow_place;
	m_flow_place = 0;
	return result;
}

// Paint the shadow (bottom/right) and the thin outline (top/left) around the window
void Window::paint_shadow(const Region & parent_region)
{
	Size screen_size = UIManager::renderer()->size();
	Coord window_left = m_backclip.x_q6();
	Coord window_top = m_backclip.y_q6();
	Coord window_right = window_left + (Coord)m_backclip.width_q6();
	Coord window_bottom = window_top + (Coord)m_backclip.height_q6();
	bool covers_viewport = window_left <= 0 && window_top <= 0 &&
		window_right >= (Coord)screen_size.width_q6() &&
		window_bottom >= (Coord)screen_size.height_q6();

	bool shadows_enabled = true;
#ifdef _DEBUG
	shadows_enabled = test_shadows_enabled;
#endif
	if (shadows_enabled && m_shadow_color != 0 && m_shadow_thickness > 0 && !covers_viewport)
	{
		// Base shadow opacity curve; the five-point profile preserves the default appearance
		static const uint8_t alpha_curve[] = {32, 25, 18, 12, 6};
		uint32_t layer_count = m_shadow_thickness > 5 ? m_shadow_thickness : 5;

		// Clip to the area around the window, without the window itself and the windows in front
		Area outer(m_backclip);
		outer.move(Point(-1, -1));
		outer.width(m_backclip.width() + m_shadow_thickness + 1);
		outer.height(m_backclip.height() + m_shadow_thickness + 1);
		Region clip(outer);
		clip.subtract(Region(m_backclip));
		clip.subtract(parent_region);
		UIManager::renderer()->region(clip);

		uint32_t color = UIManager::colors()->color(m_shadow_color) & 0x00FFFFFF;
		Point shift;

		// Fill one rectangle given by its Q6 bounds (right and bottom excluded)
		auto fill = [&](Coord left, Coord top, Coord right, Coord bottom, uint32_t layer_color)
		{
			if (right > left && bottom > top)
			{
				Size rect_size;
				rect_size.set_q6((Dim)(right - left), (Dim)(bottom - top));
				Point rect_position;
				rect_position.set_q6(left, top);
				Rect rect(0);
				rect.size(rect_size);
				rect.position(rect_position);
				rect.color(layer_color);
				rect.paint(shift);
			}
		};

		uint32_t outline_color = color | (16u << 24);
		fill(window_left - (1 << 6), window_top - (1 << 6),
			window_right + (1 << 6), window_top, outline_color);
		fill(window_left - (1 << 6), window_top,
			window_left, window_bottom + (1 << 6), outline_color);

		for (uint32_t index = 0; index < layer_count; index++)
		{
			uint32_t alpha_position = (index * 4 * 256) / (layer_count - 1);
			uint32_t alpha_index = alpha_position >> 8;
			uint32_t alpha_fraction = alpha_position & 0xFF;
			uint32_t alpha = alpha_curve[4];
			if (alpha_index < 4)
			{
				uint32_t alpha_drop = alpha_curve[alpha_index] - alpha_curve[alpha_index + 1];
				alpha = alpha_curve[alpha_index] -
					((alpha_drop * alpha_fraction + 128) >> 8);
			}
			// Normalize opacity as layer count grows to keep the cumulative shadow strength stable
			alpha = (alpha * 5 + layer_count / 2) / layer_count;
			uint32_t layer_color = color | (alpha << 24);

			// Paint the right and bottom shadow as one rounded border to avoid overlapping corner fills
			Area shadow_area(m_backclip);
			Dim thickness = (Dim)(((uint64_t)m_shadow_thickness * (index + 1) * (1 << 6)) / layer_count);
			shadow_area.width_q6(shadow_area.width_q6() + thickness);
			shadow_area.height_q6(shadow_area.height_q6() + thickness);
			RectRenderer::paint_border_round_rect(shadow_area, thickness >> 1, thickness, 0,
				(uint8_t)(Borders::RIGHT_BORDER | Borders::BOTTOM_BORDER),
				Color::TRANSPARENT, layer_color);
		}
	}

}

#ifdef _DEBUG
// Enable or disable window shadows globally for tests
void Window::test_shadows(bool enabled)
{
	test_shadows_enabled = enabled;
}
#endif

void Window::paint(const Region & parent_region)
{
	// Paint the shadow around the window
	paint_shadow(parent_region);

	// Create region of window
	Region region(m_backclip);

	// Remove other windows region
	region.subtract(parent_region);

	// If widget visible
	if (region.is_inside(m_backclip.position(), m_backclip.size()) != Overlap::OUT)
	{
		// Register region
		UIManager::renderer()->region(region);

		// Open svg export if it required
		Exporter * exporter = UIManager::exporter();

		// If export svg required
		if(exporter)
		{
			// Open svg group for the current window
			exporter->open_group(m_backclip.position(), m_backclip.size());
		}

		// Show window background
		Point shift;
		Rect rect(0);
			rect.size(m_backclip.size());
			rect.position(m_backclip.position());
			rect.radius_q6(0);
			rect.color(stated_color(m_color));
			rect.paint(shift);

		// Paint widgets children
		Widget::paint(region);

		// If svg export required
		if(exporter)
		{
			// Close svg group for the current window
			exporter->close_group();
		}
	}
}

/** Get the widget hovered */
Widget * Window::hovered(const Region & parent_region, const Point & position)
{
	Widget * result = 0;

	// Create region with window area
	Region region(m_backclip);

	// Remove the other window at foreground from the region
	region.subtract(parent_region);

	// If the touch is in the current window
	if(region.is_inside(position) != Overlap::OUT)
	{
		Widget* child = m_children;
		Widget * hovered = 0;
		Widget * found = 0;

		result = this;

		// Scan all widget children
		while (child)
		{
			found = child->hovered(region, position);
			if (found)
			{
				hovered = found;
			}
			child = child->next();
		}

		// If children hovered
		if(hovered)
		{
			// Select children
			result = hovered;
		}
	}
	return result;
}

/** Places the specified window at the top of its parents canvas stack, above all of its sibling window. */
void Window::back()
{
	UIManager::desktop()->back(this);
}

/** Places the specified window at the bottom of its parents canvas stack, below all of its sibling window.*/
void Window::front()
{
	UIManager::desktop()->front(this);
}

/** Force flow replacement */
void Window::force_flow_replacement()
{
	m_flow_in_children = 1;
	m_flow_place = 1;
}

/** Treat the key to change the focused widget */
void Window::on_key_focus(Widget * widget, const KeyEvent & evt)
{
	if (evt.state() == KeyEvent::KEY_DOWN)
	{
		switch(evt.key())
		{
		case (wchar_t)ReservedKey::KEY_ESCAPE:
			if (m_popup)
			{
				m_popup->close();
			}
			break;
		case (wchar_t)ReservedKey::KEY_TABULATION  :
			if (evt.modifier() & KeyEvent::MODIFIER_SHIFT)
			{
				focus_previous(m_with_focus);
			}
			else
			{
				focus_next(m_with_focus);
			}
			break;
		}
	}
}

/** Treat the click on widget, used to change the focus */
void Window::on_click_widget(Widget * widget, const ClickEvent & evt)
{
	if (m_popup && m_popup->contains(widget) == false)
	{
		bool anchor_clicked = false;
		if (m_popup->m_anchor)
		{
			Widget * current = widget;
			while (current && current != m_popup->m_anchor)
			{
				current = current->parent();
			}
			anchor_clicked = current == m_popup->m_anchor;
		}
		if (anchor_clicked == false)
		{
			bool parent_clicked = false;
			Popup * parent_popup = m_popup->m_parent_popup;
			while (parent_popup && parent_clicked == false)
			{
				parent_clicked = parent_popup->contains(widget);
				parent_popup = parent_popup->m_parent_popup;
			}
			if (parent_clicked)
			{
				m_popup->close();
			}
			else
			{
				close_popup_chain();
			}
		}
	}
	Widget::focus_to(m_with_focus, widget);
}

/** Treat the select widget, used to change the focus */
void Window::on_select_widget(Widget * widget, const SelectEvent & evt)
{
	Widget::focus_to(m_with_focus, widget);
}

/** Set the focus on this widget if it focusable */
void Window::focus_to(Widget * widget)
{
	Widget::focus_to(m_with_focus, widget);
}

// Activate a popup, nesting it when its anchor belongs to an active popup.
void Window::activate_popup(Popup * popup)
{
	if (m_popup && m_popup != popup)
	{
		Popup * parent_popup = m_popup;
		while (parent_popup && popup->m_anchor && parent_popup->contains(popup->m_anchor) == false)
		{
			parent_popup = parent_popup->m_parent_popup;
		}
		if (parent_popup)
		{
			while (m_popup && m_popup != parent_popup)
			{
				m_popup->close();
			}
			popup->m_parent_popup = parent_popup;
		}
		else
		{
			close_popup_chain();
			popup->m_parent_popup = nullptr;
		}
	}
	m_popup = popup;
}

// Deactivate a popup and restore its active parent when one remains open.
void Window::deactivate_popup(Popup * popup, bool scroll_to_focus)
{
	bool in_active_chain = false;
	Popup * current_popup = m_popup;
	while (current_popup && in_active_chain == false)
	{
		in_active_chain = current_popup == popup;
		current_popup = current_popup->m_parent_popup;
	}
	if (in_active_chain)
	{
		while (m_popup && m_popup != popup)
		{
			Popup * active_popup = m_popup;
			active_popup->close_internal(scroll_to_focus);
			if (m_popup == active_popup)
			{
				Popup * parent_popup = active_popup->m_parent_popup;
				active_popup->m_parent_popup = nullptr;
				m_popup = parent_popup && parent_popup->is_open() ? parent_popup : nullptr;
			}
		}
		if (m_popup == popup)
		{
			if (m_with_focus && popup->contains(m_with_focus))
			{
				if (scroll_to_focus && popup->m_anchor &&
					(popup->m_parent_popup == nullptr || popup->m_parent_popup->is_open()))
				{
					focus_to(popup->m_anchor);
				}
				else
				{
					focus_next(m_with_focus, scroll_to_focus);
				}
			}
			Popup * parent_popup = popup->m_parent_popup;
			popup->m_parent_popup = nullptr;
			m_popup = parent_popup && parent_popup->is_open() ? parent_popup : nullptr;
		}
	}
	if (popup->is_open() == false)
	{
		popup->m_parent_popup = nullptr;
	}
}

// Close the active popup and every popup nested beneath its parents.
void Window::close_popup_chain(bool scroll_to_focus)
{
	while (m_popup)
	{
		Popup * active_popup = m_popup;
		Popup * parent_popup = active_popup->m_parent_popup;
		active_popup->m_parent_popup = nullptr;
		active_popup->close_internal(scroll_to_focus);
		if (m_popup == active_popup || m_popup == nullptr)
		{
			m_popup = parent_popup;
		}
	}
}

void Window::close_popup_if_anchor(Widget * widget)
{
	bool anchor_found = false;
	Popup * popup = m_popup;
	while (popup && anchor_found == false)
	{
		Widget * anchor = popup->m_anchor;
		while (anchor && anchor != widget)
		{
			anchor = anchor->parent();
		}
		anchor_found = anchor == widget;
		popup = popup->m_parent_popup;
	}
	if (anchor_found)
	{
		close_popup_chain();
	}
}

void Window::close_popup_for_scroll(Widget * widget)
{
	if (m_popup && m_popup->contains(widget) == false)
	{
		bool parent_contains_widget = false;
		Popup * parent_popup = m_popup->m_parent_popup;
		while (parent_popup && parent_contains_widget == false)
		{
			parent_contains_widget = parent_popup->contains(widget);
			parent_popup = parent_popup->m_parent_popup;
		}
		if (parent_contains_widget)
		{
			m_popup->close_internal(false);
		}
		else
		{
			close_popup_chain(false);
		}
	}
}

