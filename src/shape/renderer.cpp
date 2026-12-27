#include "berialdraw_imp.hpp"

using namespace berialdraw;

namespace
{
	// Compute numerator/denominator in signed Q16 without multiplying numerator by 65536.
	static int64_t ratio_q16(int64_t numerator, int64_t denominator)
	{
		int64_t result = 0;
		if (denominator != 0)
		{
			int64_t whole = numerator / denominator;
			int64_t remainder = numerator % denominator;
			result = whole * 65536 + (remainder * 65536) / denominator;
		}
		return result;
	}
}

static Coord scaled_coord(Coord value, Dim scale)
{
	int64_t product = (int64_t)value * (int64_t)scale;
	int64_t result = product >> 6;
	if (result > INT32_MAX) { result = INT32_MAX; }
	if (result < INT32_MIN) { result = INT32_MIN; }
	return (Coord)result;
}

static Dim scaled_dimension(Dim value, Dim scale)
{
	uint64_t result = ((uint64_t)value * scale) >> 6;
	return (Dim)(result > UINT32_MAX ? UINT32_MAX : result);
}

extern "C"
{
	#include "ft_system.c"
}

// FreeType span callback that routes spans to a ClipMask instead of the framebuffer
static void clip_vector(int y, int count, const FT_Span * spans, void * user)
{
	if (user)
	{
		reinterpret_cast<ClipMask*>(user)->add_span_row(y, count, spans);
	}
}

inline uint32_t compute_alpha(uint8_t a_, uint32_t b_) 
{
	return ((((a_)+1)*(b_))>>8) ;
}

Renderer::~Renderer()
{
	ft_grays_vector_raster.raster_done(m_raster);
	delete m_region;
	delete m_pool;
}

Renderer::Renderer(Dim width, Dim height, Dim scale, uint32_t pool_size)
{
	m_color = 0;
	m_region = new Region;
	m_scale = scale;
	m_size.set(width, height);

	m_pool = new uint8_t[sizeof(gray_TWorker) + pool_size]();
	m_pool_size = sizeof(gray_TWorker) + pool_size;

	memset(&m_params, 0, sizeof(m_params));
	ft_grays_vector_raster.raster_new(&FtSystemAllocator, &m_raster);

	m_params.target = 0;
	m_params.flags = FT_RASTER_FLAG_AA | FT_RASTER_FLAG_DIRECT;
	m_params.gray_spans = (FT_SpanFunc)draw_vector;
	m_params.user = this;
	m_params.clip_box.xMin = 0;
	m_params.clip_box.xMax = (width*m_scale)>>6;
	m_params.clip_box.yMin = 0;
	m_params.clip_box.yMax = (height*m_scale)>>6;
}

void Renderer::clear()
{
	UIManager::framebuf()->clear();
}

uint32_t Renderer::color()
{
	return m_color;
}

/** Set the drawing region
@param region Reference to the Region object */
void Renderer::region(Region& region)
{
	*m_region = region;
}

Region & Renderer::region()
{
	return *m_region;
}

void Renderer::draw_line(Coord x, Coord y, uint32_t length, uint32_t coverage, uint32_t alpha, uint32_t color)
{
	Framebuf * framebuf = UIManager::framebuf();

	// Proceed only if there is something to draw
	if (coverage && framebuf && alpha)
	{
		// Combine the base color with the computed alpha value
		uint32_t pixel_color = color | (compute_alpha(alpha, coverage) << 24);
		Dim add = 0;

		if (((int64_t)x * 64) % m_scale)
		{
			add = m_scale>>6;
		}
		if (((uint64_t)length << 6) % m_scale)
		{
			add += m_scale>>6;
		}

		// Check if the horizontal line is fully within the drawable region
		Overlap draw = m_region->is_inside_scale(x, y, length+add, m_scale >> 6, m_scale, alpha);

		if (draw == Overlap::IN)
		{
			// Draw the entire line in one go
			framebuf->paint_rect(x, y, length, 1, pixel_color);
		}
		else if (draw == Overlap::PART)
		{
			// The line is partially visible, so we draw it in segments
			uint32_t step = 64;
			uint32_t pos  = 0;
			uint32_t len  = step;

			// Iterate over the line in chunks
			for (pos = 0; pos < length; pos += step)
			{
				// Adjust the length for the last segment if needed
				if ((length - pos) <= step)
				{
					len = (length - pos);
				}

				// Check if the current segment is fully visible
				draw = m_region->is_inside_scale(x + pos, y, len+add, m_scale >> 6, m_scale, alpha);
				if (draw == Overlap::IN)
				{
					// Draw the visible segment
					framebuf->paint_rect(x + pos, y, len, 1, pixel_color);
				}
				else if (draw == Overlap::PART)
				{
					// Segment is partially visible, draw pixel by pixel
					for (uint32_t i = 0; i < len; i++)
					{
						if (m_region->is_inside_scale((x + i + pos), y, 1, 1, m_scale, alpha) != Overlap::OUT)
						{
							// Draw individual visible pixel
							framebuf->pixel(x + i + pos, y, pixel_color);
						}
					}
				}
				else
				{
					// Check if the rest of the line is completely outside the drawable region
					draw = m_region->is_inside_scale(x + pos, y, length - pos+add, m_scale >> 6, m_scale, alpha);

					// If so, stop drawing
					if (draw == Overlap::OUT)
					{
						break;
					}
				}
			}
		}
	}
}

/** Fill rectangle */
void Renderer::fillrect(Coord x, Coord y, Dim width, Dim height, uint32_t color)
{
	// Get color and alpha
	uint32_t col   = color & 0x00FFFFFF;
	uint32_t alpha = color >> 24;

	x      = scaled_coord(x, m_scale);
	y      = scaled_coord(y, m_scale);
	width  = scaled_dimension(width, m_scale);
	height = scaled_dimension(height, m_scale);

	// If the buffer is visible
	if(m_region->is_inside_scale(x, y, width, height, m_scale, alpha) != Overlap::OUT)
	{
		// Fill rectangle
		for (uint32_t row = 0; row < height; row++)
		{
			// Fill line
			draw_line(x, y+row, width, 255, alpha, col);
		}
	}
}

void Renderer::paint(int y, int count, const FT_Span* spans)
{
	uint32_t color = m_color & 0x00FFFFFF;
	uint32_t alpha = m_color >> 24;

	for (; count > 0; count--, spans++)
	{
		if (m_active_gradient)
		{
			draw_gradient_span(y, *spans);
		}
		else
		{
			draw_line(spans->x, y, spans->len, spans->coverage, alpha, color);
		}
	}
}

void Renderer::draw_buffer(Coord x_, Coord y_, const uint8_t * buffer, Dim width, Dim height, uint32_t color)
{
	// Get color and alpha
	uint32_t col   = color & 0x00FFFFFF;
	uint32_t alpha = color >> 24;

	Coord x = (x_ * (Coord)m_scale) >> 12;
	Coord y = (y_ * (Coord)m_scale) >> 12;

	// If the buffer is visible
	if(m_region->is_inside_scale(x, y, width, height, m_scale, alpha) != Overlap::OUT)
	{
		// For each bitmap pixel draw it
		for (uint32_t row = 0; row < height; row++)
		{
			for (uint32_t column = 0; column < width; column++)
			{
				uint8_t coverage = buffer[(row * width) + column];

				// If pixel is not transparent
				if(coverage)
				{
					uint32_t length = 1;
					const uint8_t * buf = &(buffer[(row * width) + column + length]);

					// Count all other pixels with same color in the row
					while ((column + length) < width && *buf == coverage)
					{
						buf++;
						length++;
					}

					// Draw line
					draw_line(x+column, y+row, length, coverage, alpha, col);
					column += (length-1);
				}
			}
		}
	}
}

void Renderer::draw(const Shape & shape, const Point & shift)
{
	// Copy and create polygon
	Polygon copy_poly(shape.polygon());
	draw_outline(shape.position(), shape.margin(), shift, shape.center(), shape.color(),
		shape.angle_q6(), copy_poly.outline(), shape.linear_gradient());
}

/** Interpolate one precomputed premultiplied ARGB segment using integer arithmetic. */
uint32_t Renderer::gradient_color(int64_t position_q16, uint32_t segment_index) const
{
	uint32_t result = 0;
	if (m_gradient_segments.size() > 0)
	{
		const GradientSegment& segment = m_gradient_segments[(int32_t)segment_index];
		int64_t start_position_q16 = (int64_t)segment.m_start_offset << 16;
		int64_t end_position_q16 = (int64_t)segment.m_end_offset << 16;
		if (segment.m_end_offset == segment.m_start_offset)
		{
			result = segment.m_end_color;
		}
		else if (position_q16 <= start_position_q16)
		{
			result = segment.m_start_color;
		}
		else if (position_q16 >= end_position_q16)
		{
			result = segment.m_end_color;
		}
		else
		{
			int64_t local_position_q16 = position_q16 - start_position_q16;
			auto interpolate = [local_position_q16](int64_t start, int64_t slope_q16) -> uint32_t
			{
				int64_t delta = slope_q16 * local_position_q16;
				int64_t rounded_delta = delta >= 0 ?
					(delta + (1LL << 31)) >> 32 :
					-(((-delta) + (1LL << 31)) >> 32);
				int64_t value = start + rounded_delta;
				return (uint32_t)(value < 0 ? 0 : value);
			};

			uint32_t alpha = interpolate(segment.m_start_alpha, segment.m_alpha_slope_q16);
			uint32_t red = interpolate(segment.m_start_red, segment.m_red_slope_q16);
			uint32_t green = interpolate(segment.m_start_green, segment.m_green_slope_q16);
			uint32_t blue = interpolate(segment.m_start_blue, segment.m_blue_slope_q16);
			if (segment.m_opaque == false && alpha > 0)
			{
				red = (red + alpha / 2) / alpha;
				green = (green + alpha / 2) / alpha;
				blue = (blue + alpha / 2) / alpha;
			}
			result = (alpha << 24) | (red << 16) | (green << 8) | blue;
		}
	}
	return result;
}

/** Paint one FreeType span with a linear gradient. */
void Renderer::draw_gradient_span(int y, const FT_Span& span)
{
	Framebuf* framebuf = UIManager::framebuf();
	if (m_active_gradient && framebuf && m_gradient_segments.size() > 0 && span.len > 0)
	{
		int64_t logical_x = (((int64_t)span.x * 64 + 32) * 64) / m_scale;
		int64_t logical_y = (((int64_t)y * 64 + 32) * 64) / m_scale;
		int64_t dot = (logical_x - m_gradient_start_x) * m_gradient_axis_x +
			(logical_y - m_gradient_start_y) * m_gradient_axis_y;
		int64_t position_q16 = ratio_q16(dot * LinearGradient::MAX_VALUE,
			m_gradient_axis_length_squared);
		uint32_t segment_index = 0;
		const int64_t maximum_position_q16 = (int64_t)LinearGradient::MAX_VALUE << 16;
		if (position_q16 < 0)
		{
			position_q16 = 0;
		}
		else if (position_q16 > maximum_position_q16)
		{
			position_q16 = maximum_position_q16;
		}
		while (segment_index + 1 < m_gradient_segments.size() &&
			position_q16 >= ((int64_t)m_gradient_segments[(int32_t)segment_index + 1].m_start_offset << 16))
		{
			segment_index++;
		}
		int64_t position_step_q16 = m_gradient_pixel_step_q16;
		Dim clip_add = 0;
		if (((int64_t)span.x * 64) % m_scale)
		{
			clip_add = m_scale >> 6;
		}
		if (((uint64_t)span.len << 6) % m_scale)
		{
			clip_add += m_scale >> 6;
		}
		Overlap span_overlap = m_region->is_inside_scale(span.x, y, span.len + clip_add,
			m_scale >> 6, m_scale, 255);
		if (position_step_q16 == 0)
		{
			uint32_t color = gradient_color(position_q16, segment_index);
			if ((color >> 24) > 0)
			{
				draw_line(span.x, y, span.len, span.coverage, color >> 24, color & 0x00FFFFFF);
			}
		}
		else if (span_overlap != Overlap::OUT)
		{
			if (span_overlap == Overlap::IN)
			{
				for (uint32_t index = 0; index < span.len; index++)
				{
					int64_t clamped_position = position_q16 < 0 ? 0 :
						(position_q16 > maximum_position_q16 ? maximum_position_q16 : position_q16);
					while (segment_index > 0 &&
						clamped_position < ((int64_t)m_gradient_segments[(int32_t)segment_index].m_start_offset << 16))
					{
						segment_index--;
					}
					while (segment_index + 1 < m_gradient_segments.size() &&
						clamped_position >= ((int64_t)m_gradient_segments[(int32_t)segment_index + 1].m_start_offset << 16))
					{
						segment_index++;
					}
					uint32_t color = gradient_color(clamped_position, segment_index);
					uint32_t alpha = compute_alpha((uint8_t)(color >> 24), span.coverage);
					if (alpha > 0)
					{
						framebuf->pixel(span.x + (Coord)index, y,
							(color & 0x00FFFFFF) | (alpha << 24));
					}
					position_q16 += position_step_q16;
				}
			}
			else
			{
				for (uint32_t index = 0; index < span.len; index++)
				{
					int64_t clamped_position = position_q16 < 0 ? 0 :
						(position_q16 > maximum_position_q16 ? maximum_position_q16 : position_q16);
					while (segment_index > 0 &&
						clamped_position < ((int64_t)m_gradient_segments[(int32_t)segment_index].m_start_offset << 16))
					{
						segment_index--;
					}
					while (segment_index + 1 < m_gradient_segments.size() &&
						clamped_position >= ((int64_t)m_gradient_segments[(int32_t)segment_index + 1].m_start_offset << 16))
					{
						segment_index++;
					}
					uint32_t color = gradient_color(clamped_position, segment_index);
					uint32_t alpha = compute_alpha((uint8_t)(color >> 24), span.coverage);
					if (alpha > 0 && m_region->is_inside_scale(span.x + (Coord)index, y, 1, 1, m_scale, (uint8_t)alpha) != Overlap::OUT)
					{
						framebuf->pixel(span.x + (Coord)index, y,
							(color & 0x00FFFFFF) | (alpha << 24));
					}
					position_q16 += position_step_q16;
				}
			}
		}
	}
}

// Build a clip mask from a shape outline using the same transforms as draw()
void Renderer::build_clip_from_shape(const Shape & shape, const Point & shift, ClipMask & mask)
{
	mask.clear();

	// Copy polygon so transforms don't mutate the original
	Polygon      copy_poly(shape.polygon());
	Outline &    out     = copy_poly.outline();
	FT_Outline & outline = out.get();

	// Apply zoom if present
	if (out.zoom_q6() != 1 << 6)
	{
		FT_Matrix matrix;
		matrix.xx = (FT_Fixed)out.zoom_q6() << 10;
		matrix.xy = 0;
		matrix.yx = 0;
		matrix.yy = (FT_Fixed)out.zoom_q6() << 10;
		FT_Outline_Transform(&outline, &matrix);
	}

	// Build position with shift
	Point pos;
	pos.x_q6(shape.position().x_q6() + shift.x_q6());
	pos.y_q6(shape.position().y_q6() + shift.y_q6());

	// Apply common transforms (center, rotation, translation)
	apply_outline_transforms(outline, pos, shape.margin(), shape.center(), shape.angle_q6());

	// Apply scale (same as draw_outline step 4)
	if (m_scale != 1 << 6)
	{
		FT_Matrix matrix;
		matrix.xx = (FT_Fixed)m_scale << 10;
		matrix.xy = 0;
		matrix.yx = 0;
		matrix.yy = (FT_Fixed)m_scale << 10;
		FT_Outline_Transform(&outline, &matrix);
	}

	// Rasterize with clip mask callback
	m_params.gray_spans = (FT_SpanFunc)clip_vector;
	m_params.user       = &mask;
	m_params.source     = &outline;

	ft_grays_vector_raster.raster_reset(m_raster, m_pool, (unsigned long)m_pool_size);
	ft_grays_vector_raster.raster_render(m_raster, &m_params);

	// Restore drawing callback
	m_params.gray_spans = (FT_SpanFunc)draw_vector;
	m_params.user       = this;

	mask.finalize();
}

/** Apply common outline transformations: translate to center, rotate, translate to position.
This is the core transform logic shared by draw() and transform_rect(). */
void Renderer::apply_outline_transforms(FT_Outline & outline, const Point & position, const Margin & margin, const Point & center, Coord angle)
{
	// Add margins
	Coord dx = margin.left_q6();
	Coord dy = margin.top_q6();

	// Position + margin
	Coord x = position.x_q6() + dx;
	Coord y = position.y_q6() + dy;

	// Step 1: Move to rotation center
	FT_Outline_Translate(&outline, -(center.x_q6() + dx), -(center.y_q6() + dy));

	// Step 2: Apply rotation if needed
	if (angle != 0)
	{
		FT_Matrix rotation = vector_matrix((angle << 10));
		FT_Outline_Transform(&outline, &rotation);
	}

	// Step 3: Translate to final position
	if (x != 0 || y != 0)
	{
		FT_Outline_Translate(&outline, x, y);
	}
}

/** Transform a rectangle using the same FT_Outline logic as draw().
Creates a 4-point outline, applies the same transformations (including scale), then extracts bounding box.
origin_x/origin_y allow placing the rect at an offset in the widget's local coordinate system (for centering). */
void Renderer::transform_rect(Coord origin_x, Coord origin_y, Dim rect_w, Dim rect_h, const Point & position, const Margin & margin, const Point & center, Coord angle, Coord & out_min_x, Coord & out_min_y)
{
	// Create a 4-point outline representing the rectangle (with optional origin offset)
	FT_Vector points[4];
	points[0].x = origin_x;                     points[0].y = origin_y;
	points[1].x = origin_x + (Coord)rect_w;     points[1].y = origin_y;
	points[2].x = origin_x + (Coord)rect_w;     points[2].y = origin_y + (Coord)rect_h;
	points[3].x = origin_x;                     points[3].y = origin_y + (Coord)rect_h;

	unsigned char tags[4] = {FT_CURVE_TAG_ON, FT_CURVE_TAG_ON, FT_CURVE_TAG_ON, FT_CURVE_TAG_ON};
	unsigned short contours[1] = {3};  // Last point index of contour

	FT_Outline outline;
	outline.n_contours = 1;
	outline.n_points = 4;
	outline.points = points;
	outline.tags = tags;
	outline.contours = contours;
	outline.flags = 0;

	// Apply common transformations (steps 1-3)
	apply_outline_transforms(outline, position, margin, center, angle);

	// Step 4: Apply scale (same as draw() after export)
	if (m_scale != 1 << 6)
	{
		FT_Matrix matrix;
		matrix.xx = (FT_Fixed)m_scale << 10;
		matrix.xy = 0;
		matrix.yx = 0;
		matrix.yy = (FT_Fixed)m_scale << 10;
		FT_Outline_Transform(&outline, &matrix);
	}

	// Extract bounding box from transformed points (now in screen coordinates)
	out_min_x = points[0].x >> 6;  // Convert from Q6 to screen pixels
	out_min_y = points[0].y >> 6;
	for (int i = 1; i < 4; i++)
	{
		Coord px = points[i].x >> 6;
		Coord py = points[i].y >> 6;
		if (px < out_min_x) out_min_x = px;
		if (py < out_min_y) out_min_y = py;
	}
}

void Renderer::draw_image(const Point & position, const Size & size, const Point & center, const Margin & margin, Coord angle, ImageItem* item, ImageFitMode fit_mode, uint8_t alpha)
{
	Framebuf * framebuf = UIManager::framebuf();
	
	bool should_draw = false;
	Coord sx = 0, sy = 0;
	uint32_t rot_w = 0, rot_h = 0;
	const uint32_t* pixels = nullptr;

	// Validation phase
	if (framebuf && item && item->is_valid() && alpha > 0 && size.width_q6() > 0 && size.height_q6() > 0)
	{
		// Calculate screen dimensions
		uint32_t size_px_w = size.width_q6() >> 6;
		uint32_t size_px_h = size.height_q6() >> 6;
		uint32_t scale_factor = m_scale >> 6;
		uint32_t final_w = size_px_w * scale_factor;
		uint32_t final_h = size_px_h * scale_factor;

		if (final_w > 0 && final_h > 0)
		{
			// Compute fitted image dimensions in logical pixels
				Size fit_lpx_size;
				ImageProcessor::compute_fit_size(item->source_size(),
					Size(size_px_w, size_px_h), fit_mode, fit_lpx_size);
				uint32_t fit_lpx_w = fit_lpx_size.width();
				uint32_t fit_lpx_h = fit_lpx_size.height();
			// Centering offset in Q6 (image within widget area)
			Coord off_x = (Coord)(size.width_q6()  - (fit_lpx_w << 6)) / 2;
			Coord off_y = (Coord)(size.height_q6() - (fit_lpx_h << 6)) / 2;

			// Transform fitted image rect with centering offset
			transform_rect(off_x, off_y, (Dim)(fit_lpx_w << 6), (Dim)(fit_lpx_h << 6),
				position, margin, center, angle, sx, sy);

			// Get pre-rotated pixels from cache
				Size rot_size;
				pixels = item->get_pixels(angle, Size(final_w, final_h), fit_mode, rot_size);
				rot_w = rot_size.width();
				rot_h = rot_size.height();
			// Finalize drawing conditions
			if (pixels && rot_w > 0 && rot_h > 0 && 
				m_region->is_inside_scale(sx, sy, rot_w, rot_h, m_scale, alpha) != Overlap::OUT)
			{
				should_draw = true;
			}
		}
	}

	// Export image to SVG if exporter active
	if (item && UIManager::exporter())
	{
		// Compute area top-left: position is reference point, center is offset to widget origin
		int32_t svg_x = (int32_t)((position.x_q6() - center.x_q6()) >> 6);
		int32_t svg_y = (int32_t)((position.y_q6() - center.y_q6()) >> 6);

		// Rotation center offset from area top-left (includes margin)
		int32_t svg_cx = (int32_t)((center.x_q6() + (Coord)margin.left_q6()) >> 6);
		int32_t svg_cy = (int32_t)((center.y_q6() + (Coord)margin.top_q6()) >> 6);

		UIManager::exporter()->add_image_file(
			item->filename().c_str(),
			svg_x,
			svg_y,
			(uint32_t)(size.width_q6() >> 6),
			(uint32_t)(size.height_q6() >> 6),
			alpha,
			fit_mode,
			item->source_size().width(),
			item->source_size().height(),
			angle,
			svg_cx,
			svg_cy);
	}

	// Single point of exit: perform drawing
	if (should_draw)
	{
		for (uint32_t py = 0; py < rot_h; py++)
		{
			for (uint32_t px = 0; px < rot_w; px++)
			{
				uint32_t pixel = pixels[py * rot_w + px];
				uint8_t pixel_alpha = (uint8_t)((pixel >> 24) & 0xFF);

				// Combine pixel alpha with widget alpha
				uint8_t final_alpha = (uint8_t)(((uint32_t)pixel_alpha * (uint32_t)alpha) / 255);

				if (final_alpha > 0)
				{
					uint32_t col = (pixel & 0x00FFFFFF);
					draw_line(sx + px, sy + py, 1, 255, final_alpha, col);
				}
			}
		}
	}
}

void Renderer::draw_outline(const Point & position, const Margin & margin, const Point & shift,
	const Point & center, uint32_t color, Coord angle_, Outline & out, const LinearGradient* gradient)
{
	FT_Outline & outline = out.get();
	m_color = color;
	m_active_gradient = gradient && gradient->valid() ? gradient : nullptr;
	m_gradient_segments.clear();
	m_params.gray_spans = (FT_SpanFunc)draw_vector;

	// If the polygon must be zoomed
	if (out.zoom_q6() != 1<< 6)
	{
		FT_Matrix matrix;
		matrix.xx = (FT_Fixed)out.zoom_q6() << 10;
		matrix.xy = 0;
		matrix.yx = 0;
		matrix.yy = (FT_Fixed)out.zoom_q6() << 10;
		FT_Outline_Transform(&outline, &matrix);
	}

	// Create position with shift included
	Point pos_with_shift;
	pos_with_shift.x_q6(position.x_q6() + shift.x_q6());
	pos_with_shift.y_q6(position.y_q6() + shift.y_q6());

	// Apply common transformations (steps 1-3)
	apply_outline_transforms(outline, pos_with_shift, margin, center, angle_);
	if (m_active_gradient && outline.n_points > 0)
	{
		Coord min_x = outline.points[0].x;
		Coord max_x = outline.points[0].x;
		Coord min_y = outline.points[0].y;
		Coord max_y = outline.points[0].y;
		for (int32_t index = 1; index < outline.n_points; index++)
		{
			if (outline.points[index].x < min_x) min_x = outline.points[index].x;
			if (outline.points[index].x > max_x) max_x = outline.points[index].x;
			if (outline.points[index].y < min_y) min_y = outline.points[index].y;
			if (outline.points[index].y > max_y) max_y = outline.points[index].y;
		}
		const GradientPoint& start = m_active_gradient->start();
		const GradientPoint& end = m_active_gradient->end();
		int64_t width = (int64_t)max_x - min_x;
		int64_t height = (int64_t)max_y - min_y;
		m_gradient_start_x = (Coord)(min_x + (width * start.x) / LinearGradient::MAX_VALUE);
		m_gradient_start_y = (Coord)(min_y + (height * start.y) / LinearGradient::MAX_VALUE);
		Coord gradient_end_x = (Coord)(min_x + (width * end.x) / LinearGradient::MAX_VALUE);
		Coord gradient_end_y = (Coord)(min_y + (height * end.y) / LinearGradient::MAX_VALUE);
		m_gradient_axis_x = gradient_end_x - m_gradient_start_x;
		m_gradient_axis_y = gradient_end_y - m_gradient_start_y;
		m_gradient_axis_length_squared = (int64_t)m_gradient_axis_x * m_gradient_axis_x +
			(int64_t)m_gradient_axis_y * m_gradient_axis_y;
		int64_t pixel_step_q16 = ((int64_t)4096 * 65536) / m_scale;
		m_gradient_pixel_step_q16 = m_gradient_axis_length_squared > 0 ?
			((int64_t)m_gradient_axis_x * pixel_step_q16 * LinearGradient::MAX_VALUE) /
			m_gradient_axis_length_squared : 0;

		uint32_t stop_count = m_active_gradient->stop_count();
		for (uint32_t index = 0; index + 1 < stop_count; index++)
		{
			GradientStop left = m_active_gradient->stop(index);
			GradientStop right = m_active_gradient->stop(index + 1);
			left.color = UIManager::colors()->color(left.color);
			right.color = UIManager::colors()->color(right.color);
			GradientSegment segment;
			segment.m_start_offset = left.offset;
			segment.m_end_offset = right.offset;
			segment.m_start_color = left.color;
			segment.m_end_color = right.color;
			uint32_t left_alpha = left.color >> 24;
			uint32_t right_alpha = right.color >> 24;
			segment.m_opaque = left_alpha == 255 && right_alpha == 255;
			segment.m_start_alpha = left_alpha;
			segment.m_start_red = (left.color >> 16) & 0xFF;
			segment.m_start_green = (left.color >> 8) & 0xFF;
			segment.m_start_blue = left.color & 0xFF;
			if (segment.m_opaque == false)
			{
				segment.m_start_red *= left_alpha;
				segment.m_start_green *= left_alpha;
				segment.m_start_blue *= left_alpha;
			}
			uint32_t distance = right.offset - left.offset;
			if (distance > 0)
			{
				segment.m_alpha_slope_q16 = ((int64_t)((int32_t)right_alpha - (int32_t)left_alpha) * 65536) / distance;
				int64_t right_red = (right.color >> 16) & 0xFF;
				int64_t right_green = (right.color >> 8) & 0xFF;
				int64_t right_blue = right.color & 0xFF;
				if (segment.m_opaque == false)
				{
					right_red *= right_alpha;
					right_green *= right_alpha;
					right_blue *= right_alpha;
				}
				segment.m_red_slope_q16 = ((right_red - segment.m_start_red) * 65536) / distance;
				segment.m_green_slope_q16 = ((right_green - segment.m_start_green) * 65536) / distance;
				segment.m_blue_slope_q16 = ((right_blue - segment.m_start_blue) * 65536) / distance;
			}
			m_gradient_segments.push_back(segment);
		}
		if (m_gradient_axis_length_squared == 0)
		{
			m_active_gradient = nullptr;
			m_gradient_segments.clear();
		}
	}

	// If export svg required
	if (UIManager::exporter())
	{
		if (m_active_gradient)
		{
			UIManager::exporter()->add_gradient_path(out, m_color, *m_active_gradient);
		}
		else
		{
			UIManager::exporter()->add_path(out, m_color);
		}
	}

	// If the scale different than 1 defined (step 4)
	if (m_scale != 1<<6)
	{
		// Resize the polygon according to the render scale
		FT_Matrix matrix;
		matrix.xx = (FT_Fixed)m_scale << 10;
		matrix.xy = 0;
		matrix.yx = 0;
		matrix.yy = (FT_Fixed)m_scale << 10;
		FT_Outline_Transform(&outline, &matrix);
	}

	// Render shape
	m_params.source = &outline;
	ft_grays_vector_raster.raster_reset(m_raster, m_pool, (unsigned long)m_pool_size);
	ft_grays_vector_raster.raster_render(m_raster, &m_params);
	m_active_gradient = nullptr;
	m_gradient_segments.clear();
}

/** Get the scale factor for screen resolution. A value of 64 corresponds to a scale factor of 1 (1 << 6).
@return The current scale factor. */
Dim Renderer::scale_q6()
{
	return m_scale;
}

/** Get the scale factor for screen resolution. 
@return The current scale factor. */
Dim Renderer::scale()
{
	return m_scale>>6;
}

/** Return the renderer size 
@return size */
Size Renderer::size() const
{
	return m_size;
}


