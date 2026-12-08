#pragma once
namespace berialdraw
{
	/**
	 * @brief Scrollable, multi-column view of hierarchical data.
	 *
	 * TreeGrid displays TreeItem objects as rows. Exactly one column is designated
	 * as the hierarchy column; it may appear at any position. That cell contains
	 * the item label, indentation and an expansion marker. Remaining columns show
	 * item data. Column headers remain fixed during vertical scrolling, and
	 * resizable columns support horizontal scrolling.
	 *
	 * TreeGrid owns all its items. The logical parent/child links exposed by
	 * TreeItem do not transfer ownership.
	 */
	class TreeGrid : public ScrollableContent, public TextStyle, public TreeGridStyle
	{
	public:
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
		/** Serialize style, columns, and the hierarchical item model. */
		void serialize(JsonIterator& it) override;
		/** Restore style, columns, and the hierarchical item model. */
		void unserialize(JsonIterator& it) override;
		/** Direct child widgets are stored flat under TreeGrid; hierarchy is logical. */
		Widget* get_parent_for_child() override { return this; }
#ifdef _DEBUG
		static void test();
		// Test 1
		static void test1();
		// Test 2
		static void test2();
		// Test 3
		static void test3();
		// Test 4
		static void test4();
#endif

	protected:
		void place(const Area& area, bool in_layout) override;
		void paint(const Region& parent_region) override;
		void paint_content_overlay(const Region& region) override;
		Widget* hovered(const Region& parent_region, const Point& position) override;
		void on_key(Widget* widget, const KeyEvent& event);
		void on_click(Widget* widget, const ClickEvent& event);
		void on_touch(Widget* widget, const TouchEvent& event);
		void space_occupied(Point& min_position, Point& max_position) override;
		Dim scroll_viewport_inset_top_q6() const override;
		int32_t column_index(uint64_t column_id) const;
		bool contains(const TreeItem* item) const;
		bool is_logically_visible(const TreeItem* item) const;
		void append_visible(TreeItem* item, Vector<TreeItem*>& items) const;
		void remove_subtree(TreeItem* item);
		void select_internal(TreeItem* item, bool selected);
		Vector<uint64_t> selection_ids() const;
		void publish_selection_change(const Vector<uint64_t>& previous);
		void draw_header(const Region& parent_region);
		void draw_text(const Region& region, const String& text, const Area& area, uint32_t color, Align align);
		struct Column
		{
			uint64_t id = 0;
			String title;
			Dim width = 0;
			Dim min_width = 0;
			Dim max_width = UINT32_MAX;
			bool resizable = true;
		};
		Vector<Column> m_columns;
		Vector<TreeItem*> m_roots;
		uint64_t m_hierarchy_column = 0;
		uint64_t m_next_column_id = 1;
		uint64_t m_next_node_id = 1;
		TreeItem* m_focused_item = nullptr;
		TreeItem* m_hovered_item = nullptr;
		TreeItem* m_pending_scroll_item = nullptr;
		int32_t m_resize_column = -1;
		Coord m_resize_start_x = 0;
		Dim m_resize_start_width = 0;
		bool m_deserializing = false;
		friend class TreeItem;
	};
}
