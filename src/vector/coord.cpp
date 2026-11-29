#include "berialdraw_imp.hpp"
#include <cmath>

using namespace berialdraw;

int64_t berialdraw::float_to_q6(float value)
{
	return std::lround(value * 64.0f);
}

float berialdraw::q6_to_float(int64_t value)
{
	return static_cast<float>(value) / 64.0f;
}

Coord berialdraw::multiply(Coord a, Coord b)
{
	return a*b;
}

Coord berialdraw::multiply_q6(Coord a, Coord b)
{
	Coord result;
	result = (Coord)(((uint64_t) a * (uint64_t) b)>>6);
	return result;
}


bool berialdraw::unserialize(const char * name, JsonIterator & it, Coord & value)
{
	int v     = it[name]    | Size::MAX_SIZE;
	value     = (v    == Size::MAX_SIZE) ? value    : v ;
	return v == Size::MAX_SIZE;
}
