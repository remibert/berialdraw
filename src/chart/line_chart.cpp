#include "berialdraw_imp.hpp"

using namespace berialdraw;

static const Coord ONE_PIXEL = 1 << 6;

// Constructor
LineChart::LineChart(Canvas * canvas):
	CartesianChart(canvas, sizeof(LineChart))
{
}

// Destructor
LineChart::~LineChart()
{
}

// The legend displays a short line for each series
ChartLegendMark LineChart::legend_mark() const
{
	return CHART_LEGEND_MARK_LINE;
}

// The first point is on the left of the plot, the last point is on the right
Coord LineChart::category_x(const ChartRect & plot, uint32_t count, uint32_t index) const
{
	Coord result = plot.x + (plot.w >> 1);
	if (count > 1)
	{
		result = plot.x + (Coord)(((int64_t)index * plot.w) / (int64_t)(count - 1));
	}
	return result;
}

// Get the width available for the label of a category
Coord LineChart::category_slot(const ChartRect & plot, uint32_t count) const
{
	Coord result = plot.w;
	if (count > 1)
	{
		result = (Coord)((int64_t)plot.w / (int64_t)(count - 1));
	}
	return result;
}

// Paint the points collected since the last missing value
void LineChart::paint_run(const Point & shift, PolyLines & lines, uint32_t length, Coord last_x, Coord last_y, ChartSeries * current)
{
	if (length >= 2)
	{
		lines.build();
		UIManager::renderer()->draw(lines, shift);
	}
	else if (length == 1)
	{
		// An isolated point is drawn as a small square
		Coord dot = (Coord)current->thickness_q6() * 2;
		if (dot < 3 * ONE_PIXEL)
		{
			dot = 3 * ONE_PIXEL;
		}
		fill_rect(shift, last_x - (dot >> 1), last_y - (dot >> 1), dot, dot, current->color(), true);
	}
	lines.clear();
}

// Paint one line per series
void LineChart::paint_series(const Point & shift, const ChartRect & plot, const ChartScale & scale, uint32_t count)
{
	for (uint32_t s = 0; s < series_count(); s++)
	{
		ChartSeries * current = series(s);
		PolyLines lines(0);
		lines.color(current->color());
		lines.thickness_q6(current->thickness_q6());

		// Lines are interrupted by the missing values
		uint32_t length = 0;
		Coord last_x = 0;
		Coord last_y = 0;
		for (uint32_t i = 0; i < count; i++)
		{
			int64_t value = 0;
			if (current->value_scaled(i, value))
			{
				last_x = category_x(plot, count, i);
				last_y = value_y(plot, scale, value);
				lines.append_q6(last_x, last_y);
				length++;
			}
			else
			{
				paint_run(shift, lines, length, last_x, last_y, current);
				length = 0;
			}
		}
		paint_run(shift, lines, length, last_x, last_y, current);

		// Markers over the lines
		Coord marker = (Coord)current->marker_size_q6();
		if (marker > 0)
		{
			for (uint32_t i = 0; i < count; i++)
			{
				int64_t value = 0;
				if (current->value_scaled(i, value))
				{
					Coord x = category_x(plot, count, i);
					Coord y = value_y(plot, scale, value);
					fill_rect(shift, x - (marker >> 1), y - (marker >> 1), marker, marker, current->color(), true);
				}
			}
		}
	}
}
