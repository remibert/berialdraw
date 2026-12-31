#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create the menu dialog facade over the shared screen shell.
MenuDialogBase::MenuDialogBase(Window* owner, const char* classname, const char* title_id) :
	ScreenBase(owner, classname, title_id)
{
}

// Destroy the shared menu shell.
MenuDialogBase::~MenuDialogBase()
{
}

// Open the menu when its owner and shared shell are available.
bool MenuDialogBase::show()
{
	return ScreenBase::show();
}

// Return to the previous menu page, or close the menu at its root.
void MenuDialogBase::navigate_back()
{
	ScreenBase::navigate_back();
}

// Set the menu title.
void MenuDialogBase::title(const String& text)
{
	ScreenBase::title(text);
}

// Return the current menu title.
const String& MenuDialogBase::title() const
{
	return ScreenBase::title();
}

// Set the visible label of the back action.
void MenuDialogBase::back_text(const String& text)
{
	ScreenBase::back_text(text);
}

// Check the controls loaded from menu_dialog.sty.
bool MenuDialogBase::menu_shell_ready() const
{
	return screen_shell_ready();
}
