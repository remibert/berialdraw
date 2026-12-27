#pragma once
#include <cstdint>
#include "tool/vector.hpp"

namespace berialdraw
{
	/** A point in normalized object coordinates, from 0 to 65535 on each axis. */
	struct GradientPoint
	{
		std::uint16_t x = 0;
		std::uint16_t y = 0;
	};

	/** One color stop on a linear gradient. The color uses ARGB or a themed color ID. */
	struct GradientStop
	{
		std::uint16_t offset = 0;
		std::uint32_t color = 0;
	};

	/** Linear gradient whose axis is relative to the filled object's bounds. */
	class LinearGradient
	{
	public:
		static constexpr std::uint16_t MAX_VALUE = 65535;

		/** Create a horizontal gradient axis from the left to the right edge. */
		LinearGradient() = default;

		/** Set the normalized start and end points. */
		void endpoints(const GradientPoint& start, const GradientPoint& end);
		void endpoints(std::uint16_t start_x, std::uint16_t start_y,
			std::uint16_t end_x, std::uint16_t end_y);

		/** Return the normalized start point. */
		const GradientPoint& start() const { return m_start; }

		/** Return the normalized end point. */
		const GradientPoint& end() const { return m_end; }

		/** Add a stop in nondecreasing offset order. Equal offsets create a hard transition. */
		bool add_stop(std::uint16_t offset, std::uint32_t color);

		/** Remove every color stop. */
		void clear_stops();

		/** Return the number of stops. */
		std::uint32_t stop_count() const { return m_stops.size(); }

		/** Return a stop by index; index must be less than stop_count(). */
		const GradientStop& stop(std::uint32_t index) const { return m_stops[(int)index]; }

		/** Return whether this gradient has a nonzero axis and at least two stops. */
		bool valid() const;

#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
#endif

	private:
		GradientPoint m_start { 0, 0 };
		GradientPoint m_end { MAX_VALUE, 0 };
		Vector<GradientStop> m_stops;
	};
}
