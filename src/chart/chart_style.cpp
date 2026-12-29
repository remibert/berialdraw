#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Constructor
ChartStyle::ChartStyle():
	m_chart_padding(8 << 6),
	m_label_font_size(0),
	m_label_font_role("small"),
	m_label_font_size_custom(false),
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
	m_label_font_role = "";
	m_label_font_size_custom = true;
	changed();
}

// Get the font height in pixels of the axis labels and of the legend
Dim ChartStyle::label_font_size() const
{
	return label_font().height();
}

// Set the named font size role used by axis labels and the legend
void ChartStyle::label_font_role(const String & value)
{
	Size resolved;
	if (UIManager::is_initialized() && UIManager::fonts()->font_size(value, resolved))
	{
		m_label_font_role = value;
		m_label_font_size_custom = false;
		changed();
	}
}

// Get the resolved font dimensions of axis labels and the legend
Size ChartStyle::label_font() const
{
	Size result(0, 10);
	if (m_label_font_size_custom)
	{
		result = Size(0, m_label_font_size);
	}
	else if (UIManager::is_initialized())
	{
		UIManager::fonts()->font_size(m_label_font_role, result);
	}
	return result;
}
// Set the background color
void ChartStyle::background_color(uint32_t value)
{
	m_background_color = value;
	changed();
}
