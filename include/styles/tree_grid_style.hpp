#pragma once
namespace berialdraw
{
	/**
	 * @brief Visual and interaction properties shared by TreeGrid rows and columns.
	 *
	 * Dimensions exposed by this style are expressed in pixels and stored internally
	 * in Q6 fixed-point units. The style is loaded from tree_grid.sty.
	 */
	class TreeGridStyle : public Style
	{
	public:
		/** Create a style with the framework defaults. */
		TreeGridStyle();

		/** Serialize style properties to JSON. */
		void serialize(JsonIterator& it) override;

		/** Restore style properties from JSON, retaining defaults for missing keys. */
		void unserialize(JsonIterator& it) override;

		/** Copy the values from another style. */
		TreeGridStyle& operator=(const TreeGridStyle& other);

		/** Copy all properties from another style. */
		void set(const TreeGridStyle& other);

		/** Allocate a style instance for the style factory. */
		static Style* create();

		/** Return the row-selection policy. */
		ListSelectionMode selection_mode() const { return m_selection_mode; }
		/** Set the row-selection policy. */
		void selection_mode(ListSelectionMode mode);
		/** Return indentation per tree depth in pixels. */
		Dim indentation() const { return m_indentation >> 6; }
		/** Set indentation per tree depth in pixels. */
		void indentation(Dim pixels);
		/** Return the fixed row height in pixels. */
		Dim row_height() const { return m_row_height >> 6; }
		/** Set the fixed row height in pixels. */
		void row_height(Dim pixels);
		/** Return the fixed header height in pixels. */
		Dim header_height() const { return m_header_height >> 6; }
		/** Set the fixed header height in pixels. */
		void header_height(Dim pixels);
		/** Return the spacing after the expander and between cell content in pixels. */
		Dim cell_spacing() const { return m_cell_spacing >> 6; }
		/** Set the spacing after the expander and between cell content in pixels. */
		void cell_spacing(Dim pixels);
		/** Return the padding around column-header text. */
		const Margin& header_text_padding() const { return m_header_text_padding; }
		/** Set the padding around column-header text. */
		void header_text_padding(const Margin& padding);
		/** Return the padding around each TreeGrid row cell. */
		const Margin& row_padding() const { return m_row_padding; }
		/** Set the padding around each TreeGrid row cell. */
		void row_padding(const Margin& padding);
		/** Return the icon displayed for ascending column sorting. */
		const String& sort_ascending_icon() const { return m_sort_ascending_icon; }
		/** Set the icon displayed for ascending column sorting. */
		void sort_ascending_icon(const String& icon);
		/** Return the icon displayed for descending column sorting. */
		const String& sort_descending_icon() const { return m_sort_descending_icon; }
		/** Set the icon displayed for descending column sorting. */
		void sort_descending_icon(const String& icon);
		/** Return the header background color. */
		uint32_t header_color() const { return m_header_color; }
		/** Set the header background color. */
		void header_color(uint32_t color);
		/** Return whether cell separators are drawn. */
		bool grid_visible() const { return m_grid_visible; }
		/** Enable or disable cell separators. */
		void grid_visible(bool visible);
		/** Return the cell-separator color. */
		uint32_t grid_color() const { return m_grid_color; }
		/** Set the cell-separator color. */
		void grid_color(uint32_t color);
		/** Return the cell-separator thickness in pixels. */
		Dim grid_thickness() const { return m_grid_thickness >> 6; }
		/** Set the cell-separator thickness in pixels. */
		void grid_thickness(Dim pixels);
		/** Return the first alternating row background color. */
		uint32_t alternating_row_color1() const { return m_alternating_row_color1; }
		/** Set the first alternating row background color. */
		void alternating_row_color1(uint32_t color);
		/** Return the second alternating row background color. */
		uint32_t alternating_row_color2() const { return m_alternating_row_color2; }
		/** Set the second alternating row background color. */
		void alternating_row_color2(uint32_t color);
		/** Return the style property namespace. */
		const char* property_name() const override { return "treegrid"; }

	protected:
		/// @cond DOXYGEN_IGNORE
		ListSelectionMode m_selection_mode = ListSelectionMode::LIST_SINGLE_SELECTION;
		Dim m_indentation = 16 << 6;
		Dim m_row_height = 24 << 6;
		Dim m_header_height = 28 << 6;
		Dim m_cell_spacing = 6 << 6;
		Margin m_header_text_padding = Margin(0, 8, 0, 8);
		Margin m_row_padding = Margin(0, 3, 0, 3);
		String m_sort_ascending_icon = "$<'path':'.810,683;.213,683;.213,683;.512,214;.512,214;.810,683;~;','size':{'width':20,'height':20},'align':'center'>";
		String m_sort_descending_icon = "$<'path':'.214,341;.811,341;.811,341;.512,810;.512,810;.214,341;~;','size':{'width':20,'height':20},'align':'center'>";
		uint32_t m_header_color = Color::TREEGRID_HEADER_COLOR;
		bool m_grid_visible = true;
		uint32_t m_grid_color = Color::TREEGRID_GRID_COLOR;
		Dim m_grid_thickness = 1 << 6;
		uint32_t m_alternating_row_color1 = Color::TREEGRID_ALTERNATING_ROW_COLOR_1;
		uint32_t m_alternating_row_color2 = Color::TREEGRID_ALTERNATING_ROW_COLOR_2;
		/// @endcond
	};
}
