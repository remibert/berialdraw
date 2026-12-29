#pragma once
namespace berialdraw
{
	/** The TextStyle class defines the font, size, color, and alignment of text displayed within widgets. 
	It ensures consistent text rendering across the UI. */
	class TextStyle : public Style
	{
	public:
		/** Constructor */
		TextStyle();

		/** Serialize the content of widget into json */
		void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		void unserialize(JsonIterator & it) override;

		/** Copy operator */
		TextStyle& operator=(const TextStyle& other);

		/** Set properties with another */
		void set(const TextStyle & other);

		/** Create new text style */
		static Style * create();


		/** Get the text color */
		uint32_t text_color() const { return m_text_color; }

		/** Set the text color */
		void text_color(uint32_t col);

		/** Set the text color with alpha */
		void text_color(uint32_t col, uint8_t alpha);


		/** Get the font familly selected */
		const String & font_familly();

		/** Set the font familly */
		void font_familly(const char * f);

		/** Get the font size */
		const Size & font_size() const;
		
		/** Set the font size */
		void font_size(const Size & s);

		/** Set the font size using a named size */
		void font_size(const String & role);

		/** Set the font size with width and height */
		void font_size(Dim w, Dim h=0);

		/** Set the font size with a precision of 64th of a pixel */
		void font_size_q6(Dim w, Dim h=0);
		void font_size_f(float w, float h=0.0f)
		{
			font_size_q6(float_to_q6<Dim>(w), float_to_q6<Dim>(h));
		}

		/** Select font */
		void select_font() const;


		/** Get the text value */
		const String & text();

		/** Set text value with printf format */
		void text(const char * t, ...);

		/** Set text value with string */
		void text(const String & s);

		/** Set text value with unicode value */
		void text(wchar_t value);


		/** Get the text align */
		Align text_align() const { return m_text_align; }

		/** Set the text align */
		void text_align(Align v);

		/** Get the property name for this style */
		const char* property_name() const override { return "text"; }

	protected:
/// @cond DOXYGEN_IGNORE
		/** Notify derived widgets when font metrics change. */
		virtual void on_text_metrics_changed();

		/** Resolve the inherited or named font size from the global typography settings. */
		void update_font_size() const;

		/** Notify derived text widgets when their content changes. */
		virtual void on_text_changed(const String & previous_text);

		uint32_t m_text_color   = 0xFF000000;
		String  m_font_familly;
		mutable String m_default_family_used;
		String  m_font_size_role;
		mutable Size m_font_size = {20,22};
		mutable FontPtr m_font;
		String  m_text;
		Size    m_text_size = {0,0};

		Margin m_padding = {0,0,0,0};
		Align m_text_align;
		mutable unsigned int m_font_modified:1;
		mutable unsigned int m_font_size_resolved:1;
		unsigned int m_font_size_default:1;
		unsigned int m_text_modified:1;
		unsigned int m_edit_modified:1;
/// @endcond 
	};
}
