#pragma once
namespace berialdraw
{
	/** Shared helper window used by interactive widget samples. */
	class Dialog
	{
	public:
		enum class ContentMode
		{
			SCROLLABLE,
			PLAIN
		};

		/** Create a sample window with scrollable or plain content. */
		explicit Dialog(ContentMode content_mode = ContentMode::SCROLLABLE);

		/** Add a title to the sample header. */
		void title(const String& title);

		/** Add a button that exits the sample loop. */
		void add_back_button(const String& text);

		/** Run the sample event loop and return its selected value. */
		const String& exec();
	protected:
		/** Stop the sample loop when the Back button is clicked. */
		void on_menu_quit(Widget* widget, const ClickEvent& event);

		/** Return the next color from the active palette. */
		uint32_t next_backcolor();

		Window m_window;
		String m_selected;
		Pane* m_header = nullptr;
		Widget* m_main_layout = nullptr;
		Widget* m_content = nullptr;
		uint32_t m_backcolor = Color::FIRST_PALETTE_COLOR;
	};
}
