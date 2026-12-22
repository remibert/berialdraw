#pragma once
namespace berialdraw
{
	/** Event emitted when a TreeGrid selection changes. */
	class TreeSelectionEvent : public Event
	{
	public:
		/** Create an event containing the previous and current selected node IDs. */
		TreeSelectionEvent(const Vector<uint64_t>& previous, const Vector<uint64_t>& current, Widget* source);
		/** Return the selected node IDs before the change. */
		const Vector<uint64_t>& previous_ids() const { return m_previous; }
		/** Return the selected node IDs after the change. */
		const Vector<uint64_t>& selected_ids() const { return m_current; }
		/** Return the TreeGrid that emitted the event. */
		Widget* widget() const override { return m_source; }
		/** Return the event type identifier. */
		static uint32_t type_id();
		/** Serialize the event type for diagnostics. */
		void to_string(String& str) const override;
	private:
		Vector<uint64_t> m_previous;
		Vector<uint64_t> m_current;
		Widget* m_source = nullptr;
	};

	/** Event emitted when a TreeGrid node is expanded or collapsed. */
	class TreeExpansionEvent : public Event
	{
	public:
		/** Create an expansion event for a tree node. */
		TreeExpansionEvent(uint64_t node_id, bool expanded, Widget* source);
		/** Return the affected node's stable identifier. */
		uint64_t node_id() const { return m_node_id; }
		/** Return whether the node is expanded after the change. */
		bool expanded() const { return m_expanded; }
		/** Return the TreeGrid that emitted the event. */
		Widget* widget() const override { return m_source; }
		/** Return the event type identifier. */
		static uint32_t type_id();
		/** Serialize the event type for diagnostics. */
		void to_string(String& str) const override;
	private:
		uint64_t m_node_id = 0;
		bool m_expanded = false;
		Widget* m_source = nullptr;
	};

	/** Event emitted when a TreeGrid row receives a double-click. */
	class TreeActivationEvent : public Event
	{
	public:
		/** Create an activation event for a tree node. */
		TreeActivationEvent(uint64_t node_id, Widget* source);
		/** Return the activated node's stable identifier. */
		uint64_t node_id() const { return m_node_id; }
		/** Return the TreeGrid that emitted the event. */
		Widget* widget() const override { return m_source; }
		/** Return the event type identifier. */
		static uint32_t type_id();
		/** Serialize the event type for diagnostics. */
		void to_string(String& str) const override;
	private:
		uint64_t m_node_id = 0;
		Widget* m_source = nullptr;
	};

	/** Event emitted when a TreeGrid column is resized. */
	class TreeColumnResizeEvent : public Event
	{
	public:
		/** Create a resize event for a column. */
		TreeColumnResizeEvent(uint64_t column_id, uint32_t width, Widget* source);
		/** Return the resized column's identifier. */
		uint64_t column_id() const { return m_column_id; }
		/** Return the column's new width in pixels. */
		uint32_t width() const { return m_width; }
		/** Return the TreeGrid that emitted the event. */
		Widget* widget() const override { return m_source; }
		/** Return the event type identifier. */
		static uint32_t type_id();
		/** Serialize the event type for diagnostics. */
		void to_string(String& str) const override;
	private:
		uint64_t m_column_id = 0;
		uint32_t m_width = 0;
		Widget* m_source = nullptr;
	};

	/** Event emitted when a TreeGrid column header is clicked. */
	class TreeColumnHeaderEvent : public Event
	{
	public:
		/** Create a header-click event for a column. */
		TreeColumnHeaderEvent(uint64_t column_id, Widget* source);
		/** Return the clicked column's identifier. */
		uint64_t column_id() const { return m_column_id; }
		/** Return the TreeGrid that emitted the event. */
		Widget* widget() const override { return m_source; }
		/** Return the event type identifier. */
		static uint32_t type_id();
		/** Serialize the event type for diagnostics. */
		void to_string(String& str) const override;
	private:
		uint64_t m_column_id = 0;
		Widget* m_source = nullptr;
	};
}
