#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Constructor
ChartAxis::ChartAxis(bool grid):
	m_visible(true),
	m_grid(grid),
	m_range_set(false),
	m_include_zero(false),
	m_color((uint32_t)Color::SHAPE_COLOR),
	m_grid_color(0x40808080),
	m_thickness(1 << 6),
	m_tick_length(4 << 6),
	m_max_ticks(6),
	m_tick_step(0),
	m_range_min(0),
	m_range_max(0)
{
}

// Redraw the chart owning this axis (the axis lives inside the chart memory range)
void ChartAxis::changed()
{
	UIManager::invalidator()->dirty((void*)this, Invalidator::GEOMETRY);
}

// Show or hide the axis
void ChartAxis::visible(bool value)
{
	m_visible = value;
	changed();
}

// Set the axis title
void ChartAxis::title(const String & value)
{
	m_title = value;
	changed();
}

// Set the color of the axis
void ChartAxis::color(uint32_t value)
{
	m_color = value;
	changed();
}

// Set the line thickness in pixels
void ChartAxis::thickness(Dim value)
{
	m_thickness = value << 6;
	changed();
}

// Set the line thickness with a precision of 64th of a pixel
void ChartAxis::thickness_q6(Dim value)
{
	m_thickness = value;
	changed();
}

// Set the tick length in pixels
void ChartAxis::tick_length(Dim value)
{
	m_tick_length = value << 6;
	changed();
}

// Show or hide the grid lines
void ChartAxis::grid(bool value)
{
	m_grid = value;
	changed();
}

// Set the grid lines color
void ChartAxis::grid_color(uint32_t value)
{
	m_grid_color = value;
	changed();
}

// Set the maximum quantity of ticks
void ChartAxis::max_ticks(uint32_t value)
{
	m_max_ticks = (value < 2) ? 2 : value;
	changed();
}

// Set a manual range for the Y axis
void ChartAxis::range(int32_t minimum, int32_t maximum)
{
	m_range_set = (maximum > minimum);
	m_range_min = ChartValue::from_integer(minimum);
	m_range_max = ChartValue::from_integer(maximum);
	changed();
}

// Set a manual range with floating-point values
bool ChartAxis::range(double minimum, double maximum)
{
	int64_t scaled_minimum = 0;
	int64_t scaled_maximum = 0;
	bool accepted = ChartValue::from_float(minimum, scaled_minimum) &&
		ChartValue::from_float(maximum, scaled_maximum) &&
		(scaled_maximum > scaled_minimum);
	if (accepted)
	{
		m_range_set = true;
		m_range_min = scaled_minimum;
		m_range_max = scaled_maximum;
		changed();
	}
	return accepted;
}

// Compute the range of the Y axis from the data
void ChartAxis::auto_range()
{
	m_range_set = false;
	changed();
}

// Set the distance between two ticks
void ChartAxis::tick_step(uint32_t value)
{
	m_tick_step = (int64_t)value * ChartValue::SCALE;
	changed();
}

// Set the distance between two ticks with a floating-point value
bool ChartAxis::tick_step_f(double value)
{
	int64_t scaled = 0;
	bool accepted = (value >= 0) && ChartValue::from_float(value, scaled);
	if (accepted)
	{
		m_tick_step = scaled;
		changed();
	}
	return accepted;
}

// Force the automatic range to include zero
void ChartAxis::include_zero(bool value)
{
	m_include_zero = value;
	changed();
}
