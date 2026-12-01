#pragma once
namespace berialdraw
{
	class Desktop;
	/** Allows you to manage predefined colors for color palette display */
	class Colors
	{
	public:
		/** Create colors */
		Colors();

		/** Destroy widget */
		~Colors();

		/** Choose the name of the appearance mode
		@param name name of appearance (can be "light", "dark")
		@return true if load with success */
		bool appearance(const char * name);

		/** Get the name of the current appearance mode */
		const String & appearance() const;

		/** Choose the color palette
		@param color palette */
		void palette(uint32_t color);

		/** Redefine predefined color */
		void color(uint32_t id, uint32_t color, bool focused=false);

		/** Return the color according to its id 
		@param id color identifier
		@param focused indicates if the color is focused or not
		@return color predefined or id value if not found */
		uint32_t color(uint32_t id, bool focused=false);

/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
#endif

	protected:
		void load();
		/** Get style filename according to class name */
		void filename(const char * classname, String & filename_);
		Vector<uint32_t> m_colors_primary;
		Vector<uint32_t> m_colors_secondary;
		uint32_t m_palette_values[(Color::LAST_PALETTE_VALUE-Color::FIRST_PALETTE_VALUE) + 1];
		uint32_t m_palette;
		String m_appearance = "light";
		bool m_loaded = false;
/// @endcond
	};
}
