#pragma once
struct FT_Outline_;

namespace berialdraw
{
	class Point;

	/** Class to create bezier shapes using the FreeType render engine */
	class Polygon : public Shape
	{
	public:
		/**	Constructor
		@param canvas Pointer to the Canvas object, default is nullptr */
		Polygon(Canvas * canvas);

		/** Copy constructor
		@param other Polygon object to copy from */
		Polygon(const Polygon & other);

		/** Destructor */
		virtual ~Polygon();

		/** Add a point to the polygon
		@param p Point object to add */
		void add_point(const Point & p);

		/** Add a point to the polygon
		@param x X-coordinate of the point
		@param y Y-coordinate of the point */
		void add_point(Coord x, Coord y);

		/** Add a point to the polygon with a precision of 64th of a pixel 
		@param x X-coordinate
		@param y Y-coordinate */
		void add_point_q6(Coord x, Coord y);
		void add_point_f(float x, float y) { add_point_q6(float_to_q6<Coord>(x), float_to_q6<Coord>(y)); }

		/** Add a cubic bezier curve to the polygon
		@param p Point object representing the curve control point */
		void add_cubic(const Point & p);

		/** Add a cubic bezier curve to the polygon
		@param x X-coordinate
		@param y Y-coordinate */
		void add_cubic(Coord x, Coord y);

		/** Add a cubic bezier curve to the polygon with a precision of 64th of a pixel 
		@param x X-coordinate
		@param y Y-coordinate */
		void add_cubic_q6(Coord x, Coord y);
		void add_cubic_f(float x, float y) { add_cubic_q6(float_to_q6<Coord>(x), float_to_q6<Coord>(y)); }

		/** Add a conic bezier curve to the polygon
		@param p Point object representing the curve control point */
		void add_conic(const Point & p);

		/** Add a conic bezier curve to the polygon
		@param x X-coordinate of the curve control point
		@param y Y-coordinate of the curve control point */
		void add_conic(Coord x, Coord y);

		/** Add a conic bezier curve to the polygon with a precision of 64th of a pixel 
		@param x X-coordinate
		@param y Y-coordinate*/
		void add_conic_q6(Coord x, Coord y);
		void add_conic_f(float x, float y) { add_conic_q6(float_to_q6<Coord>(x), float_to_q6<Coord>(y)); }

		/** Resize the FT_Outline buffer
		@param nb_points Number of points to resize the buffer to
		@param nb_contours Number of contours to resize the buffer to */
		void resize(uint32_t nb_points, uint32_t nb_contours);

		/** Select the next contour
		(This is required after each add operation, otherwise nothing will be rendered) */
		void next_contour();

		/** Clear the polygon, removing all points */
		void clear();

		/** Get the FreeType outline object
		@return Reference to the associated Outline object */
		Outline & outline() const
		{
			return *m_outline;
		}

		/** Set the zoom ratio for the polygon
		@param z zoom value */
		void zoom(int z);
		
		/** Get the zoom ratio for the polygon
		@return zoom zoom value */
		uint32_t zoom();

		/** Set the zoom ratio for the polygon with a precision of 64th of a pixel 
		@param z zoom value */
		void zoom_q6(int z);
		void zoom_f(float z) { zoom_q6(float_to_q6<int>(z)); }
		
		/** Get the zoom ratio for the polygon with a precision of 64th of a pixel 
		@return zoom zoom value */
		uint32_t zoom_q6();
		float zoom_f() { return q6_to_float(zoom_q6()); }


		/** Render the polygon outline
		@param shift Point object representing the shift to apply */
		virtual void paint(const Point & shift) override;

		/** Get the polygon object
		@return Reference to the current Polygon object */
		virtual const Polygon & polygon() const override
		{
			return *this;
		}

		/** Defines the position and direction of a rounded arc tip. */
		enum ArcFlags
		{
			LEFT_TO_TOP     = 0, ///< Arc on the left add_corner, curving upward.
			TOP_TO_RIGHT    = 1, ///< Arc on the top add_corner, curving to the right.
			RIGHT_TO_BOTTOM = 2, ///< Arc on the right add_corner, curving downward.
			BOTTOM_TO_LEFT  = 3, ///< Arc on the bottom add_corner, curving to the left.

			TOP_TO_LEFT     = 4, ///< Arc on the top add_corner, curving to the left.
			LEFT_TO_BOTTOM  = 5, ///< Arc on the left add_corner, curving downward.
			BOTTOM_TO_RIGHT = 6, ///< Arc on the bottom add_corner, curving to the right.
			RIGHT_TO_TOP    = 7, ///< Arc on the right add_corner, curving upward.

			EDGE_MASK       = 7,

			FLAG_REVERSE         = 8,  ///< Reverse the bezier path
			FLAG_RIGHT_ANGLE_END = 16, ///< The end is with a rigth angle
			FLAG_INTERNAL        = 32, ///< The bezier path is internal
			FLAG_END             = 64, ///< This part is end of border
			FLAG_INNER           = 128,///< This part is only the internal path
			FLAG_STRAIGHT        = 256,///< The extremity is straight
		};

		// Draws a rounded arc at a given point with specified parameters.
		void arc_(Coord x, Coord y, Coord radius, Dim thickness, uint32_t flags);
		
#ifdef _DEBUG
		static void test();
#endif

	protected:
/// @cond DOXYGEN_IGNORE
		Outline * m_outline; /**< Pointer to the Outline object associated with the polygon */
/// @endcond
	};
}
