#pragma once
#include <stdint.h>

namespace berialdraw
{
	int64_t float_to_q6(float value);
	float q6_to_float(int64_t value);

	template<typename T>
	inline T float_to_q6(float value)
	{
		return static_cast<T>(float_to_q6(value));
	}

	template<typename T>
	inline float q6_to_float(T value)
	{
		return q6_to_float(static_cast<int64_t>(value));
	}

	inline float multiply_f(float a, float b)
	{
		return a * b;
	}
}