#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Create an invisible spacer. */
Spacer::Spacer(Widget * parent, SpacerDirection direction) :
	Widget(StyleNames::TYPE_SPACER, parent, sizeof(Spacer)),
	m_direction(direction)
{
	apply_direction();
}

/** Apply the expansion policy represented by the spacer direction. */
void Spacer::apply_direction()
{
	if (m_direction == SpacerDirection::HORIZONTAL)
	{
		size_policy(SizePolicy::ENLARGE_WIDTH);
	}
	else if (m_direction == SpacerDirection::VERTICAL)
	{
		size_policy(SizePolicy::ENLARGE_HEIGHT);
	}
	else
	{
		size_policy(SizePolicy::ENLARGE_ALL);
	}
}

/** Change the axes in which this spacer absorbs free space. */
void Spacer::direction(SpacerDirection value)
{
	if (m_direction != value)
	{
		m_direction = value;
		apply_direction();
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

/** Serialize the spacer type, direction, and common widget properties. */
void Spacer::serialize(JsonIterator & it)
{
	it[StyleNames::WIDGET_TYPE] = m_classname;
	CommonStyle::serialize(it);
	WidgetStyle::serialize(it);
	Widget::serialize(it);
	if (m_direction == SpacerDirection::HORIZONTAL)
	{
		it[StyleNames::SPACER_DIRECTION] = "horizontal";
	}
	else if (m_direction == SpacerDirection::VERTICAL)
	{
		it[StyleNames::SPACER_DIRECTION] = "vertical";
	}
	else
	{
		it[StyleNames::SPACER_DIRECTION] = "both";
	}
}

/** Restore the spacer direction and common widget properties. */
void Spacer::unserialize(JsonIterator & it)
{
	CommonStyle::unserialize(it);
	WidgetStyle::unserialize(it);
	if (it.exists(StyleNames::SPACER_DIRECTION))
	{
		String value = it[StyleNames::SPACER_DIRECTION];
		if (value == "horizontal")
		{
			m_direction = SpacerDirection::HORIZONTAL;
		}
		else if (value == "vertical")
		{
			m_direction = SpacerDirection::VERTICAL;
		}
		else if (value == "both")
		{
			m_direction = SpacerDirection::BOTH;
		}
	}
	apply_direction();
	UIManager::invalidator()->dirty(this, Invalidator::ALL);
}

/** Return the style cascade mode for this widget. */
StyleCascadeMode Spacer::style_cascade_mode() const
{
	return StyleCascadeMode::NONE;
}

/** Return the spacer's empty content size. */
Size Spacer::content_size()
{
	return Size(0, 0);
}

/** Keep the spacer completely invisible. */
void Spacer::paint(const Region & parent_region)
{
	(void)parent_region;
}

/** Fill only the axes on which the spacer is allowed to expand. */
void Spacer::place(const Area & area, bool in_layout)
{
	Area placed = area;
	if (m_direction != SpacerDirection::HORIZONTAL)
	{
		placed.width_q6(0);
	}
	if (m_direction != SpacerDirection::VERTICAL)
	{
		placed.height_q6(0);
	}
	Widget::place(placed, in_layout);
}
