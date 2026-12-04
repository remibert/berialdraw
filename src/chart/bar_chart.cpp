#include "berialdraw_imp.hpp"

using namespace berialdraw;

static const Coord ONE_PIXEL = 1 << 6;

// Constructor
BarChart::BarChart(Canvas * canvas):
	CartesianChart(canvas, sizeof(BarChart)),
	m_group_spacing(20),
	m_bar_spacing(2 << 6)
{
}

// Destructor
BarChart::~BarChart()
{
}

// Set the space between two groups of bars
void BarChart::group_spacing(uint32_t percent)
{
	m_group_spacing = (percent > 90) ? 90 : percent;
	invalidate_chart();
}

// Set the space in pixels between two bars of the same group
void BarChart::bar_spacing(Dim value)
{
	m_bar_spacing = value << 6;
	invalidate_chart();
}

// The bars always start from zero
bool BarChart::zero_included() const
{
	return true;
}

// Get the X position of the center of a group of bars
Coord BarChart::category_x(const ChartRect & plot, uint32_t count, uint32_t index) const
{
	return plot.x + (Coord)((((int64_t)index * 2 + 1) * plot.w) / (2 * (int64_t)count));
}

// Get the width available for the label of a category
Coord BarChart::category_slot(const ChartRect & plot, uint32_t count) const
{
	return (Coord)((int64_t)plot.w / (int64_t)count);
}

// Paint the bars
void BarChart::paint_series(const Point & shift, const ChartRect & plot, const ChartScale & scale, uint32_t count)
{
	Coord groups = (Coord)series_count();
	if (groups > 0)
	{
		Coord zero = value_y(plot, scale, 0);
		for (uint32_t i = 0; i < count; i++)
		{
			// Width of the category and of the group of bars centered in it
			Coord slot_start = plot.x + (Coord)(((int64_t)i * plot.w) / (int64_t)count);
			Coord slot_end   = plot.x + (Coord)(((int64_t)(i + 1) * plot.w) / (int64_t)count);
			Coord slot = slot_end - slot_start;
			Coord group_width = (Coord)(((int64_t)slot * (100 - m_group_spacing)) / 100);
			if (group_width < 1)
			{
				group_width = 1;
			}

			// Bars with a minimum width of one pixel when possible
			Coord spacing = (groups > 1) ? (Coord)m_bar_spacing : 0;
			Coord bar_width = (group_width - spacing * (groups - 1)) / groups;
			if (bar_width < ONE_PIXEL)
			{
				spacing = 0;
				bar_width = group_width / groups;
				if (bar_width < 1)
				{
					bar_width = 1;
				}
			}
			Coord used = bar_width * groups + spacing * (groups - 1);
			Coord x = slot_start;
			if (slot > used)
			{
				x += (slot - used) >> 1;
			}

			for (uint32_t s = 0; s < (uint32_t)groups; s++)
			{
				ChartSeries * current = series(s);
				int64_t value = 0;
				if (current->value_scaled(i, value) && value != 0)
				{
					// The bar goes from the zero line to the value
					Coord y = value_y(plot, scale, value);
					Coord top = (y < zero) ? y : zero;
					Coord height = (y < zero) ? zero - y : y - zero;
					if (height < 1)
					{
						height = 1;
					}
					fill_rect(shift, x + (Coord)s * (bar_width + spacing), top, bar_width, height, current->color(), true);
				}
			}
		}
	}
}
