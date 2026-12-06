#pragma once
namespace berialdraw
{
	/** Styles shared by tree-grid widgets. */
	class TreeGridStyle : public Style
	{
	public:
		TreeGridStyle();
		void serialize(JsonIterator& it) override;
		void unserialize(JsonIterator& it) override;
		TreeGridStyle& operator=(const TreeGridStyle& other);
		void set(const TreeGridStyle& other);
		static Style* create();

		ListSelectionMode selection_mode() const { return m_selection_mode; }
		void selection_mode(ListSelectionMode mode);
		Dim indentation() const { return m_indentation >> 6; }
		void indentation(Dim pixels);
		Dim row_height() const { return m_row_height >> 6; }
		void row_height(Dim pixels);
		Dim header_height() const { return m_header_height >> 6; }
		void header_height(Dim pixels);
		Dim cell_spacing() const { return m_cell_spacing >> 6; }
		void cell_spacing(Dim pixels);
		uint32_t header_color() const { return m_header_color; }
		void header_color(uint32_t color);
		bool grid_visible() const { return m_grid_visible; }
		void grid_visible(bool visible);
		uint32_t grid_color() const { return m_grid_color; }
		void grid_color(uint32_t color);
		Dim grid_thickness() const { return m_grid_thickness >> 6; }
		void grid_thickness(Dim pixels);
		uint32_t alternating_row_color1() const { return m_alternating_row_color1; }
		void alternating_row_color1(uint32_t color);
		uint32_t alternating_row_color2() const { return m_alternating_row_color2; }
		void alternating_row_color2(uint32_t color);
		const char* property_name() const override { return "treegrid"; }

	protected:
		ListSelectionMode m_selection_mode = ListSelectionMode::LIST_SINGLE_SELECTION;
		Dim m_indentation = 16 << 6;
		Dim m_row_height = 24 << 6;
		Dim m_header_height = 28 << 6;
		Dim m_cell_spacing = 6 << 6;
		uint32_t m_header_color = 0xFFE0E0E0;
		bool m_grid_visible = true;
		uint32_t m_grid_color = 0xFFB0B0B0;
		Dim m_grid_thickness = 1 << 6;
		uint32_t m_alternating_row_color1 = 0xFFFFFFFF;
		uint32_t m_alternating_row_color2 = 0xFFF0F0F0;
	};
}
