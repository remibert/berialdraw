#pragma once
namespace berialdraw
{

	/** The CommonStyle class provides a set of general styling properties, such as background color, 
	and margin, that can be applied across multiple widgets for consistent design. */
	class CommonStyle : public Style
	{
	public:
		/** Constructor */
		CommonStyle();

		/** Copy operator */
		CommonStyle& operator=(const CommonStyle& other);


		/** Serialize the content of widget into json */
		void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		void unserialize(JsonIterator & it) override;

		/** Set properties with another */
		void set(const CommonStyle & other);

		/** Create new shape style */
		static Style * create();

		/** Get the margin */
		const Margin & margin() const { return m_margin; }
		
		/** Set the margin */
		void margin(const Margin & m);
		
		/** Set the margin in pixels */
		void margin(Dim top, Dim left, Dim bottom, Dim right);
		
		/** Set the margin with a precision of 64th of a pixel */
		void margin_q6(Dim top, Dim left, Dim bottom, Dim right);
		void margin_f(float top, float left, float bottom, float right)
		{
			margin_q6(float_to_q6<Dim>(top), float_to_q6<Dim>(left),
				float_to_q6<Dim>(bottom), float_to_q6<Dim>(right));
		}

		/** Set the margin */
		void margin(Dim value);

		/** Set the margin */
		void margin(Dim horizontal, Dim vertical);

		/** Set the margin top in pixels */
		void margin_top(Dim top);

		/** Set the margin left in pixels */
		void margin_left(Dim left);

		/** Set the margin bottom in pixels */
		void margin_bottom(Dim bottom);

		/** Set the margin right in pixels */
		void margin_right(Dim right);
		

		/** Get the angle */
		Coord angle() const { return m_angle >> 6; }

		/** Get the angle with a precision of 64th of a degres */
		Coord angle_q6() const { return m_angle; }
		float angle_f() const { return q6_to_float(m_angle); }
	
		/** Set the angle in pixels */
		void angle(Coord v);

		/** Set the angle with a precision of 64th of a degres */
		void angle_q6(Coord v);
		void angle_f(float v) { angle_q6(float_to_q6<Coord>(v)); }



		/** Get the center */
		const Point & center() const { return m_center; }
		
		/** Set the center */
		void center(const Point & s);

		/** Set the center with x and y in pixels */
		void center(Coord x, Coord y=0);

		/** Set the center with a precision of 64th of a pixel */
		void center_q6(Coord x, Coord y=0);
		void center_f(float x, float y=0.0f)
		{
			center_q6(float_to_q6<Coord>(x), float_to_q6<Coord>(y));
		}


		/** Get the position */
		const Point & position() const { return m_position; }
		
		/** Set the position */
		void position(const Point & s);

		/** Set the position with x and y in pixels */
		void position(Coord x, Coord y=0);

		/** Set the position with a precision of 64th of a pixel */
		void position_q6(Coord x, Coord y=0);
		void position_f(float x, float y=0.0f)
		{
			position_q6(float_to_q6<Coord>(x), float_to_q6<Coord>(y));
		}


		/** Get the color */
		uint32_t color() const;

		/** Set the color */
		void color(uint32_t col);

		/** Set the color with alpha */
		void color(uint32_t col, uint8_t alpha);

		/** Set the color */
		void color(Color col);

		/** Return the optional linear gradient, or nullptr when the fill is solid. */
		const LinearGradient* linear_gradient() const { return m_linear_gradient.get(); }

		/** Return a shared immutable handle to the optional linear gradient. */
		const SharedPtr<const LinearGradient>& linear_gradient_shared() const { return m_linear_gradient; }

		/** Set the linear gradient fill by copying its definition. */
		void linear_gradient(const LinearGradient& gradient);

		/** Share an existing immutable gradient definition. */
		void linear_gradient(const SharedPtr<const LinearGradient>& gradient);

		/** Remove the gradient and restore the solid color fill. */
		void clear_linear_gradient();

		/** Enlighten the back color
		@param level value added [-100..100] */
		void enlighten(int8_t level);

		/** Saturate the back color
		@param level value added [-100..100] */
		void saturate(int8_t level);

		/** Change to pastel the back color
		@param level value added [-100..100] */
		void to_pastel(int8_t level);

		/** Get the size */
		const Size & size() const { return m_size; }
		
		/** Set the size */
		void size(const Size & s);

		/** Set the size with width and height in pixels */
		void size(Dim w, Dim h=0);

		/** Set the size with a precision of 64th of a pixel */
		void size_q6(Dim w, Dim h=0);
		void size_f(float w, float h=0.0f)
		{
			size_q6(float_to_q6<Dim>(w), float_to_q6<Dim>(h));
		}



		/** Get the align */
		Align align() const { return m_align; }

		/** Set the align */
		void align(Align v);


		/** Select the displayed border of the rectangle */
		void borders(uint16_t side);

		/** Gets the displayed border of the rectangle */
		uint16_t borders() const { return m_borders; }


		/** Get whether the widget is hidden while retaining its layout space. */
		bool hidden() const { return m_hidden == true; }

		/** Hide or show the widget without changing its layout allocation. */
		void hidden(bool v);

		/** Get whether the widget is collapsed out of its layout. */
		bool collapsed() const { return m_collapsed == true; }

		/** Collapse the widget so it is neither laid out nor displayed. */
		void collapsed(bool v);

/// @cond DOXYGEN_IGNORE
		/** Place the widget in absolute coordinates on the window */
		void place_absolutly(const Point & root, const Size & content, Area & foreclip, const Size & size, const Size & min_size, const Size & max_size);

		/** Place the widget in the layout cell */
		void place_in_layout(const Area & area, const Size & content, const Margin & margin, Extend extend, Area & foreclip, Align align);

		/** Get the property name for this style */
		const char* property_name() const override { return "common"; }

	protected:
		/** Notify derived widgets when their hidden state changes. */
		virtual void on_hidden_changed();
		/** Notify derived widgets when their collapsed state changes. */
		virtual void on_collapsed_changed();

		Dim reduce(Dim  dimension, Dim reduction);

		Coord get_position(Coord position, Coord size, Coord marge_begin, Coord marge_end, Coord area, Align align);

		Dim adapt_size(Dim content, Dim size, Dim mini, Dim maxi);

		Margin m_margin = {0,0,0,0};
		Point m_center;
		Point m_position;
		Size m_size;
		Coord m_angle = 0;
		uint32_t m_color   = 0xFF000000;
		SharedPtr<const LinearGradient> m_linear_gradient;

		Align m_align;
		unsigned int m_angle_modified:1;
		unsigned int m_geometry_modified:1;
		unsigned int m_style_modified:1;
		unsigned int m_hidden:1;
		unsigned int m_collapsed:1;
		int          m_light:8;
		int          m_saturation:8;
		Borders m_borders;
/// @endcond 
	}; 
}
