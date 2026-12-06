#pragma once
namespace berialdraw
{
	class TreeGrid;

	/** One hierarchy row in a TreeGrid. Items are owned by their TreeGrid. */
	class TreeItem : public Widget, public TextStyle, public TreeItemStyle
	{
	public:
		TreeItem* append_child(const String& text);
		TreeItem* insert_child(int index, const String& text);
		TreeItem* parent_item() const { return m_parent_item; }
		Vector<TreeItem*> children() const { return m_children_items; }
		size_t child_count() const { return m_children_items.size(); }
		uint64_t node_id() const { return m_node_id; }
		const String& cell(uint64_t column_id) const;
		void cell(uint64_t column_id, const String& value);
		bool expanded() const { return m_expanded; }
		void expanded(bool value);
		bool has_children() const { return !m_children_items.empty(); }
		void toggle();
		bool selected() const { return m_selected; }
		void selected(bool value);
		StyleCascadeMode style_cascade_mode() const override;
		void serialize(JsonIterator& it) override;
		void unserialize(JsonIterator& it) override;

	protected:
		Size content_size() override;
		void place(const Area& area, bool in_layout) override;
		void paint(const Region& parent_region) override;
		Widget* hovered(const Region& parent_region, const Point& position) override;
		void on_click(Widget* widget, const ClickEvent& event);
		void paint_text(Region& region, const String& value, const Area& area, uint32_t color, Align align);
		TreeGrid* m_owner = nullptr;
		TreeItem* m_parent_item = nullptr;
		Vector<TreeItem*> m_children_items;
		Vector<String> m_cells;
		uint64_t m_node_id = 0;
		bool m_expanded = true;
		bool m_selected = false;
		bool m_visible = true;
		uint32_t m_visible_index = 0;
		TreeItem(Widget* parent, TreeGrid* owner, uint64_t id);
		virtual ~TreeItem();
		friend class TreeGrid;
	};
}
