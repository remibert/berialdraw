#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create the shared top-level overlay lifecycle.
OverlayBase::OverlayBase(Window* owner) :
	Window(),
	m_owner(owner)
{
	Window::back();
}

// Destroy the overlay base.
OverlayBase::~OverlayBase()
{
}

// Show the overlay above its owner.
bool OverlayBase::show()
{
	bool result = false;
	if (m_owner)
	{
		m_visible = true;
		Window::front();
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		result = true;
	}
	return result;
}

// Hide the overlay and restore its owner to the front.
void OverlayBase::close()
{
	if (m_visible)
	{
		m_visible = false;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		Window::back();
		if (m_owner)
		{
			m_owner->front();
		}
	}
}

// Enable or disable modal input blocking outside the overlay.
void OverlayBase::modal(bool enabled)
{
	if (m_modal != enabled)
	{
		m_modal = enabled;
	}
}

// Request full-screen placement from the concrete overlay.
void OverlayBase::full_screen(bool enabled)
{
	if (m_full_screen != enabled)
	{
		m_full_screen = enabled;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

// Capture pointer input outside a visible modal overlay.
Widget* OverlayBase::hovered(const Region& parent_region, const Point& position)
{
	Widget* result = Window::hovered(parent_region, position);
	if (!result && m_visible && m_modal && parent_region.is_inside(position) == Overlap::OUT)
	{
		result = this;
	}
	return result;
}