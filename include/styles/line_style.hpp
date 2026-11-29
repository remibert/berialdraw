#pragma once
namespace berialdraw
{
	/** The LineStyle class customizes the visual properties of drawn shapes, such as lines, curves, or polygons. */
	class LineStyle : public Style
	{
	public:
		/** Constructor */
		LineStyle();

		/** Serialize the content of widget into json */
		void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		void unserialize(JsonIterator & it) override;

		/** Copy operator */
		LineStyle& operator=(const LineStyle& other);

		/** Set properties with another */
		void set(const LineStyle & other);

		/** Create new shape style */
		static Style * create();


		/** Get the point1 */
		const Point & point1() const { return m_point1; }
		
		/** Set the point1 */
		void point1(const Point & s);

		/** Set the point1 with x and y in pixels */
		void point1(Coord x, Coord y);

		/** Set the point1 with a precision of 64th of a pixel */
	void point1_q6(Coord x, Coord y);
	void point1_f(float x, float y) { point1_q6(float_to_q6<Coord>(x), float_to_q6<Coord>(y)); }



		/** Get the point2 */
		const Point & point2() const { return m_point2; }
		
		/** Set the point2 */
		void point2(const Point & s);

		/** Set the point2 with x and y in pixels */
		void point2(Coord x, Coord y);

		/** Set the point2 with a precision of 64th of a pixel */
	void point2_q6(Coord x, Coord y);
	void point2_f(float x, float y) { point2_q6(float_to_q6<Coord>(x), float_to_q6<Coord>(y)); }

		/** Get the property name for this style */
		const char* property_name() const override { return "line"; }

	protected:
/// @cond DOXYGEN_IGNORE
		Point m_point1;
		Point m_point2;
/// @endcond 
	};
}
