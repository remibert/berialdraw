#pragma once
namespace berialdraw
{
	/** Scrollable hierarchical data grid with a single designated hierarchy column. */
	class TreeGrid : public ScrollableContent, public TextStyle, public TreeGridStyle
	{
	public:
		TreeGrid(Widget* parent);
		virtual ~TreeGrid();
		uint64_t add_column(const String& title, uint32_t width, uint32_t min_width, uint32_t max_width, bool resizable = true);
		bool hierarchy_column(uint64_t column_id);
		uint64_t hierarchy_column() const { return m_hierarchy_column; }
		size_t column_count() const { return m_columns.size(); }
		uint64_t column_id(size_t index) const;
		uint32_t column_width(uint64_t column_id) const;
		void column_width(uint64_t column_id, uint32_t width);
		TreeItem* append(const String& text);
		TreeItem* insert(TreeItem* parent, int index, const String& text);
		TreeItem* root_at(int index) const;
		size_t root_count() const { return m_roots.size(); }
		void remove(TreeItem* item);
		void clear() override;
		Vector<TreeItem*> visible_items() const;
		Vector<TreeItem*> selected_items() const;
		TreeItem* selected_item() const;
		void select(TreeItem* item);
		void unselect(TreeItem* item);
		void clear_selection();
		void expand_all();
		void collapse_all();
		void scroll_to(TreeItem* item);
		Size content_size() override;
		StyleCascadeMode style_cascade_mode() const override;
		void serialize(JsonIterator& it) override;
		void unserialize(JsonIterator& it) override;
		Widget* get_parent_for_child() override { return this; }
#ifdef _DEBUG
		static void test();
#endif

	protected:
		void place(const Area& area, bool in_layout) override;
		void paint(const Region& parent_region) override;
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
