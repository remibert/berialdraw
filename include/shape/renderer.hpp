#pragma once
namespace berialdraw
{
	class Widget;
	class ClipMask;

	/** Rendering motor, use freetype to show all vector shapes and widgets */
	class Renderer
	{
	public:
		/** Constructor
		@param width The width of the renderer in points
		@param height The height of the renderer in points
		@param scale display scale, a value less than or equal to 15 will be multiplied by 64, otherwise the value will be taken into account, scale 0 will be set to 1
		@param pool Size of the memory pool (default is 8192) */
		Renderer(Dim width, Dim height, Dim scale=1, uint32_t pool=8192);

		/** Destructor */
		~Renderer();

		/** Build a clip mask from a shape's outline using the FreeType rasterizer.
		Uses the same transforms as draw() but routes spans to the ClipMask
		instead of the framebuffer. The shape's polygon must already be built
		(create_part() called). mask is cleared and finalized inside this call.
		@param shape Shape whose polygon defines the clip boundary
		@param shift Position shift (same semantics as draw())
		@param mask  Output clip mask */
		void build_clip_from_shape(const Shape & shape, const Point & shift, ClipMask & mask);

		/** Draw a shape with a shift
		@param shape Reference to the Shape object
		@param shift Shift point for drawing */
		void draw(const Shape & shape, const Point & shift);

		/** Paint spans on the framebuffer
		@param y Y-coordinate
		@param count Number of spans
		@param spans Pointer to the FT_Span array */
		void paint(int y, int count, const FT_Span* spans);

		/** Clear the framebuffer */
		void clear();

		/** Draw font bitmap buffer
		@param x_ X-coordinate with a precision of 64th of a pixel .
		@param y_ Y-coordinate with a precision of 64th of a pixel .
		@param buffer Pointer to the buffer
		@param width Width of the buffer
		@param height Height of the buffer
		@param color Color for drawing */
		void draw_buffer(Coord x_, Coord y_, const uint8_t * buffer, Dim width, Dim height, uint32_t color);

		/** Draw a raster image from an image item.
		This method handles center/angle the same way as draw() for vector shapes.
		@param position Position of the image
		@param size Size of the target area (for fit computation)
		@param center Center point for rotation (relative to image origin)
		@param margin Margin around the image
		@param angle Angle of rotation (in 64th of degrees)
		@param item The image item containing cached pixels and metadata
		@param fit_mode How to fit the image in the target area
		@param alpha Global alpha (0-255) */
		void draw_image(const Point & position, const Size & size, const Point & center, const Margin & margin, Coord angle, ImageItem* item, ImageFitMode fit_mode, uint8_t alpha);

		/** Draw freetype outline object
		@param position Position for drawing
		@param margin Margin for drawing
		@param shift Shift point for drawing
		@param center Center point for drawing
		@param color Color for drawing
		@param angle_ Angle for drawing
		@param outline Reference to the Outline object */
		void draw_outline(const Point & position, const Margin & margin, const Point & shift,
			const Point & center, uint32_t color, Coord angle_, Outline & outline,
			const LinearGradient* gradient = nullptr);

		/** Fill a rectangle
		@param x X-coordinate
		@param y Y-coordinate
		@param width Width of the rectangle
		@param height Height of the rectangle
		@param color Color for filling */
		void fillrect(Coord x, Coord y, Dim width, Dim height, uint32_t color);

		/** Draw a line
		@param x X-coordinate
		@param y Y-coordinate
		@param length Length of the line
		@param coverage Coverage of the line
		@param alpha Alpha value for drawing
		@param color Color for drawing */
		void draw_line(Coord x, Coord y, uint32_t length, uint32_t coverage, uint32_t alpha, uint32_t color);

		/** Get the current color
		@return Current color */
		uint32_t color();

		/** Set the drawing region
		@param region Reference to the Region object */
		void region(Region& region);

		/** Get the drawing region
		@return Reference to the Region object */
		Region & region();

		/** Get the scale factor for screen resolution. A value of 64 corresponds to a scale factor of 1 (1 << 6).
		The scale is defined in the class constructor.
		@return The current scale factor (<< 6). */
		Dim scale_q6();
		float scale_f() { return q6_to_float(scale_q6()); }

		/** Get the scale factor for screen resolution. The scale is defined in the class constructor.
		@return The current scale factor. */
		Dim scale();

		/** Return the renderer size 
		@return size */
		Size size() const;

	protected:
/// @cond DOXYGEN_IGNORE
		uint32_t         m_color = 0;     /**< Current color */
		uint8_t*         m_pool = 0;      /**< Pointer to the memory pool */
		uint32_t         m_pool_size = 0; /**< Size of the memory pool */
		uint32_t         m_x_min = 0;     /**< Minimum X-coordinate */
		uint32_t         m_y_min = 0;     /**< Minimum Y-coordinate */
		uint32_t         m_x_max = 0;     /**< Maximum X-coordinate */
		uint32_t         m_y_max = 0;     /**< Maximum Y-coordinate */
		FT_Raster        m_raster;        /**< FreeType raster object */
		FT_Raster_Params m_params;        /**< FreeType raster parameters */
		Region *         m_region = 0;    /**< Pointer to the Region object */
		Dim              m_scale = 1*64;    /**< Scale factor for screen resolution. A value of 64 corresponds to a scale factor of 1 (1 << 6). */
		Size             m_size;          /**< Renderer size in points */
		const LinearGradient* m_active_gradient = nullptr;
		struct GradientSegment
		{
			uint16_t m_start_offset = 0;
			uint16_t m_end_offset = 0;
			uint32_t m_start_color = 0;
			uint32_t m_end_color = 0;
			int64_t m_start_alpha = 0;
			int64_t m_start_red = 0;
			int64_t m_start_green = 0;
			int64_t m_start_blue = 0;
			int64_t m_alpha_slope_q16 = 0;
			int64_t m_red_slope_q16 = 0;
			int64_t m_green_slope_q16 = 0;
			int64_t m_blue_slope_q16 = 0;
			bool m_opaque = false;
		};
		Vector<GradientSegment> m_gradient_segments;
		Coord m_gradient_start_x = 0;
		Coord m_gradient_start_y = 0;
		Coord m_gradient_axis_x = 0;
		Coord m_gradient_axis_y = 0;
		int64_t m_gradient_axis_length_squared = 0;
		int64_t m_gradient_pixel_step_q16 = 0;

		/** Apply common outline transformations: translate to center, rotate, translate to position.
		@param outline FreeType outline to transform
		@param position Target position (Q6)
		@param margin Margin to apply
		@param center Center of rotation (Q6)
		@param angle Rotation angle in Q6 */
		void apply_outline_transforms(FT_Outline & outline, const Point & position, const Margin & margin, const Point & center, Coord angle);

		/** Transform a rectangle with the same logic as Outline rendering.
		Applies: translate(-(center+margin)), rotate(angle), translate(position), then scale.
		@param rect_w Rectangle width in Q6
		@param rect_h Rectangle height in Q6
		@param position Target position
		@param margin Margin to apply
		@param center Center of rotation
		@param angle Rotation angle in Q6
		@param out_min_x Output: min X of bounding box (screen pixels)
		@param out_min_y Output: min Y of bounding box (screen pixels) */
		void transform_rect(Coord origin_x, Coord origin_y, Dim rect_w, Dim rect_h, const Point & position, const Margin & margin, const Point & center, Coord angle, Coord & out_min_x, Coord & out_min_y);

		/** Draw one raster span using the active linear gradient. */
		void draw_gradient_span(int y, const FT_Span& span);

		/** Interpolate one precomputed gradient segment at a signed Q16 position. */
		uint32_t gradient_color(int64_t position_q16, uint32_t segment_index) const;
/// @endcond
	};
}
