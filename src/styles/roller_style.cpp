#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create Roller style properties with theme color identifiers.
RollerStyle::RollerStyle()
{
}

// Serialize Roller-specific color identifiers.
void RollerStyle::serialize(JsonIterator& it)
{
	it[StyleNames::ROLLER_WHEEL_COLOR] = m_wheel_color;
	it[StyleNames::ROLLER_TEXT_COLOR] = m_text_color;
	it[StyleNames::ROLLER_SELECTED_COLOR] = m_selected_color;
	it[StyleNames::ROLLER_SELECTED_TEXT_COLOR] = m_selected_text_color;
	it[StyleNames::ROLLER_POPUP_CLOSE_DELAY] = m_popup_close_delay;
}

// Restore Roller-specific color identifiers.
void RollerStyle::unserialize(JsonIterator& it)
{
	if (it.exists(StyleNames::ROLLER_WHEEL_COLOR))
	{
		m_wheel_color = (uint32_t)(int)it[StyleNames::ROLLER_WHEEL_COLOR];
	}
	if (it.exists(StyleNames::ROLLER_TEXT_COLOR))
	{
		m_text_color = (uint32_t)(int)it[StyleNames::ROLLER_TEXT_COLOR];
	}
	if (it.exists(StyleNames::ROLLER_SELECTED_COLOR))
	{
		m_selected_color = (uint32_t)(int)it[StyleNames::ROLLER_SELECTED_COLOR];
	}
	if (it.exists(StyleNames::ROLLER_SELECTED_TEXT_COLOR))
	{
		m_selected_text_color = (uint32_t)(int)it[StyleNames::ROLLER_SELECTED_TEXT_COLOR];
	}
	if (it.exists(StyleNames::ROLLER_POPUP_CLOSE_DELAY))
	{
		m_popup_close_delay = (uint32_t)(int)it[StyleNames::ROLLER_POPUP_CLOSE_DELAY];
	}
}

// Copy Roller-specific properties.
RollerStyle& RollerStyle::operator=(const RollerStyle& other)
{
	set(other);
	return *this;
}

// Copy Roller-specific properties without invalidating.
void RollerStyle::copy_from(const RollerStyle& other)
{
	m_wheel_color = other.m_wheel_color;
	m_text_color = other.m_text_color;
	m_selected_color = other.m_selected_color;
	m_selected_text_color = other.m_selected_text_color;
	m_popup_close_delay = other.m_popup_close_delay;
}

// Set Roller-specific properties and invalidate rendering.
void RollerStyle::set(const RollerStyle& other)
{
	copy_from(other);
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
}

// Create Roller style properties.
Style* RollerStyle::create()
{
	return new RollerStyle;
}

// Set the Roller background color identifier.
void RollerStyle::wheel_color(uint32_t value)
{
	if (m_wheel_color != value)
	{
		m_wheel_color = value;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}

// Set the unselected Roller text color identifier.
void RollerStyle::text_color(uint32_t value)
{
	if (m_text_color != value)
	{
		m_text_color = value;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}

// Set the selected Roller band color identifier.
void RollerStyle::selected_color(uint32_t value)
{
	if (m_selected_color != value)
	{
		m_selected_color = value;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}

// Set the selected Roller text color identifier.
void RollerStyle::selected_text_color(uint32_t value)
{
	if (m_selected_text_color != value)
	{
		m_selected_text_color = value;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}

// Set the popup close delay after a drag is released outside the popup.
void RollerStyle::popup_close_delay(uint32_t value)
{
	if (m_popup_close_delay != value)
	{
		m_popup_close_delay = value;
		UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	}
}
