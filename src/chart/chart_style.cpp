#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Constructor
ChartStyle::ChartStyle():
	m_chart_padding(8 << 6),
	m_label_font_size(10),
	m_background_color(0)
{
	m_legend_visible = 1;
	m_legend_position = CHART_LEGEND_BOTTOM;
}

// Redraw the chart owning this style (the style lives inside the chart memory range)
void ChartStyle::changed()
{
	UIManager::invalidator()->dirty((void*)this, Invalidator::GEOMETRY);
}

// Show or hide the legend
void ChartStyle::legend_visible(bool value)
{
	m_legend_visible = value ? 1 : 0;
	changed();
}

// Set the legend position
void ChartStyle::legend_position(ChartLegendPosition value)
{
	m_legend_position = (unsigned int)value;
	changed();
}

// Set the space in pixels between the border of the chart and its content
void ChartStyle::chart_padding(Dim value)
{
	m_chart_padding = value << 6;
	changed();
}

// Set the font height in pixels of the axis labels and of the legend
void ChartStyle::label_font_size(Dim value)
{
	m_label_font_size = value;
	changed();
}

// Set the background color
void ChartStyle::background_color(uint32_t value)
{
	m_background_color = value;
	changed();
}
