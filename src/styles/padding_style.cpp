#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Constructor */
PaddingStyle::PaddingStyle()
{
}

/** Serialize the content of widget into json */
void PaddingStyle::serialize(JsonIterator & it)
{
	m_padding.serialize (StyleNames::TEXT_PADDING,it);
}

/** Unserialize the content of widget from json */
void PaddingStyle::unserialize(JsonIterator & it)
{
	m_padding.unserialize (StyleNames::TEXT_PADDING,it);
}

/** Copy operator */
PaddingStyle& PaddingStyle::operator=(const PaddingStyle& other)
{
	set(other);
	return *this;
}

/** Set properties with another */
void PaddingStyle::set(const PaddingStyle & other)
{
	if (this != &other)
	{
		m_padding     = other.m_padding;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		on_padding_changed();
	}
}

Style * PaddingStyle::create()
{
	return new PaddingStyle;
}

/** Set the padding */
// Notify derived widgets when their content padding changes
void PaddingStyle::on_padding_changed()
{
}

void PaddingStyle::padding(const Margin & m)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_padding = m;
	on_padding_changed();
}

/** Set the padding in pixels */
void PaddingStyle::padding(Dim top, Dim left, Dim bottom, Dim right)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_padding.set(top,left,bottom,right);
	on_padding_changed();
}

/** Set the padding with a precision of 64th of a pixel */
void PaddingStyle::padding_q6(Dim top, Dim left, Dim bottom, Dim right)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_padding.set_q6(top,left,bottom,right);
	on_padding_changed();
}

/** Set the padding */
void PaddingStyle::padding(Dim horizontal, Dim vertical)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_padding.set(vertical,horizontal,vertical,horizontal);
	on_padding_changed();
}

/** Set the padding */
void PaddingStyle::padding(Dim value)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_padding.set(value,value,value,value);
	on_padding_changed();
}

