#pragma once
namespace berialdraw
{
	class TreeSelectionEvent : public Event
	{
	public:
		TreeSelectionEvent(const Vector<uint64_t>& previous, const Vector<uint64_t>& current, Widget* source);
		const Vector<uint64_t>& previous_ids() const { return m_previous; }
		const Vector<uint64_t>& selected_ids() const { return m_current; }
		Widget* widget() const override { return m_source; }
		static uint32_t type_id();
		void to_string(String& str) const override;
	private:
		Vector<uint64_t> m_previous;
		Vector<uint64_t> m_current;
		Widget* m_source = nullptr;
	};

	class TreeExpansionEvent : public Event
	{
	public:
		TreeExpansionEvent(uint64_t node_id, bool expanded, Widget* source);
		uint64_t node_id() const { return m_node_id; }
		bool expanded() const { return m_expanded; }
		Widget* widget() const override { return m_source; }
		static uint32_t type_id();
		void to_string(String& str) const override;
	private:
		uint64_t m_node_id = 0;
		bool m_expanded = false;
		Widget* m_source = nullptr;
	};

	class TreeColumnResizeEvent : public Event
	{
	public:
		TreeColumnResizeEvent(uint64_t column_id, uint32_t width, Widget* source);
		uint64_t column_id() const { return m_column_id; }
		uint32_t width() const { return m_width; }
		Widget* widget() const override { return m_source; }
		static uint32_t type_id();
		void to_string(String& str) const override;
	private:
		uint64_t m_column_id = 0;
		uint32_t m_width = 0;
		Widget* m_source = nullptr;
	};

	class TreeColumnHeaderEvent : public Event
	{
	public:
		TreeColumnHeaderEvent(uint64_t column_id, Widget* source);
		uint64_t column_id() const { return m_column_id; }
		Widget* widget() const override { return m_source; }
		static uint32_t type_id();
		void to_string(String& str) const override;
	private:
		uint64_t m_column_id = 0;
		Widget* m_source = nullptr;
	};
}
