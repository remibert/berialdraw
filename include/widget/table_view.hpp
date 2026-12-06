#pragma once
namespace berialdraw
{
	/** The TableView class provides a scrollable table container for displaying widgets in a grid layout.
	Each cell can contain any widget, making it highly flexible for custom content. */
	class TableView : public ScrollableContent, public GridStyle, public TableViewStyle, public TextStyle
	{
	public:
		/** Create widget */
		TableView(Widget * parent);

		/** Destroy widget */
		virtual ~TableView();

		/** Set a widget in a specific cell */
		void set_widget(Dim row, Dim column, Widget* widget);

		/** Get the widget at a specific cell */
		Widget* get_widget(Dim row, Dim column);

		/** Remove the widget at a specific cell */
		void remove_widget(Dim row, Dim column);

		/** Clear all widgets from the table */
		virtual void clear() override;

		/** Get the number of rows */
		Dim row_count() const;

		/** Get the number of columns */
		Dim column_count() const;

		/** Add a named, optionally resizable column. Returns its stable identifier. */
		uint64_t add_column(const String& title, uint32_t width, uint32_t min_width, uint32_t max_width, bool resizable = true);
		uint32_t column_width(uint64_t column_id) const;
		void column_width(uint64_t column_id, uint32_t width);
		bool header_visible() const { return m_header_visible; }
		void header_visible(bool visible);

		/** Serialize the content of widget into json */
		virtual void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		virtual void unserialize(JsonIterator & it) override;

		/** Get the style cascade mode for this widget */
		virtual StyleCascadeMode style_cascade_mode() const override;

		/** Load table data from JSON stream (can throw JsonUnserializeError)
		@param stream TextStream containing JSON data */
		void load(TextStream& stream);

		/** Save table data to JSON stream
		@param stream TextStream to write JSON data */
		void save(TextStream& stream);

		/** Return the size of content without marges */
		virtual Size content_size() override;
		virtual Dim scroll_viewport_inset_top_q6() const override;
		virtual void place(const Area& area, bool in_layout) override;

		/** Get the actual parent for child widgets (redirect to internal grid) */
		virtual Widget * get_parent_for_child() override
		{
			return m_grid;
		}

/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
		static void test5();
		static void test6();
		static void test7();
		static void test8();
		static void test9();
		static void test10();
#endif
	protected:
		/** Load JSON data from stream */
		void load_json_from_stream(TextStream& stream);

		/** Populate Json object with table data */
		void populate_json_from_data(Json& json);

		/** Remove operator = */
		TableView& operator=(const TableView& other) = delete;

		/** Paint on screen memory the content of this widget (adds table-specific rendering) */
		virtual void paint(const Region & parent_region) override;
		virtual void paint_content_overlay(const Region& region) override;

		/** Get the widget hovered */
		virtual Widget * hovered(const Region & parent_region, const Point & position) override;

		/** Paint alternating row backgrounds */
		void paint_row_backgrounds();

		/** Paint grid lines and borders */
		void paint_grid_lines();
		void draw_header(const Region& parent_region);
		void on_touch(Widget* widget, const TouchEvent& event);
		int32_t column_index(uint64_t column_id) const;
		struct TableColumn
		{
			uint64_t id = 0;
			String title;
			Dim width = 0;
			Dim min_width = 0;
			Dim max_width = UINT32_MAX;
			bool resizable = true;
		};

		Grid* m_grid;
		uint8_t m_table_view_modified;
		Vector<TableColumn> m_columns;
		uint64_t m_next_column_id = 1;
		bool m_header_visible = false;
		int32_t m_resize_column = -1;
		Coord m_resize_start_x = 0;
		Dim m_resize_start_width = 0;
/// @endcond
	};
}
