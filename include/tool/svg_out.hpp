struct FT_Outline_;
typedef struct FT_Outline_ FT_Outline;

struct FT_Vector_;
typedef struct FT_Vector_ FT_Vector;

namespace berialdraw
{
	/** Class used to serialize bezier path in svg format */
	class SvgOut : public Exporter
	{
	public:
		/** Create an SVG exporter.
		@param filename Optional filename for the SVG export.
		@param text_vectorized If true, export text as individual vectorized glyphs; otherwise, export each complete string as an SVG text element. */
		SvgOut(const char * filename = 0, bool text_vectorized=false);

		/** Destructor */
		~SvgOut() override;

		/** Set the svg size 
		@param size Size of the SVG */
		void size(const Size & size) override;

		/** Add path in svg 
		@param outline Outline of the path
		@param color Color of the path */
		void add_path(Outline & outline, uint32_t color) override;

		/** Add a path filled with a linear gradient. */
		void add_gradient_path(Outline & outline, uint32_t fallback_color,
			const LinearGradient& gradient) override;

		/** Add text in svg 
		@param position Position of the text
		@param size Size of the text
		@param center Center point of the text
		@param margin Margin around the text
		@param angle Angle of the text
		@param text Text to be added
		@param font Font of the text
		@param color Color of the text */
		void add_text(const Point & position, const Size & size, const Point & center, const Margin & margin, Coord angle, const String & text, const Font & font, uint32_t color) override;

		/** Add image in svg from original image file (PNG, JPEG)
		@param filename Path to the image file
		@param x X position in the SVG (in logical pixels)
		@param y Y position in the SVG (in logical pixels)
		@param display_width Display width in the SVG (in logical pixels)
		@param display_height Display height in the SVG (in logical pixels)
		@param alpha Global alpha (0-255)
		@param fit_mode How the image fits in its area
		@param src_width Source image width in pixels
		@param src_height Source image height in pixels
		@param angle Rotation angle (in Q6 degrees)
		@param center_x X coordinate of the rotation center (in logical pixels)
		@param center_y Y coordinate of the rotation center (in logical pixels) */
		void add_image_file(const char * filename, int32_t x, int32_t y, uint32_t display_width, uint32_t display_height, uint8_t alpha, ImageFitMode fit_mode = FIT, uint32_t src_width = 0, uint32_t src_height = 0, Coord angle = 0, int32_t center_x = 0, int32_t center_y = 0) override;

		/** Open clipping and group 
		@param position Position of the group
		@param size Size of the group */
		void open_group(const Point & position, const Size & size) override;

		/** Close clipping and group */
		void close_group() override;

		/** Get the content of svg generated 
		@return Content of the SVG as a String */
		const String & get();

		/** Close svg 
		@param crc32 CRC32 checksum for the SVG */
		void close(uint32_t crc32) override;

	protected:
		/** Indicates whether text should be exported as individual vectorized glyphs or as a text string.
		@return true to export each character as vector paths, or false to export the complete string as text. */
		bool is_text_vectorized() const override;

		/** Add text in svg 
		@param position Position of the text
		@param size Size of the text
		@param center Center point of the text
		@param margin Margin around the text
		@param angle Angle of the text
		@param text Text to be added
		@param font Font of the text
		@param color Color of the text */
		virtual void add_text_line(const Point & position, const Size & size, const Point & center, const Margin & margin, Coord angle, const String & text, const Font & font, uint32_t color);


		/** Add value to the string 
		@param str String to add value to
		@param value Value to be added */
		static void add_value(String & str, int32_t value);

		/** Add vector to the string 
		@param str String to add vector to
		@param vector Vector to be added */
		static void add_vector(String & str, const FT_Vector* vector);

		/** Move to a point 
		@param to Point to move to
		@param user User data
		@return Status of the operation */
		static int move_to(const FT_Vector* to, void* user);

		/** Draw a line to a point 
		@param to Point to draw line to
		@param user User data
		@return Status of the operation */
		static int line_to(const FT_Vector* to, void* user);

		/** Draw a conic curve to a point 
		@param control Control point for the curve
		@param to Point to draw curve to
		@param user User data
		@return Status of the operation */
		static int conic_to(const FT_Vector* control, const FT_Vector* to, void* user);

		/** Draw a cubic curve to a point 
		@param control1 First control point for the curve
		@param control2 Second control point for the curve
		@param to Point to draw curve to
		@param user User data
		@return Status of the operation */
		static int cubic_to(const FT_Vector* control1, const FT_Vector* control2, const FT_Vector* to, void* user);

	protected:
/// @cond DOXYGEN_IGNORE
		String  m_content;        /**< Content of the SVG */
		bool    m_closed = false; /**< Flag to indicate if SVG is closed */
		String  m_filename;       /**< Filename for the SVG export */
		int32_t m_id = 0;         /**< ID counter for elements in the SVG */
		bool m_text_vectorized = false; /**< Indicates if text is vectorized */
/// @endcond
	};
}
