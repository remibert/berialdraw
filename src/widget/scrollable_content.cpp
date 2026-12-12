#include "berialdraw_imp.hpp"

using namespace berialdraw;

ScrollableContent::ScrollableContent(const char * classname, Widget * parent, size_t size_of_widget):
	Widget(classname, parent, size_of_widget)
{
	UIManager::styles()->apply(this, (CommonStyle    *)this);
	UIManager::styles()->apply(this, (WidgetStyle    *)this);
	UIManager::styles()->apply(this, (ScrollViewStyle*)this);
	UIManager::styles()->apply(this, (ScrollbarStyle *)this);
	UIManager::styles()->apply(this, (BorderStyle    *)this);
	bind(this, &ScrollableContent::on_scroll);
}

ScrollableContent::~ScrollableContent()
{
}

/** Copy all styles of the scrollable content */
void ScrollableContent::copy(const ScrollableContent& scroll_content)
{
	*((CommonStyle    *)this) = *(CommonStyle    *)(&scroll_content);
	*((WidgetStyle    *)this) = *(WidgetStyle    *)(&scroll_content);
	*((ScrollViewStyle*)this) = *(ScrollViewStyle*)(&scroll_content);
	*((ScrollbarStyle *)this) = *(ScrollbarStyle *)(&scroll_content);
	*((BorderStyle    *)this) = *(BorderStyle    *)(&scroll_content);
}

/** Copy all styles of the scrollable content */
void ScrollableContent::copy(const ScrollableContent* scroll_content)
{
	if (scroll_content)
	{
		copy(*scroll_content);
	}
}

/** Serialize the content of widget into json */
void ScrollableContent::serialize(JsonIterator& it)
{
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	ScrollViewStyle::serialize(it);
	ScrollbarStyle::serialize(it);
	BorderStyle::serialize(it);
}

/** Unserialize the content of widget from json */
void ScrollableContent::unserialize(JsonIterator& it)
{
	CommonStyle::unserialize(it);
	WidgetStyle::unserialize(it);
	ScrollViewStyle::unserialize(it);
	ScrollbarStyle::unserialize(it);
	BorderStyle::unserialize(it);
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

/** Call back on scroll */
void ScrollableContent::on_scroll(Widget * widget, const ScrollEvent & evt)
{
	Window * window = dynamic_cast<Window*>(root());
	if (window)
	{
		window->close_popup_for_scroll(widget);
	}
	m_scroll_position.move(evt.shift());
	UIManager::invalidator()->dirty(this,Invalidator::GEOMETRY);
}

/** Compute the scroll area — only direct children with explicit positions */
void ScrollableContent::space_occupied(Point & min_position, Point & max_position)
{
	// Only consider direct children with explicit absolute positions.
	// Do not recurse: sub-widget positions are relative to their own parent, not this scroll area.
	Widget* child = m_children;
	while (child)
	{
		Point pos = child->position();
		if (!pos.is_x_undefined() || !pos.is_y_undefined())
		{
			Size marged = child->content_size();
			one_space_occupied(min_position, max_position, pos, marged);
		}
		child = child->next();
	}
}

Coord ScrollableContent::calc_shift_focus(Coord widget_position, Dim widget_size, Coord viewport_position, Dim viewport_size)
{
	Coord result = 0;

	// shift to center widget in view
	Coord shift = ((Coord)viewport_size - (Coord)widget_size) / 2;

	// If shift is greater than the widget
	if (shift > (Coord)widget_size)
	{
		shift = widget_size;
	}
	
	// If the focused widget after view port
	if ((widget_position + (Coord)widget_size) > (viewport_position + (Coord)viewport_size))
	{
		result -= (viewport_position + (Coord)viewport_size) - (widget_position + (Coord)widget_size) -  shift;
	}
	// If the focused widget is before view port
	else if (widget_position < viewport_position)
	{
		result -= viewport_position - widget_position + shift;
	}
	return result;
}

Coord ScrollableContent::compute_scroll(Coord & scroll_position, Coord & m_scroll_position, Dim scroll_size, Dim area, Align align)
{
	Coord result = 0;

	// If the view is smaller than the content size
	if (area <= scroll_size)
	{
		Coord delta = (Coord)(scroll_size - area);

		// If the scroll is before the content
		if (scroll_position < 0)
		{
			result = scroll_position;
			scroll_position = 0;
			m_scroll_position = 0;
		}
		// If the scroll is after the content
		else if (scroll_position > delta)
		{
			result = scroll_position-delta;
			scroll_position = delta;
			m_scroll_position = delta;
		}
		scroll_position = -scroll_position;
	}
	// If the view is greater than the content size
	else
	{
		Coord delta = (Coord)(area - scroll_size);
		
		// If the scrolled content must be aligned to the left
		if ((align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_LEFT)
		{
			result = scroll_position;
			scroll_position = 0;
			m_scroll_position = 0;
		}
		// If the scrolled content must be aligned to the right
		else if ((align & Align::ALIGN_HORIZONTAL) == Align::ALIGN_RIGHT)
		{
			result = scroll_position-delta;
			scroll_position = delta;
			m_scroll_position = delta;
		}
		// the scrolled content is centered
		else
		{
			result = scroll_position-(delta/2);
			scroll_position = delta/2;
			m_scroll_position = delta/2;
		}
	}
	return result;
}

// Compute content dimensions per axis, respecting explicit scroll_size settings
void ScrollableContent::compute_content_dimensions(const Area & viewport, Size & scroll_size, Area & fixed_area)
{
	bool auto_width  = m_scroll_size.is_width_undefined();
	bool auto_height = m_scroll_size.is_height_undefined();

	// Only compute layout and absolute positions if at least one axis is auto
	if (auto_width || auto_height)
	{
		// Layout children size (containers like Grid/Column report their total size)
		Size children_size = Widget::children_marged_size();

		// Bounding box of absolutely positioned direct children only
		scroll_area(fixed_area);

		// Width axis
		if (auto_width)
		{
			Dim width = children_size.width_q6();

			// Expand to fit absolutely positioned widgets
			if (fixed_area.width_q6() > width)
			{
				width = fixed_area.width_q6();
			}

			// Vertical-only scroll: constrain width to viewport
			if (m_scroll_direction == SCROLL_VERTICAL)
			{
				width = viewport.size().width_q6();
			}
			m_content_size.width_q6(width);
		}
		else
		{
			m_content_size.width_q6(m_scroll_size.width_q6());
		}

		// Height axis
		if (auto_height)
		{
			Dim height = children_size.height_q6();

			// Expand to fit absolutely positioned widgets
			if (fixed_area.height_q6() > height)
			{
				height = fixed_area.height_q6();
			}

			// Horizontal-only scroll: constrain height to viewport
			if (m_scroll_direction == SCROLL_HORIZONTAL)
			{
				height = viewport.size().height_q6();
			}
			m_content_size.height_q6(height);
		}
		else
		{
			m_content_size.height_q6(m_scroll_size.height_q6());
		}
	}
	else
	{
		// Both axes explicitly defined by user
		m_content_size = m_scroll_size;
	}

	scroll_size = m_content_size;
}

Point ScrollableContent::compute_scroll_view(const Area & area, Point & scroll_position, Size & scroll_size)
{
	Point result;
	Area fixed_area;

	// Compute content size per axis independently
	compute_content_dimensions(area, scroll_size, fixed_area);

	// Clamp scroll position within valid range
	Coord scroll_position_x   = scroll_position.x();
	Coord scroll_position_y   = scroll_position.y();
	Coord m_scroll_position_x = m_scroll_position.x();
	Coord m_scroll_position_y = m_scroll_position.y();
	Coord result_x;
	Coord result_y;
	result_x = compute_scroll(scroll_position_x, m_scroll_position_x, scroll_size.width(),  area.width(),  m_align);
	result_y = compute_scroll(scroll_position_y, m_scroll_position_y, scroll_size.height(), area.height(), (m_align>>2));
	result.set(result_x, result_y);

	// Adjust origin for absolutely positioned content offset
	scroll_position_x -= fixed_area.position().x();
	scroll_position_y -= fixed_area.position().y();

	scroll_position.set(scroll_position_x, scroll_position_y);
	m_scroll_position.set(m_scroll_position_x, m_scroll_position_y);

	return result;
}

void ScrollableContent::place(const Area & area, bool in_layout)
{
	// Place the viewport
	compute_widget_placement(area, in_layout, m_thickness);
	Dim top_inset = scroll_viewport_inset_top_q6();
	if (top_inset > 0 && top_inset < m_contentclip.size().height_q6())
	{
		m_contentclip.position().move_q6(0, top_inset);
		m_contentclip.size().decrease_q6(0, top_inset);
	}
	
	// Save the viewport
	Area backclip = m_backclip;
	Area foreclip = m_foreclip;

	// Remove padding
	Size scroll_size(m_scroll_size);
	Point scroll_position(m_scroll_position);

	// Compute the scroll position and size
	Point scroll_out = compute_scroll_view(m_contentclip, scroll_position, scroll_size);

	if (scroll_out.x() | scroll_out.y())
	{
		if (m_parent)
		{
			UIManager::notifier()->scroll(scroll_out.x(), scroll_out.y(), m_parent->scrollable_content());
		}
	}

	// Move to the screen position
	scroll_position.move(m_contentclip.position());

	// Set the scroll area to calculate the position of all widgets in the scrolled content
	Area scroll_area(scroll_position, scroll_size);

	// Place children in scrolled area
	place_scroll_children(scroll_area);

	// Recompute content size after flow layouts have placed their children.
	Size updated_scroll_size(m_scroll_size);
	Area updated_fixed_area;
	compute_content_dimensions(m_contentclip, updated_scroll_size, updated_fixed_area);
	if (updated_scroll_size.width_q6() != scroll_size.width_q6() ||
		updated_scroll_size.height_q6() != scroll_size.height_q6())
	{
		Point updated_scroll_position(m_scroll_position);
		Point updated_scroll_out = compute_scroll_view(m_contentclip, updated_scroll_position, updated_scroll_size);
		if (updated_scroll_out.x() | updated_scroll_out.y())
		{
			if (m_parent)
			{
				UIManager::notifier()->scroll(updated_scroll_out.x(), updated_scroll_out.y(), m_parent->scrollable_content());
			}
		}

		updated_scroll_position.move(m_contentclip.position());
		Area updated_scroll_area(updated_scroll_position, updated_scroll_size);
		place_scroll_children(updated_scroll_area);
	}

	// Restore viewport
	m_backclip = backclip;
	m_foreclip = foreclip;
}

// Place all children in the scrollable content area
void ScrollableContent::place_scroll_children(const Area& area)
{
	Widget::place(area, false);
}

// Paint all children in the scrollable content area
void ScrollableContent::paint_scroll_children(const Region& region)
{
	Widget::paint(region);
}

/** Paint on screen memory the content of this widget */
void ScrollableContent::paint(const Region & parent_region)
{
	Region back_region(parent_region);
	back_region.intersect(m_backclip);

	// If widget visible
	if (back_region.is_inside(m_backclip.position(), m_backclip.size()) != Overlap::OUT)
	{
		Exporter * exporter = UIManager::exporter();

		if (exporter)
		{
			exporter->open_group(m_backclip.position(), m_backclip.size());
		}

		// Paint background and border
		{

			UIManager::renderer()->region(back_region);

			// Paint background and border
			paint_background(m_foreclip, *(CommonStyle*)this, *(BorderStyle*)this);
		}

		back_region.intersect(m_contentclip);
	
		// Paint scroll content
		{
			Region scroll_region(back_region);
			scroll_region.intersect(m_contentclip);

			// Build rounded-corner clip mask so child widgets don't bleed into the corners
			ClipMask clip_mask;
			if (m_radius > 0)
			{
				Area border_area(m_contentclip);
				RectRenderer::build_clip_mask_rounded_rect(border_area, m_radius, m_thickness, 0, m_borders, clip_mask);
				if (!clip_mask.is_empty())
				{
					scroll_region.set_clip_mask(&clip_mask);
				}
			}

			UIManager::renderer()->region(scroll_region);
			paint_content_overlay(scroll_region);
			UIManager::renderer()->region(scroll_region);
			paint_scroll_children(scroll_region);
		}

		// Paint scroll bar
		{
			Region scrollbar_region(parent_region);
			scrollbar_region.intersect(m_foreclip);
			UIManager::renderer()->region(scrollbar_region);

			// Paint scrollbar indicator if visible
			paint_scrollbar();
		}

		if (exporter)
		{
			exporter->close_group();
		}
	}
}

/** Get scroll size */
const Size & ScrollableContent::scroll_size() const
{
	if (m_scroll_size.is_width_undefined() && m_scroll_size.is_height_undefined())
	{
		return m_content_size;
	}
	else
	{
		return m_scroll_size;
	}
}

/** Set scroll size */
void ScrollableContent::scroll_size(const Size & size)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_scroll_size = size;
}

/** Set the scroll size with width and height in pixels */
void ScrollableContent::scroll_size(Dim w, Dim h)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_scroll_size.set(w,h);
}

/** Set scroll position */
void ScrollableContent::scroll_position(const Point & position)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_scroll_position = position;
}

/** Set the scroll position with x and y in pixels */
void ScrollableContent::scroll_position(Coord x, Coord y)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_scroll_position.set(x,y);
}

/** Get scroll position */
const Point & ScrollableContent::scroll_position() const
{
	return m_scroll_position;
}

/** Check whether a vertical wheel step can move the content in the specified direction */
bool ScrollableContent::can_scroll_vertically(Coord direction) const
{
	bool result = false;
	if (direction != 0 &&
		(scroll_direction() == ScrollDirection::SCROLL_VERTICAL || scroll_direction() == ScrollDirection::SCROLL_ALL_DIRECTIONS))
	{
		int64_t max_scroll = (int64_t)m_content_size.height_q6() - (int64_t)m_contentclip.size().height_q6();
		int64_t scroll_position = (int64_t)m_scroll_position.y_q6();
		if (max_scroll > 0 && ((direction > 0 && scroll_position < max_scroll) ||
			(direction < 0 && scroll_position > 0)))
		{
			result = true;
		}
	}
	return result;
}

/** Return the size of content without marges */
Size ScrollableContent::content_size()
{
	Size result = Widget::children_marged_size();
	if (!m_size.is_width_undefined())
	{
		result.width_q6(m_size.width_q6());
	}
	if (!m_size.is_height_undefined())
	{
		result.height_q6(m_size.height_q6());
	}

	if (scroll_direction() == ScrollDirection::SCROLL_VERTICAL || scroll_direction() == ScrollDirection::SCROLL_ALL_DIRECTIONS)
	{
		result.increase_q6(0, thickness_q6() + thickness_q6());
		result.increase_q6(0, padding().top_q6() + padding().bottom_q6());
	}
	if (scroll_direction() == ScrollDirection::SCROLL_HORIZONTAL || scroll_direction() == ScrollDirection::SCROLL_ALL_DIRECTIONS)
	{
		result.increase_q6(thickness_q6() + thickness_q6(), 0);
		result.increase_q6(padding().left_q6() + padding().right_q6(), 0);
	}

	return result;
}

/** Move the scroll view to see the widget with the focus */
void ScrollableContent::scroll_focus(Widget * widget)
{
	if (widget)
	{
		Coord x = calc_shift_focus(widget->backclip().x(), widget->backclip().width(), m_contentclip.position().x(), m_contentclip.size().width());
		Coord y = calc_shift_focus(widget->backclip().y(), widget->backclip().height(), m_contentclip.position().y(), m_contentclip.size().height());
		if (x | y)
		{
			UIManager::notifier()->scroll(x, y, this);
		}
	}
}

/** Compute the scroll area */
void ScrollableContent::scroll_area(Area & area)
{
	Point min_position;
	Point max_position;

	space_occupied(min_position,max_position);

	area.position().set_q6(min_position.x_q6(), min_position.y_q6());
	area.size().set_q6(max_position.x_q6()-min_position.x_q6(), max_position.y_q6()-min_position.y_q6());
}

StyleCascadeMode ScrollableContent::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

// Paint scrollbar thumb with given orientation and layout
void ScrollableContent::paint_scrollbar_thumb_internal(bool is_vertical, const Size& content_size, 
                                                       const Area& viewport_area)
{
	// Determine dimensions based on orientation
	Dim viewport_size    = is_vertical ? viewport_area.size().height_q6() : viewport_area.size().width_q6();
	Dim content_dim      = is_vertical ? content_size.height_q6() : content_size.width_q6();
	Coord scroll_pos_raw = is_vertical ? m_scroll_position.y_q6() : m_scroll_position.x_q6();

	// Calculate thumb size proportional to visible content
	Dim scrollbar_size = viewport_size - (m_scrollbar_margin << 1);

	Dim reduce_length = 0;

	// If the corners are rounded, the length of the scrollbar must be reduced.
	if (m_radius > 0)
	{
		if (m_radius > (m_thickness >> 1))
		{
			reduce_length = m_radius - (m_thickness >> 1);
		}
		else
		{
			reduce_length = 0;
		}
	}

	// If If the scrollbar length must be reduced
	if (reduce_length  > 0)
	{
		if (scrollbar_size > (reduce_length << 1))
		{
			scrollbar_size -= (reduce_length << 1);
		}
	}

	// Compute the thumb size
	Dim thumb_size = (viewport_size * scrollbar_size) / content_dim;

	// Minimum thumb size
	Dim min_thumb_size = m_scrollbar_width << 1;
	if (thumb_size < min_thumb_size)
	{
		thumb_size = min_thumb_size;
	}

	// Calculate thumb position based on scroll position
	Dim available_track = scrollbar_size - thumb_size;
	Dim content_scroll_range = content_dim - viewport_size;
	Dim thumb_position = 0;

	if (content_scroll_range > 0)
	{
		// m_scroll_position is negated for display
		Coord scroll_pos = scroll_pos_raw;
		if (scroll_pos < 0)
		{
			scroll_pos = 0;
		}
		if ((Dim)scroll_pos > content_scroll_range)
		{
			scroll_pos = content_scroll_range;
		}
		thumb_position = (Dim)(((uint64_t)scroll_pos * available_track) / content_scroll_range);
	}

	// Build scrollbar area
	Area scrollbar_area;
	if (is_vertical)
	{
		// Right side of viewport
		scrollbar_area = Area(
			viewport_area.position().x_q6() + viewport_area.size().width_q6() - m_scrollbar_width - m_scrollbar_margin,
			viewport_area.position().y_q6() + reduce_length + m_scrollbar_margin + thumb_position, 
			m_scrollbar_width, thumb_size, false);
	}
	else
	{
		// Bottom of viewport, adjust for vertical scrollbar if present
		scrollbar_area = Area(
			viewport_area.position().x_q6() + reduce_length + m_scrollbar_margin + thumb_position,
			viewport_area.position().y_q6() + viewport_area.size().height_q6() - m_scrollbar_width - m_scrollbar_margin,
			thumb_size - m_scrollbar_width + m_scrollbar_margin, m_scrollbar_width, false);
	}

	scrollbar_area.nearest_pixel();

	// Draw scrollbar thumb with rounded corners
	RectRenderer::paint_round_rect(scrollbar_area, m_scrollbar_radius,scrollbar_thumb_color());
}

/** Paint the scrollbar indicator */
void ScrollableContent::paint_scrollbar()
{
	// Check if scrollbar should be visible
	if (m_scrollbar_visible)
	{
		// Draw vertical scrollbar
		if ((m_scroll_direction == SCROLL_VERTICAL || m_scroll_direction == SCROLL_ALL_DIRECTIONS)
			&& (scroll_size().height_q6() > m_contentclip.size().height_q6()))
		{
			paint_scrollbar_thumb_internal(true, scroll_size(), m_contentclip);
		}

		// Draw horizontal scrollbar
		if ((m_scroll_direction == SCROLL_HORIZONTAL || m_scroll_direction == SCROLL_ALL_DIRECTIONS) &&
			(scroll_size().width_q6()  > m_contentclip.size().width_q6()))
		{
			paint_scrollbar_thumb_internal(false, scroll_size(), m_contentclip);
		}
	}
}
