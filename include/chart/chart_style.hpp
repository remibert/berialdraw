#pragma once
namespace berialdraw
{
	/** Position of the legend around the plot */
	enum ChartLegendPosition
	{
		CHART_LEGEND_TOP    = 0,
		CHART_LEGEND_BOTTOM = 1,
		CHART_LEGEND_LEFT   = 2,
		CHART_LEGEND_RIGHT  = 3,
	};

	/** Style shared by all charts: legend, padding, font of labels and background */
	class ChartStyle
	{
	public:
		/** Constructor */
		ChartStyle();

		/** Get the legend visibility */
		bool legend_visible() const { return m_legend_visible; }

		/** Show or hide the legend */
		void legend_visible(bool value);

		/** Get the legend position */
		ChartLegendPosition legend_position() const { return (ChartLegendPosition)m_legend_position; }

		/** Set the legend position */
		void legend_position(ChartLegendPosition value);

		/** Get the space in pixels between the border of the chart and its content */
		Dim chart_padding() const { return m_chart_padding >> 6; }

		/** Get the space between the border of the chart and its content with a precision of 64th of a pixel */
		Dim chart_padding_q6() const { return m_chart_padding; }

		/** Set the space in pixels between the border of the chart and its content */
		void chart_padding(Dim value);

		/** Get the font height in pixels of the axis labels and of the legend */
		Dim label_font_size() const;

		/** Set the font height in pixels of the axis labels and of the legend */
		void label_font_size(Dim value);

		/** Get the named font size role used by axis labels and the legend */
		const String & label_font_role() const { return m_label_font_role; }

		/** Set the named font size role used by axis labels and the legend */
		void label_font_role(const String & value);

		/** Get the resolved font dimensions of axis labels and the legend */
		Size label_font() const;

		/** Get the background color (transparent by default) */
		uint32_t background_color() const { return m_background_color; }

		/** Set the background color (0 for transparent) */
		void background_color(uint32_t value);

/// @cond DOXYGEN_IGNORE
	protected:
		/** Redraw the chart owning this style */
		void changed();

		unsigned int m_legend_visible:1;
		unsigned int m_legend_position:2;
		Dim          m_chart_padding;
		Dim          m_label_font_size;
		String       m_label_font_role;
		bool         m_label_font_size_custom;
		uint32_t     m_background_color;
/// @endcond
	};
}
