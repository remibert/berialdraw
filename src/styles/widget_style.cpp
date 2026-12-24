#include "berialdraw_imp.hpp"
using namespace berialdraw;

static String empty_string;

static bool has_other_focusable_widget(Widget * current, Widget * excluded)
{
	bool result = false;
	if (current && current->enabled() && current->hidden() == false && current->collapsed() == false)
	{
		if (current->focusable())
		{
			result = current != excluded;
		}
		else
		{
			Widget * child = current->children();
			while (child && result == false)
			{
				result = has_other_focusable_widget(child, excluded);
				child = child->next();
			}
		}
	}
	return result;
}

WidgetStyle::WidgetStyle()
{
	m_extend      = 0;
	m_size_policy = 0;
	m_id          = 0;
	m_pressed     = 0;
	m_focusable   = 0;
	m_parent_focusable = 0;
	m_focused     = 0;
	m_checked     = 0;
	m_pressable   = 0;
	m_flow_place  = 0;
	m_selectable  = 0;
	m_selected    = 0;
	m_inherited_focus_color   = 0;
	m_enabled     = 1;  // Enabled by default
	m_flow        = 0;
	m_flow_in_children = 0;
}

/** Serialize the content of widget into json */
void WidgetStyle::serialize(JsonIterator & it)
{
	m_min_size.serialize(StyleNames::WIDGET_MIN_SIZE,it),
	m_max_size.serialize(StyleNames::WIDGET_MAX_SIZE,it);
	it[StyleNames::KEY_ID]                  = (int)m_id       ;
	it[StyleNames::WIDGET_CELL][StyleNames::WIDGET_ROW]         = (int)m_row      ;
	it[StyleNames::WIDGET_CELL][StyleNames::WIDGET_COLUMN]      = (int)m_column   ;
	berialdraw::serialize(it, (Extend)m_extend);
	berialdraw::serialize(it, (SizePolicy)m_size_policy);
	it[StyleNames::WIDGET_PRESSED]         = (int)m_pressed;
	it[StyleNames::WIDGET_CHECKED]         = (int)m_checked;
	it[StyleNames::WIDGET_FOCUSABLE]       = (int)m_focusable;
	it[StyleNames::WIDGET_PARENT_FOCUSABLE]= (int)m_parent_focusable;
	it[StyleNames::WIDGET_SELECTABLE]      = (int)m_selectable;
	it[StyleNames::WIDGET_SELECTED]        = (int)m_selected;
	it[StyleNames::WIDGET_INHERITED_FOCUS_COLOR]     = (int)m_inherited_focus_color;
	it[StyleNames::WIDGET_PRESSABLE]     = (int)m_pressable;
	it[StyleNames::WIDGET_FLOW]    = (int)m_flow;
	it[StyleNames::WIDGET_ENABLED]     = (int)m_enabled;
	if (m_style)
	{
		it[StyleNames::WIDGET_STYLE] = m_style->c_str();
	}
}

/** Unserialize the content of widget from json */
void WidgetStyle::unserialize(JsonIterator & it)
{
	m_min_size.unserialize(StyleNames::WIDGET_MIN_SIZE,it),
	m_max_size.unserialize(StyleNames::WIDGET_MAX_SIZE,it);
	if (it.exists(StyleNames::KEY_ID))
	{
		m_id = (Dim)(unsigned int)it[StyleNames::KEY_ID];
	}
	if (it[StyleNames::WIDGET_CELL].exists(StyleNames::WIDGET_ROW))
	{
		m_row = (Dim)(unsigned int)it[StyleNames::WIDGET_CELL][StyleNames::WIDGET_ROW];
	}
	if (it[StyleNames::WIDGET_CELL].exists(StyleNames::WIDGET_COLUMN))
	{
		m_column = (Dim)(unsigned int)it[StyleNames::WIDGET_CELL][StyleNames::WIDGET_COLUMN];
	}
	Extend extend = (Extend)m_extend;
	berialdraw::unserialize(it, extend);
	m_extend = extend;

	SizePolicy size_policy = (SizePolicy)m_size_policy;
	berialdraw::unserialize(it, size_policy);
	m_size_policy = size_policy;
	if (it.exists(StyleNames::WIDGET_PRESSED))
	{
		m_pressed = (int)it[StyleNames::WIDGET_PRESSED] != 0;
	}
	if (it.exists(StyleNames::WIDGET_CHECKED))
	{
		m_checked = (int)it[StyleNames::WIDGET_CHECKED] != 0;
	}
	if (it.exists(StyleNames::WIDGET_FOCUSABLE))
	{
		m_focusable = (int)it[StyleNames::WIDGET_FOCUSABLE] != 0;
	}
	if (it.exists(StyleNames::WIDGET_PARENT_FOCUSABLE))
	{
		m_parent_focusable = (int)it[StyleNames::WIDGET_PARENT_FOCUSABLE] != 0;
	}
	if (it.exists(StyleNames::WIDGET_SELECTABLE))
	{
		m_selectable = (int)it[StyleNames::WIDGET_SELECTABLE] != 0;
	}
	if (it.exists(StyleNames::WIDGET_SELECTED))
	{
		m_selected = (int)it[StyleNames::WIDGET_SELECTED] != 0;
	}
	if (it.exists(StyleNames::WIDGET_INHERITED_FOCUS_COLOR))
	{
		m_inherited_focus_color = (int)it[StyleNames::WIDGET_INHERITED_FOCUS_COLOR] != 0;
	}
	if (it.exists(StyleNames::WIDGET_PRESSABLE))
	{
		m_pressable = (int)it[StyleNames::WIDGET_PRESSABLE] != 0;
	}
	if (it.exists(StyleNames::WIDGET_FLOW))
	{
		m_flow = (int)it[StyleNames::WIDGET_FLOW] != 0;
	}
	if (it.exists(StyleNames::WIDGET_ENABLED))
	{
		m_enabled = (int)it[StyleNames::WIDGET_ENABLED] != 0;
	}

	if (it.exists(StyleNames::WIDGET_STYLE))
	{
		m_style = std::make_unique<String>(it[StyleNames::WIDGET_STYLE]);
	}

	UIManager::styles()->add_style(it);
}

/** Copy operator */
WidgetStyle& WidgetStyle::operator=(const WidgetStyle& other)
{
	set(other);
	return *this;
}

/** Set properties with another */
void WidgetStyle::set(const WidgetStyle & other)
{
	if (this != &other)
	{
		m_min_size        = other.m_min_size,
		m_max_size        = other.m_max_size;
		m_id              = other.m_id;
		m_row             = other.m_row;
		m_column          = other.m_column;
		m_extend          = other.m_extend;
		m_size_policy     = other.m_size_policy;
		m_focusable       = other.m_focusable;
		m_parent_focusable = other.m_parent_focusable;
		m_checked         = other.m_checked;
		m_selectable      = other.m_selectable;
		m_selected        = other.m_selected;
		m_inherited_focus_color       = other.m_inherited_focus_color;
		m_pressable       = other.m_pressable;
		m_enabled         = other.m_enabled;
		m_flow_place      = other.m_flow_place;
		m_flow            = other.m_flow;
		m_flow_in_children = other.m_flow_in_children;
		if (other.m_style)
		{
			m_style = std::make_unique<String>(*other.m_style);
		}
		else
		{
			m_style = nullptr;
		}
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

Style * WidgetStyle::create()
{
	return new WidgetStyle;
}

/** Set the row in the grid */
void WidgetStyle::row(Dim r)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_row = r;
}

/** Set the column in the grid */
void WidgetStyle::column(Dim c)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_column = c;
}

/** Set the cell in the grid */
void WidgetStyle::cell(Dim r, Dim c)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_row = r;
	m_column = c;
}

/** Set the cell size policy */
void WidgetStyle::size_policy(SizePolicy v)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_size_policy = (SizePolicy)v;
}

/** Set the minsize */
void WidgetStyle::min_size(const Size & min_size_)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_min_size = min_size_;
}

/** Set the minsize with width and height in pixels */
void WidgetStyle::min_size(Dim w, Dim h)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_min_size.set(w,h);
}

/** Set the minsize with a precision of 64th of a pixel */
void WidgetStyle::min_size_q6(Dim w, Dim h)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_min_size.set_q6(w,h);
}

/** Set the max size */
void WidgetStyle::max_size(const Size & max_size_)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_max_size = max_size_;
}

/** Set the max size with width and height */
void WidgetStyle::max_size(Dim w, Dim h)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_max_size.set(w,h);
}

/** Set the max size with a precision of 64th of a pixel */
void WidgetStyle::max_size_q6(Dim w, Dim h)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_max_size.set_q6(w,h);
}

/** Set the id */
void WidgetStyle::id(Dim v)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_id = (Dim)v;
}

/** Set the extend */
void WidgetStyle::extend(Extend v)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_extend = (Extend)v;
}

/** Set the pressable */
void WidgetStyle::pressable(bool v)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_pressable = v;
}

/** Set the pressed */
void WidgetStyle::pressed(bool v)
{
	if (m_pressable)
	{
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
		m_pressed = v;
	}
}

/** Set the focusable */
void WidgetStyle::focusable(bool v)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_focusable = v;
}

/** Set the selectable (used for the SelectEvent) */
void WidgetStyle::selectable(bool v)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_selectable = v;
}

/** Set the checked */
void WidgetStyle::checked(bool v)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_checked = v;
}

/** Set the focused */
void WidgetStyle::focused(bool v)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_focused = v;
}

/** Set the selected */
void WidgetStyle::selected(bool v)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_selected = v;
}

/** Set the enabled state */
void WidgetStyle::enabled(bool v)
{
	if (m_enabled != v)
	{
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
		m_enabled = v;
		if (v == false)
		{
			Widget * widget = dynamic_cast<Widget*>(this);
			Window * window = widget ? dynamic_cast<Window*>(widget->root()) : nullptr;
			if (window && widget->focused())
			{
				window->remove_focus(widget);
			}
		}
		else
		{
			Widget * widget = dynamic_cast<Widget*>(this);
			Window * window = widget ? dynamic_cast<Window*>(widget->root()) : nullptr;
			if (window && widget->focusable() && widget->focused() == false &&
				has_other_focusable_widget(window, widget) == false)
			{
				widget->focus_to(widget);
			}
		}
	}
}

/** Set the inherited focus color from focusable parent */
void WidgetStyle::inherited_focus_color(bool v)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_inherited_focus_color = v;
}


/** Get the style string (empty string if not set) */
const String & WidgetStyle::style() const
{
	return m_style ? *m_style : empty_string;
}

/** Set the style string (creates String instance if needed) */
void WidgetStyle::style(const String & s)
{
	if (!m_style)
	{
		m_style = std::make_unique<String>(s);
	}
	else
	{
		*m_style = s;
	}
}



