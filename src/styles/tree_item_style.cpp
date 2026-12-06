#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeItemStyle::TreeItemStyle()
{
}

void TreeItemStyle::serialize(JsonIterator& it)
{
	it["selected_color"] = (int64_t)m_selected_color;
	it["selected_text_color"] = (int64_t)m_selected_text_color;
	it["hover_color"] = (int64_t)m_hover_color;
	it["hover_text_color"] = (int64_t)m_hover_text_color;
	it["disabled_color"] = (int64_t)m_disabled_color;
	it["disabled_text_color"] = (int64_t)m_disabled_text_color;
	it["indicator_color"] = (int64_t)m_indicator_color;
	it["indicator_size"] = (int64_t)m_indicator_size;
}

void TreeItemStyle::unserialize(JsonIterator& it)
{
	m_selected_color = (uint32_t)(it["selected_color"] | (int64_t)m_selected_color);
	m_selected_text_color = (uint32_t)(it["selected_text_color"] | (int64_t)m_selected_text_color);
	m_hover_color = (uint32_t)(it["hover_color"] | (int64_t)m_hover_color);
	m_hover_text_color = (uint32_t)(it["hover_text_color"] | (int64_t)m_hover_text_color);
	m_disabled_color = (uint32_t)(it["disabled_color"] | (int64_t)m_disabled_color);
	m_disabled_text_color = (uint32_t)(it["disabled_text_color"] | (int64_t)m_disabled_text_color);
	m_indicator_color = (uint32_t)(it["indicator_color"] | (int64_t)m_indicator_color);
	m_indicator_size = (Dim)(it["indicator_size"] | (int64_t)m_indicator_size);
}

TreeItemStyle& TreeItemStyle::operator=(const TreeItemStyle& other)
{
	set(other);
	return *this;
}

void TreeItemStyle::set(const TreeItemStyle& other)
{
	if (this != &other)
	{
		m_selected_color = other.m_selected_color;
		m_selected_text_color = other.m_selected_text_color;
		m_hover_color = other.m_hover_color;
		m_hover_text_color = other.m_hover_text_color;
		m_disabled_color = other.m_disabled_color;
		m_disabled_text_color = other.m_disabled_text_color;
		m_indicator_color = other.m_indicator_color;
		m_indicator_size = other.m_indicator_size;
	}
}

Style* TreeItemStyle::create()
{
	return new TreeItemStyle;
}

void TreeItemStyle::selected_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_selected_color = color;
}

void TreeItemStyle::selected_text_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_selected_text_color = color;
}

void TreeItemStyle::hover_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_hover_color = color;
}

void TreeItemStyle::hover_text_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_hover_text_color = color;
}

void TreeItemStyle::disabled_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_disabled_color = color;
}

void TreeItemStyle::disabled_text_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_disabled_text_color = color;
}

void TreeItemStyle::indicator_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_indicator_color = color;
}

void TreeItemStyle::indicator_size(Dim pixels)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_indicator_size = pixels << 6;
}
