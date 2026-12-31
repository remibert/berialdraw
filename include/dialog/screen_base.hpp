#pragma once
namespace berialdraw
{
	class Button;
	class ClickEvent;
	class Column;
	class KeyEvent;
	class Label;
	class Pane;
	class Navigator;

	/** Shared full-screen page shell with a title, back action, and content slot. */
	class ScreenBase : public OverlayBase
	{
	public:
		/** Create the standard full-screen page shell for a window owner. */
		explicit ScreenBase(Window* owner);

		/** Destroy the screen shell. */
		~ScreenBase() override;

		/** Show the screen when its owner and shared shell are available. */
		bool show() override;

		/** Close the current screen through its navigator when it is on the stack. */
		void close() override;

		/** Request return to the previous screen, or close at the root. */
		virtual void navigate_back();

		/** Set or return the screen title. */
		void title(const String& text);
		const String& title() const;

		/** Set the visible label of the back action. */
		void back_text(const String& text);
		Button* back_button() const;

		/** Return the screen's content column. */
		Column* content() const;

		/** Return the window that owns this screen. */
		Window* owner_window() const;

	protected:
		friend class Navigator;

		/** Create the shared screen shell and load a named content style. */
		ScreenBase(Window* owner, const char* content_classname, const char* title_id);

		/** Place the screen panel over the available area. */
		void place() override;

		/** Return whether all shared screen controls were created. */
		bool screen_shell_ready() const;

		/** Translate a message using the active UI language. */
		String translate(const char* message_id) const;

		Pane* m_panel = nullptr;
		Pane* m_header = nullptr;
		Button* m_back_button = nullptr;
		Label* m_title = nullptr;
		Column* m_content = nullptr;
		Navigator* m_navigator = nullptr;

		static constexpr Dim PANEL_ID = 7201;
		static constexpr Dim HEADER_ID = 7203;
		static constexpr Dim BACK_BUTTON_ID = 7205;
		static constexpr Dim TITLE_ID = 7206;
		static constexpr Dim CONTENT_ID = 7207;

		void on_key(Widget* widget, const KeyEvent& event);
		void on_back_click(Widget* widget, const ClickEvent& event);
	};
}
