#pragma once
namespace berialdraw
{
	class Button;
	class Popup;
	class RollerWheel;
	class Timer;

	/** Compact value field that opens a vertically scrolling, centered selection wheel. */
	class Roller : public Widget, public BorderStyle, public RollerStyle
	{
	public:
		/** Create a roller field. */
		explicit Roller(Widget* parent);

		/** Close and destroy the transient selection popup. */
		~Roller() override;

		/** Open the selection wheel. */
		bool open();

		/** Close the selection wheel without changing the current selection. */
		void close();

		/** Return whether the selection wheel is open. */
		bool is_open() const;

		/** Append an option and select it if this is the first option. */
		void append(const String& text);

		/** Insert an option at an index; negative indices count from the end. */
		void insert(int index, const String& text);

		/** Remove an option by index; negative indices count from the end. */
		void remove(int index);

		/** Remove all options and clear the selected value. */
		void clear() override;

		/** Return the number of options. */
		size_t count() const;

		/** Return an option by index, or an empty string when out of range. */
		const String& at(int index) const;

		/** Return the selected option index, or -1 if there is no selection. */
		int selected_index() const;

		/** Select an option by index; out-of-range values are ignored. */
		void select(int index);

		/** Return the currently selected text. */
		const String& value() const;

		/** Set the selected option by matching its text. */
		bool value(const String& text);

		/** Serialize the roller widget and its child field. */
		void serialize(JsonIterator& it) override;

		/** Restore the roller widget and its child field. */
		void unserialize(JsonIterator& it) override;

		/** Return the widget style cascade mode. */
		StyleCascadeMode style_cascade_mode() const override;

#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
		static void test5();
		static void test6();
		static void test7();
#endif

	protected:
		void place(const Area& area, bool in_layout) override;
		void paint(const Region& parent_region) override;
		void on_key(Widget* widget, const KeyEvent& event);
		void on_touch(Widget* widget, const TouchEvent& event);
		void on_button_click(Widget* widget, const ClickEvent& event);
		void on_popup_close_timer(Widget* widget, const TimerEvent& event);
		void notify_selection_changed(int previous_index);
		void rebuild_wheel();
		void schedule_popup_close();
		void cancel_popup_close();
		bool point_inside_popup(const Point& position) const;

	private:
		friend class RollerWheel;
		void ensure_value_button();
		void set_button_text();
		void preview_select(int index);

		Button* m_value_button = nullptr;
		Popup* m_popup = nullptr;
		RollerWheel* m_wheel = nullptr;
		Timer* m_popup_close_timer = nullptr;
		Vector<String> m_options;
		int m_selected_index = -1;
		bool m_touch_opened_popup = false;
		bool m_popup_close_pending = false;

		static constexpr Dim BUTTON_ID = 1;
	};
}
