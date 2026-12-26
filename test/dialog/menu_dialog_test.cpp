#include "berialdraw_imp.hpp"

using namespace berialdraw;

#ifdef _DEBUG
namespace
{
	class ReentrantNotifierTestEvent : public Event
	{
	public:
		ReentrantNotifierTestEvent(uint32_t id, Widget* owner) :
			Event(type_id()),
			m_id(id),
			m_owner(owner)
		{
		}

		uint32_t id() const { return m_id; }
		Widget* widget() const override { return m_owner; }
		static uint32_t type_id() { return 0x4D444E54; }
		void to_string(String& text) const override { (void)text; }

	private:
		uint32_t m_id;
		Widget* m_owner;
	};

	class ReentrantNotifierTestState
	{
	public:
		void on_event(Widget* widget, const ReentrantNotifierTestEvent& event)
		{
			(void)widget;
			if (event.id() == 1 && !m_nested_dispatch_started)
			{
				m_nested_dispatch_started = true;
				UIManager::notifier()->dispatch();
				UIManager::notifier()->push_event(new ReentrantNotifierTestEvent(2, m_owner));
			}
			else if (event.id() == 2)
			{
				m_appended_event_count++;
			}
		}

		Widget* m_owner = nullptr;
		uint32_t m_appended_event_count = 0;
		bool m_nested_dispatch_started = false;
	};

	class MenuDialogTestState
	{
	public:
		void on_result(Widget* widget, const MenuDialogEvent& event)
		{
			(void)widget;
			result = event.result();
			choice_id = event.choice_id();
		}

		MenuDialogResult result = MenuDialogResult::CANCELLED;
		uint32_t choice_id = 0;
	};
}

// Verify events appended during nested dispatch are delivered instead of leaked.
static void test_reentrant_notifier_event()
{
	UIManager::notifier()->dispatch();
	ReentrantNotifierTestState state;
	Window owner;
	state.m_owner = &owner;
	owner.bind(&state, &ReentrantNotifierTestState::on_event);
	UIManager::notifier()->push_event(new ReentrantNotifierTestEvent(0, &owner));
	UIManager::notifier()->push_event(new ReentrantNotifierTestEvent(1, &owner));
	UIManager::notifier()->dispatch();
	assert(state.m_appended_event_count == 1);
}

// Verify both presentations publish stable selection and cancellation results.
void MenuDialog::test1()
{
	MemoryLeakLog
	test_reentrant_notifier_event();

	Window owner;
	owner.size(480, 480);
	MenuDialogTestState state;
	owner.bind(&state, &MenuDialogTestState::on_result);

	MenuDialog list(&owner, MenuPresentation::LIST);
	Widget* first = list.add_choice(42, "Open", "$(ui.icons)/file.icn");
	uint32_t list_color = UIManager::colors()->color(Color::PALETTE_BLUE);
	Widget* colored = list.add_choice(43, "Colored", "$(ui.icons)/calendar_month.icn", list_color);
	assert(first != nullptr);
	assert(colored != nullptr);
	assert(list.choice_count() == 2);
	assert(list.choice_widget(42) == first);
	assert(list.choice_widget(99) == nullptr);
	ListItem* first_item = dynamic_cast<ListItem*>(first);
	ListItem* colored_item = dynamic_cast<ListItem*>(colored);
	assert(first_item != nullptr);
	assert(colored_item != nullptr);
	String default_icon_leading;
	default_icon_leading.print(
		"$<'sketch':'$(ui.icons)/file.icn',"
		"'size':{'width':40,'height':40},"
		"'align':'center',"
		"'color':%d>", UIManager::colors()->color(Color::BLACK));
	assert(first_item->leading() == default_icon_leading);
	String colored_icon_leading;
	colored_icon_leading.print(
		"$<'sketch':'$(ui.icons)/calendar_month.icn',"
		"'size':{'width':40,'height':40},"
		"'align':'center',"
		"'color':%d>", list_color);
	assert(colored_item->leading() == colored_icon_leading);
	assert(list.add_choice(42, "Duplicate", "") == nullptr);
	assert(list.show());
	UIManager::desktop()->dispatch("$(ui.tests)/out/menu_dialog_list_1.svg");
	ClickEvent click(Point(), first);
	list.on_choice_click(first, click);
	UIManager::notifier()->dispatch();
	assert(state.result == MenuDialogResult::SELECTED);
	assert(state.choice_id == 42);
	assert(list.m_visible == false);
	list.clear_choices();
	assert(list.choice_count() == 0);

	MenuDialog grid(&owner, MenuPresentation::ICON_GRID);
	uint32_t first_color = UIManager::colors()->color(Color::PALETTE_RED);
	Widget* first_tile = grid.add_choice(7, "Charts", "$(ui.icons)/bar_chart.icn",
		first_color);
	Widget* second_tile = grid.add_choice(8, "Calendar", "$(ui.icons)/calendar_month.icn",
		UIManager::colors()->color(Color::PALETTE_CYAN));
	assert(first_tile != nullptr);
	assert(second_tile != nullptr);
	Icon* first_icon = dynamic_cast<Icon*>(first_tile);
	assert(first_icon != nullptr);
	assert(first_icon->color() == first_color);
	assert(grid.show());
	UIManager::desktop()->dispatch("$(ui.tests)/out/menu_dialog_grid_1.svg");
	grid.navigate_back();
	UIManager::notifier()->dispatch();
	assert(state.result == MenuDialogResult::CANCELLED);
	assert(grid.m_visible == false);
	grid.clear_choices();
	assert(grid.choice_count() == 0);
}

// Run MenuDialog tests once.
void MenuDialog::test()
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
