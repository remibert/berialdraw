#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Constructor */
TouchEvent::TouchEvent(const Point & point, enum TouchState state, KeyEvent::Modifier modifier) :
	Event(TouchEvent::type_id()),
	m_position(point),
	m_state(state),
	m_modifier(modifier)
{
}

/** Destructor */
TouchEvent::~TouchEvent()
{
}

/** Return the event type */
enum TouchEvent::TouchState TouchEvent::state() const
{
	return m_state;
}

const Point & TouchEvent::position() const
{
	return m_position;
}

// Return the keyboard modifiers held during the touch.
KeyEvent::Modifier TouchEvent::modifier() const
{
	return m_modifier;
}

/** Get type */
uint32_t TouchEvent::type_id()
{
	static uint32_t result = 0;
	if (result == 0)
	{
		result = (uint32_t)typeid(TouchEvent).hash_code();
	}
	return result;
}

/** To string */
void TouchEvent::to_string(String & str) const
{
	const char * state = "move";
	if (m_state == TOUCH_UP)
	{
		state = "up";
	}
	else if (m_state == TOUCH_DOWN)
	{
		state = "down";
	}
	else if (m_state == TOUCH_CONTEXT_MENU)
	{
		state = "context-menu";
	}
	str.print("{'type':'touch','x':%3d,'y':%3d,'state':'%s'},",m_position.x(), m_position.y(), state);
}
