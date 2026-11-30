#pragma once
namespace berialdraw
{
	/** Bar chart: the series of a category are displayed side by side (grouped bars).
	The bars start from zero, the range of the Y axis always includes zero unless it is set manually.
	A missing value is not drawn. */
	class BarChart : public CartesianChart
	{
	public:
		/** Constructor for BarChart.
		@param canvas Pointer to the canvas object. */
		BarChart(Canvas * canvas);

		/** Destructor for BarChart. */
		virtual ~BarChart();

		/** Get the space between two groups of bars, in percent of the width of a category */
		uint32_t group_spacing() const { return m_group_spacing; }

		/** Set the space between two groups of bars, in percent of the width of a category (0 to 90) */
		void group_spacing(uint32_t percent);

		/** Get the space in pixels between two bars of the same group */
		Dim bar_spacing() const { return m_bar_spacing >> 6; }

		/** Set the space in pixels between two bars of the same group */
		void bar_spacing(Dim value);

#ifdef _DEBUG
		/** Unitary tests for the BarChart class. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
#endif

/// @cond DOXYGEN_IGNORE
	protected:
		/** Paint the bars */
		virtual void paint_series(const Point & shift, const ChartRect & plot, const ChartScale & scale, uint32_t count) override;

		/** Get the X position of the center of a group of bars */
		virtual Coord category_x(const ChartRect & plot, uint32_t count, uint32_t index) const override;

		/** Get the width available for the label of a category */
		virtual Coord category_slot(const ChartRect & plot, uint32_t count) const override;

		/** The bars always start from zero */
		virtual bool zero_included() const override;

		uint32_t m_group_spacing;
		Dim      m_bar_spacing;
/// @endcond
	};
}
