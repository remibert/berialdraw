#include "berialdraw_imp.hpp"
using namespace berialdraw;

// Create a new window style
Style * WindowStyle::create()
{
	return new WindowStyle();
}

// Serialize window-specific properties
void WindowStyle::serialize(JsonIterator & it)
{
	it[StyleNames::WINDOW_SHADOW_COLOR] = m_shadow_color;
	it[StyleNames::WINDOW_SHADOW_THICKNESS] = m_shadow_thickness;
}

// Unserialize window-specific properties
void WindowStyle::unserialize(JsonIterator & it)
{
	m_shadow_color = (uint32_t)(it[StyleNames::WINDOW_SHADOW_COLOR] | (int)m_shadow_color);
	shadow_thickness((uint32_t)(it[StyleNames::WINDOW_SHADOW_THICKNESS] | (int)m_shadow_thickness));
}

// Get the property name for this style
const char* WindowStyle::property_name() const
{
	return StyleNames::TYPE_WINDOW;
}