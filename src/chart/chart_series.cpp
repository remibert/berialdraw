#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Constructor
ChartSeries::ChartSeries(Chart * chart, const String & name, uint32_t color):
	m_chart(chart),
	m_name(name),
	m_color(color),
	m_thickness(2 << 6),
	m_marker_size(0)
{
}

// Redraw the chart
void ChartSeries::changed()
{
	if (m_chart)
	{
		Shape * shape = m_chart;
		UIManager::invalidator()->dirty(shape, Invalidator::GEOMETRY);
	}
}

// Set the name displayed in the legend
void ChartSeries::name(const String & value)
{
	m_name = value;
	changed();
}

// Set the color of the series
void ChartSeries::color(uint32_t value)
{
	m_color = value;
	changed();
}

// Set the line thickness in pixels
void ChartSeries::thickness(Dim value)
{
	m_thickness = value << 6;
	changed();
}

// Set the line thickness with a precision of 64th of a pixel
void ChartSeries::thickness_q6(Dim value)
{
	m_thickness = value;
	changed();
}

// Set the size in pixels of the markers
void ChartSeries::marker_size(Dim value)
{
	m_marker_size = value << 6;
	changed();
}

// Set the size of the markers with a precision of 64th of a pixel
void ChartSeries::marker_size_q6(Dim value)
{
	m_marker_size = value;
	changed();
}

// Append a value
void ChartSeries::add(int32_t value)
{
	m_values.push_back(value);
	m_present.push_back(1);
	changed();
}

// Append a missing value
void ChartSeries::add_missing()
{
	m_values.push_back(0);
	m_present.push_back(0);
	changed();
}

// Set the value at the index
void ChartSeries::set(uint32_t index, int32_t value)
{
	// Extend the series with missing values
	while (m_values.size() <= index)
	{
		m_values.push_back(0);
		m_present.push_back(0);
	}
	m_values[index] = value;
	m_present[index] = 1;
	changed();
}

// Remove all values
void ChartSeries::clear()
{
	m_values.clear();
	m_present.clear();
	changed();
}

// Get the value at the index
bool ChartSeries::value(uint32_t index, int32_t & result) const
{
	bool found = false;
	if (index < m_values.size() && m_present[index] != 0)
	{
		result = m_values[index];
		found = true;
	}
	return found;
}

// Get the minimum and the maximum of the values present
bool ChartSeries::range(int32_t & minimum, int32_t & maximum) const
{
	bool found = false;
	for (uint32_t i = 0; i < m_values.size(); i++)
	{
		if (m_present[i] != 0)
		{
			int32_t current = m_values[i];
			if (found == false)
			{
				minimum = current;
				maximum = current;
				found = true;
			}
			else
			{
				if (current < minimum)
				{
					minimum = current;
				}
				if (current > maximum)
				{
					maximum = current;
				}
			}
		}
	}
	return found;
}
