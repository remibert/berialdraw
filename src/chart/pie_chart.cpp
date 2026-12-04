#include "berialdraw_imp.hpp"

using namespace berialdraw;

static const Coord ONE_PIXEL = 1 << 6;
static const Coord FULL_TURN = 360 << 6;

// Constructor
PieChart::PieChart(Canvas * canvas):
	Chart(canvas, sizeof(PieChart)),
	m_percent_labels(false)
{
}

// Destructor
PieChart::~PieChart()
{
}

// Display the percentage in the slices
void PieChart::percent_labels(bool value)
{
	m_percent_labels = value;
	invalidate_chart();
}

// Add a slice
bool PieChart::add(const String & label, int32_t value, uint32_t color)
{
	bool accepted = (value >= 0);
	if (accepted)
	{
		if (series_count() == 0)
		{
			add_series("");
		}
		category(label, color);
		series(0)->add_scaled(ChartValue::from_integer(value));
	}
	return accepted;
}

// Add a floating-point slice
bool PieChart::add(const String & label, double value, uint32_t color)
{
	int64_t scaled = 0;
	bool accepted = (value >= 0) && ChartValue::from_float(value, scaled);
	if (accepted)
	{
		if (series_count() == 0)
		{
			add_series("");
		}
		category(label, color);
		series(0)->add_scaled(scaled);
	}
	return accepted;
}

// The legend displays one entry per category
void PieChart::legend_entries(Vector<ChartLegendEntry> & entries)
{
	uint32_t count = data_count();
	for (uint32_t i = 0; i < count; i++)
	{
		ChartLegendEntry entry;
		category_label(i, entry.label);
		entry.color = category_color(i);
		entries.push_back(entry);
	}
}

// Paint a part of a slice, angles are measured counterclockwise from the right
void PieChart::paint_pie(const Point & shift, Coord cx, Coord cy, Coord radius, Coord start, Coord end, uint32_t color)
{
	if (end > start)
	{
		Pie pie(0);
		pie.position_q6(cx, cy);
		pie.radius_q6((Dim)radius);
		pie.color(color);
		pie.start_angle_q6(start);
		pie.end_angle_q6(end);
		pie.paint(shift);
	}
}

// Paint a slice between two angles measured clockwise from the top
void PieChart::paint_slice(const Point & shift, Coord cx, Coord cy, Coord radius, Coord from, Coord to, uint32_t color)
{
	// The pie angles start on the right and go counterclockwise
	Coord low = (90 << 6) - to;
	while (low < 0)
	{
		low += FULL_TURN;
	}
	Coord high = low + (to - from);

	// A slice crossing the right axis is drawn in two parts
	if (high <= FULL_TURN)
	{
		paint_pie(shift, cx, cy, radius, low, high, color);
	}
	else
	{
		paint_pie(shift, cx, cy, radius, low, FULL_TURN, color);
		paint_pie(shift, cx, cy, radius, 0, high - FULL_TURN, color);
	}
}

// Paint the percentage in the middle of a slice
void PieChart::paint_percent(const Point & shift, Coord cx, Coord cy, Coord radius, Coord from, Coord to, int64_t value, int64_t total, uint32_t slice_color)
{
	// Small slices have no label
	if ((to - from) >= (15 << 6) && radius >= 24 * ONE_PIXEL)
	{
		Coord middle = from + ((to - from) >> 1);
		FT_Vector direction;
		FT_Vector_Unit(&direction, ((90 << 6) - middle) << 10);

		Coord distance = (radius * 4) / 5;
		Coord x = cx + (Coord)(((int64_t)direction.x * distance) >> 16);
		Coord y = cy - (Coord)(((int64_t)direction.y * distance) >> 16);

		String label;
		label.print("%d%%", (int)((value * 100 + (total >> 1)) / total));
		Size font(0, label_font_size());
		Size size = measure_text(label, font);
		uint32_t text_color = m_text_color;
		if (m_text_color == (uint32_t)Color::SHAPE_COLOR)
		{
			if (slice_color >= Color::FIRST_PALETTE_COLOR && slice_color <= Color::LAST_PALETTE_COLOR)
			{
				text_color = UIManager::colors()->color(slice_color, true);
			}
			else
			{
				text_color = UIManager::colors()->color(Color::LABEL_TEXT_COLOR);
			}
		}
		paint_text(shift, label, x - ((Coord)size.width_q6() >> 1), y - ((Coord)size.height_q6() >> 1), font, text_color);
	}
}

// Paint the slices
void PieChart::paint_plot(const Point & shift, const ChartRect & area)
{
	uint32_t count = data_count();
	ChartSeries * values = series(0);

	// Only the positive values are displayed
	int64_t total = 0;
	for (uint32_t i = 0; values && i < count; i++)
	{
		int64_t value = 0;
		if (values->value_scaled(i, value) && value > 0)
		{
			total += value;
		}
	}

	Coord radius = ((area.w < area.h) ? area.w : area.h) >> 1;
	Coord cx = area.x + (area.w >> 1);
	Coord cy = area.y + (area.h >> 1);
	if (radius >= ONE_PIXEL)
	{
		if (total == 0)
		{
			// Empty chart: only a thin circle
			Pie ring(0);
			ring.position_q6(cx, cy);
			ring.radius_q6((Dim)radius);
			ring.thickness_q6((Dim)ONE_PIXEL);
			ring.color(0x40808080);
			ring.start_angle_q6(0);
			ring.end_angle_q6(FULL_TURN);
			ring.paint(shift);
		}
		else
		{
			// The last slice ends exactly on a full turn
			int64_t sum = 0;
			Coord previous = 0;
			for (uint32_t i = 0; i < count; i++)
			{
				int64_t value = 0;
				if (values->value_scaled(i, value) && value > 0)
				{
					sum += value;
					Coord next = (sum == total) ? FULL_TURN : (Coord)((sum * FULL_TURN) / total);
					if (next > previous)
					{
						uint32_t slice_color = category_color(i);
						paint_slice(shift, cx, cy, radius, previous, next, slice_color);
						if (m_percent_labels)
						{
							paint_percent(shift, cx, cy, radius, previous, next, value, total, slice_color);
						}
					}
					previous = next;
				}
			}
		}
	}
}
