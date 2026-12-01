#pragma once
namespace berialdraw
{
	class Region;

	/** Rectangle expressed with a precision of 64th of a pixel */
	struct ChartRect
	{
		Coord x = 0; ///< Left position
		Coord y = 0; ///< Top position
		Coord w = 0; ///< Width
		Coord h = 0; ///< Height
	};

	/** Kind of swatch displayed in front of each legend entry */
	enum ChartLegendMark
	{
		CHART_LEGEND_MARK_LINE = 0, ///< Short horizontal line
		CHART_LEGEND_MARK_BOX  = 1, ///< Filled square
	};

	/** One entry of the legend */
	struct ChartLegendEntry
	{
		String   label;         ///< Text displayed
		uint32_t color = 0;     ///< Swatch color
		Dim      thickness = 0; ///< Swatch thickness for line marks (64th of a pixel)
	};

/// @cond DOXYGEN_IGNORE
	/** Measures shared by all the entries of a legend */
	struct ChartLegendLayout
	{
		Size            font;
		Coord           line_height = 0;
		Coord           gap = 0;
		Coord           row_gap = 0;
		Coord           swatch_width = 0;
		ChartLegendMark mark = CHART_LEGEND_MARK_BOX;
		Vector<Coord>   widths;
	};
/// @endcond

	/** Base class of all charts. A chart is a shape drawn in a Canvas.
	It manages the title (text of the chart), the legend, the categories and the series.
	The chart is drawn inside the position and size of the shape. If no size is set,
	it uses the content area of its canvas.

	The chart owns its series: they are created with add_series() and destroyed with the chart.

	Example:
	@code
	LineChart * chart = new LineChart(canvas);
	chart->position(10, 10);
	chart->size(460, 460);
	chart->title("Monthly revenue");
	chart->category("Jan");
	chart->category("Feb");
	ChartSeries * actual = chart->add_series("Actual", Color::BLUE);
	actual->add(120);
	actual->add(95);
	@endcode */
	class Chart : public Shape, public TextStyle, public ChartStyle
	{
	public:
		/** Destructor, destroys all series */
		virtual ~Chart();

		/** Set the title of the chart (empty for no title) */
		void title(const String & value);

		/** Get the title of the chart */
		const String & title();

		/** Create a new series owned by the chart
		@param name Name displayed in the legend
		@param color Color of the series (0 to take a color of the default palette)
		@return The new series, valid until the series or the chart is removed */
		ChartSeries * add_series(const String & name, uint32_t color = 0);

		/** Get a series
		@param index Index of the series
		@return The series or null if the index is out of range */
		ChartSeries * series(uint32_t index) const;

		/** Get the quantity of series */
		uint32_t series_count() const;

		/** Remove and destroy a series (the pointers on this series are no longer valid)
		@param index Index of the series */
		void remove_series(uint32_t index);

		/** Append a category: a label of the X axis or the name of a slice of a pie chart
		@param label Text displayed
		@param color Color of the category used by the pie chart (0 to take a color of the default palette) */
		void category(const String & label, uint32_t color = 0);

		/** Get the quantity of categories */
		uint32_t category_count() const;

		/** Get the label of a category
		@param index Index of the category
		@param label Label found
		@return false if the index is out of range */
		bool category_label(uint32_t index, String & label) const;

		/** Get the color of a category (explicit color or color of the default palette) */
		uint32_t category_color(uint32_t index) const;

		/** Remove all series and categories */
		void clear();

		/** Paint the chart */
		virtual void paint(const Point & shift) override;

		/** Get the polygon of the shape (unused, charts draw several shapes) */
		virtual const Polygon & polygon() const override
		{
			return m_polygon;
		}

		/** Get a color from the full theme palette, cycling back to the first color */
		static uint32_t palette_color(uint32_t index);

/// @cond DOXYGEN_IGNORE
	protected:
		/** Constructor
		@param canvas Canvas where the chart is drawn
		@param shape_size Size of the derived class (required by the invalidator) */
		Chart(Canvas * canvas, size_t shape_size);

		/** Remove operator = and copy */
		Chart(const Chart & other) = delete;
		Chart& operator=(const Chart & other) = delete;

		/** Paint the content of the chart in the area left by the title and the legend */
		virtual void paint_plot(const Point & shift, const ChartRect & area) = 0;

		/** Get the entries of the legend (by default one entry by series) */
		virtual void legend_entries(Vector<ChartLegendEntry> & entries);

		/** Get the kind of swatch of the legend */
		virtual ChartLegendMark legend_mark() const;

		/** Get the quantity of categories displayed: the greater of the quantity of categories and of the values of each series */
		uint32_t data_count() const;

		/** Redraw the chart */
		void invalidate_chart();

		/** Measure a text with a font */
		Size measure_text(const String & value, const Size & font);

		/** Paint a horizontal text, x and y are the top left corner */
		void paint_text(const Point & shift, const String & value, Coord x, Coord y, const Size & font, uint32_t color);

		/** Paint a text rotated around its center, cx and cy are the center of the text */
		void paint_text_rotated(const Point & shift, const String & value, Coord cx, Coord cy, const Size & font, uint32_t color, Coord angle);

		/** Fill a rectangle aligned on the pixels
		@param min_one Indicates if the rectangle must be at least one pixel wide and high */
		void fill_rect(const Point & shift, Coord x, Coord y, Coord w, Coord h, uint32_t color, bool min_one);

		/** Limit the drawing to a rectangle */
		void clip_begin(const Point & shift, const ChartRect & rect, Region & saved);

		/** Restore the drawing region */
		void clip_end(Region & saved);

		/** Paint the title and reduce the area left */
		void paint_title(const Point & shift, ChartRect & area);

		/** Paint the legend and reduce the area left */
		void paint_legend(const Point & shift, ChartRect & area);

		/** Paint the legend in rows above or below the plot */
		void paint_legend_rows(const Point & shift, ChartRect & area, const Vector<ChartLegendEntry> & entries, const ChartLegendLayout & layout, bool top);

		/** Paint the legend in a column on the left or on the right of the plot */
		void paint_legend_column(const Point & shift, ChartRect & area, const Vector<ChartLegendEntry> & entries, const ChartLegendLayout & layout, bool left);

		/** Paint one entry of the legend */
		void paint_legend_entry(const Point & shift, const ChartLegendEntry & entry, Coord x, Coord y, const ChartLegendLayout & layout);

		Polygon                  m_polygon;
		Vector<ChartSeries*>     m_series;
		Vector<String>           m_categories;
		Vector<uint32_t>         m_category_colors;
/// @endcond
	};
}
