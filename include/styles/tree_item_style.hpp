#pragma once
namespace berialdraw
{
	/**
	 * @brief Visual properties for a TreeGrid item, including its expansion markers.
	 *
	 * The expanded and collapsed markers are rich-text strings. They can contain
	 * vector paths using the same $<'path':...> syntax as other widget styles.
	 */
	class TreeItemStyle : public Style
	{
	public:
		/** Create an item style with default colors and text markers. */
		TreeItemStyle();
		/** Serialize style properties to JSON. */
		void serialize(JsonIterator& it) override;
		/** Restore style properties from JSON, retaining defaults for missing keys. */
		void unserialize(JsonIterator& it) override;
		/** Copy the values from another style. */
		TreeItemStyle& operator=(const TreeItemStyle& other);
		/** Copy all properties from another style. */
		void set(const TreeItemStyle& other);
		/** Allocate a style instance for the style factory. */
		static Style* create();

		/** Return the selected row background color. */
		uint32_t selected_color() const { return m_selected_color; }
		/** Set the selected row background color. */
		void selected_color(uint32_t color);
		/** Return the selected row text color. */
		uint32_t selected_text_color() const { return m_selected_text_color; }
		/** Set the selected row text color. */
		void selected_text_color(uint32_t color);
		/** Return the default row text color. */
		uint32_t row_text_color() const { return m_row_text_color; }
		/** Set the default row text color. */
		void row_text_color(uint32_t color);
		/** Return the hovered row background color. */
		uint32_t hover_color() const { return m_hover_color; }
		/** Set the hovered row background color. */
		void hover_color(uint32_t color);
		/** Return the hovered row text color. */
		uint32_t hover_text_color() const { return m_hover_text_color; }
		/** Set the hovered row text color. */
		void hover_text_color(uint32_t color);
		/** Return the disabled row background color. */
		uint32_t disabled_color() const { return m_disabled_color; }
		/** Set the disabled row background color. */
		void disabled_color(uint32_t color);
		/** Return the disabled row text color. */
		uint32_t disabled_text_color() const { return m_disabled_text_color; }
		/** Set the disabled row text color. */
		void disabled_text_color(uint32_t color);
		/** Return the expander icon color. */
		uint32_t expander_color() const { return m_expander_color; }
		/** Set the expander icon color. */
		void expander_color(uint32_t color);
		/** Return the expander icon color when this row is selected. */
		uint32_t expander_selected_color() const { return m_expander_selected_color; }
		/** Set the expander icon color when this row is selected. */
		void expander_selected_color(uint32_t color);
		/** Return the minimum expander slot width in pixels; wider icons expand the slot automatically. */
		Dim expander_width() const { return m_expander_width >> 6; }
		/** Set the minimum expander slot width in pixels. */
		void expander_width(Dim pixels);
		/** Return the icon displayed for an expanded item. */
		const String& expanded_icon() const { return m_expanded_icon; }
		/** Set the icon displayed for an expanded item. */
		void expanded_icon(const String& icon);
		/** Return the icon displayed for a collapsed item. */
		const String& collapsed_icon() const { return m_collapsed_icon; }
		/** Set the icon displayed for a collapsed item. */
		void collapsed_icon(const String& icon);
		/** Return whether the default node icons are displayed next to the expander. */
		bool show_icons() const { return m_show_icons; }
		/** Show or hide the default node icons. */
		void show_icons(bool value);
		/** Return the default icon (rich text) of an expanded node with children. */
		const String& folder_open_icon() const { return m_folder_open_icon; }
		/** Set the default icon (rich text: glyph, $<'path'...> or $<'sketch'...>) of an expanded node. */
		void folder_open_icon(const String& icon);
		/** Return the default icon (rich text) of a collapsed node with children. */
		const String& folder_closed_icon() const { return m_folder_closed_icon; }
		/** Set the default icon (rich text) of a collapsed node. */
		void folder_closed_icon(const String& icon);
		/** Return the default icon (rich text) of a node without children. */
		const String& leaf_icon() const { return m_leaf_icon; }
		/** Set the default icon (rich text) of a node without children. */
		void leaf_icon(const String& icon);
		/** Return the style property namespace. */
		const char* property_name() const override { return "treeitem"; }

	protected:
		/// @cond DOXYGEN_IGNORE
		/** Notify derived widgets when node icons can change row metrics. */
		virtual void on_tree_item_metrics_changed();

		uint32_t m_selected_color = Color::TREE_ITEM_SELECTED_COLOR;
		uint32_t m_selected_text_color = Color::TREE_ITEM_SELECTED_TEXT_COLOR;
		uint32_t m_row_text_color = Color::TREE_ITEM_TEXT_COLOR;
		uint32_t m_hover_color = Color::TREE_ITEM_HOVER_COLOR;
		uint32_t m_hover_text_color = Color::TREE_ITEM_HOVER_TEXT_COLOR;
		uint32_t m_disabled_color = Color::TREE_ITEM_DISABLED_COLOR;
		uint32_t m_disabled_text_color = Color::TREE_ITEM_DISABLED_TEXT_COLOR;
		uint32_t m_expander_color = Color::TREE_ITEM_EXPANDER_COLOR;
		uint32_t m_expander_selected_color = Color::TREE_ITEM_EXPANDER_SELECTED_COLOR;
		Dim m_expander_width = 10 << 6;
		String m_expanded_icon = "v";
		String m_collapsed_icon = ">";
		bool m_show_icons = false;
		String m_folder_open_icon;
		String m_folder_closed_icon;
		String m_leaf_icon;
		/// @endcond
	};
}
