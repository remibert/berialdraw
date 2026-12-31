#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class MenuDialogBaseTestMenu : public MenuDialogBase
	{
	public:
		explicit MenuDialogBaseTestMenu(Window* owner) :
			MenuDialogBase(owner, StyleNames::TYPE_MENU_DIALOG, "menu_dialog_title")
		{
		}

		bool visible() const { return m_visible; }
	};
}

// Verify the menu shell opens full-screen and its back action closes it.
void MenuDialogBase::test1()
{
	MemoryLeakLog
	Window owner;
	owner.size(480, 480);
	MenuDialogBaseTestMenu menu(&owner);
	assert(menu.menu_shell_ready());
	assert(menu.content() == menu.m_content);
	assert(menu.title().size() != 0);
	assert(menu.m_back_button->text().find("<") == 0);
	menu.title("Themed menu title");
	assert(menu.title() == "Themed menu title");
	assert(menu.show());
	UIManager::desktop()->dispatch("$(ui.tests)/out/menu_dialog_base_1.svg");
	assert(menu.visible());
	assert(menu.size() == UIManager::renderer()->size());
	ClickEvent back_click(Point(0, 0), menu.m_back_button);
	menu.on_back_click(menu.m_back_button, back_click);
	assert(menu.visible() == false);
	assert(menu.show());
	Pane* oversized_content = new Pane(menu.m_content);
	oversized_content->size(900, 900);
	menu.full_screen(false);
	UIManager::desktop()->dispatch();
	assert(menu.size() == UIManager::renderer()->size());
	KeyEvent escape((wchar_t)ReservedKey::KEY_ESCAPE, KeyEvent::KEY_DOWN);
	menu.on_key(&menu, escape);
	assert(menu.visible() == false);
}

// Run MenuDialogBase tests once.
void MenuDialogBase::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test1();
	}
}
#endif
