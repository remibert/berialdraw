#pragma once
#include <cmath>
#include <cstdio>
#include <cstring>

namespace berialdraw
{
	/** Shared fixed-point helpers for chart data and axis values. */
	namespace ChartValue
	{
		/** Internal precision: three decimal places; magnitude is bounded by the int32 value range. */
		static const int64_t SCALE = 1000;
		static const int64_t MINIMUM = (int64_t)INT32_MIN * SCALE;
		static const int64_t MAXIMUM = (int64_t)INT32_MAX * SCALE + (SCALE - 1);

		inline int64_t from_integer(int32_t value)
		{
			return (int64_t)value * SCALE;
		}

		inline bool from_float(double value, int64_t & result)
		{
			bool valid = std::isfinite(value);
			if (valid)
			{
				double scaled = value * (double)SCALE;
				if (scaled < (double)MINIMUM - 0.5 || scaled > (double)MAXIMUM + 0.5)
				{
					valid = false;
				}
				else
				{
					scaled += (scaled < 0) ? -0.5 : 0.5;
					result = (int64_t)scaled;
					if (result < MINIMUM || result > MAXIMUM)
					{
						valid = false;
					}
				}
			}
			return valid;
		}

		inline float to_float(int64_t value)
		{
			return (float)value / (float)SCALE;
		}

		inline double to_double(int64_t value)
		{
			return (double)value / (double)SCALE;
		}

		inline int32_t to_integer(int64_t value)
		{
			return (int32_t)(value / SCALE);
		}

		inline void format(String & result, int64_t value)
		{
			bool negative = value < 0;
			uint64_t magnitude = negative ? (uint64_t)(-(value + 1)) + 1 : (uint64_t)value;
			uint64_t integer = magnitude / (uint64_t)SCALE;
			uint32_t fraction = (uint32_t)(magnitude % (uint64_t)SCALE);
			char buffer[64];
			if (fraction == 0)
			{
				snprintf(buffer, sizeof(buffer), "%s%llu", negative ? "-" : "", (unsigned long long)integer);
			}
			else
			{
				snprintf(buffer, sizeof(buffer), "%s%llu.%03u", negative ? "-" : "", (unsigned long long)integer, fraction);
				size_t length = strlen(buffer);
				while (length > 0 && buffer[length - 1] == '0')
				{
					buffer[--length] = '\0';
				}
			}
			result = buffer;
		}

		inline int64_t multiply_divide(int64_t value, int64_t multiplier, int64_t divisor)
		{
			int64_t result = 0;
			int64_t remainder = 0;
			// Compute the quotient by bits to avoid overflowing value * multiplier.
			for (int bit = 63; bit >= 0; bit--)
			{
				result <<= 1;
				remainder <<= 1;
				if (((uint64_t)multiplier & ((uint64_t)1 << bit)) != 0)
				{
					remainder += value;
				}
				result += remainder / divisor;
				remainder %= divisor;
			}
			return result;
		}
	}
}
