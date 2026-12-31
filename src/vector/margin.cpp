#include "berialdraw_imp.hpp"

using namespace berialdraw;

Margin::Margin(int v)
{
	set(v,v,v,v);
}

Margin::Margin(Dim t, Dim l, Dim b, Dim r, bool pixel)
{
	if(pixel)
	{
		set(t,l,b,r);
	}
	else
	{
		set_q6(t,l,b,r);
	}
}

Margin::Margin(const Margin& p) : m_top(p.m_top), m_left(p.m_left),m_bottom(p.m_bottom),m_right(p.m_right)
{
}

void Margin::serialize(const char * name, JsonIterator & it) const
{
	it[name][q6(StyleNames::MARGIN_TOP)]    = (int)(m_top);
	it[name][q6(StyleNames::MARGIN_LEFT)]   = (int)(m_left);
	it[name][q6(StyleNames::MARGIN_BOTTOM)] = (int)(m_bottom);
	it[name][q6(StyleNames::MARGIN_RIGHT)]  = (int)(m_right);
}

void Margin::unserialize(const char * name, JsonIterator & it)
{
	JsonIterator margin = it[name];
	if (margin.type() == JsonType::INT)
	{
		int value = margin;
		if (value >= 0)
		{
			Dim value_q6 = (Dim)value << 6;
			m_top = (uint16_t)value_q6;
			m_left = (uint16_t)value_q6;
			m_bottom = (uint16_t)value_q6;
			m_right = (uint16_t)value_q6;
		}
	}
	else if (margin.type() == JsonType::OBJECT && margin.exists(q6(StyleNames::MARGIN_TOP)))
	{
		m_top = margin[q6(StyleNames::MARGIN_TOP)] | m_top;
	}
	else if (margin.type() == JsonType::OBJECT && margin.exists(StyleNames::MARGIN_TOP))
	{
		m_top = (Dim)(margin[StyleNames::MARGIN_TOP] | (int)(m_top >> 6)) << 6;
	}
	if (margin.type() == JsonType::OBJECT && margin.exists(q6(StyleNames::MARGIN_LEFT)))
	{
		m_left = margin[q6(StyleNames::MARGIN_LEFT)] | m_left;
	}
	else if (margin.type() == JsonType::OBJECT && margin.exists(StyleNames::MARGIN_LEFT))
	{
		m_left = (Dim)(margin[StyleNames::MARGIN_LEFT] | (int)(m_left >> 6)) << 6;
	}
	if (margin.type() == JsonType::OBJECT && margin.exists(q6(StyleNames::MARGIN_BOTTOM)))
	{
		m_bottom = margin[q6(StyleNames::MARGIN_BOTTOM)] | m_bottom;
	}
	else if (margin.type() == JsonType::OBJECT && margin.exists(StyleNames::MARGIN_BOTTOM))
	{
		m_bottom = (Dim)(margin[StyleNames::MARGIN_BOTTOM] | (int)(m_bottom >> 6)) << 6;
	}
	if (margin.type() == JsonType::OBJECT && margin.exists(q6(StyleNames::MARGIN_RIGHT)))
	{
		m_right = margin[q6(StyleNames::MARGIN_RIGHT)] | m_right;
	}
	else if (margin.type() == JsonType::OBJECT && margin.exists(StyleNames::MARGIN_RIGHT))
	{
		m_right = (Dim)(margin[StyleNames::MARGIN_RIGHT] | (int)(m_right >> 6)) << 6;
	}
}

/** Print content */
void Margin::print(const char* name, bool newline) const
{
	bd_printf("%s t=%s l=%s b=%s r=%s%s", name, format_dim(m_top).c_str(), format_dim(m_left).c_str(), format_dim(m_bottom).c_str(), format_dim(m_right).c_str(), newline ? "\n" : "");
}
