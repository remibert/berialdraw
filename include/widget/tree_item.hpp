#pragma once
namespace berialdraw
{
	class TreeGrid;

	/**
	 * @brief A row and node in a TreeGrid hierarchy.
	 *
	 * Each TreeItem stores a label for the hierarchy column and text values for
	 * the other columns. Its logical children are owned by the TreeGrid alongside
	 * all other nodes; parent_item() and children() expose non-owning links.
	 */
	class TreeItem : public Widget, public TextStyle, public TreeItemStyle
	{
	public:
		/** Append a child item with the specified label. */
		TreeItem* append_child(const String& text);
		
		/** Insert a child item at a zero-based position; invalid indices return nullptr. */
		TreeItem* insert_child(int index, const String& text);
		
		/** Return the logical parent item, or nullptr for a root. */
		TreeItem* parent_item() const { return m_parent_item; }
		
		/** Return the logical children in display order. */
		Vector<TreeItem*> children() const { return m_children_items; }
		
		/** Return the number of logical children. */
		size_t child_count() const { return m_children_items.size(); }
		
		/** Return the stable node identifier assigned by the owning TreeGrid. */
		uint64_t node_id() const { return m_node_id; }
		
		/** Return a data-cell value by column identifier; the hierarchy label is text(). */
		const String& cell(uint64_t column_id) const;
		
		/** Set a data-cell value by column identifier. */
		void cell(uint64_t column_id, const String& value);
		
		/** Return whether this item is expanded. */
		bool expanded() const { return m_expanded; }
		
		/** Expand or collapse the item's descendants. */
		void expanded(bool value);
		
		/** Return whether this item currently has children. */
		bool has_children() const { return !m_children_items.empty(); }
		
		/** Toggle this item's expansion state. */
		void toggle();
		
		/** Return whether this item is selected. */
		bool selected() const { return m_selected; }
		
		/** Return the item-specific icon (rich text); empty means the style default icons are used. */
		const String& icon() const { return m_icon; }
		
		/** Set an item-specific icon (rich text: glyph, $<'path'...> or $<'sketch'...>), displayed right of the expander. */
		void icon(const String& value);
		
		/** Select or unselect this item using the owning TreeGrid's selection rules. */
		void selected(bool value);
		
		/** Return the style-cascade behavior for this widget. */
		StyleCascadeMode style_cascade_mode() const override;
		
		/** Serialize the item, its cells, state, and recursive children. */
		void serialize(JsonIterator& it) override;
		
		/** Restore this item's properties and recursively recreate its children. */
		void unserialize(JsonIterator& it) override;

/// @cond DOXYGEN_IGNORE
	protected:
		/** Calculate the intrinsic size of this row. */
		Size content_size() override;
		
		/** Position the row in its allocated area. */
		void place(const Area& area, bool in_layout) override;
		
		/** Draw the row and its current interaction state. */
		void paint(const Region& parent_region) override;
		
		/** Return this row when the pointer is inside its visible bounds. */
		Widget* hovered(const Region& parent_region, const Point& position) override;
		
		/** Handle clicks that expand or select this row. */
		void on_click(Widget* widget, const ClickEvent& event);

		/** Invalidate sorted row order when the hierarchy label changes. */
		void on_text_changed(const String& previous_text) override;
		
		/** Draw aligned text clipped to the given region. */
		void paint_text(Region& region, const String& value, const Area& area, uint32_t color, Align align);
		
		/** Return the width reserved for the tree expander. */
		Dim expander_slot_width_q6();
		
		/** Resolve the icon for this row's current state. */
		String resolved_icon() const;
		
		/** Measure text with the current font and style. */
		Size measure_text_size_q6(const String& value);
		
		/** Return the width reserved for this row's icon. */
		Dim icon_slot_width_q6();
		
		/** Calculate the row height from its contents. */
		Dim row_height_q6();

		String m_icon;
		Dim m_cached_icon_slot_width_q6 = 0;
		Dim m_cached_icon_height_q6 = 0;
		Font* m_cached_icon_font = nullptr;
		String m_cached_icon_key;
		TreeGrid* m_owner = nullptr;
		TreeItem* m_parent_item = nullptr;
		Vector<TreeItem*> m_children_items;
		Vector<String> m_cells;
		uint64_t m_node_id = 0;
		uint32_t m_visible_index = 0;
		Dim m_cached_expander_slot_width_q6 = 0;
		Dim m_cached_expander_width_q6 = 0;
		Font* m_cached_expander_font = nullptr;
		String m_cached_expanded_icon;
		String m_cached_collapsed_icon;
		
		// Pack row state and cache validity flags into individual bits.
		bool m_icon_slot_cache_valid : 1;
		bool m_expander_slot_cache_valid : 1;
		bool m_expanded : 1;
		bool m_selected : 1;
		bool m_visible : 1;

		/** Create an item owned by the given TreeGrid. */
		TreeItem(Widget* parent, TreeGrid* owner, uint64_t id);

		/** Destroy this item. */
		virtual ~TreeItem();
		friend class TreeGrid;
/// @endcond
	};
}
