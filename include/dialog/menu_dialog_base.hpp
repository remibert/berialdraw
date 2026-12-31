#pragma once
namespace berialdraw
{
	/** Compatibility base for menu dialogs using the shared screen shell. */
	class MenuDialogBase : public ScreenBase
	{
	public:
		/** Destroy the menu dialog shell. */
		~MenuDialogBase() override;

		/** Open the menu when its owner and shared shell are available. */
		bool show() override;

		/** Return to the previous menu page, or close the menu at its root. */
		void navigate_back() override;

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
		/** Create a menu dialog using the shared screen shell. */
		MenuDialogBase(Window* owner, const char* classname, const char* title_id);

		/** Return whether all shared menu-shell controls were created. */
		bool menu_shell_ready() const;
	/// @endcond
	};
}