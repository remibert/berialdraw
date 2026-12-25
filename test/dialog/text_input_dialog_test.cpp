#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class TextInputDialogTestReceiver
	{
	public:
		void on_result(Widget* widget, const TextInputDialogEvent& event)
		{
			(void)widget;
			m_count++;
			m_accepted = event.accepted();
			m_text = event.text();
			m_source = event.widget();
		}

		uint32_t count() const { return m_count; }
		bool accepted() const { return m_accepted; }
		const String& text() const { return m_text; }
		Widget* source() const { return m_source; }

	private:
		uint32_t m_count = 0;
		bool m_accepted = false;
		String m_text;
		Widget* m_source = nullptr;
	};
}

// Verify the prompt, text, and maximum input length properties.
void TextInputDialog::test1()
{
	MemoryLeakLog
	Window owner;
	TextInputDialog dialog(&owner);

	assert(dialog.prompt().size() == 0);
	assert(dialog.text().size() == 0);
	dialog.prompt("Enter a folder name:");
	dialog.text("Documents");
	dialog.max_length(12);
	assert(dialog.prompt() == "Enter a folder name:");
	assert(dialog.text() == "Documents");

	Edit* input = dynamic_cast<Edit*>(dialog.search(7111));
	assert(input != nullptr);
	assert(input->max_length() == 12);
}

// Verify empty input is rejected and Enter submits non-empty text.
void TextInputDialog::test2()
{
	MemoryLeakLog
	TextInputDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	TextInputDialog dialog(&owner);
	owner.bind(&receiver, &TextInputDialogTestReceiver::on_result);

	dialog.prompt("Enter a folder name:");
	assert(dialog.show());
	UIManager::desktop()->dispatch("$(ui.tests)/out/text_input_dialog_1.svg");
	dialog.accept();
	UIManager::notifier()->dispatch();
	assert(receiver.count() == 0);
	assert(dialog.m_visible);

	dialog.text("BerialDraw");
	UIManager::notifier()->key((wchar_t)ReservedKey::KEY_ENTER, KeyEvent::KEY_DOWN);
	UIManager::notifier()->dispatch();
	assert(receiver.count() == 1);
	assert(receiver.accepted());
	assert(receiver.text() == "BerialDraw");
	assert(receiver.source() == &owner);
	assert(dialog.accepted());
	assert(dialog.m_visible == false);
}

// Verify cancellation publishes an empty text result.
void TextInputDialog::test3()
{
	MemoryLeakLog
	TextInputDialogTestReceiver receiver;
	Window owner;
	owner.size(480, 480);
	TextInputDialog dialog(&owner);
	owner.bind(&receiver, &TextInputDialogTestReceiver::on_result);

	assert(dialog.show());
	UIManager::desktop()->dispatch();
	dialog.text("Discard this value");
	dialog.cancel();
	UIManager::notifier()->dispatch();
	assert(receiver.count() == 1);
	assert(receiver.accepted() == false);
	assert(receiver.text().size() == 0);
	assert(receiver.source() == &owner);
	assert(dialog.accepted() == false);
}

// Run all TextInputDialog tests once.
void TextInputDialog::test()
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