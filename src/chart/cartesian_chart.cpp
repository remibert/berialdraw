#include "berialdraw_imp.hpp"

using namespace berialdraw;

static const Coord ONE_PIXEL = 1 << 6;

// Floor of a division by a positive divisor
static int64_t floor_div(int64_t value, int64_t divisor)
{
	int64_t result;
	if (value >= 0)
	{
		result = value / divisor;
	}
	else
	{
		result = -((-value + divisor - 1) / divisor);
	}
	return result;
}

// Ceil of a division by a positive divisor
static int64_t ceil_div(int64_t value, int64_t divisor)
{
	int64_t result;
	if (value >= 0)
	{
		result = (value + divisor - 1) / divisor;
	}
	else
	{
		result = -((-value) / divisor);
	}
	return result;
}

// Smallest step of the form 1, 2 or 5 times a power of ten which is not lower than the raw step
static int64_t nice_step(int64_t raw)
{
	int64_t magnitude = 1;
	while (magnitude * 10 <= raw)
	{
		magnitude *= 10;
	}

	int64_t result = magnitude * 10;
	if (raw <= magnitude)
	{
		result = magnitude;
	}
	else if (raw <= 2 * magnitude)
	{
		result = 2 * magnitude;
	}
	else if (raw <= 5 * magnitude)
	{
		result = 5 * magnitude;
	}
	return result;
}

// Constructor
CartesianChart::CartesianChart(Canvas * canvas, size_t shape_size):
	Chart(canvas, shape_size),
	m_x_axis(false),
	m_y_axis(true)
{
}

// Indicates if the automatic range of the Y axis includes zero
bool CartesianChart::zero_included() const
{
	return m_y_axis.include_zero();
}

// Get the label of a category
void CartesianChart::category_text(uint32_t index, String & label) const
{
	if (category_label(index, label) == false)
	{
		label.print("%u", (unsigned int)(index + 1));
	}
}

// Compute the range and the ticks of the Y axis
void CartesianChart::compute_scale(ChartScale & scale, Coord plot_height, Coord label_height)
{
	// Range of the data
	int64_t low = 0;
	int64_t high = 0;
	bool found = false;
	for (uint32_t s = 0; s < series_count(); s++)
	{
		int64_t minimum = 0;
		int64_t maximum = 0;
		if (series(s)->range_scaled(minimum, maximum))
		{
			if (found == false)
			{
				low = minimum;
				high = maximum;
				found = true;
			}
			else
			{
				if (minimum < low)
				{
					low = minimum;
				}
				if (maximum > high)
				{
					high = maximum;
				}
			}
		}
	}
	scale.has_data = found;

	// Manual range, or automatic range widened to avoid a null height
	bool manual = m_y_axis.range_set() && (m_y_axis.m_range_max > m_y_axis.m_range_min);
	if (manual)
	{
		low = m_y_axis.m_range_min;
		high = m_y_axis.m_range_max;
	}
	else if (found == false)
	{
		low = 0;
		high = 10 * ChartValue::SCALE;
	}
	else
	{
		if (zero_included())
		{
			if (low > 0)
			{
				low = 0;
			}
			if (high < 0)
			{
				high = 0;
			}
		}
		if (low == high)
		{
			int64_t delta = ((low < 0) ? -low : low) / 10;
			if (delta < 1)
			{
				delta = 1;
			}
			low -= delta;
			high += delta;
		}
	}

	// Quantity of ticks limited by the height of the labels
	int64_t max_ticks = m_y_axis.max_ticks();
	if (label_height > 0)
	{
		int64_t fit = (int64_t)plot_height / ((int64_t)label_height * 2) + 1;
		if (fit < max_ticks)
		{
			max_ticks = fit;
		}
	}
	if (max_ticks < 2)
	{
		max_ticks = 2;
	}

	// Distance between ticks (the range is always greater than zero)
	int64_t range = high - low;
	int64_t raw = (range + max_ticks - 2) / (max_ticks - 1);
	int64_t step = nice_step(raw);
	if (m_y_axis.m_tick_step > 0 && (range / m_y_axis.m_tick_step) <= 200)
	{
		step = m_y_axis.m_tick_step;
	}

	// The automatic range is rounded on the ticks
	if (manual == false)
	{
		low = floor_div(low, step) * step;
		high = ceil_div(high, step) * step;
	}

	scale.minimum = low;
	scale.maximum = high;
	scale.step = step;
	scale.ticks.clear();
	for (int64_t tick = ceil_div(low, step) * step; tick <= high; tick += step)
	{
		scale.ticks.push_back(tick);
	}
}

// Get the Y position of a value
Coord CartesianChart::value_y(const ChartRect & plot, const ChartScale & scale, int64_t value) const
{
	int64_t limited = value;
	if (limited < scale.minimum)
	{
		limited = scale.minimum;
	}
	if (limited > scale.maximum)
	{
		limited = scale.maximum;
	}

	int64_t range = scale.maximum - scale.minimum;
	int64_t offset = 0;
	if (range > 0)
	{
		offset = ChartValue::multiply_divide(limited - scale.minimum, plot.h, range);
	}
	return plot.y + plot.h - (Coord)offset;
}

// Paint the axes, the grid and the series
void CartesianChart::paint_plot(const Point & shift, const ChartRect & area)
{
	ChartAxisLayout layout;
	layout.font = Size(0, label_font_size());
	layout.line_height = (Coord)measure_text("Ag", layout.font).height_q6();
	layout.label_gap = 2 * ONE_PIXEL;

	uint32_t count = data_count();
	bool x_visible = m_x_axis.visible();
	bool y_visible = m_y_axis.visible();
	bool x_title = x_visible && m_x_axis.title().count() > 0;
	bool y_title = y_visible && m_y_axis.title().count() > 0;

	// Space reserved above and below the plot
	Coord top = y_visible ? (layout.line_height >> 1) : 0;
	Coord bottom = 0;
	if (x_visible)
	{
		bottom = (Coord)m_x_axis.tick_length_q6() + layout.label_gap + layout.line_height;
		if (x_title)
		{
			bottom += layout.label_gap + layout.line_height;
		}
	}

	// Scale of the Y axis
	ChartScale scale;
	Coord estimate = area.h - top - bottom;
	compute_scale(scale, (estimate > 0) ? estimate : 0, layout.line_height);

	// Width of the labels of the Y axis
	Coord widest_y = 0;
	for (uint32_t i = 0; i < scale.ticks.size(); i++)
	{
		String label;
		ChartValue::format(label, scale.ticks[i]);
		Coord width = (Coord)measure_text(label, layout.font).width_q6();
		layout.y_labels.push_back(label);
		layout.y_label_widths.push_back(width);
		if (width > widest_y)
		{
			widest_y = width;
		}
	}

	// Width of the labels of the X axis (a sample is enough for a lot of categories)
	if (x_visible && count > 0)
	{
		uint32_t sample = count / 32 + 1;
		for (uint32_t i = 0; i < count; i += sample)
		{
			String label;
			category_text(i, label);
			Coord width = (Coord)measure_text(label, layout.font).width_q6();
			if (width > layout.x_label_width)
			{
				layout.x_label_width = width;
			}
		}
	}

	// Space reserved on the left and on the right of the plot
	Coord left = 0;
	if (y_visible)
	{
		left = widest_y + (Coord)m_y_axis.tick_length_q6() + layout.label_gap;
		if (y_title)
		{
			left += layout.label_gap + layout.line_height;
		}
	}
	Coord right = 0;
	if (x_visible)
	{
		right = layout.x_label_width >> 1;
		if (right > area.w / 6)
		{
			right = area.w / 6;
		}
	}

	ChartRect plot;
	plot.x = area.x + left;
	plot.y = area.y + top;
	plot.w = area.w - left - right;
	plot.h = area.h - top - bottom;

	// Too small to display the labels: only the axes lines and the series are drawn
	layout.labels = (plot.w >= 24 * ONE_PIXEL && plot.h >= 16 * ONE_PIXEL);
	if (layout.labels == false)
	{
		plot = area;
	}

	if (plot.w > 0 && plot.h > 0)
	{
		paint_grid(shift, plot, scale, count);
		if (count > 0)
		{
			paint_series(shift, plot, scale, count);
		}
		paint_axes(shift, area, plot, scale, count, layout);
	}
}

// Paint the grid lines behind the series
void CartesianChart::paint_grid(const Point & shift, const ChartRect & plot, const ChartScale & scale, uint32_t count)
{
	if (m_y_axis.visible() && m_y_axis.grid())
	{
		for (uint32_t i = 0; i < scale.ticks.size(); i++)
		{
			Coord y = value_y(plot, scale, scale.ticks[i]);
			fill_rect(shift, plot.x, y - (ONE_PIXEL >> 1), plot.w, ONE_PIXEL, m_y_axis.grid_color(), true);
		}
	}
	if (m_x_axis.visible() && m_x_axis.grid())
	{
		for (uint32_t i = 0; i < count; i++)
		{
			Coord x = category_x(plot, count, i);
			fill_rect(shift, x - (ONE_PIXEL >> 1), plot.y, ONE_PIXEL, plot.h, m_x_axis.grid_color(), true);
		}
	}
}

// Paint the axes lines, the ticks, the labels and the titles over the series
void CartesianChart::paint_axes(const Point & shift, const ChartRect & area, const ChartRect & plot, const ChartScale & scale, uint32_t count, const ChartAxisLayout & layout)
{
	Coord plot_bottom = plot.y + plot.h;

	// Horizontal axis
	if (m_x_axis.visible())
	{
		uint32_t color = m_x_axis.color();
		Coord thickness = (Coord)m_x_axis.thickness_q6();
		Coord tick_length = (Coord)m_x_axis.tick_length_q6();

		// Line at the bottom and baseline at zero
		fill_rect(shift, plot.x, plot_bottom, plot.w, thickness, color, true);
		if (scale.minimum < 0 && scale.maximum > 0)
		{
			Coord y = value_y(plot, scale, 0);
			fill_rect(shift, plot.x, y - (thickness >> 1), plot.w, thickness, color, true);
		}

		if (layout.labels && count > 0)
		{
			// Labels are skipped when they would overlap
			Coord slot = category_slot(plot, count);
			uint32_t stride = 1;
			if (slot > 0)
			{
				stride = (uint32_t)(((int64_t)layout.x_label_width + 2 * layout.label_gap + slot - 1) / slot);
			}
			for (uint32_t i = 0; i < count; i += stride)
			{
				Coord x = category_x(plot, count, i);
				fill_rect(shift, x - (ONE_PIXEL >> 1), plot_bottom, ONE_PIXEL, tick_length, color, true);

				String label;
				category_text(i, label);
				Coord width = (Coord)measure_text(label, layout.font).width_q6();
				Coord label_x = x - (width >> 1);
				if (label_x + width > area.x + area.w)
				{
					label_x = area.x + area.w - width;
				}
				if (label_x < area.x)
				{
					label_x = area.x;
				}
				paint_text(shift, label, label_x, plot_bottom + tick_length + layout.label_gap, layout.font, color);
			}

			// Title centered under the labels
			if (m_x_axis.title().count() > 0)
			{
				Coord width = (Coord)measure_text(m_x_axis.title(), layout.font).width_q6();
				paint_text(shift, m_x_axis.title(), plot.x + ((plot.w - width) >> 1), area.y + area.h - layout.line_height, layout.font, color);
			}
		}
	}

	// Vertical axis
	if (m_y_axis.visible())
	{
		uint32_t color = m_y_axis.color();
		Coord thickness = (Coord)m_y_axis.thickness_q6();
		Coord tick_length = (Coord)m_y_axis.tick_length_q6();

		fill_rect(shift, plot.x - thickness, plot.y, thickness, plot.h, color, true);

		if (layout.labels)
		{
			for (uint32_t i = 0; i < scale.ticks.size(); i++)
			{
				Coord y = value_y(plot, scale, scale.ticks[i]);
				fill_rect(shift, plot.x - tick_length, y - (thickness >> 1), tick_length, thickness, color, true);
				paint_text(shift, layout.y_labels[i], plot.x - tick_length - layout.label_gap - layout.y_label_widths[i], y - (layout.line_height >> 1), layout.font, color);
			}

			// Title rotated on the left of the labels
			if (m_y_axis.title().count() > 0)
			{
				paint_text_rotated(shift, m_y_axis.title(), area.x + (layout.line_height >> 1), plot.y + (plot.h >> 1), layout.font, color, -90);
			}
		}
	}
}
