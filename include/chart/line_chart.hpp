#pragma once
namespace berialdraw
{
	class PolyLines;

	/** Line chart: one line per series, one point per category.
	A missing value interrupts the line. Markers can be displayed on the points with ChartSeries::marker_size(). */
	class LineChart : public CartesianChart
	{
	public:
		/** Constructor for LineChart.
		@param canvas Pointer to the canvas object. */
		LineChart(Canvas * canvas);

		/** Destructor for LineChart. */
		virtual ~LineChart();

#ifdef _DEBUG
		/** Unitary tests for the LineChart class. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
#endif

/// @cond DOXYGEN_IGNORE
	protected:
		/** Paint one line per series */
		virtual void paint_series(const Point & shift, const ChartRect & plot, const ChartScale & scale, uint32_t count) override;

		/** The first point is on the left of the plot, the last point is on the right */
		virtual Coord category_x(const ChartRect & plot, uint32_t count, uint32_t index) const override;

		/** Get the width available for the label of a category */
		virtual Coord category_slot(const ChartRect & plot, uint32_t count) const override;

		/** The legend displays a short line for each series */
		virtual ChartLegendMark legend_mark() const override;

		/** Paint the points collected since the last missing value */
		void paint_run(const Point & shift, PolyLines & lines, uint32_t length, Coord last_x, Coord last_y, ChartSeries * current);
/// @endcond
	};
}
