#pragma once
namespace berialdraw
{
	/** Visual state colors and indicator metrics for a tree-grid item. */
	class TreeItemStyle : public Style
	{
	public:
		TreeItemStyle();
		void serialize(JsonIterator& it) override;
		void unserialize(JsonIterator& it) override;
		TreeItemStyle& operator=(const TreeItemStyle& other);
		void set(const TreeItemStyle& other);
		static Style* create();

		uint32_t selected_color() const { return m_selected_color; }
		void selected_color(uint32_t color);
		uint32_t selected_text_color() const { return m_selected_text_color; }
		void selected_text_color(uint32_t color);
		uint32_t hover_color() const { return m_hover_color; }
		void hover_color(uint32_t color);
		uint32_t hover_text_color() const { return m_hover_text_color; }
		void hover_text_color(uint32_t color);
		uint32_t disabled_color() const { return m_disabled_color; }
		void disabled_color(uint32_t color);
		uint32_t disabled_text_color() const { return m_disabled_text_color; }
		void disabled_text_color(uint32_t color);
		uint32_t indicator_color() const { return m_indicator_color; }
		void indicator_color(uint32_t color);
		Dim indicator_size() const { return m_indicator_size >> 6; }
		void indicator_size(Dim pixels);
		const char* property_name() const override { return "treeitem"; }

	protected:
		uint32_t m_selected_color = Color::GRAY;
		uint32_t m_selected_text_color = Color::WHITE;
		uint32_t m_hover_color = 0xFFE7F1FF;
		uint32_t m_hover_text_color = Color::BLACK;
		uint32_t m_disabled_color = 0xFFE8E8E8;
		uint32_t m_disabled_text_color = 0xFF808080;
		uint32_t m_indicator_color = Color::BLACK;
		Dim m_indicator_size = 10 << 6;
	};
}
