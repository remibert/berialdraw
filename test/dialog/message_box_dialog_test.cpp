#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class MessageBoxDialogTestReceiver
	{
	public:
		void on_result(Widget* widget, const MessageBoxDialogEvent& event)
		{
			(void)widget;
			m_count++;
			m_result = event.result();
			m_source = event.widget();
		}

		uint32_t count() const { return m_count; }
		MessageBoxResult result() const { return m_result; }
		Widget* source() const { return m_source; }

	private:
		uint32_t m_count = 0;
		MessageBoxResult m_result = MessageBoxResult::CANCELLED;
		Widget* m_source = nullptr;
	};
}

// Verify the message and details properties.
void MessageBoxDialog::test1()
{
	MemoryLeakLog
	Window owner;
	MessageBoxDialog dialog(&owner);

	assert(dialog.message().size() == 0);
	assert(dialog.details().size() == 0);
	assert(dialog.icon() == MessageBoxIcon::NONE);
	Picture* icon = dynamic_cast<Picture*>(dialog.search(7103));
	assert(icon != nullptr);
	assert(icon->collapsed());
	dialog.icon(MessageBoxIcon::ERROR);
	assert(dialog.icon() == MessageBoxIcon::ERROR);
	assert(icon->collapsed() == false);
	assert(icon->filename() == UIManager::settings()->resolve("$(ui.icons)/error.icn"));
	dialog.icon(MessageBoxIcon::WARNING);
	assert(icon->filename() == UIManager::settings()->resolve("$(ui.icons)/warning.icn"));
	dialog.icon(MessageBoxIcon::HELP);
	assert(icon->filename() == UIManager::settings()->resolve("$(ui.icons)/help.icn"));
	dialog.icon(MessageBoxIcon::INFO);
	assert(icon->filename() == UIManager::settings()->resolve("$(ui.icons)/info.icn"));
	dialog.icon(MessageBoxIcon::NONE);
	assert(icon->collapsed());
	assert(icon->filename().size() == 0);
	dialog.message("Continue with this operation?");
	dialog.details("The operation can be reversed later.");
	assert(dialog.message() == "Continue with this operation?");
	assert(dialog.details() == "The operation can be reversed later.");

	Label* details = dynamic_cast<Label*>(dialog.search(7102));
	assert(details != nullptr);
	assert(details->collapsed() == false);
	String fallback_text("Preserve the original details when no font is available.");
	MessageBoxDialog::set_wrapped_text(details, fallback_text, 200, nullptr);
	assert(details->text() == fallback_text);
	dialog.details("");
	assert(dialog.details().size() == 0);
	assert(details->collapsed());
	dialog.details("The operation can be reversed later.");
	assert(dialog.show());
	TouchEvent context_menu(Point(100, 100), TouchEvent::TOUCH_CONTEXT_MENU);
	dialog.on_message_touch(dialog.m_message, context_menu);
	assert(dialog.m_context_menu && dialog.m_context_menu->is_open());
	assert(dialog.m_context_menu_list && dialog.m_context_menu_list->count() == 1);
	ListItem* copy_all = dialog.m_context_menu_list->at(0);
	assert(copy_all->text() == dialog.translate("edit_copy_all"));
	ClickEvent copy_click(Point(), copy_all);
	dialog.on_context_menu_item_click(copy_all, copy_click);
	assert(UIManager::clipboard()->text() ==
		"Continue with this operation?\n\nThe operation can be reversed later.");
	dialog.close();
}

// Verify accepted and cancelled results are sent to the owner.
void MessageBoxDialog::test2()
{
	MemoryLeakLog
	MessageBoxDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	MessageBoxDialog dialog(&owner);
	owner.bind(&receiver, &MessageBoxDialogTestReceiver::on_result);
	dialog.message("Continue with this operation?");
	dialog.details("The operation can be reversed later.");

	assert(dialog.show());
	UIManager::desktop()->dispatch("$(ui.tests)/out/message_box_dialog_1.svg");
	dialog.accept();
	UIManager::notifier()->dispatch();
	assert(receiver.count() == 1);
	assert(receiver.result() == MessageBoxResult::ACCEPTED);
	assert(receiver.source() == &owner);
	assert(dialog.accepted());

	assert(dialog.show());
	UIManager::desktop()->dispatch();
	dialog.cancel();
	UIManager::notifier()->dispatch();
	assert(receiver.count() == 2);
	assert(receiver.result() == MessageBoxResult::CANCELLED);
	assert(receiver.source() == &owner);
	assert(dialog.accepted() == false);
}

// Verify Retry keeps the dialog open and Other closes it as accepted.
void MessageBoxDialog::test3()
{
	MemoryLeakLog
	MessageBoxDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	MessageBoxDialog dialog(&owner);
	owner.bind(&receiver, &MessageBoxDialogTestReceiver::on_result);

	assert(dialog.show());
	UIManager::desktop()->dispatch();
	dialog.retry();
	UIManager::notifier()->dispatch();
	assert(receiver.count() == 1);
	assert(receiver.result() == MessageBoxResult::RETRY);
	assert(dialog.m_visible);

	dialog.other();
	UIManager::notifier()->dispatch();
	assert(receiver.count() == 2);
	assert(receiver.result() == MessageBoxResult::OTHER);
	assert(receiver.source() == &owner);
	assert(dialog.m_visible == false);
	assert(dialog.accepted());
}

// Run all MessageBoxDialog tests once.
void MessageBoxDialog::test()
{
	static bool done = false;
	if (!done)
	{
		MemoryLeakLog
		done = true;
		test3();
		test2();
		test1();
	}
}
#endif