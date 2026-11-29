#pragma once
namespace berialdraw
{
	/** The CheckboxStyle class customizes the visual properties of checkboxes, including the checkbox box,
	check mark, colors, padding and other styling elements. */
	class CheckboxStyle : public Style
	{
	public:
		/** Constructor */
		CheckboxStyle();

		/** Serialize the content of widget into json */
		void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		void unserialize(JsonIterator & it) override;

		/** Copy operator */
		CheckboxStyle& operator=(const CheckboxStyle& other);

		/** Set properties with another */
		void set(const CheckboxStyle & other);

		/** Create new checkbox style */
		static Style * create();



		// Checkbox box properties

		/** Get the checkbox box size */
		inline const Size & checkbox_size() const
		{
			return m_checkbox_size;
		}
		
		/** Set the checkbox box size */
		void checkbox_size(const Size & s);

		/** Set the checkbox box size with width and height in pixels */
		void checkbox_size(Dim w, Dim h);

		/** Set the checkbox box size with a precision of 64th of a pixel */
		void checkbox_size_q6(Dim w, Dim h);
		void checkbox_size_f(float w, float h)
		{
			checkbox_size_q6(float_to_q6<Dim>(w), float_to_q6<Dim>(h));
		}


		/** Get the checkbox padding in pixels */
		inline Dim check_padding() const
		{
			return m_check_padding >> 6;
		}

		/** Set the checkbox padding in pixels */
		void check_padding(Dim pad);

		// Check mark properties

		/** Get the check mark color */
		inline uint32_t check_color() const
		{
			return m_check_color;
		}

		/** Set the check mark color */
		void check_color(uint32_t col);

		/** Set the check mark color with alpha */
		void check_color(uint32_t col, uint8_t alpha);


		/** Get the check mark text, including optional rich-text tags */
		const String & check_mark() const { return m_check_mark; }

		/** Set the check mark text, including optional rich-text tags */
		void check_mark(const String & mark);

		/** Get the text padding in pixels */
		inline Dim text_padding() const
		{
			return m_text_padding >> 6;
		}

		/** Set the text padding in pixels */
		void text_padding(Dim pad);


		/** Get the property name for this style */
		const char* property_name() const override { return "checkbox"; }

	protected:
/// @cond DOXYGEN_IGNORE
		Size m_checkbox_size;
		Dim m_check_padding = 2<<6;
		uint32_t m_check_color = 0xFF000000;
		String m_check_mark;
		Dim m_text_padding = 2 << 6;
/// @endcond
	}; 
}
