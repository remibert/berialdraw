#pragma once
namespace berialdraw
{
	class Button;
	class Calendar;
	class Popup;

	/** Editable Gregorian date field with an anchored calendar popup. */
	class DateEntry : public Edit
	{
	public:
		/** Create a date field initialized to the local date when available.
		@param parent Parent widget */
		DateEntry(Widget * parent);

		/** Destroy the date field and its popup calendar. */
		virtual ~DateEntry();

		/** Return the last valid date committed to this field. */
		const CalendarDate & date() const;

		/** Set the field's date.
		@param value Gregorian date
		@return True when the date was valid and accepted */
		bool date(const CalendarDate & value);

		/** Return the display and input format. */
		const String & format() const;

		/** Set the date format using YYYY or YY, MM, DD tokens and ASCII separators.
		YY maps 50-99 to 1950-1999 and 00-49 to 2000-2049.
		@return True when the format contains exactly one year, month, and day token */
		bool format(const String & value);

		/** Check whether the current edit text is a complete valid date. */
		bool is_valid() const;

		/** Open the anchored calendar popup.
		@return True when the popup was opened */
		bool open();

		/** Close the calendar popup and restore focus to the field. */
		void close();

		/** Check whether the calendar popup is open. */
		bool is_open() const;

		/** Clear the date text without removing the widget's controls. */
		void clear() override;

		/** Serialize the edit styles and date format. */
		void serialize(JsonIterator & it) override;

		/** Restore the edit styles and date format. */
		void unserialize(JsonIterator & it) override;

		/** Return the widget style cascade mode. */
		StyleCascadeMode style_cascade_mode() const override;

/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
#endif

	protected:
		void on_text_changed(const String & previous_text) override;
		void on_key(Widget * widget, const KeyEvent & event);
		void on_button_click(Widget * widget, const ClickEvent & event);
		void on_calendar_changed(Widget * widget, const CalendarEvent & event);
		Size content_size() override;
		void place(const Area & area, bool in_layout) override;
		Widget * hovered(const Region & parent_region, const Point & position) override;

	private:
		struct DateFormatParts
		{
			uint32_t year_start = UINT32_MAX;
			uint32_t year_width = 0;
			uint32_t month_start = UINT32_MAX;
			uint32_t day_start = UINT32_MAX;
			uint32_t length = 0;
		};

		bool ensure_popup();
		bool parse_date(const String & value, CalendarDate & result) const;
		bool parse_format(DateFormatParts & result) const;
		String format_date(const CalendarDate & value) const;
		void update_input_mask();
		void set_display_text(const String & value);
		bool set_date(const CalendarDate & value, bool notify);

		static constexpr Dim BUTTON_ID = 1;
		static constexpr Dim CALENDAR_ID = 2;
		static constexpr Dim BUTTON_WIDTH = 28;

		CalendarDate m_date;
		String m_format = "YYYY-MM-DD";
		Button * m_button = nullptr;
		Popup * m_popup = nullptr;
		Calendar * m_calendar = nullptr;
		bool m_restoring = false;
	};
/// @endcond
}