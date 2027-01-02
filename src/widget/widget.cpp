#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a supported child widget from its serialized type.
// Top-level windows and dialogs are intentionally excluded: they require a Window owner and are not child widgets.
static Widget * create_child_widget(const String & type, Widget * parent)
{
	Widget * result = nullptr;

	if      (type == StyleNames::TYPE_BUTTON)       result = new Button(parent);
	else if (type == StyleNames::TYPE_CANVAS)       result = new Canvas(parent);
	else if (type == StyleNames::TYPE_CALENDAR)     result = new Calendar(parent);
	else if (type == StyleNames::TYPE_CHECKBOX)     result = new Checkbox(parent);
	else if (type == StyleNames::TYPE_COLUMN)       result = new Column(parent);
	else if (type == StyleNames::TYPE_COMBO)        result = new Combo(parent);
	else if (type == StyleNames::TYPE_ROLLER)       result = new Roller(parent);
	else if (type == StyleNames::TYPE_COLOR_PICKER) result = new ColorPicker(parent);
	else if (type == StyleNames::TYPE_COLOR_SELECTOR) result = new ColorSelector(parent);
	else if (type == StyleNames::TYPE_DATE_ENTRY)   result = new DateEntry(parent);
	else if (type == StyleNames::TYPE_EDIT)         result = new Edit(parent);
	else if (type == StyleNames::TYPE_GRID)         result = new Grid(parent);
	else if (type == StyleNames::TYPE_ICON)         result = new Icon(parent);
	else if (type == StyleNames::TYPE_LABEL)        result = new Label(parent);
	else if (type == StyleNames::TYPE_LIST)         result = new List(parent);
	else if (type == StyleNames::TYPE_LIST_ITEM)    result = new ListItem(parent);
	else if (type == StyleNames::TYPE_PANE)         result = new Pane(parent);
	else if (type == StyleNames::TYPE_PICTURE)      result = new Picture(parent);
	else if (type == StyleNames::TYPE_PROGRESS_BAR) result = new ProgressBar(parent);
	else if (type == StyleNames::TYPE_RADIO)        result = new Radio(parent);
	else if (type == StyleNames::TYPE_ROW)          result = new Row(parent);
	else if (type == StyleNames::TYPE_SCROLL_VIEW)  result = new ScrollView(parent);
	else if (type == StyleNames::TYPE_SEPARATOR)    result = new Separator(parent);
	else if (type == StyleNames::TYPE_SLIDER)       result = new Slider(parent);
	else if (type == StyleNames::TYPE_SPACER)       result = new Spacer(parent);
	else if (type == StyleNames::TYPE_SWITCH)       result = new Switch(parent);
	else if (type == StyleNames::TYPE_TAB)          result = new Tab(parent);
	else if (type == StyleNames::TYPE_TABLE_VIEW)   result = new TableView(parent);
	else if (type == StyleNames::TYPE_TREE_GRID)    result = new TreeGrid(parent);
	else if (type == StyleNames::TYPE_TREE_FILE)    result = new TreeFile(parent);
	else if (type == StyleNames::TYPE_TIMER)        result = new Timer(parent);
	return result;
}

// Apply properties and recursively create a widget's children.
static bool unserialize_child_tree(Widget * parent, JsonIterator & it)
{
	bool result = true;
	JsonIterator children = it[StyleNames::WIDGET_CHILDREN];

	if (children.exist())
	{
		if (children.type() == JsonType::ARRAY)
		{
			for (int32_t index = 0; index < children.count(); index++)
			{
				JsonIterator child_data = children[index];
				if (child_data.type() == JsonType::OBJECT &&
					child_data.type(StyleNames::WIDGET_TYPE) == JsonType::STRING)
				{
					String type = child_data[StyleNames::WIDGET_TYPE];
					Widget * child = create_child_widget(type, parent);
					if (child)
					{
						child->unserialize(child_data);
						if (unserialize_child_tree(child, child_data) == false)
						{
							result = false;
						}
					}
					else
					{
						bd_printf_release("Widget: unsupported child type '%s'\n", type.c_str());
						result = false;
					}
				}
				else
				{
					bd_printf_release("Widget: child entry must be an object with a string type\n");
					result = false;
				}
			}
		}
		else
		{
			bd_printf_release("Widget: children must be an array\n");
			result = false;
		}
	}

	return result;
}

Widget::Widget(const char * classname, Widget * parent, size_t size_of_widget, Dim index):
	m_classname(classname),
	m_parent(parent)
{
	m_pressed   = 0;
	m_focused   = 0;
	m_selected  = 0;
	m_focusable = 0;
	m_refocus   = 1;
	m_extend    = 0;
	m_size_policy = 0;

	// If parent exists
	if(parent)
	{
		// Get the actual parent (may be different if parent redirects children)
		Widget * parent_for_child = parent->get_parent_for_child();
		if (parent_for_child)
		{
			parent = parent_for_child;
		}
		m_parent = parent;

		// If parent has not yet a children
		if (parent->m_children == 0)
		{
			// Add current widget in the children list
			parent->m_children = this;
			parent->m_last_children = this;
		}
		else if (index == UNDEFINED_INDEX)
		{
			// Add to the last children directly using the cached pointer
			parent->m_last_children->m_next = this;
			parent->m_last_children = this;
		}
		else
		{
			// Insert at specific index
			if (index == 0)
			{
				// Insert before the first child
				this->m_next = parent->m_children;
				parent->m_children = this;
			}
			else
			{
				// Find the position to insert
				Widget* current = parent->m_children;
				size_t current_index = 0;
				
				// Traverse the list to find the position
				while (current->m_next && current_index+1 < index)
				{
					current = current->m_next;
					current_index++;
				}
				
				// Insert after current
				this->m_next = current->m_next;
				current->m_next = this;
				
				// Update m_last_children if we inserted at the end
				if (this->m_next == 0)
				{
					parent->m_last_children = this;
				}
			}
		}
	}
	UIManager::invalidator()->add(this, size_of_widget);
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

/* Clears all children from the widget */
void Widget::clear()
{
	// Delete the current head because a child destructor may also delete a sibling.
	while (m_children)
	{
		delete m_children;
	}
}

Widget::~Widget()
{
	Window * window = dynamic_cast<Window*>(root());
	if (window)
	{
		window->close_popup_if_anchor(this);
	}
	clear();

	if (UIManager::invalidator())
	{
		UIManager::invalidator()->remove(this);
	}

	if (m_focused)
	{
		Window * window = dynamic_cast<Window*>(Widget::root());
		if (window)
		{
			window->remove_focus(this);
		}
	}

	// Unlink parent
	if(m_parent)
	{
		if (UIManager::invalidator())
		{
			UIManager::invalidator()->dirty(m_parent, Invalidator::GEOMETRY);
		}
		// If the parent has children
		if(m_parent->m_children)
		{
			// If the first children is the current widget
			if(m_parent->m_children == this)
			{
				// Change the first children
				m_parent->m_children = m_parent->m_children->m_next;
				// If no more children, reset m_last_children
				if(m_parent->m_children == 0)
				{
					m_parent->m_last_children = 0;
				}
			}
			else
			{
				// Search the current widget in children
				Widget* child = m_parent->m_children;
				while (child)
				{
					// If current widget found
					if (child->m_next == this)
					{
						// Remove current widget from the list
						child->m_next = child->m_next->m_next;
						
						// If this was the last child, update m_last_children to point to the previous child
						if(m_parent->m_last_children == this)
						{
							m_parent->m_last_children = child;
						}
						break;
					}

					// Select next widget
					child = child->m_next;
				}
			}
		}
	}


	if (UIManager::notifier())
	{
		UIManager::notifier()->remove(this);
	}
}

Widget * Widget::parent()
{
	return m_parent;
}

void Widget::apply_cascade_styles()
{
	// Apply style to this widget if parent is cascading
	Widget * style_source = m_parent;
	
	while (style_source && style_source->style_cascade_mode() == StyleCascadeMode::TRANSPARENT)
	{
		style_source = style_source->m_parent;
	}
	if (m_style_modified == 1)
	{
		// If we found a cascading parent with a style, apply it
		if (style_source && style_source->style_cascade_mode() == StyleCascadeMode::CASCADING)
		{
			const String & style_name = style_source->style();
			if (style_name.size() > 0)
			{
				// Use cached parsed properties to avoid re-parsing JSON for each cell
				Json * cached_properties = UIManager::styles()->get_style_properties(style_name.c_str());
				if (cached_properties)
				{
					JsonIterator it(*cached_properties);
					unserialize(it);
					UIManager::invalidator()->dirty(this, Invalidator::ALL);
				}
			}
		}
		m_style_modified = 0;
	}
	
	// Recursively apply styles to all children
	Widget * child = m_children;
	while (child)
	{
		child->apply_cascade_styles();
		child = child->m_next;
	}
}

const Area & Widget::foreclip() const
{
	return m_foreclip;
}

const Area & Widget::backclip() const
{
	return m_backclip;
}

void Widget::place(const Area & area, bool in_layout)
{
	m_backclip = area;
	Widget* child = m_children;
	while (child)
	{
		if (!child->collapsed())
		{
			child->place(area, in_layout);
		}
		child = child->m_next;
	}
}

/** Place the widget in the area */
void Widget::place_children(const Area& area, bool in_layout)
{
	Area backclip   (m_backclip);
	Area foreclip   (m_foreclip);
	Area contentclip(m_contentclip);

	Widget::place(m_foreclip, in_layout);

	m_backclip    = backclip;
	m_foreclip    = foreclip;
	m_contentclip = contentclip;
}

void Widget::move_to_end()
{
	if (m_parent && m_parent->m_last_children != this)
	{
		Widget * previous = 0;
		Widget * current = m_parent->m_children;
		while (current && current != this)
		{
			previous = current;
			current = current->m_next;
		}

		if (current && current->m_next)
		{
			if (previous)
			{
				previous->m_next = current->m_next;
			}
			else
			{
				m_parent->m_children = current->m_next;
			}
			m_parent->m_last_children->m_next = current;
			current->m_next = 0;
			m_parent->m_last_children = current;
			UIManager::invalidator()->dirty(m_parent, Invalidator::GEOMETRY);
		}
	}
}


void Widget::scroll(const Point & move)
{
	Widget* child = m_children;
	while (child)
	{
		child->m_backclip.move(move);
		child->m_foreclip.move(move);
		child->scroll(move);
		child = child->m_next;
	}
}

void Widget::paint(const Region & parent_region)
{
	// Get the bounding box of the parent region for fast culling
	Area bounds = parent_region.get_extents();
	
	Widget* child = m_children;
	while (child)
	{
		// Fast check: skip if child is completely outside the parent region bounds
		if (!child->m_backclip.is_outside(bounds))
		{
			if (child->hidden() == false && child->collapsed() == false)
			{
				child->paint(parent_region);
			}
		}
		child = child->next();
	}
}

/** Return the focusable widget parent of this widget */
Widget * Widget::focusable_parent()
{
	Widget * result = 0;
	Widget * parent = this;
	while(parent->m_parent)
	{
		parent = parent->m_parent;
		if (parent->m_focusable)
		{
			result = parent;
		}
	}
	return result;
}

Widget * Widget::root()
{
	Widget * parent = this;
	while(parent->m_parent)
	{
		parent = parent->m_parent;
	}
	return parent;
}

/** Return the scroll_view parent of this widget or null if not found */
Widget * Widget::scrollable_content()
{
	Widget * result = 0;
	Widget * current = this;

	while(current)
	{
		result = dynamic_cast<ScrollView*>(current);
		if(result)
		{
			break;
		}
		result = dynamic_cast<TableView*>(current);
		if(result)
		{
			break;
		}
		result = dynamic_cast<TreeGrid*>(current);
		if(result)
		{
			break;
		}

		result = dynamic_cast<List*>(current);
		if(result)
		{
			break;
		}
		current = current->m_parent;
	}
	return result;
}

/** Clean all dirty flag in all */
void Widget::clean_all()
{
	UIManager::invalidator()->window_clean_all(root());
}

Area Widget::area()
{
	return m_backclip;
}

void Widget::place_in_area(const Area & area, bool in_layout)
{
	m_backclip = area;
	
	if(in_layout)
	{
		place_in_layout(area, content_size(), margin(), extend(), m_foreclip, align());
	}
	else
	{
		place_absolutly(area.position(), content_size(), m_foreclip, m_size, m_min_size, m_max_size);
	}

	m_contentclip = m_foreclip;
	m_contentclip.decrease(padding());
}

// Place widget in area not extend widget and align it in the area
void Widget::place_in_area_extend(const Area& area, bool & in_layout)
{
	if (!is_absolute())
	{
		in_layout = true;
	}
	place_in_area(area, in_layout);
}

// Check if the widget has any axis of position explicitly defined
bool Widget::has_defined_position() const
{
	bool result = false;
	if (m_position.is_x_defined() || m_position.is_y_defined())
	{
		result = true;
	}
	return result;
}

// Determine if widget should use layout mode
bool Widget::resolve_in_layout(bool parent_in_layout) const
{
	bool result = parent_in_layout;

	// If parent does not impose layout, check widget properties
	if (!result)
	{
		// Widget enters layout mode if it has no explicit position and has an extend policy
		if (!has_defined_position() && m_extend != Extend::EXTEND_NONE)
		{
			result = true;
		}
	}
	return result;
}

// Constrain a base size by clamping to m_min_size and m_max_size
Size Widget::constrain_content_size(const Size & base) const
{
	Size result = base;

	// Clamp to minimum size
	if (result.width_q6() < m_min_size.width_q6())
	{
		result.width_q6(m_min_size.width_q6());
	}
	if (result.height_q6() < m_min_size.height_q6())
	{
		result.height_q6(m_min_size.height_q6());
	}

	// Clamp to maximum size
	if (result.width_q6() > m_max_size.width_q6())
	{
		result.width_q6(m_max_size.width_q6());
	}
	if (result.height_q6() > m_max_size.height_q6())
	{
		result.height_q6(m_max_size.height_q6());
	}

	return result;
}

// Compute m_foreclip in layout mode using margin, extend, align
void Widget::compute_layout_clip(const Area & area)
{
	// content_size() already returns max(children_size, explicit_size)
	Size constrained = constrain_content_size(content_size());
	place_in_layout(area, constrained, margin(), extend(), m_foreclip, align());
}

// Compute m_foreclip in absolute mode using position offset and constrained size
void Widget::compute_absolute_clip(const Area & area)
{
	Size base = content_size();
	Dim w = adapt_size(
		base.width_q6(),
		m_size.is_width_undefined() ? base.width_q6() : m_size.width_q6(),
		m_min_size.width_q6(),
		m_max_size.width_q6()
	);
	Dim h = adapt_size(
		base.height_q6(),
		m_size.is_height_undefined() ? base.height_q6() : m_size.height_q6(),
		m_min_size.height_q6(),
		m_max_size.height_q6()
	);

	// Position: area origin + explicit position offset (if defined)
	Coord x = area.x_q6();
	Coord y = area.y_q6();

	if (m_position.is_x_defined())
	{
		x += m_position.x_q6();
	}
	if (m_position.is_y_defined())
	{
		y += m_position.y_q6();
	}

	Area absolute_area;
	absolute_area.x_q6(x);
	absolute_area.y_q6(y);
	absolute_area.width_q6(w);
	absolute_area.height_q6(h);
	Margin margin;
	place_in_layout(absolute_area, base, margin,(Extend) m_extend, m_foreclip, m_align);
}

// Full placement pipeline
void Widget::compute_widget_placement(const Area & area, bool & in_layout, 
	uint16_t thickness, bool expand)
{
	if (expand == false)
	{
		// backclip to parent area
		m_backclip = area;

		// Resolve placement mode
		in_layout = resolve_in_layout(in_layout);

		// Compute foreclip based on mode
		if (in_layout)
		{
			compute_layout_clip(area);
		}
		else
		{
			compute_absolute_clip(area);
		}

		// Compute content clip
		m_contentclip = m_foreclip;

		// If border detected
		if (thickness > 0)
		{
			// Remove border
			m_contentclip.decrease_thickness(thickness);
		}

		// Remove padding
		m_contentclip.decrease(padding());
	}
	else
	{
		// Layout mode: fill the available area minus margin
		m_backclip = area;
		m_foreclip = m_backclip;
		m_foreclip.decrease(margin());
		m_contentclip = m_foreclip;
		m_contentclip.decrease(padding());
	}
}


// Place text beside an element (checkbox, radio, switch)
void Widget::place_text_with_element(
	const Size& text_size,
	const Size& element_size,
	Dim text_padding,

	Area& text_foreclip,
	Area& element_foreclip,

	Align text_align_with_bottom,
	Extend extend)
{
	element_foreclip = m_contentclip;

	// If text defined
	if (text_size.width() > 0)
	{
		Margin marg;

		// Place the text
		Area text_area = m_contentclip;
		text_area.position().move_q6(element_size.width_q6() + text_padding, 0);
		text_area.size().decrease_q6(element_size.width_q6() + text_padding, 0);
		place_in_layout(text_area, text_size, marg, EXTEND_NONE, text_foreclip, text_align_with_bottom);

		// Place the element
		element_foreclip = text_foreclip;

		element_foreclip.size(element_size);
		Coord move_y =
			(element_size.height_q6() > text_size.height_q6() ?
				0 - ((element_size.height_q6() - text_size.height_q6()) >> 1) :
				((text_size.height_q6() - element_size.height_q6()) >> 1));
		element_foreclip.position().move_q6(0 - (element_size.width_q6() + text_padding), move_y);
		element_foreclip.position().nearest_pixel();
	}
	else
	{
		// Reduce the element forclip to minimal value
		element_foreclip.size().set_q6(element_size.width_q6(), element_size.height_q6());
	}
	if (extend & Extend::EXTEND_WIDTH)
	{
		element_foreclip.size(m_contentclip.size());
	}
}

/** Paint a rich-text indicator centered and clipped to its element area */
void Widget::paint_indicator_mark(const Region & parent_region, const Area & area,
	String & mark, const String & font_family, uint32_t color,
	FontPtr & font, TextBox & text_box)
{
	if (mark.size() > 0)
	{
		Size font_size;
		font_size.set_q6(area.size().width_q6(), area.size().height_q6());
		font = UIManager::fonts()->select(font_family, font_size);

		if (font.get())
		{
			// Indicator paths use a 24 px reference canvas; legacy vectors span 16 px.
			Size path_size;
			path_size.set_q6(
				(Dim)(((uint64_t)area.size().width_q6() * 3) / 2),
				(Dim)(((uint64_t)area.size().height_q6() * 3) / 2));

			Area text_area;
			text_box.parse(text_area, *font.get(), mark,
				UINT32_MAX, UINT32_MAX, UINT32_MAX, Align::ALIGN_LEFT, true, &path_size);

			Size mark_size = text_box.content_size();
			Point mark_position(area.position());
			mark_position.move_q6(
				((Coord)area.size().width_q6() - (Coord)mark_size.width_q6()) / 2,
				((Coord)area.size().height_q6() - (Coord)mark_size.height_q6()) / 2);

			Region mark_region(parent_region);
			mark_region.intersect(area);
			UIManager::renderer()->region(mark_region);
			text_box.paint(*font.get(), mark, mark_position, area, color);
		}
	}
}


/** Indicates whether the widget is positioned absolutely */
bool Widget::is_absolute()
{
	if (m_size.is_width_undefined() && m_size.is_height_undefined() && m_extend != Extend::EXTEND_NONE && 
		m_position.is_x_undefined() && m_position.is_y_undefined())
	{
		return false;
	}
	return true;
}

/** Return the size of children content without marges */
Size Widget::children_content_size()
{
	Size result;
	Size size;

	Widget* child = m_children;
	while (child)
	{
		if (!child->collapsed())
		{
			size = child->content_size();
			if (size.height_q6() > result.height_q6())
			{
				result.height_q6(size.height_q6());
			}
			if (size.width_q6() > result.width_q6())
			{
				result.width_q6(size.width_q6());
			}
		}
		child = child->next();
	}
	return result;
}

/** Return the size of children content with marges */
Size Widget::children_marged_size()
{
	Size result;
	Size size;

	Widget* child = m_children;
	while (child)
	{
		if (!child->collapsed())
		{
			size = child->marged_size();
			if (size.height_q6() > result.height_q6())
			{
				result.height_q6(size.height_q6());
			}
			if (size.width_q6() > result.width_q6())
			{
				result.width_q6(size.width_q6());
			}
		}
		child = child->next();
	}
	return result;
}



Size Widget::content_size()
{
	Size result = children_content_size();

	if (size().is_width_defined())
	{
		if (size().width_q6() > result.width_q6())
		{
			result.width_q6(size().width_q6());
		}
	}

	if (size().is_height_defined())
	{
		if (size().height_q6() > result.height_q6())
		{
			result.height_q6(size().height_q6());
		}
	}
	
	return result;
}

Size Widget::marged_size()
{
	Size result;
	if (!collapsed())
	{
		result = content_size();
		result.height_q6(result.height_q6() + margin().bottom_q6() + margin().top_q6());
		result.width_q6(result.width_q6() + margin().left_q6() + margin().right_q6());
	}
	//result.print(String("\nmarged size ")+ m_classname);
	return result;
}

/** Get the size of children */
Size Widget::children_size()
{
	Size result = size();

	// If size not defined, set null size
	if (result.is_width_undefined())
	{
		result.width_q6(0);
	}
	if (result.is_height_undefined())
	{
		result.height_q6(0);
	}

	// Compute the children with marged size
	Size size;
	Widget* child = m_children;
	while (child)
	{
		if (!child->collapsed())
		{
			size = child->marged_size();
			// If the children height is greater than pane height
			if(size.height_q6() > result.height_q6())
			{
				// Keep the greater height
				result.height_q6(size.height_q6());
			}

			// If the children width is greater than pane width
			if(size.width_q6() > result.width_q6())
			{
				// Keep the greater width
				result.width_q6(size.width_q6());
			}
		}
		child = child->next();
	}
	return result;
}


/** Add dirty on the widget and all of its children */
void Widget::dirty_children(enum Invalidator::Status status)
{
	Widget* child = m_children;
	UIManager::invalidator()->dirty(this, status);
	if (status & Invalidator::GEOMETRY)
	{
		m_geometry_modified = 1;
	}

	while (child)
	{
		child->dirty_children(status);
		child = child->next();
	}
}

/** Compute the size according to different size defined */
Size Widget::compute_size(const Size & size, const Size & min_size, const Size & max_size, const Margin & margin)
{
	Size result;

	if (!size.is_height_undefined())
	{
		result.height_q6(size.height_q6());
	}

	if (!size.is_width_undefined())
	{
		result.width_q6(size.width_q6());
	}

	if (!min_size.is_height_undefined())
	{
		if (result.height_q6() < min_size.height_q6())
		{
			result.height_q6(min_size.height_q6());
		}
	}

	if (!min_size.is_width_undefined())
	{
		if (result.width_q6() < min_size.width_q6())
		{
			result.width_q6(min_size.width_q6());
		}
	}

	if (!max_size.is_height_undefined())
	{
		if (result.height_q6() > max_size.height_q6())
		{
			result.height_q6(max_size.height_q6());
		}
	}

	if (!max_size.is_width_undefined())
	{
		if (result.width_q6() > max_size.width_q6())
		{
			result.width_q6(max_size.width_q6());
		}
	}

	if (result.is_height_undefined() == false || result.is_width_undefined() == false)
	{
		result.increase_q6(margin.left_q6() + margin.right_q6(), margin.top_q6() + margin.bottom_q6());
	}
	return result;
}

/** Compute the scroll area */
void Widget::one_space_occupied(Point & min_position, Point & max_position, const Point & position, const Size & marged)
{
	Point min;
	Point max;
	if (position.is_x_undefined() == false)
	{
		min.move_q6(position.x_q6(),0);
	}

	if (position.is_y_undefined() == false)
	{
		min.move_q6(0,position.y_q6());
	}

	max = min;

	max.move_q6(marged.width_q6(),marged.height_q6());

	if (min.x_q6() < min_position.x_q6())
	{
		min_position.x_q6(min.x_q6());
	}

	if (min.y_q6() < min_position.y_q6())
	{
		min_position.y_q6(min.y_q6());
	}

	if (max.x_q6() > max_position.x_q6())
	{
		max_position.x_q6(max.x_q6());
	}

	if (max.y_q6() > max_position.y_q6())
	{
		max_position.y_q6(max.y_q6());
	}
}


/** Compute the scroll area */
void Widget::space_occupied(Point & min_position, Point & max_position)
{
	Widget* child = m_children;
	if (child)
	{
		Size marged;
		while (child)
		{
			if (!child->collapsed())
			{
				marged = child->content_size();
				Point pos = child->position();
				one_space_occupied(min_position, max_position, pos, marged);
				child->space_occupied(min_position, max_position);
			}
			child = child->next();
		}
	}
}

/** Return the color value when the widget is pressed */
uint32_t Widget::pressed_color(uint32_t color, bool pressed)
{
	uint32_t result = color;
	if (pressed)
	{
		// If color is transparent
		if (color == Color::TRANSPARENT)
		{
			// Search parent color
			Widget * widget = this;

			// Search the first color not transparent in widget parent
			do
			{
				widget = widget->parent();
				if (widget)
				{
					uint32_t parent_color = UIManager::colors()->color(widget->color());

					// Check if parent color not transparent
					if ((parent_color & Color::TRANSPARENT_MASK) == Color::TRANSPARENT_MASK)
					{
						color = parent_color;
						break;
					}
				}
			}
			while (widget);
		}

		// If dark color
		if ((Hsl::to_gray(color) & 0xFF) < 0x76)
		{
			// Enlight the color
			result = Hsl::add_color(color, Color::WHITE, 40);
		}
		else
		{
			// Darken the color
			result = Hsl::add_color(color, Color::BLACK, 10);
		}
	}
	return result;
}

/** Return the state color */
uint32_t Widget::stated_color(uint32_t color, int state)
{
	uint32_t result = color;
	if (state == -1)
	{
		state = m_focused;
	}
	result = UIManager::colors()->color(color, state == 1);
	if (enabled())
	{
		if (m_pressed)
		{
			result = pressed_color(result, true);
		}
	}
	else
	{
		uint32_t alpha = result & 0xFF000000;
		uint32_t gray = Hsl::to_gray(result);
		uint32_t tint = UIManager::colors()->appearance() == "dark" ? Color::BLACK : Color::WHITE;
		result = (Hsl::add_color(gray, tint, 40) & 0x00FFFFFF) | alpha;
	}
	return result;
}

/** Paint the widget background */
void Widget::paint_background(Area & rectclip, const CommonStyle& common_style,
	const BorderStyle& border_style, bool selected_state)
{
	bool color_state = m_focused || selected_state;
	RectRenderer::paint_focused_round_rect(rectclip,
		(Borders)common_style.borders(),
		stated_color(m_color, color_state),
		stated_color(border_style.border_color(), color_state),
		border_style.radius_q6(),
		border_style.thickness_q6(),
		border_style.focus_thickness(),
		border_style.focus_gap() << 6,
		stated_color(border_style.focus_color(), m_focused),
		m_focused,
		common_style.linear_gradient_shared());
}


/** Return the stated color with alpha */
uint32_t Widget::stated_color_alpha(uint32_t color, uint8_t alpha)
{
	return (stated_color(color) & 0xFFFFFF) | (((uint32_t)(alpha)) << 24);
}

/** Return the parent focus color */
uint32_t Widget::parent_focus_color(uint32_t color)
{
	uint32_t result = color;

	// If focus color inherited from focusable parent
	if (m_inherited_focus_color)
	{
		Widget * parent = focusable_parent();
	
		if (parent)
		{
			TextStyle * style = dynamic_cast<TextStyle*>(parent);
			if (style)
			{
				result = parent->stated_color(style->text_color());
			}
		}
	}
	return result;
}

/** Return the parent focus color with alpha */
uint32_t Widget::parent_focus_color(uint32_t color, uint8_t alpha)
{
	return (parent_focus_color(color) & 0xFFFFFF) | (((uint32_t)(alpha)) << 24);
}

Widget * Widget::search(Dim id)
{
	Widget * result = 0;

	if(id == this->id())
	{
		result = this;
	}
	else
	{
		Widget* child = m_children;
		while (child)
		{
			result = child->search(id);
			if(result)
			{
				break;
			}
			child = child->m_next;
		}
	}
	return result;
}

// Create child widgets recursively from a JSON children array.
bool Widget::unserialize_children(JsonIterator & it)
{
	bool result = false;
	if (it.type() == JsonType::OBJECT)
	{
		String serialized = it.serialize();
		Json snapshot(serialized.c_str());
		JsonIterator snapshot_iterator(snapshot);
		result = unserialize_child_tree(this, snapshot_iterator);
	}
	else
	{
		bd_printf_release("Widget: widget data must be an object\n");
	}

	return result;
}

void Widget::focusables(Vector<Widget *> & lst)
{
	if (enabled() == false || collapsed())
	{
		return;
	}
	if (m_focusable == 0)
	{
		Widget * child = m_children;
		while (child)
		{
			// Ignore hidden widget, in this case it cannot receive focus
			if (child->hidden() == false && child->collapsed() == false)
			{
				child->focusables(lst);
			}
			child = child->m_next;
		}
	}
	else
	{
		lst.push_back(this);
	}
}

/** Set the focus on this widget */
void Widget::focus_to(Widget * new_focus)
{
	Window * window = dynamic_cast<Window*>(root());
	if (window)
	{
		window->focus_to(new_focus);
	}
}

/** Set the focus on this widget */
void Widget::focus_to(Widget * & current_focus, Widget * new_focus)
{
	if (new_focus)
	{
		Widget * ancestor = new_focus;
		while (ancestor && ancestor->enabled() && !ancestor->collapsed())
		{
			ancestor = ancestor->parent();
		}

		// If list item or other with parent focusable clicked
		if (ancestor == nullptr && new_focus->m_parent_focusable)
		{
			// Search the parent focusable
			Widget * parent = new_focus->m_parent;
			while (parent && (parent->m_focusable == 0 || parent->enabled() == false ||
				parent->collapsed()))
			{
				parent = parent->m_parent;
			}

			// If parent found
			if (parent)
			{
				// Choose the parent to set the focus
				new_focus = parent;
			}
		}
		if (ancestor == nullptr && new_focus->m_focusable && new_focus->enabled() &&
			!new_focus->collapsed())
		{
			if (current_focus)
			{
				current_focus->m_focused = 0;
			}
			UIManager::invalidator()->dirty(current_focus, Invalidator::REDRAW);
			UIManager::notifier()->push_event(new FocusEvent(false, current_focus));

			UIManager::invalidator()->dirty(new_focus, Invalidator::REDRAW);
			UIManager::notifier()->push_event(new FocusEvent(true, new_focus));
			current_focus = new_focus;
			
			new_focus->m_focused = 1;

			ScrollView * scroll_view = dynamic_cast<ScrollView*>(new_focus->scrollable_content());
			if (scroll_view)
			{
				scroll_view->scroll_focus(new_focus);
			}
		}
	}
}

void Widget::focus_next(Widget * & widget, bool scroll_to_focus)
{
	Vector<Widget *> all;
	focusables(all);

	if (widget)
	{
		UIManager::invalidator()->dirty(widget, Invalidator::REDRAW);
		UIManager::notifier()->push_event(new FocusEvent(false, widget));
		widget->m_focused = 0;
	}

	if (all.size() >= 1)
	{
		Widget * new_widget_focus = 0;
		bool found = false;
		
		// Find the widget next to the one with focus
		for (uint32_t i= 0; i < all.size(); i++)
		{
			if (all[i] == widget)
			{
				if (i == (all.size() -1))
				{
					new_widget_focus = all[0];
				}
				else
				{
					new_widget_focus = all[i+1];
				}
				break;
			}
		}

		change_focus(widget, new_widget_focus, all, scroll_to_focus);
	}
	else
	{
		widget = 0;
	}
}

void Widget::focus_previous(Widget * & widget)
{
	Vector<Widget *> all;
	focusables(all);
	if (widget)
	{
		UIManager::invalidator()->dirty(widget, Invalidator::REDRAW);
		UIManager::notifier()->push_event(new FocusEvent(false, widget));
		widget->m_focused = 0;
	}
	if (all.size() >= 1)
	{
		Widget * new_widget_focus = 0;

		// Find the widget previous to the one with focus
		for (int32_t i= (all.size()-1); i >= 0; i--)
		{
			if (all[i] == widget)
			{
				if (i == 0)
				{
					new_widget_focus = all[all.size()-1];
				}
				else
				{
					new_widget_focus = all[i-1];
				}
				break;
			}
		}

		change_focus(widget, new_widget_focus, all);
	}
	else
	{
		widget = 0;
	}
}


void Widget::change_focus(Widget * & widget, Widget * & new_widget_focus, Vector<Widget *> & all, bool scroll_to_focus)
{
	// If no widget widget was found
	if (new_widget_focus == 0)
	{
		// If no widget has yet received focus
		if (widget == 0)
		{
			// Checks if a widget has focus
			for (uint32_t i= 0; i < all.size(); i++)
			{
				// If a widget has focus
				if (all[i]->focused())
				{
					// If a widget with focus has not already been found
					if (widget == 0)
					{
						widget = all[i];
						new_widget_focus = all[i];
					}
					else
					{
						// Remove focus
						all[i]->focused(false);
					}
				}
			}
		}

		// If no next widget was found
		if (new_widget_focus == 0)
		{
			new_widget_focus = all[0];
		}
	}

	if (new_widget_focus)
	{
		UIManager::invalidator()->dirty(new_widget_focus, Invalidator::REDRAW);
		UIManager::notifier()->push_event(new FocusEvent(true, new_widget_focus));
		widget = new_widget_focus;
		new_widget_focus->m_focused = 1;

		if (scroll_to_focus)
		{
			ScrollView * scroll_view = dynamic_cast<ScrollView*>(widget->scrollable_content());
			if (scroll_view)
			{
				scroll_view->scroll_focus(widget);
			}
		}
	}
}


/** Get the widget hovered */
Widget * Widget::hovered(const Region & parent_region, const Point & position)
{
	Widget * result = 0;

	if (hidden() == false && collapsed() == false)
	{
		// Create region with parent
		Region region(parent_region);

		// Restrict the region with the current widget area
		region.intersect(m_backclip);

		// If the widget hovered
		if(region.is_inside(position) != Overlap::OUT)
		{
			Widget * result_child = 0;
			Widget* child = m_children;

			result = this;

			// Scan all widget children
			while (child && result_child == 0)
			{
				result_child = child->hovered(region, position);
				child = child->next();
			}

			// If children hovered
			if(result_child)
			{
				// Select children
				result = result_child;
			}
		}
	}
	return result;
}

/** Serialize the content of widget into json */
void Widget::serialize(JsonIterator & it)
{
	int index = 0;
	Widget* child = m_children;
	JsonIterator children = it[StyleNames::WIDGET_CHILDREN];
	while (child)
	{
		if (child->is_transient() == false)
		{
			JsonIterator widget = children[index];
			child->serialize(widget);
			index++;
		}
		child = child->m_next;
	}
}

void Widget::dump(Widget * parent, int level)
{
	Widget* current = parent;
	String pad;
	for (int i = 0; i < level; i++)
	{
		pad.write_char(' ');
	}

	while (current)
	{
		bd_printf_release("%s%s : (r=%d,c=%d) id=%08X\n",pad.c_str(),current->classname(), current->m_row, current->m_column, current->m_id);

		if (current->m_children)
		{
			dump(current->m_children, level+1);
		}
		current = current->next();
	}
}


