#pragma once
namespace berialdraw
{
	class Chart;

	/** A series of values displayed by a chart: one line, one bar per category or the slices of a pie.
	A value can be missing for a category, it is then not drawn.
	The series are owned by the chart which created them with Chart::add_series(). */
	class ChartSeries
	{
	public:
		/** Constructor, use Chart::add_series() to create a series attached to a chart
		@param chart Chart redrawn when the series changes
		@param name Name displayed in the legend
		@param color Series color */
		ChartSeries(Chart * chart, const String & name, uint32_t color);

		/** Get the name displayed in the legend */
		const String & name() const { return m_name; }

		/** Set the name displayed in the legend */
		void name(const String & value);

		/** Get the color of the series */
		uint32_t color() const { return m_color; }

		/** Set the color of the series */
		void color(uint32_t value);

		/** Get the line thickness in pixels */
		Dim thickness() const { return m_thickness >> 6; }

		/** Get the line thickness with a precision of 64th of a pixel */
		Dim thickness_q6() const { return m_thickness; }

		/** Set the line thickness in pixels */
		void thickness(Dim value);

		/** Set the line thickness with a precision of 64th of a pixel */
		void thickness_q6(Dim value);

		/** Get the size in pixels of the markers drawn on each point of a line (0 for no marker) */
		Dim marker_size() const { return m_marker_size >> 6; }

		/** Get the size of the markers with a precision of 64th of a pixel */
		Dim marker_size_q6() const { return m_marker_size; }

		/** Set the size in pixels of the markers drawn on each point of a line (0 for no marker) */
		void marker_size(Dim value);

		/** Set the size of the markers with a precision of 64th of a pixel */
		void marker_size_q6(Dim value);

		/** Append a value */
		void add(int32_t value);

		/** Append a missing value */
		void add_missing();

		/** Set the value at the index, the series is extended with missing values if the index is out of range
		@param index Category index
		@param value New value */
		void set(uint32_t index, int32_t value);

		/** Remove all values */
		void clear();

		/** Get the quantity of values, including the missing ones */
		uint32_t count() const { return m_values.size(); }

		/** Get the value at the index
		@param index Category index
		@param result Value found
		@return false if the index is out of range or if the value is missing */
		bool value(uint32_t index, int32_t & result) const;

		/** Get the minimum and the maximum of the values present
		@return false if the series has no value */
		bool range(int32_t & minimum, int32_t & maximum) const;

/// @cond DOXYGEN_IGNORE
	protected:
		/** Redraw the chart */
		void changed();

		Chart *          m_chart;
		String           m_name;
		uint32_t         m_color;
		Dim              m_thickness;
		Dim              m_marker_size;
		Vector<int32_t>  m_values;
		Vector<uint8_t>  m_present;
/// @endcond
	};
}
