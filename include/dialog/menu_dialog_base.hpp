#pragma once
#include "dialog/overlay_base.hpp"
namespace berialdraw
{
	class Button;
	class ClickEvent;
	class Column;
	class KeyEvent;
	class Label;
	class Pane;

	/** Shared full-screen navigation shell for menu-style overlays. */
	class MenuDialogBase : public OverlayBase
	{
	public:
		/** Destroy the menu shell. */
		virtual ~MenuDialogBase();

		/** Open the menu when its owner and shared shell are available. */
		bool show() override;

		/** Return to the previous menu page, or close the menu at its root. */
		virtual void navigate_back();

		/** Set or return the menu title. */
		void title(const String& text);
		const String& title() const;

		/** Set the visible label of the back action. */
		void back_text(const String& text);

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
#endif

	protected:
		/** Create a full-screen menu shell using the named content style. */
		MenuDialogBase(Window* owner, const char* classname, const char* title_id);

		/** Fill the screen with the menu panel while visible. */
		void place() override;

		/** Return whether all shared menu-shell controls were created. */
		bool menu_shell_ready() const;

		/** Translate a message using the active UI language. */
		String translate(const char* message_id) const;

		Pane* m_panel = nullptr;
		Pane* m_header = nullptr;
		Button* m_back_button = nullptr;
		Label* m_title = nullptr;
		Column* m_content = nullptr;

		static constexpr Dim PANEL_ID = 7201;
		static constexpr Dim HEADER_ID = 7203;
		static constexpr Dim BACK_BUTTON_ID = 7205;
		static constexpr Dim TITLE_ID = 7206;
		static constexpr Dim CONTENT_ID = 7207;

		void on_key(Widget* widget, const KeyEvent& event);
		void on_back_click(Widget* widget, const ClickEvent& event);
	/// @endcond
	};
}