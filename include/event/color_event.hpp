#pragma once
#include "event/event.hpp"
#include "styles/color.hpp"
namespace berialdraw
{
	/** Event emitted when a color is previewed or explicitly accepted. */
	class ColorEvent : public Event
	{
	public:
		ColorEvent(uint32_t color, Widget* source, bool selection = false);
		uint32_t color() const { return m_color; }
		bool selection() const { return m_selection; }
		Widget* widget() const override { return m_source; }
		static uint32_t type_id();
		void to_string(String& text) const override;

	private:
		uint32_t m_color = Color::WHITE;
		Widget* m_source = nullptr;
		bool m_selection = false;
	};
}