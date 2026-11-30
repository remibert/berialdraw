#pragma once
namespace berialdraw
{
	/** Scale of the Y axis computed from the data and the configuration of the axis */
	struct ChartScale
	{
		int64_t         minimum = 0;      ///< Value at the bottom of the plot
		int64_t         maximum = 1;      ///< Value at the top of the plot (always greater than minimum)
		int64_t         step = 1;         ///< Distance between two ticks
		bool            has_data = false; ///< false if no series contains a value
		Vector<int64_t> ticks;            ///< Values of the ticks
	};

/// @cond DOXYGEN_IGNORE
	/** Measures of the labels around the plot */
	struct ChartAxisLayout
	{
		Size            font;
		Coord           line_height = 0;
		Coord           label_gap = 0;
		Coord           x_label_width = 0;
		bool            labels = true;
		Vector<String>  y_labels;
		Vector<Coord>   y_label_widths;
	};
/// @endcond

	/** Base class of charts having a X axis of categories and a Y axis of values (line chart and bar chart).
	The Y range and the ticks are computed from the data, or set with y_axis().range().
	The X labels are the labels of the categories, or the number of the category if there is no label. */
	class CartesianChart : public Chart
	{
	public:
		/** Get the axis of the categories (bottom of the plot) */
		ChartAxis & x_axis() { return m_x_axis; }

		/** Get the axis of the values (left of the plot) */
		ChartAxis & y_axis() { return m_y_axis; }

/// @cond DOXYGEN_IGNORE
	protected:
		/** Constructor */
		CartesianChart(Canvas * canvas, size_t shape_size);

		/** Paint the axes, the grid and the series */
		virtual void paint_plot(const Point & shift, const ChartRect & area) override;

		/** Paint the series inside the plot
		@param count Quantity of categories (greater than zero) */
		virtual void paint_series(const Point & shift, const ChartRect & plot, const ChartScale & scale, uint32_t count) = 0;

		/** Get the X position of the center of a category */
		virtual Coord category_x(const ChartRect & plot, uint32_t count, uint32_t index) const = 0;

		/** Get the width available for the label of a category */
		virtual Coord category_slot(const ChartRect & plot, uint32_t count) const = 0;

		/** Indicates if the automatic range of the Y axis includes zero */
		virtual bool zero_included() const;

		/** Compute the range and the ticks of the Y axis */
		void compute_scale(ChartScale & scale, Coord plot_height, Coord label_height);

		/** Get the Y position of a value (the value is limited to the range of the scale) */
		Coord value_y(const ChartRect & plot, const ChartScale & scale, int64_t value) const;

		/** Get the label of a category */
		void category_text(uint32_t index, String & label) const;

		/** Paint the grid lines behind the series */
		void paint_grid(const Point & shift, const ChartRect & plot, const ChartScale & scale, uint32_t count);

		/** Paint the axes lines, the ticks, the labels and the titles over the series */
		void paint_axes(const Point & shift, const ChartRect & area, const ChartRect & plot, const ChartScale & scale, uint32_t count, const ChartAxisLayout & layout);

		ChartAxis m_x_axis;
		ChartAxis m_y_axis;
/// @endcond
	};
}
