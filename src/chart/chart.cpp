#include "berialdraw_imp.hpp"

using namespace berialdraw;

static const Coord ONE_PIXEL = 1 << 6;

// Constructor
Chart::Chart(Canvas * canvas, size_t shape_size):
	Shape(canvas, shape_size),
	m_polygon(0)
{
	m_font_modified = 1;
	m_text_color = (uint32_t)Color::SHAPE_COLOR;
	font_size(String("medium"));
}

// Destructor, destroys all series
Chart::~Chart()
{
	for (uint32_t i = 0; i < m_series.size(); i++)
	{
		delete m_series[i];
	}
	m_series.clear();
}

// Get a color of the default palette
uint32_t Chart::palette_color(uint32_t index)
{
	uint32_t palette_size = (uint32_t)(Color::LAST_PALETTE_COLOR - Color::FIRST_PALETTE_COLOR + 1);
	return (uint32_t)Color::FIRST_PALETTE_COLOR + (index % palette_size);
}

// Redraw the chart
void Chart::invalidate_chart()
{
	Shape * shape = this;
	UIManager::invalidator()->dirty(shape, Invalidator::GEOMETRY);
}

// Set the title of the chart
void Chart::title(const String & value)
{
	text(value);
}

// Get the title of the chart
const String & Chart::title()
{
	return text();
}

// Create a new series owned by the chart
ChartSeries * Chart::add_series(const String & name, uint32_t color)
{
	if (color == 0)
	{
		color = palette_color(m_series.size());
	}
	ChartSeries * result = new ChartSeries(this, name, color);
	m_series.push_back(result);
	invalidate_chart();
	return result;
}

// Get a series
ChartSeries * Chart::series(uint32_t index) const
{
	ChartSeries * result = 0;
	if (index < m_series.size())
	{
		result = m_series[index];
	}
	return result;
}

// Get the quantity of series
uint32_t Chart::series_count() const
{
	return m_series.size();
}

// Remove and destroy a series
void Chart::remove_series(uint32_t index)
{
	if (index < m_series.size())
	{
		delete m_series[index];
		m_series.remove(index);
		invalidate_chart();
	}
}

// Append a category
void Chart::category(const String & label, uint32_t color)
{
	m_categories.push_back(label);
	m_category_colors.push_back(color);
	invalidate_chart();
}

// Get the quantity of categories
uint32_t Chart::category_count() const
{
	return m_categories.size();
}

// Get the label of a category
bool Chart::category_label(uint32_t index, String & label) const
{
	bool found = false;
	if (index < m_categories.size())
	{
		label = m_categories[index];
		found = true;
	}
	return found;
}

// Get the color of a category
uint32_t Chart::category_color(uint32_t index) const
{
	uint32_t result = palette_color(index);
	if (index < m_category_colors.size() && m_category_colors[index] != 0)
	{
		result = m_category_colors[index];
	}
	return result;
}

// Remove all series and categories
void Chart::clear()
{
	for (uint32_t i = 0; i < m_series.size(); i++)
	{
		delete m_series[i];
	}
	m_series.clear();
	m_categories.clear();
	m_category_colors.clear();
	invalidate_chart();
}

// Get the quantity of categories displayed
uint32_t Chart::data_count() const
{
	uint32_t result = m_categories.size();
	for (uint32_t i = 0; i < m_series.size(); i++)
	{
		if (m_series[i]->count() > result)
		{
			result = m_series[i]->count();
		}
	}
	return result;
}

// Get the entries of the legend
void Chart::legend_entries(Vector<ChartLegendEntry> & entries)
{
	for (uint32_t i = 0; i < m_series.size(); i++)
	{
		ChartLegendEntry entry;
		entry.label = m_series[i]->name();
		entry.color = m_series[i]->color();
		entry.thickness = m_series[i]->thickness_q6();
		entries.push_back(entry);
	}
}

// Get the kind of swatch of the legend
ChartLegendMark Chart::legend_mark() const
{
	return CHART_LEGEND_MARK_BOX;
}

// Measure a text with a font
Size Chart::measure_text(const String & value, const Size & font)
{
	Text text(0);
	if (m_font_familly.count() > 0)
	{
		text.font_familly(m_font_familly.c_str());
	}
	text.font_size(font);
	text.text(value);
	return text.content_size();
}

// Paint a horizontal text, x and y are the top left corner
void Chart::paint_text(const Point & shift, const String & value, Coord x, Coord y, const Size & font, uint32_t color)
{
	if (value.count() > 0)
	{
		Text text(0);
		if (m_font_familly.count() > 0)
		{
			text.font_familly(m_font_familly.c_str());
		}
		text.font_size(font);
		text.text(value);
		text.color(color);
		text.position((x + 32) >> 6, (y + 32) >> 6);
		text.paint(shift);
	}
}

// Paint a text rotated around its center
void Chart::paint_text_rotated(const Point & shift, const String & value, Coord cx, Coord cy, const Size & font, uint32_t color, Coord angle)
{
	if (value.count() > 0)
	{
		Text text(0);
		if (m_font_familly.count() > 0)
		{
			text.font_familly(m_font_familly.c_str());
		}
		text.font_size(font);
		text.text(value);
		text.color(color);

		// The center of rotation of the text is placed at the requested position
		Size size = text.content_size();
		text.center_q6((Coord)(size.width_q6() >> 1), (Coord)(size.height_q6() >> 1));
		text.position_q6(cx, cy);
		text.angle(angle);
		text.paint(shift);
	}
}

// Fill a rectangle aligned on the pixels
void Chart::fill_rect(const Point & shift, Coord x, Coord y, Coord w, Coord h, uint32_t color, bool min_one)
{
	if (w > 0 && h > 0)
	{
		Coord x0 = (x + 32) >> 6;
		Coord y0 = (y + 32) >> 6;
		Coord x1 = (x + w + 32) >> 6;
		Coord y1 = (y + h + 32) >> 6;
		if (min_one)
		{
			if (x1 <= x0)
			{
				x1 = x0 + 1;
			}
			if (y1 <= y0)
			{
				y1 = y0 + 1;
			}
		}
		if (x1 > x0 && y1 > y0)
		{
			Rect rect(0);
			rect.position(x0, y0);
			rect.size((Dim)(x1 - x0), (Dim)(y1 - y0));
			rect.color(color);
			rect.paint(shift);
		}
	}
}

// Limit the drawing to a rectangle
void Chart::clip_begin(const Point & shift, const ChartRect & rect, Region & saved)
{
	saved = UIManager::renderer()->region();

	Point position;
	position.set_q6(rect.x, rect.y);
	position.move(shift);
	Size size;
	size.set_q6((Dim)rect.w, (Dim)rect.h);

	Region clipped(saved);
	clipped.intersect(Region(Area(position, size)));
	UIManager::renderer()->region(clipped);
}

// Restore the drawing region
void Chart::clip_end(Region & saved)
{
	UIManager::renderer()->region(saved);
}

// Paint the chart
void Chart::paint(const Point & shift)
{
	ChartRect frame;
	frame.x = m_position.x_q6() + m_margin.left_q6();
	frame.y = m_position.y_q6() + m_margin.top_q6();
	Area canvas_area;
	if (m_canvas)
	{
		// Resolve the available canvas area inside its border and padding.
		canvas_area = m_canvas->foreclip();
		canvas_area.decrease_thickness(m_canvas->thickness_q6());
		canvas_area.decrease(m_canvas->padding());
	}
	if (m_size.is_width_undefined() == false)
	{
		frame.w = (Coord)m_size.width_q6();
	}
	else if (m_canvas)
	{
		frame.w = (Coord)canvas_area.width_q6();
	}
	if (m_size.is_height_undefined() == false)
	{
		frame.h = (Coord)m_size.height_q6();
	}
	else if (m_canvas)
	{
		frame.h = (Coord)canvas_area.height_q6();
	}

	if (frame.w > 0 && frame.h > 0)
	{
		// Background
		if (m_background_color != 0)
		{
			fill_rect(shift, frame.x, frame.y, frame.w, frame.h, m_background_color, false);
		}

		// Padding limited to a quarter of the smallest dimension
		Coord padding = (Coord)m_chart_padding;
		Coord limit = ((frame.w < frame.h) ? frame.w : frame.h) >> 2;
		if (padding > limit)
		{
			padding = limit;
		}
		ChartRect area;
		area.x = frame.x + padding;
		area.y = frame.y + padding;
		area.w = frame.w - 2 * padding;
		area.h = frame.h - 2 * padding;

		// Title, legend, then the plot in the remaining area
		paint_title(shift, area);
		paint_legend(shift, area);
		if (area.w > 0 && area.h > 0)
		{
			paint_plot(shift, area);
		}
	}
}

// Paint the title and reduce the area left
void Chart::paint_title(const Point & shift, ChartRect & area)
{
	if (m_text.count() > 0)
	{
		const Size & title_font = font_size();
		Size size = measure_text(m_text, title_font);
		Coord x = area.x;
		if (area.w > (Coord)size.width_q6())
		{
			x += (area.w - (Coord)size.width_q6()) >> 1;
		}
		paint_text(shift, m_text, x, area.y, title_font, m_text_color);

		Coord used = (Coord)size.height_q6() + 4 * ONE_PIXEL;
		area.y += used;
		area.h = (area.h > used) ? area.h - used : 0;
	}
}

// Paint the legend and reduce the area left
void Chart::paint_legend(const Point & shift, ChartRect & area)
{
	Vector<ChartLegendEntry> entries;
	if (m_legend_visible)
	{
		legend_entries(entries);
	}

	uint32_t count = entries.size();
	if (count > 0 && area.w > 0 && area.h > 0)
	{
		// Measures shared by all entries
		ChartLegendLayout layout;
		layout.font = label_font();
		layout.line_height = (Coord)measure_text("Ag", layout.font).height_q6();
		layout.gap = 4 * ONE_PIXEL;
		layout.row_gap = 2 * ONE_PIXEL;
		layout.mark = legend_mark();
		if (layout.mark == CHART_LEGEND_MARK_LINE)
		{
			layout.swatch_width = layout.line_height + (layout.line_height >> 1);
		}
		else
		{
			layout.swatch_width = (layout.line_height * 3) / 4;
		}
		for (uint32_t i = 0; i < count; i++)
		{
			Coord width = layout.swatch_width;
			Coord text_width = (Coord)measure_text(entries[i].label, layout.font).width_q6();
			if (text_width > 0)
			{
				width += layout.gap + text_width;
			}
			layout.widths.push_back(width);
		}

		ChartLegendPosition position = legend_position();
		if (position == CHART_LEGEND_TOP || position == CHART_LEGEND_BOTTOM)
		{
			paint_legend_rows(shift, area, entries, layout, position == CHART_LEGEND_TOP);
		}
		else
		{
			paint_legend_column(shift, area, entries, layout, position == CHART_LEGEND_LEFT);
		}
	}
}

// Paint the legend in rows above or below the plot
void Chart::paint_legend_rows(const Point & shift, ChartRect & area, const Vector<ChartLegendEntry> & entries, const ChartLegendLayout & layout, bool top)
{
	uint32_t count = entries.size();
	Coord spacing = layout.gap * 2;

	// The legend takes at most a third of the area
	uint32_t max_rows = 1;
	Coord max_band = area.h / 3;
	if (max_band > layout.line_height)
	{
		max_rows = (uint32_t)((max_band + layout.row_gap) / (layout.line_height + layout.row_gap));
	}

	// Distribute the entries in rows
	Vector<uint32_t> row_of;
	Vector<Coord>    x_in_row;
	Vector<Coord>    row_width;
	bool             overflow = false;
	uint32_t         row = 0;
	Coord            cursor = 0;
	for (uint32_t i = 0; i < count; i++)
	{
		Coord need = layout.widths[i];
		if (cursor > 0 && cursor + spacing + need > area.w)
		{
			row++;
			cursor = 0;
		}
		if (row < max_rows)
		{
			Coord start = (cursor > 0) ? cursor + spacing : 0;
			row_of.push_back(row);
			x_in_row.push_back(start);
			cursor = start + need;
			if (row_width.size() <= row)
			{
				row_width.push_back(cursor);
			}
			else
			{
				row_width[row] = cursor;
			}
			if (cursor > area.w)
			{
				overflow = true;
			}
		}
		else
		{
			row_of.push_back(UINT32_MAX);
			x_in_row.push_back(0);
			overflow = true;
		}
	}

	// Place the rows at the top or at the bottom
	Coord rows = (Coord)row_width.size();
	Coord band = rows * layout.line_height + (rows - 1) * layout.row_gap;
	Coord y0 = top ? area.y : area.y + area.h - band;

	Region saved;
	if (overflow)
	{
		ChartRect clip;
		clip.x = area.x;
		clip.y = y0;
		clip.w = area.w;
		clip.h = band;
		clip_begin(shift, clip, saved);
	}
	for (uint32_t i = 0; i < count; i++)
	{
		if (row_of[i] != UINT32_MAX)
		{
			// Each row is centered
			Coord x = area.x;
			if (area.w > row_width[row_of[i]])
			{
				x += (area.w - row_width[row_of[i]]) >> 1;
			}
			Coord y = y0 + (Coord)row_of[i] * (layout.line_height + layout.row_gap);
			paint_legend_entry(shift, entries[i], x + x_in_row[i], y, layout);
		}
	}
	if (overflow)
	{
		clip_end(saved);
	}

	// Reduce the area left for the plot
	Coord used = band + layout.gap;
	if (top)
	{
		area.y += used;
	}
	area.h = (area.h > used) ? area.h - used : 0;
}

// Paint the legend in a column on the left or on the right of the plot
void Chart::paint_legend_column(const Point & shift, ChartRect & area, const Vector<ChartLegendEntry> & entries, const ChartLegendLayout & layout, bool left)
{
	uint32_t count = entries.size();

	// The legend takes at most a third of the width
	Coord widest = 0;
	for (uint32_t i = 0; i < count; i++)
	{
		if (layout.widths[i] > widest)
		{
			widest = layout.widths[i];
		}
	}
	Coord band_w = (widest < area.w / 3) ? widest : area.w / 3;

	// Entries displayed
	uint32_t max_rows = (uint32_t)((area.h + layout.row_gap) / (layout.line_height + layout.row_gap));
	if (max_rows == 0)
	{
		max_rows = 1;
	}
	uint32_t shown = (count < max_rows) ? count : max_rows;
	Coord content_h = (Coord)shown * layout.line_height + (Coord)(shown - 1) * layout.row_gap;
	Coord y0 = area.y;
	if (area.h > content_h)
	{
		y0 += (area.h - content_h) >> 1;
	}
	Coord x0 = left ? area.x : area.x + area.w - band_w;

	bool overflow = (widest > band_w) || (shown < count);
	Region saved;
	if (overflow)
	{
		ChartRect clip;
		clip.x = x0;
		clip.y = area.y;
		clip.w = band_w;
		clip.h = area.h;
		clip_begin(shift, clip, saved);
	}
	for (uint32_t i = 0; i < shown; i++)
	{
		Coord y = y0 + (Coord)i * (layout.line_height + layout.row_gap);
		paint_legend_entry(shift, entries[i], x0, y, layout);
	}
	if (overflow)
	{
		clip_end(saved);
	}

	// Reduce the area left for the plot
	Coord used = band_w + 2 * layout.gap;
	if (left)
	{
		area.x += used;
	}
	area.w = (area.w > used) ? area.w - used : 0;
}

// Paint one entry of the legend
void Chart::paint_legend_entry(const Point & shift, const ChartLegendEntry & entry, Coord x, Coord y, const ChartLegendLayout & layout)
{
	if (layout.mark == CHART_LEGEND_MARK_LINE)
	{
		// Thickness of the line limited by the height of the text
		Coord thickness = (Coord)entry.thickness;
		if (thickness < 2 * ONE_PIXEL)
		{
			thickness = 2 * ONE_PIXEL;
		}
		if (thickness > layout.line_height)
		{
			thickness = layout.line_height;
		}
		fill_rect(shift, x, y + ((layout.line_height - thickness) >> 1), layout.swatch_width, thickness, entry.color, true);
	}
	else
	{
		fill_rect(shift, x, y + ((layout.line_height - layout.swatch_width) >> 1), layout.swatch_width, layout.swatch_width, entry.color, true);
	}
	paint_text(shift, entry.label, x + layout.swatch_width + layout.gap, y, layout.font, m_text_color);
}
