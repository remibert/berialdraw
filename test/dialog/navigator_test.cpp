#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class NavigatorTestScreen : public ScreenBase
	{
	public:
		explicit NavigatorTestScreen(Window* owner) :
			ScreenBase(owner, StyleNames::TYPE_MENU_DIALOG, "menu_dialog_title")
		{
		}

		bool visible() const { return m_visible; }
		bool block_back = false;
		bool fail_show = false;

		bool show() override
		{
			return fail_show ? false : ScreenBase::show();
		}

		void navigate_back() override
		{
			if (block_back == false)
			{
				ScreenBase::navigate_back();
			}
		}
	};
}

// Verify push, back, close, clear, and non-owning screen stack behavior.
void Navigator::test1()
{
	MemoryLeakLog
	Window owner;
	owner.size(480, 480);
	Window other_owner;
	NavigatorTestScreen first(&owner);
	NavigatorTestScreen second(&owner);
	NavigatorTestScreen failing(&owner);
	NavigatorTestScreen foreign(&other_owner);
	Navigator navigator(&owner);
	uint32_t empty_notifications = 0;
	navigator.on_empty([&empty_notifications]() { empty_notifications++; });

	assert(navigator.depth() == 0);
	assert(navigator.current() == nullptr);
	assert(navigator.push(&foreign) == false);
	assert(navigator.depth() == 0);
	assert(navigator.push(&first));
	assert(navigator.depth() == 1);
	assert(navigator.current() == &first);
	assert(first.visible());

	assert(navigator.push(&second));
	assert(navigator.depth() == 2);
	assert(navigator.current() == &second);
	assert(first.visible() == false);
	assert(second.visible());
	assert(navigator.push(&second) == false);
	assert(navigator.depth() == 2);
	assert(navigator.current() == &second);

	second.block_back = true;
	assert(navigator.back());
	assert(navigator.depth() == 2);
	assert(navigator.current() == &second);
	second.block_back = false;

	second.navigate_back();
	assert(navigator.depth() == 1);
	assert(navigator.current() == &first);
	assert(first.visible());
	assert(second.visible() == false);

	// Restore the current screen if a pushed page cannot be shown.
	failing.fail_show = true;
	assert(navigator.push(&failing) == false);
	assert(navigator.depth() == 1);
	assert(navigator.current() == &first);
	assert(first.visible());
	assert(failing.visible() == false);
	failing.fail_show = false;

	// Removing a current screen directly must resume its previous screen.
	assert(navigator.push(&second));
	second.close();
	assert(navigator.depth() == 1);
	assert(navigator.current() == &first);
	assert(first.visible());

	// Backing out of the root uses pop_current and emits the empty callback.
	first.navigate_back();
	assert(navigator.depth() == 0);
	assert(navigator.current() == nullptr);
	assert(first.visible() == false);
	assert(empty_notifications == 1);

	// Closing the root directly removes it and consumes the empty callback.
	assert(navigator.push(&first));
	first.close();
	assert(navigator.depth() == 0);
	assert(first.visible() == false);
	assert(empty_notifications == 2);

	assert(navigator.push(&second));
	navigator.clear();
	assert(navigator.depth() == 0);
	assert(navigator.current() == nullptr);
	assert(second.visible() == false);
}

// Run Navigator tests once.
void Navigator::test()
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
