#pragma once
namespace berialdraw
{
	/** The WindowStyle class defines window-specific properties */
	class WindowStyle : public Style
	{
	public:
		/** Create a new window style */
		static Style * create();

		/** Serialize the content into json */
		void serialize(JsonIterator & it) override;

		/** Unserialize the content from json */
		void unserialize(JsonIterator & it) override;

		/** Get the window shadow color */
		uint32_t shadow_color() const { return m_shadow_color; }

		/** Set the window shadow color; zero disables the shadow */
		void shadow_color(uint32_t color) { m_shadow_color = color; }

		/** Get the window shadow thickness in pixels, from 0 to 16. */
		uint32_t shadow_thickness() const { return m_shadow_thickness; }

		/** Set the window shadow thickness in pixels, clamped to 0 through 16. */
		void shadow_thickness(uint32_t thickness) { m_shadow_thickness = (uint8_t)(thickness > 16 ? 16 : thickness); }

		/** Get the property name for this style */
		const char* property_name() const override;

	protected:
/// @cond DOXYGEN_IGNORE
		uint32_t m_shadow_color = Color::WINDOW_SHADOW_COLOR;
		uint8_t m_shadow_thickness = 5;
/// @endcond
	};
}