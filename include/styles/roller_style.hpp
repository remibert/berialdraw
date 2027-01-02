#pragma once
namespace berialdraw
{
	/** Skin and interaction settings used by the compact Roller field and selection wheel. */
	class RollerStyle : public Style
	{
	public:
		/** Create Roller style properties with theme color identifiers. */
		RollerStyle();

		/** Serialize Roller-specific color identifiers. */
		void serialize(JsonIterator& it) override;

		/** Restore Roller-specific color identifiers. */
		void unserialize(JsonIterator& it) override;

		/** Copy Roller-specific properties. */
		RollerStyle& operator=(const RollerStyle& other);

		/** Copy Roller-specific properties without invalidating. */
		void copy_from(const RollerStyle& other);

		/** Set Roller-specific properties and invalidate rendering. */
		void set(const RollerStyle& other);

		/** Create Roller style properties. */
		static Style* create();

		/** Return/set the wheel background color identifier. */
		uint32_t wheel_color() const { return m_wheel_color; }
		void wheel_color(uint32_t value);

		/** Return/set the option text color identifier. */
		uint32_t text_color() const { return m_text_color; }
		void text_color(uint32_t value);

		/** Return/set the selected-band background color identifier. */
		uint32_t selected_color() const { return m_selected_color; }
		void selected_color(uint32_t value);

		/** Return/set the selected-band text color identifier. */
		uint32_t selected_text_color() const { return m_selected_text_color; }
		void selected_text_color(uint32_t value);

		/** Return/set the outside-release popup close delay in milliseconds. */
		uint32_t popup_close_delay() const { return m_popup_close_delay; }
		void popup_close_delay(uint32_t value);

		/** Return the Roller style property name. */
		const char* property_name() const override { return "roller"; }

	protected:
		uint32_t m_wheel_color = Color::ROLLER_COLOR;
		uint32_t m_text_color = Color::ROLLER_TEXT_COLOR;
		uint32_t m_selected_color = Color::ROLLER_SELECTED_COLOR;
		uint32_t m_selected_text_color = Color::ROLLER_SELECTED_TEXT_COLOR;
		uint32_t m_popup_close_delay = 700;
	};
}
