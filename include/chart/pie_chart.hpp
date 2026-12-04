#pragma once
namespace berialdraw
{
	/** Pie chart: one slice per category, the angle of a slice is proportional to its value.
	The values come from the first series. Slices start from the top and go clockwise.
	Zero and negative values are not displayed. The chart has no axis. */
	class PieChart : public Chart
	{
	public:
		/** Constructor for PieChart.
		@param canvas Pointer to the canvas object. */
		PieChart(Canvas * canvas);

		/** Destructor for PieChart. */
		virtual ~PieChart();

		/** Add a slice
		@param label Name of the slice displayed in the legend
		@param value Value of the slice
		@param color Color of the slice (0 to take a color of the default palette)
		@return false if the value is negative, the slice is then not added */
		bool add(const String & label, int32_t value, uint32_t color = 0);

		/** Add a non-negative floating-point slice rounded to the nearest thousandth
		@return false if the value is negative, invalid, or outside the chart value range */
		bool add(const String & label, double value, uint32_t color = 0);

		/** Indicates if the percentage is displayed in the slices */
		bool percent_labels() const { return m_percent_labels; }

		/** Display the percentage in the slices, small slices have no label */
		void percent_labels(bool value);

#ifdef _DEBUG
		/** Unitary tests for the PieChart class. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
#endif

/// @cond DOXYGEN_IGNORE
	protected:
		/** Paint the slices */
		virtual void paint_plot(const Point & shift, const ChartRect & area) override;

		/** The legend displays one entry per category */
		virtual void legend_entries(Vector<ChartLegendEntry> & entries) override;

		/** Paint a slice between two angles measured clockwise from the top (64th of a degree) */
		void paint_slice(const Point & shift, Coord cx, Coord cy, Coord radius, Coord from, Coord to, uint32_t color);

		/** Paint a part of a slice, angles are measured counterclockwise from the right (64th of a degree) */
		void paint_pie(const Point & shift, Coord cx, Coord cy, Coord radius, Coord start, Coord end, uint32_t color);

		/** Paint the percentage in the middle of a slice using its palette foreground when available */
		void paint_percent(const Point & shift, Coord cx, Coord cy, Coord radius, Coord from, Coord to, int64_t value, int64_t total, uint32_t slice_color);

		bool m_percent_labels;
/// @endcond
	};
}
