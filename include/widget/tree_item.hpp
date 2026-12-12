#pragma once

namespace berialdraw
{
	class TreeGrid;

	/**
	 * @brief In-memory data node displayed by a TreeGrid.
	 *
	 * TreeItem stores raw cell values and links to logical children, but is not
	 * a Widget. Its TreeGrid owns the nodes and renders only viewport rows.
	 */
	class TreeItem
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

		/** Return the hierarchy label. */
		const String& text() const { return m_text; }

		/** Set the hierarchy label. */
		void text(const String& value);

		/** Set the hierarchy label using printf-style formatting. */
		void text(const char* format, ...);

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

		/** Select or unselect this item using the owning TreeGrid's selection rules. */
		void selected(bool value);

		/** Return whether this item is enabled for interaction. */
		bool enabled() const { return m_enabled; }

		/** Enable or disable interaction with this item. */
		void enabled(bool value);

		/** Return whether this item is hidden from the row projection. */
		bool hidden() const { return m_hidden; }

		/** Hide or show this item and its descendants. */
		void hidden(bool value);

		/** Serialize this node's data and recursive children. */
		void serialize(JsonIterator& it) const;

		/** Restore this node's data and recursively recreate its children. */
		void unserialize(JsonIterator& it);

		/** Invalidate cached row metrics after changing data or layout-affecting state. */
		void invalidate_layout();

/// @cond DOXYGEN_IGNORE
	private:
		/** Create a data node owned by the given TreeGrid. */
		TreeItem(TreeGrid* owner, uint64_t id);

		/** Destroy this node and release its data. */
		~TreeItem();

		String m_text;
		TreeGrid* m_owner = nullptr;
		TreeItem* m_parent_item = nullptr;
		Vector<TreeItem*> m_children_items;
		Vector<String> m_cells;
		uint64_t m_node_id = 0;

		bool m_expanded : 1;
		bool m_selected : 1;
		bool m_enabled : 1;
		bool m_hidden : 1;

		friend class TreeGrid;
/// @endcond
	};
}
