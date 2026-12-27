#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Create a separator widget. */
Separator::Separator(Widget * parent, SeparatorDirection direction) :
	Widget(StyleNames::TYPE_SEPARATOR, parent, sizeof(Separator)),
	m_direction(direction)
{
	thickness_q6(64);
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply(this, (BorderStyle*)this);
	apply_direction();
}

/** Set the expansion policy represented by the separator orientation. */
void Separator::apply_direction()
{
	if (m_direction == SeparatorDirection::HORIZONTAL)
	{
		size_policy(SizePolicy::ENLARGE_WIDTH);
		extend(Extend::EXTEND_WIDTH);
	}
	else
	{
		size_policy(SizePolicy::ENLARGE_HEIGHT);
		extend(Extend::EXTEND_HEIGHT);
	}
}

/** Change the separator orientation. */
void Separator::direction(SeparatorDirection value)
{
	if (m_direction != value)
	{
		m_direction = value;
		apply_direction();
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

/** Serialize the separator and its shared styles. */
void Separator::serialize(JsonIterator & it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	BorderStyle::serialize(it);
	Widget::serialize(it);
	it[StyleNames::SEPARATOR_DIRECTION] =
		m_direction == SeparatorDirection::HORIZONTAL ? "horizontal" : "vertical";
}

/** Restore the separator and its shared styles. */
void Separator::unserialize(JsonIterator & it)
{
	CommonStyle::unserialize(it);
	WidgetStyle::unserialize(it);
	BorderStyle::unserialize(it);
	if (it.exists(StyleNames::SEPARATOR_DIRECTION))
	{
		String value = it[StyleNames::SEPARATOR_DIRECTION];
		if (value == "horizontal")
		{
			m_direction = SeparatorDirection::HORIZONTAL;
		}
		else if (value == "vertical")
		{
			m_direction = SeparatorDirection::VERTICAL;
		}
	}
	apply_direction();
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

/** Return the style cascade mode for this widget. */
StyleCascadeMode Separator::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

/** Return the intrinsic size from line direction and thickness. */
Size Separator::content_size()
{
	Size result;
	if (m_direction == SeparatorDirection::HORIZONTAL)
	{
		result.set_q6(0, thickness_q6());
	}
	else
	{
		result.set_q6(thickness_q6(), 0);
	}
	return result;
}

/** Place the separator in its layout cell. */
void Separator::place(const Area & area, bool in_layout)
{
	compute_widget_placement(area, in_layout, 0);
}

/** Paint the separator as a clipped filled rectangle. */
void Separator::paint(const Region & parent_region)
{
	Region region(parent_region);
	region.intersect(m_foreclip);
	if (m_thickness > 0 && region.is_inside(m_foreclip.position(), m_foreclip.size()) != Overlap::OUT)
	{
		Area line(m_foreclip);
		if (m_direction == SeparatorDirection::HORIZONTAL)
		{
			Dim height = line.height_q6();
			Dim line_height = m_thickness < height ? m_thickness : height;
			line.y_q6(line.y_q6() + (Coord)((height - line_height) / 2));
			line.height_q6(line_height);
		}
		else
		{
			Dim width = line.width_q6();
			Dim line_width = m_thickness < width ? m_thickness : width;
			line.x_q6(line.x_q6() + (Coord)((width - line_width) / 2));
			line.width_q6(line_width);
		}

		UIManager::renderer()->region(region);
		uint32_t line_color = stated_color(m_border_color);
		if (UIManager::exporter())
		{
			Rect vector_line(nullptr);
			vector_line.position(line.position());
			vector_line.size(line.size());
			vector_line.color(line_color);
			vector_line.paint(Point(0, 0));
		}
		else
		{
			UIManager::renderer()->fillrect(line.x(), line.y(),
				line.width(), line.height(), line_color);
		}
		Widget::paint(region);
	}
}
