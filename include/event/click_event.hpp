#pragma once
#include "event/key_event.hpp"
namespace berialdraw
{
	class Widget;

	/** Clicking event. */
	class ClickEvent : public Event
	{
	public:
		/** Constructor. 
		@param position click position
		@param clicked widget which is clicked
		@param modifier keyboard modifiers held during the click */
		ClickEvent(const Point & position, Widget * clicked=0,
			KeyEvent::Modifier modifier=KeyEvent::MODIFIER_NONE);

		/** Destructor. */
		virtual ~ClickEvent();

		/**  To string.
		 * @param str String to append to. */
		virtual void to_string(String & str) const;

		/** Return the widget */
		virtual Widget * widget() const;

		/** Get type. */
		static uint32_t type_id();

		/** Get the position of click. */
		const Point & position() const;

		/** Return the keyboard modifiers held during the click. */
		KeyEvent::Modifier modifier() const;

	private:
/// @cond DOXYGEN_IGNORE
		Point m_position; ///< Click position.
		Widget * m_widget = 0;
		KeyEvent::Modifier m_modifier = KeyEvent::MODIFIER_NONE;
/// @endcond
	};
};
