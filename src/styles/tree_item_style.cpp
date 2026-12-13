#include "berialdraw_imp.hpp"

using namespace berialdraw;

TreeItemStyle::TreeItemStyle()
{
}

// Notify derived widgets when node icon metrics change
void TreeItemStyle::on_tree_item_metrics_changed()
{
}

void TreeItemStyle::serialize(JsonIterator& it)
{
	it[StyleNames::TREEITEM_SELECTED_COLOR] = (int64_t)m_selected_color;
	it[StyleNames::TREEITEM_SELECTED_TEXT_COLOR] = (int64_t)m_selected_text_color;
	it[StyleNames::TREEITEM_ROW_TEXT_COLOR] = (int64_t)m_row_text_color;
	it[StyleNames::TREEITEM_HOVER_COLOR] = (int64_t)m_hover_color;
	it[StyleNames::TREEITEM_HOVER_TEXT_COLOR] = (int64_t)m_hover_text_color;
	it[StyleNames::TREEITEM_DISABLED_COLOR] = (int64_t)m_disabled_color;
	it[StyleNames::TREEITEM_DISABLED_TEXT_COLOR] = (int64_t)m_disabled_text_color;
	it[StyleNames::TREEITEM_EXPANDER_COLOR] = (int64_t)m_expander_color;
	it[StyleNames::TREEITEM_EXPANDER_SELECTED_COLOR] = (int64_t)m_expander_selected_color;
	it[StyleNames::TREEITEM_EXPANDED_ICON] = m_expanded_icon;
	it[StyleNames::TREEITEM_COLLAPSED_ICON] = m_collapsed_icon;
	it[StyleNames::TREEITEM_SHOW_ICONS] = m_show_icons;
	it[StyleNames::TREEITEM_FOLDER_OPEN_ICON] = m_folder_open_icon;
	it[StyleNames::TREEITEM_FOLDER_CLOSED_ICON] = m_folder_closed_icon;
	it[StyleNames::TREEITEM_LEAF_ICON] = m_leaf_icon;
}

void TreeItemStyle::unserialize(JsonIterator& it)
{
	String previous_expanded_icon = m_expanded_icon;
	String previous_collapsed_icon = m_collapsed_icon;
	bool previous_show_icons = m_show_icons;
	String previous_folder_open_icon = m_folder_open_icon;
	String previous_folder_closed_icon = m_folder_closed_icon;
	String previous_leaf_icon = m_leaf_icon;
	m_selected_color = (uint32_t)(it[StyleNames::TREEITEM_SELECTED_COLOR] | (int64_t)m_selected_color);
	m_selected_text_color = (uint32_t)(it[StyleNames::TREEITEM_SELECTED_TEXT_COLOR] | (int64_t)m_selected_text_color);
	m_row_text_color = (uint32_t)(it[StyleNames::TREEITEM_ROW_TEXT_COLOR] | (int64_t)m_row_text_color);
	m_hover_color = (uint32_t)(it[StyleNames::TREEITEM_HOVER_COLOR] | (int64_t)m_hover_color);
	m_hover_text_color = (uint32_t)(it[StyleNames::TREEITEM_HOVER_TEXT_COLOR] | (int64_t)m_hover_text_color);
	m_disabled_color = (uint32_t)(it[StyleNames::TREEITEM_DISABLED_COLOR] | (int64_t)m_disabled_color);
	m_disabled_text_color = (uint32_t)(it[StyleNames::TREEITEM_DISABLED_TEXT_COLOR] | (int64_t)m_disabled_text_color);
	m_expander_color = (uint32_t)(it[StyleNames::TREEITEM_EXPANDER_COLOR] | (int64_t)m_expander_color);
	m_expander_selected_color = (uint32_t)(it[StyleNames::TREEITEM_EXPANDER_SELECTED_COLOR] | (int64_t)m_expander_selected_color);
	m_expanded_icon = it[StyleNames::TREEITEM_EXPANDED_ICON] | m_expanded_icon;
	m_collapsed_icon = it[StyleNames::TREEITEM_COLLAPSED_ICON] | m_collapsed_icon;
	m_show_icons = it[StyleNames::TREEITEM_SHOW_ICONS] | m_show_icons;
	m_folder_open_icon = it[StyleNames::TREEITEM_FOLDER_OPEN_ICON] | m_folder_open_icon;
	m_folder_closed_icon = it[StyleNames::TREEITEM_FOLDER_CLOSED_ICON] | m_folder_closed_icon;
	m_leaf_icon = it[StyleNames::TREEITEM_LEAF_ICON] | m_leaf_icon;
	if (previous_expanded_icon != m_expanded_icon || previous_collapsed_icon != m_collapsed_icon ||
		previous_show_icons != m_show_icons || previous_folder_open_icon != m_folder_open_icon ||
		previous_folder_closed_icon != m_folder_closed_icon || previous_leaf_icon != m_leaf_icon)
	{
		on_tree_item_metrics_changed();
	}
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
		m_row_text_color = other.m_row_text_color;
		m_hover_color = other.m_hover_color;
		m_hover_text_color = other.m_hover_text_color;
		m_disabled_color = other.m_disabled_color;
		m_disabled_text_color = other.m_disabled_text_color;
		m_expander_color = other.m_expander_color;
		m_expander_selected_color = other.m_expander_selected_color;
		m_expanded_icon = other.m_expanded_icon;
		m_collapsed_icon = other.m_collapsed_icon;
		m_show_icons = other.m_show_icons;
		m_folder_open_icon = other.m_folder_open_icon;
		m_folder_closed_icon = other.m_folder_closed_icon;
		m_leaf_icon = other.m_leaf_icon;
		on_tree_item_metrics_changed();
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

// Set the default row text color
void TreeItemStyle::row_text_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_row_text_color = color;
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

void TreeItemStyle::expander_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_expander_color = color;
}

void TreeItemStyle::expander_selected_color(uint32_t color)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_expander_selected_color = color;
}

void TreeItemStyle::expanded_icon(const String& icon)
{
	if (!(m_expanded_icon == icon))
	{
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		m_expanded_icon = icon;
		on_tree_item_metrics_changed();
	}
}

void TreeItemStyle::collapsed_icon(const String& icon)
{
	if (!(m_collapsed_icon == icon))
	{
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		m_collapsed_icon = icon;
		on_tree_item_metrics_changed();
	}
}

void TreeItemStyle::show_icons(bool value)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_show_icons = value;
	on_tree_item_metrics_changed();
}

void TreeItemStyle::folder_open_icon(const String& icon)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_folder_open_icon = icon;
	on_tree_item_metrics_changed();
}

void TreeItemStyle::folder_closed_icon(const String& icon)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_folder_closed_icon = icon;
	on_tree_item_metrics_changed();
}

void TreeItemStyle::leaf_icon(const String& icon)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_leaf_icon = icon;
	on_tree_item_metrics_changed();
}
