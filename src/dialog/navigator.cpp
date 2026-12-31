#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a non-owning screen stack for the specified window.
Navigator::Navigator(Window* owner) :
	m_owner(owner)
{
}

// Close and detach all screens before destroying the navigator.
Navigator::~Navigator()
{
	clear();
}

// Push and show a screen, restoring the previous screen if opening fails.
bool Navigator::push(ScreenBase* screen)
{
	bool result = false;
	bool already_stacked = false;
	if (screen && m_owner && screen->owner_window() == m_owner && m_transitioning == false)
	{
		for (uint32_t index = 0; index < m_screens.size(); index++)
		{
			if (m_screens[index] == screen)
			{
				already_stacked = true;
				break;
			}
		}
		if (already_stacked == false && screen->m_navigator == nullptr)
		{
			ScreenBase* previous = current();
			m_transitioning = true;
			if (previous)
			{
				previous->OverlayBase::close();
			}
			screen->m_navigator = this;
			m_screens.push_back(screen);
			result = screen->show();
			if (result == false)
			{
				screen->m_navigator = nullptr;
				m_screens.remove((int32_t)m_screens.size() - 1);
				if (previous)
				{
					previous->show();
				}
			}
			m_transitioning = false;
		}
	}
	return result;
}

// Request back navigation from the current screen so it can intercept or defer it.
bool Navigator::back()
{
	bool result = false;
	if (m_screens.size() > 0 && m_transitioning == false)
	{
		current()->navigate_back();
		result = true;
	}
	return result;
}

// Pop the current screen and resume the previous screen without taking ownership.
bool Navigator::pop_current()
{
	bool result = false;
	bool became_empty = false;
	if (m_screens.size() > 0 && m_transitioning == false)
	{
		m_transitioning = true;
		ScreenBase* leaving = m_screens[(int32_t)m_screens.size() - 1];
		leaving->m_navigator = nullptr;
		leaving->OverlayBase::close();
		m_screens.remove((int32_t)m_screens.size() - 1);
		if (m_screens.size() > 0)
		{
			m_screens[(int32_t)m_screens.size() - 1]->show();
		}
		else
		{
			became_empty = true;
		}
		result = true;
		m_transitioning = false;
		if (became_empty && m_on_empty)
		{
			// Invoke in place: copying a Python-backed std::function here can incref its
			// bound method while Desktop::mainloop() has released the GIL.
			m_on_empty();
		}
	}
	return result;
}

// Close and detach all stacked screens without resuming an intermediate page.
void Navigator::clear()
{
	if (m_transitioning == false)
	{
		m_transitioning = true;
		for (int32_t index = (int32_t)m_screens.size() - 1; index >= 0; index--)
		{
			ScreenBase* screen = m_screens[index];
			if (screen)
			{
				screen->m_navigator = nullptr;
				screen->OverlayBase::close();
			}
		}
		m_screens.clear();
		m_transitioning = false;
	}
}

// Return the top screen, if one is stacked.
ScreenBase* Navigator::current() const
{
	return m_screens.size() > 0 ? m_screens[(int32_t)m_screens.size() - 1] : nullptr;
}

// Return the number of stacked screens.
uint32_t Navigator::depth() const
{
	return m_screens.size();
}

// Set the callback for a back operation that leaves no screens on the stack.
void Navigator::on_empty(std::function<void()> callback)
{
	m_on_empty = callback;
}

// Remove a screen that is being destroyed and resume its predecessor if needed.
void Navigator::remove(ScreenBase* screen)
{
	if (screen && m_transitioning == false)
	{
		for (uint32_t index = 0; index < m_screens.size(); index++)
		{
			if (m_screens[index] == screen)
			{
				bool was_current = index == m_screens.size() - 1;
				m_transitioning = true;
				screen->m_navigator = nullptr;
				screen->OverlayBase::close();
				m_screens.remove((int32_t)index);
				if (was_current && m_screens.size() > 0)
				{
					m_screens[(int32_t)m_screens.size() - 1]->show();
				}
				bool became_empty = was_current && m_screens.size() == 0;
				std::function<void()> callback;
				if (became_empty)
				{
					callback = std::move(m_on_empty);
				}
				m_transitioning = false;
				if (callback)
				{
					callback();
				}
				break;
			}
		}
	}
}
