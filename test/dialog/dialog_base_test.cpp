#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class DialogBaseTestDialog : public DialogBase
	{
	public:
		explicit DialogBaseTestDialog(Window* owner) :
			DialogBase(owner, "message_box", "message_box_title")
		{
		}

		bool is_dialog_visible() const { return m_visible; }
		bool retry_was_called() const { return m_retry_called; }

		void retry() override
		{
			m_retry_called = true;
		}

	private:
		bool m_retry_called = false;
	};
}

// Verify the default secondary action accepts and closes a base dialog.
void DialogBase::test1()
{
	MemoryLeakLog
	Window owner;
	owner.size(480, 480);
	DialogBaseTestDialog dialog(&owner);
	Button* retry_button = dynamic_cast<Button*>(dialog.search(7026));
	assert(retry_button != nullptr);
	dialog.retry_visible(true);
	dialog.retry_text("Try again");
	assert(dialog.retry_visible());
	assert(retry_button->text() == "Try again");

	assert(dialog.show());
	UIManager::desktop()->dispatch();
	assert(dialog.is_dialog_visible());
	dialog.other();
	assert(dialog.accepted());
	assert(dialog.is_dialog_visible() == false);
}

// Verify the shared dialog properties and footer event handlers.
void DialogBase::test2()
{
	MemoryLeakLog
	Window owner;
	owner.size(480, 480);
	DialogBaseTestDialog dialog(&owner);
	Button* retry_button = dynamic_cast<Button*>(dialog.search(7026));
	Button* other_button = dynamic_cast<Button*>(dialog.search(7027));
	assert(retry_button != nullptr);
	assert(other_button != nullptr);

	dialog.title("Updated title");
	assert(dialog.title() == "Updated title");
	assert(dialog.title_visible());
	dialog.title_visible(false);
	assert(dialog.title_visible() == false);
	dialog.title_visible(true);
	assert(dialog.title_visible());

	assert(dialog.modal());
	dialog.modal(false);
	assert(dialog.modal() == false);
	dialog.modal(true);
	assert(dialog.modal());

	dialog.shadow(false);
	assert(dialog.shadow() == false);
	assert(dialog.shadow_color() == 0);
	dialog.shadow(true);
	assert(dialog.shadow());

	dialog.retry_visible(true);
	dialog.retry_text("Try again");
	assert(dialog.retry_visible());
	assert(retry_button->text() == "Try again");
	dialog.retry_visible(false);
	assert(dialog.retry_visible() == false);
	dialog.retry_text("Retry");
	dialog.retry_visible(true);
	assert(retry_button->text() == "Retry");

	dialog.other_visible(true);
	dialog.other_text("Details");
	assert(dialog.other_visible());
	assert(other_button->text() == "Details");
	dialog.other_visible(false);
	assert(dialog.other_visible() == false);
	dialog.other_text("More");
	dialog.other_visible(true);
	assert(other_button->text() == "More");

	assert(dialog.show());
	ClickEvent retry_click(Point(0, 0), retry_button);
	dialog.on_retry_click(retry_button, retry_click);
	assert(dialog.retry_was_called());
	assert(dialog.is_dialog_visible());

	ClickEvent other_click(Point(0, 0), other_button);
	dialog.on_other_click(other_button, other_click);
	assert(dialog.accepted());
	assert(dialog.is_dialog_visible() == false);

	assert(dialog.show());
	ClickEvent accept_click(Point(0, 0), dialog.m_accept_button);
	dialog.on_accept_click(dialog.m_accept_button, accept_click);
	assert(dialog.accepted());
	assert(dialog.is_dialog_visible() == false);

	assert(dialog.show());
	ClickEvent cancel_click(Point(0, 0), dialog.m_cancel_button);
	dialog.on_cancel_click(dialog.m_cancel_button, cancel_click);
	assert(dialog.accepted() == false);
	assert(dialog.is_dialog_visible() == false);

	assert(dialog.show());
	KeyEvent escape((wchar_t)ReservedKey::KEY_ESCAPE, KeyEvent::KEY_DOWN);
	dialog.on_key(&dialog, escape);
	assert(dialog.accepted() == false);
	assert(dialog.is_dialog_visible() == false);
}

// Verify compact, full-screen, constrained, and modal placement behavior.
void DialogBase::test3()
{
	MemoryLeakLog
	Window owner;
	owner.size(480, 480);
	DialogBaseTestDialog dialog(&owner);
	assert(dialog.show());
	UIManager::desktop()->dispatch("$(ui.tests)/out/dialog_base_1.svg");
	Area panel_area = dialog.m_panel->area();
	Area accept_area = dialog.m_accept_button->area();
	assert(accept_area.x() > panel_area.x() + (Coord)(panel_area.width() / 2));

	Framebuf* offscreen_framebuf = Framebuf::create(900, 800, Framebuf::ARGB8888);
	assert(offscreen_framebuf != nullptr);
	if (offscreen_framebuf)
	{
		Renderer offscreen_renderer(900, 800, 1 << 6);
		{
			UIManager::RenderContextScope render_context(offscreen_renderer, *offscreen_framebuf);
			Size available = UIManager::renderer()->size();

			Pane* panel = dialog.m_panel;
			dialog.full_screen(false);
			dialog.m_panel = nullptr;
			dialog.place();
			assert(dialog.size() == Size(280, 160));
			dialog.m_panel = panel;

			dialog.full_screen(true);
			dialog.place();
			assert(dialog.size() == available);

			dialog.full_screen(false);
			dialog.panel_size(Size(1200, 1100));
			assert(dialog.panel_size() == Size(1200, 1100));
			dialog.place();
			assert(dialog.size().width_q6() == (720u << 6));
			assert(dialog.size().height_q6() == (600u << 6));

			dialog.panel_size(Size(100, 120));
			dialog.place();
			assert(dialog.size().width_q6() == (280u << 6));

			Region parent_region(Area(0, 0, available.width(), available.height()));
			Point outside_position(-1, -1);
			dialog.modal(true);
			assert(dialog.hovered(parent_region, outside_position) == &dialog);
			dialog.modal(false);
			assert(dialog.hovered(parent_region, outside_position) == nullptr);
		}
		delete offscreen_framebuf;
	}
	dialog.close();
}

// Run all DialogBase tests once.
void DialogBase::test()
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