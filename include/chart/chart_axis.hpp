#pragma once
#include "chart/chart_value.hpp"
namespace berialdraw
{
	/** Configuration of one axis of a cartesian chart (line chart and bar chart).
	The X axis displays the categories, the Y axis displays the numeric values. */
	class ChartAxis
	{
	public:
		/** Constructor
		@param grid Initial state of the grid lines */
		ChartAxis(bool grid = false);

		/** Get the axis visibility (line, ticks and labels) */
		bool visible() const { return m_visible; }

		/** Show or hide the axis */
		void visible(bool value);

		/** Get the axis title */
		const String & title() const { return m_title; }

		/** Set the axis title (empty for no title) */
		void title(const String & value);

		/** Get the color of the axis line, ticks, labels and title */
		uint32_t color() const { return m_color; }

		/** Set the color of the axis line, ticks, labels and title */
		void color(uint32_t value);

		/** Get the line thickness in pixels */
		Dim thickness() const { return m_thickness >> 6; }

		/** Get the line thickness with a precision of 64th of a pixel */
		Dim thickness_q6() const { return m_thickness; }

		/** Set the line thickness in pixels */
		void thickness(Dim value);

		/** Set the line thickness with a precision of 64th of a pixel */
		void thickness_q6(Dim value);

		/** Get the tick length in pixels */
		Dim tick_length() const { return m_tick_length >> 6; }

		/** Get the tick length with a precision of 64th of a pixel */
		Dim tick_length_q6() const { return m_tick_length; }

		/** Set the tick length in pixels */
		void tick_length(Dim value);

		/** Get the grid lines visibility */
		bool grid() const { return m_grid; }

		/** Show or hide the grid lines */
		void grid(bool value);

		/** Get the grid lines color */
		uint32_t grid_color() const { return m_grid_color; }

		/** Set the grid lines color */
		void grid_color(uint32_t value);

		/** Get the maximum quantity of ticks of the Y axis */
		uint32_t max_ticks() const { return m_max_ticks; }

		/** Set the maximum quantity of ticks of the Y axis (at least 2) */
		void max_ticks(uint32_t value);

		/** Indicates if the range of the Y axis is set manually */
		bool range_set() const { return m_range_set; }

		/** Get the minimum of the manual range */
		int32_t range_min() const { return ChartValue::to_integer(m_range_min); }

		/** Get the minimum of the manual range, including its fractional part */
		float range_min_f() const { return ChartValue::to_float(m_range_min); }

		/** Get the maximum of the manual range */
		int32_t range_max() const { return ChartValue::to_integer(m_range_max); }

		/** Get the maximum of the manual range, including its fractional part */
		float range_max_f() const { return ChartValue::to_float(m_range_max); }

		/** Set a manual integer range for the Y axis (ignored if maximum is not greater than minimum) */
		void range(int32_t minimum, int32_t maximum);

		/** Set a floating-point range rounded to the nearest thousandth
		@return false if either value is invalid or maximum is not greater than minimum */
		bool range(double minimum, double maximum);

		/** Compute the range of the Y axis from the data */
		void auto_range();

		/** Get the distance between two ticks of the Y axis (0 for automatic) */
		uint32_t tick_step() const { return (uint32_t)(m_tick_step / ChartValue::SCALE); }

		/** Set the distance between two ticks of the Y axis (0 for automatic) */
		void tick_step(uint32_t value);

		/** Get or set the distance between two ticks as a floating-point value */
		float tick_step_f() const { return ChartValue::to_float(m_tick_step); }
		bool tick_step_f(double value);

		/** Indicates if the automatic range of the Y axis always includes zero */
		bool include_zero() const { return m_include_zero; }

		/** Force the automatic range of the Y axis to include zero (always true for bar chart) */
		void include_zero(bool value);

/// @cond DOXYGEN_IGNORE
	protected:
		friend class CartesianChart;

		/** Redraw the chart owning this axis */
		void changed();

		bool     m_visible;
		bool     m_grid;
		bool     m_range_set;
		bool     m_include_zero;
		String   m_title;
		uint32_t m_color;
		uint32_t m_grid_color;
		Dim      m_thickness;
		Dim      m_tick_length;
		uint32_t m_max_ticks;
		int64_t  m_tick_step;
		int64_t  m_range_min;
		int64_t  m_range_max;
/// @endcond
	};
}
