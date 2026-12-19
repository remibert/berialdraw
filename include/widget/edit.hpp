#pragma once
namespace berialdraw
{
	class List;
	class Popup;

	/** The Edit class allows users to enter and modify text. 
	It supports features like placeholder text, validation, and event hooks for input changes. */
	class Edit: public Widget, public TextStyle, public BorderStyle, public EditStyle, public Entry
	{
	/** @image html sample_edit_1.svg "example" width=200px height=200px
	@example sample_edit.cpp*/
	public:
		/** Create widget */
		Edit(Widget * parent);

		/** Destroy widget */
		virtual ~Edit();

		/** Serialize the content of widget into json */
		virtual void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		virtual void unserialize(JsonIterator & it) override;

		/** Get the style cascade mode for this widget */
		virtual StyleCascadeMode style_cascade_mode() const override;

		/** Copy all styles of the edit */
		void copy(const Edit & edit);

		/** Copy all styles of the edit */
		void copy(const Edit * edit);

/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
	public:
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
		static void test11();
		static void test12();
		static void test13();
		static void test14();
		static void test15();
#endif
	protected:
		friend class Notifier;

		/** Remove operator = */
		Edit& operator=(const Edit& other) = delete;

		/** Compute the vertical text shift for a wheel step if the focused edit can scroll */
		bool wheel_scroll_target(Coord lines, Coord & target_shift);
		
		/** Call back on key */
		void on_key(Widget * widget, const KeyEvent & evt);

		/** Call back on selection */
		void on_select(Widget * widget, const SelectEvent & evt);

		/** Call back on click */
		void on_click(Widget * widget, const ClickEvent & evt);

		/** Handle a context-menu request. */
		void on_touch(Widget * widget, const TouchEvent & evt);

		/** Apply the selected context-menu action. */
		void on_context_menu_item_click(Widget * widget, const ClickEvent & evt);

		/** Show the default edit context menu at a position. */
		bool show_context_menu(const Point & position);

		/** Apply an edit key action and notify listeners about text changes. */
		void apply_edit_action(wchar_t key, KeyEvent::Modifier modifier = KeyEvent::MODIFIER_NONE);

		/** Select the word at a text position. */
		void select_word(uint32_t position);

		/** Call back on mouse wheel */
		void on_wheel(Widget * widget, const ScrollEvent & evt);

		/** Notify listeners when the text value changes */
		void on_text_changed(const String & previous_text) override;

		/** Paint on screen memory the content of this widget */
		virtual void paint(const Region & parent_region) override;

		/** Place all widget in area */
		virtual void place(const Area & area, bool in_layout) override;

		/** Return the size of content without marges */
		virtual Size content_size() override;

		/** Get the widget hovered */
		virtual Widget * hovered(const Region & parent_region, const Point & position) override;

		Area m_text_foreclip;
		Point m_cursor_shift;
		TextBox m_text_box;
		uint32_t m_select_from = UINT32_MAX;
		bool m_manual_scroll = false;
		uint64_t m_last_click_time = 0;
		Point m_last_click_position;
		uint8_t m_click_count = 0;
		Popup * m_context_menu = nullptr;
		List * m_context_menu_list = nullptr;

		static constexpr uint64_t MULTI_CLICK_TIME_MS = 300;
		static constexpr Coord MULTI_CLICK_DISTANCE = 4 << 6;
		static constexpr Dim CONTEXT_MENU_CUT_ID = 1;
		static constexpr Dim CONTEXT_MENU_COPY_ID = 2;
		static constexpr Dim CONTEXT_MENU_COPY_ALL_ID = 3;
		static constexpr Dim CONTEXT_MENU_PASTE_ID = 4;
		static constexpr Dim CONTEXT_MENU_DELETE_ID = 5;
/// @endcond 
	};
}
