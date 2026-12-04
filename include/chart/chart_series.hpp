#pragma once
#include "chart/chart_value.hpp"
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

		/** Append a floating-point value rounded to the nearest thousandth, within the int32 value range
		@return false if the value is not finite or is outside the chart value range */
		bool add(double value);

		/** Append a missing value */
		void add_missing();

		/** Set the value at the index, the series is extended with missing values if the index is out of range
		@param index Category index
		@param value New value */
		void set(uint32_t index, int32_t value);

		/** Set a floating-point value rounded to the nearest thousandth, within the int32 value range
		@return false if the value is not finite or is outside the chart value range */
		bool set(uint32_t index, double value);

		/** Remove all values */
		void clear();

		/** Get the quantity of values, including the missing ones */
		uint32_t count() const { return m_values.size(); }

		/** Get the integer part of the value at the index (fractional part discarded)
		@param index Category index
		@param result Value found
		@return false if the index is out of range or if the value is missing */
		bool value(uint32_t index, int32_t & result) const;

		/** Get the value at the index as a float */
		bool value(uint32_t index, float & result) const;

		/** Get the value at the index as a double */
		bool value(uint32_t index, double & result) const;

		/** Get the integer parts of the minimum and maximum (fractional parts discarded)
		@return false if the series has no value */
		bool range(int32_t & minimum, int32_t & maximum) const;

		/** Get the minimum and maximum of the values present as floats */
		bool range(float & minimum, float & maximum) const;

		/** Get the minimum and maximum of the values present as doubles */
		bool range(double & minimum, double & maximum) const;

/// @cond DOXYGEN_IGNORE
		friend class PieChart;

		/** Append a value already converted to the internal fixed-point representation */
		void add_scaled(int64_t value);

		/** Set a value already converted to the internal fixed-point representation */
		void set_scaled(uint32_t index, int64_t value);

		/** Get the stored fixed-point value */
		bool value_scaled(uint32_t index, int64_t & result) const;

		/** Get the range of the stored fixed-point values */
		bool range_scaled(int64_t & minimum, int64_t & maximum) const;

	protected:
		/** Redraw the chart */
		void changed();

		Chart *          m_chart;
		String           m_name;
		uint32_t         m_color;
		Dim              m_thickness;
		Dim              m_marker_size;
		Vector<int64_t>  m_values;
		Vector<uint8_t>  m_present;
/// @endcond
	};
}
