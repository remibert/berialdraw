#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Set the normalized gradient axis. */
void LinearGradient::endpoints(const GradientPoint& start, const GradientPoint& end)
{
	m_start = start;
	m_end = end;
}

/** Set the normalized gradient axis from scalar coordinates. */
void LinearGradient::endpoints(std::uint16_t start_x, std::uint16_t start_y,
	std::uint16_t end_x, std::uint16_t end_y)
{
	GradientPoint start = { start_x, start_y };
	GradientPoint end = { end_x, end_y };
	endpoints(start, end);
}

/** Add a color stop in nondecreasing offset order. */
bool LinearGradient::add_stop(std::uint16_t offset, std::uint32_t color)
{
	bool result = m_stops.empty() || offset >= m_stops[(int32_t)m_stops.size() - 1].offset;
	if (result)
	{
		GradientStop stop;
		stop.offset = offset;
		stop.color = color;
		m_stops.push_back(stop);
	}
	return result;
}

/** Remove every color stop. */
void LinearGradient::clear_stops()
{
	m_stops.clear();
}

/** Check whether the gradient has a usable axis and enough stops to interpolate. */
bool LinearGradient::valid() const
{
	return m_stops.size() >= 2 &&
		(m_start.x != m_end.x || m_start.y != m_end.y);
}
