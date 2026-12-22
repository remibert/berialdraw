#pragma once

#include <functional>

namespace berialdraw
{
	/**
	 * @brief Scrollable, multi-column view of hierarchical data.
	 *
	 * TreeGrid displays TreeItem objects as rows. Exactly one column is designated
	 * as the hierarchy column; it may appear at any position. That cell contains
	 * the item label, indentation and an expansion marker. Remaining columns show
	 * item data. Column headers remain fixed during vertical scrolling. Columns
	 * can be sorted or reordered, and resizable columns support horizontal scrolling.
	 * Sorting applies independently to each sibling group and never changes the
	 * underlying insertion order.
	 *
	 * TreeGrid owns all its data items. Item values remain unformatted; the
	 * shared TreeGrid text and item styles control their visual presentation.
	 */
	class TreeGrid : public ScrollableContent, public TextStyle, public TreeGridStyle, public TreeItemStyle
	{
	public:
		/** Automatic, text, or decimal-separator-specific column sorting. */
		enum class SortMode : uint8_t
		{
			AUTO,
			TEXT,
			NUMBER_COMMA,
			NUMBER_DOT
		};

		/** Compare two cell values; return negative, zero, or positive for ordering. */
		using SortFunction = std::function<int32_t(uint64_t, const String&, const String&)>;

		/** Create an empty TreeGrid under parent. */
		TreeGrid(Widget* parent);

		/** Destroy the TreeGrid and all items it owns. */
		virtual ~TreeGrid();

		/** Add a column and return its stable identifier.
		@param title Header label
		@param width Initial width in pixels
		@param min_width Minimum width in pixels
		@param max_width Maximum width in pixels
		@param resizable Whether the column can be resized interactively */
		uint64_t add_column(const String& title, uint32_t width, uint32_t min_width, uint32_t max_width, bool resizable = true);

		/** Move a column to a new display index; return false for an unknown column or invalid index. */
		bool move_column(uint64_t column_id, int32_t display_index);

		/** Mark the flattened row projection and row metrics for rebuild. */
		void invalidate_projection();

		/** Set the sorting mode for a column and clear any custom comparator. */
		bool sort_mode(uint64_t column_id, SortMode mode);

		/** Return a column's sorting mode, or AUTO when the identifier is unknown. */
		SortMode sort_mode(uint64_t column_id) const;

		/** Set a custom comparator for a column; an empty function restores its configured mode. */
		bool sort_function(uint64_t column_id, SortFunction comparator);

		/** Designate the hierarchy column. This must be called once before adding roots.
		@return True if column_id exists and was designated */
		bool hierarchy_column(uint64_t column_id);

		/** Return the designated hierarchy-column identifier, or zero if unset. */
		uint64_t hierarchy_column() const { return m_hierarchy_column; }
		
		/** Return the number of columns. */
		size_t column_count() const { return m_columns.size(); }
		
		/** Return a column identifier by zero-based display index, or zero if invalid. */
		uint64_t column_id(size_t index) const;
		
		/** Return a column width in pixels, or zero if the identifier is unknown. */
		uint32_t column_width(uint64_t column_id) const;
		
		/** Set a column width in pixels, clamped to that column's configured limits. */
		void column_width(uint64_t column_id, uint32_t width);

		/** Return a column title, or an empty string when the identifier is unknown. */
		String column_title(uint64_t column_id) const;

		/** Set a column title for localization or runtime customization. */
		void column_title(uint64_t column_id, const String& title);
		
		/** Resize every column to fit its header and item content, within configured limits. */
		void auto_size_columns();

		/** Append a root item with the specified label. */
		TreeItem* append(const String& text);
		
		/** Insert an item at index under parent; a null parent inserts a root.
		@return The new item, or nullptr for an invalid parent/index or unset hierarchy column */
		TreeItem* insert(TreeItem* parent, int index, const String& text);
		
		/** Return a root item by zero-based index, or nullptr if invalid. */
		TreeItem* root_at(int index) const;
		
		/** Return the number of root items. */
		size_t root_count() const { return m_roots.size(); }
		
		/** Remove an item and its complete descendant subtree; foreign items are ignored. */
		void remove(TreeItem* item);
		
		/** Remove all items while retaining the column configuration. */
		void clear() override;
		
		/** Return visible items in prefix/display order. */
		Vector<TreeItem*> visible_items() const;
		
		/** Return currently selected visible items in display order. */
		Vector<TreeItem*> selected_items() const;
		
		/** Return the selected item in single-selection mode; otherwise nullptr. */
		TreeItem* selected_item() const;

		/** Return the item currently receiving keyboard navigation, or nullptr. */
		TreeItem* focused_item() const { return m_focused_item; }
		
		/** Select an owned, visible, enabled item according to selection_mode. */
		void select(TreeItem* item);
		
		/** Remove an item from the selection. */
		void unselect(TreeItem* item);
		
		/** Clear the selection. */
		void clear_selection();
		
		/** Expand every item in the tree. */
		void expand_all();
		
		/** Collapse every item in the tree. */
		void collapse_all();
		
		/** Scroll an owned, currently visible item into view. */
		void scroll_to(TreeItem* item);
		
		/** Return the intrinsic size of visible rows and configured columns. */
		Size content_size() override;
		
		/** Return the style-cascade behavior for this widget. */
		StyleCascadeMode style_cascade_mode() const override;
		
		/** Serialize style, columns, sort state, and the hierarchical item model. */
		void serialize(JsonIterator& it) override;
		
		/** Restore style, columns, sort state, and the hierarchical item model. */
		void unserialize(JsonIterator& it) override;
		
		/** Custom child widgets are stored flat; TreeItem nodes are data-only. */
		Widget* get_parent_for_child() override { return this; }

/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
		static void test5();
#endif

	protected:
		/** Construct a derived TreeGrid with its concrete object size. */
		TreeGrid(Widget* parent, size_t size_of_widget);

		/** Lay out the fixed header and scrollable item rows. */
		void place(const Area& area, bool in_layout) override;

		/** Place only rows intersecting the scroll viewport and its overscan. */
		void place_scroll_children(const Area& area) override;
		
		/** Draw column headers and visible item rows. */
		void paint(const Region& parent_region) override;

		/** Paint only rows currently placed in the viewport. */
		void paint_scroll_children(const Region& region) override;

		/** Draw fixed content layered over the scrolling rows. */
		void paint_content_overlay(const Region& region) override;
		
		/** Find the interactive item or header under the pointer. */
		Widget* hovered(const Region& parent_region, const Point& position) override;
		
		/** Handle keyboard navigation and selection. */
		void on_key(Widget* widget, const KeyEvent& event);
		
		/** Handle pointer clicks on rows and column headers. */
		void on_click(Widget* widget, const ClickEvent& event);
		
		/** Handle column resizing and header dragging gestures. */
		void on_touch(Widget* widget, const TouchEvent& event);
		
		/** Extend the occupied bounds to include fixed content. */
		void space_occupied(Point& min_position, Point& max_position) override;
		
		/** Return the fixed header inset for the scroll viewport. */
		Dim scroll_viewport_inset_top_q6() const override;
		/** Return header height including its configured vertical text padding. */
		Dim header_total_height_q6() const;

		/** Cycle one column through ascending, descending, and original row order. */
		void toggle_sort(uint64_t column_id);
		
		/** Find a column's display index by its stable identifier. */
		int32_t column_index(uint64_t column_id) const;
		
		/** Check whether an item is owned by this TreeGrid. */
		bool contains(const TreeItem* item) const;
		
		/** Check whether an item is visible through its ancestor chain. */
		bool is_logically_visible(const TreeItem* item) const;
		
		/** Append an item and its expanded descendants in display order. */
		void append_visible(TreeItem* item, Vector<TreeItem*>& items) const;

		/** Build the flattened expanded-row projection. */
		Vector<TreeItem*> build_visible_items() const;

		/** Return all nodes in the model, including collapsed descendants. */
		Vector<TreeItem*> all_items() const;

		/** Rebuild the row projection and cumulative row metrics when invalidated. */
		void ensure_projection() const;

		/** Sort one sibling group without changing its stored order. */
		void sort_siblings(Vector<TreeItem*>& siblings) const;

		/** Compare two items using the active column and sort direction. */
		int32_t compare_items(TreeItem* left, TreeItem* right) const;

		/** Measure text with the TreeGrid's shared row font. */
		Size measure_text_size_q6(const String& value) const;

		/** Return the active marker width for an item, or the widest marker width without an item. */
		Dim expander_slot_width_q6(const TreeItem* item = nullptr) const;

		/** Return the width reserved for an item's icon. */
		Dim icon_slot_width_q6(TreeItem* item) const;

		/** Resolve the icon to display for an item. */
		String resolved_icon(const TreeItem* item) const;

		/** Return the row height for an item. */
		Dim row_height_q6(TreeItem* item) const;

		/** Paint one data node into its visible row. */
		void paint_item(TreeItem* item, const Area& area, const Region& region);

		/** Find the visible item under a pointer position. */
		TreeItem* item_at(const Point& position) const;

		/** Return the screen-space area for a projected row. */
		Area item_area(const TreeItem* item) const;
		/** Return the screen-space area using a known projection index. */
		Area item_area(const TreeItem* item, uint32_t projection_index) const;
		
		/** Remove an item and its descendant subtree. */
		void remove_subtree(TreeItem* item);
		
		/** Apply selection state and enforce the configured selection mode. */
		void select_internal(TreeItem* item, bool selected);
		
		/** Collect identifiers of currently selected items. */
		Vector<uint64_t> selection_ids() const;
		
		/** Publish a selection change relative to the previous selection. */
		void publish_selection_change(const Vector<uint64_t>& previous);
		
		/** Draw the column header cells. */
		void draw_header(const Region& parent_region);
		
		/** Draw aligned text clipped to the given region. */
		void draw_text(const Region& region, const String& text, const Area& area, uint32_t color, Align align);

		/** Handle row selection; Control/Command-click toggles items in multi-selection mode. */
		void on_item_click(TreeItem* item, const ClickEvent& event);
		/** Clear the pending double-click sequence. */
		void reset_click_sequence();

		/** Invalidate row metrics when shared font metrics change. */
		void on_text_metrics_changed() override;

		/** Invalidate row metrics when shared item icon styles change. */
		void on_tree_item_metrics_changed() override;
	
		/** Column configuration and current display width. */
		struct Column
		{
			/** Default new columns to resizable. */
			Column() : resizable(true) {}

			uint64_t id = 0;
			/** Stable index used to find this column's values in TreeItem cells. */
			uint32_t cell_index = 0;
			String title;
			Dim width = 0;
			Dim min_width = 0;
			Dim max_width = UINT32_MAX;
			SortMode sort_mode = SortMode::AUTO;
			SortFunction sort_function;
			/** Whether the user can resize this column. */
			bool resizable;
		};

		/** A model node and its index in the current visible projection. */
		struct VisibleRow
		{
			VisibleRow(TreeItem* node, uint32_t index) : item(node), projection_index(index) {}
			TreeItem* item;
			uint32_t projection_index;
		};

		/** Columns in display order. */
		Vector<Column> m_columns;
		
		/** Root items in display order. */
		Vector<TreeItem*> m_roots;
		
		/** Stable identifier of the hierarchy column, or zero when unset. */
		uint64_t m_hierarchy_column = 0;
		
		/** Next identifiers assigned to columns and items. */
		uint64_t m_next_column_id = 1;
		uint64_t m_next_node_id = 1;
		
		/** Item currently receiving keyboard focus. */
		TreeItem* m_focused_item = nullptr;
		
		/** Item currently under the pointer. */
		TreeItem* m_hovered_item = nullptr;
		
		/** Item queued to be scrolled into view after layout. */
		TreeItem* m_pending_scroll_item = nullptr;

		/** Node and position of the previous row click used for double-click detection. */
		uint64_t m_last_clicked_node_id = 0;
		uint64_t m_last_click_time = 0;
		Point m_last_click_position;

		/** Cached expanded rows, row offsets, and heights. */
		mutable Vector<TreeItem*> m_projection_items;
		mutable Vector<uint64_t> m_projection_offsets;
		mutable Vector<Dim> m_projection_heights;
		mutable uint64_t m_projection_height = 0;
		mutable bool m_projection_dirty = true;
		Vector<VisibleRow> m_placed_items;
		mutable Dim m_cached_expanded_expander_width_q6 = 0;
		mutable Dim m_cached_collapsed_expander_width_q6 = 0;
		mutable Font* m_cached_expander_font = nullptr;
		mutable String m_cached_expanded_icon;
		mutable String m_cached_collapsed_icon;
		mutable bool m_expander_slot_cache_valid = false;
		mutable Font* m_cached_node_icon_font = nullptr;
		mutable Dim m_cached_folder_open_icon_width_q6 = 0;
		mutable Dim m_cached_folder_open_icon_height_q6 = 0;
		mutable Dim m_cached_folder_closed_icon_width_q6 = 0;
		mutable Dim m_cached_folder_closed_icon_height_q6 = 0;
		mutable Dim m_cached_leaf_icon_width_q6 = 0;
		mutable Dim m_cached_leaf_icon_height_q6 = 0;
		mutable bool m_node_icon_metrics_valid = false;
		
		/** Active column resize operation and its starting geometry. */
		int32_t m_resize_column = -1;
		Coord m_resize_start_x = 0;
		Dim m_resize_start_width = 0;
		
		/** Suppress runtime notifications while restoring serialized state. */
		bool m_deserializing;

		/** Column being dragged and the pointer's initial horizontal position. */
		uint64_t m_drag_column_id = 0;
		Coord m_drag_start_x = 0;
		bool m_drag_started : 1;

		/** Active sort column and direction; source sibling vectors remain unchanged. */
		enum class SortDirection : uint8_t
		{
			NONE,
			ASCENDING,
			DESCENDING
		};
		uint64_t m_sort_column_id = 0;
		SortDirection m_sort_direction = SortDirection::NONE;

		static constexpr uint64_t MULTI_CLICK_TIME_MS = 300;
		static constexpr Coord MULTI_CLICK_DISTANCE = 4 << 6;
		
		friend class TreeItem;
/// @endcond
	};
}
