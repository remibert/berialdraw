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
			dialog.panel_max_size(Size(1200, 900));
			dialog.place();
			assert(dialog.size().width_q6() == (868u << 6));
			assert(dialog.size().height_q6() == (768u << 6));
			dialog.panel_max_size(Size(720, 600));

			dialog.panel_size(Size(100, 120));
			dialog.place();
			assert(dialog.size().width_q6() == (280u << 6));

			Picture* resize_handle = dynamic_cast<Picture*>(dialog.search(7028));
			assert(resize_handle != nullptr);
			dialog.panel_size(Size(400, 300));
			dialog.place();
			Region parent_region(Area(0, 0, available.width(), available.height()));
			Point handle_position(dialog.m_panel_position.x() + dialog.size().width() - 6,
				dialog.m_panel_position.y() + dialog.size().height() - 6);
			assert(dialog.hovered(parent_region, handle_position) == resize_handle);
			Coord start_x = dialog.m_panel_position.x();
			Coord start_y = dialog.m_panel_position.y();
			TouchEvent move_down(Point(start_x + 100, start_y + 20), TouchEvent::TOUCH_DOWN);
			dialog.on_dialog_touch(dialog.m_title, move_down);
			TouchEvent move_drag(Point(start_x + 150, start_y + 50), TouchEvent::TOUCH_MOVE);
			assert(dialog.m_interaction_widget == &dialog);
			dialog.on_dialog_touch(&dialog, move_drag);
			dialog.place();
			assert(dialog.m_panel_position.x() == start_x + 50);
			assert(dialog.m_panel_position.y() == start_y + 30);
			TouchEvent move_up(Point(start_x + 150, start_y + 50), TouchEvent::TOUCH_UP);
			dialog.on_dialog_touch(&dialog, move_up);
			Coord quick_drag_x = dialog.m_panel_position.x();
			TouchEvent quick_move_down(Point(quick_drag_x + 100, start_y + 50), TouchEvent::TOUCH_DOWN);
			dialog.on_dialog_touch(dialog.m_title, quick_move_down);
			TouchEvent quick_move_up(Point(quick_drag_x + 145, start_y + 75), TouchEvent::TOUCH_UP);
			dialog.on_dialog_touch(&dialog, quick_move_up);
			assert(dialog.m_panel_position.x() == quick_drag_x + 45);
			assert(dialog.m_panel_position.y() == start_y + 55);

			Coord resize_x = dialog.m_panel_position.x() + dialog.m_last_placed_panel_size.width() - 8;
			Coord resize_y = dialog.m_panel_position.y() + dialog.m_last_placed_panel_size.height() - 8;
			TouchEvent resize_down(Point(resize_x, resize_y), TouchEvent::TOUCH_DOWN);
			dialog.on_dialog_touch(resize_handle, resize_down);
			TouchEvent resize_drag(Point(resize_x + 40, resize_y + 30), TouchEvent::TOUCH_MOVE);
			dialog.on_dialog_touch(&dialog, resize_drag);
			dialog.place();
			assert(dialog.panel_size().width() == 440);
			assert(dialog.panel_size().height() == 330);
			TouchEvent resize_up(Point(resize_x + 40, resize_y + 30), TouchEvent::TOUCH_UP);
			dialog.on_dialog_touch(&dialog, resize_up);
			TouchEvent quick_resize_down(Point(resize_x, resize_y), TouchEvent::TOUCH_DOWN);
			dialog.on_dialog_touch(resize_handle, quick_resize_down);
			TouchEvent quick_resize_up(Point(resize_x + 25, resize_y + 18), TouchEvent::TOUCH_UP);
			dialog.on_dialog_touch(&dialog, quick_resize_up);
			assert(dialog.panel_size().width() == 465);
			assert(dialog.panel_size().height() == 348);
			dialog.resizable(false);
			assert(resize_handle->collapsed());
			dialog.resizable(true);
			dialog.movable(false);
			assert(dialog.movable() == false);
			dialog.movable(true);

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