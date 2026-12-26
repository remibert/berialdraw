#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create the list or icon-grid presentation inside the shared menu shell.
MenuDialog::MenuDialog(Window* owner, MenuPresentation presentation) :
	MenuDialogBase(owner, StyleNames::TYPE_MENU_DIALOG, "menu_dialog_title"),
	m_presentation(presentation)
{
	if (m_presentation == MenuPresentation::LIST)
	{
		m_list = new List(m_content);
		m_list->size_policy(SizePolicy::ENLARGE_ALL);
		m_list->selection_mode(ListSelectionMode::LIST_SINGLE_SELECTION);
		m_list->focusable(true);
		m_list->margin(0);
		m_list->thickness(0);
	}
	else
	{
		m_grid_scroll = new ScrollView(m_content);
		m_grid_scroll->scroll_direction(SCROLL_VERTICAL);
		m_grid_scroll->size_policy(SizePolicy::ENLARGE_ALL);
		m_grid = new Row(m_grid_scroll);
		m_grid->flow(true);
		m_grid->size_policy(SizePolicy::ENLARGE_ALL);
	}
}

// Destroy the menu and its choices.
MenuDialog::~MenuDialog()
{
}

// Open the menu and focus its first choice.
bool MenuDialog::show()
{
	bool result = MenuDialogBase::show();
	if (result)
	{
		if (m_list)
		{
			if (m_list->count() > 0)
			{
				m_list->select_first();
				focus_to(m_list);
			}
		}
		else if (m_choices.size() > 0)
		{
			focus_to(m_choices[0].widget);
		}
	}
	return result;
}

// Add a choice with a stable application-defined ID.
Widget* MenuDialog::add_choice(uint32_t id, const String& text, const String& icon_filename,
	uint32_t background_color)
{
	return create_choice(id, text, icon_filename, background_color, true);
}

// Remove all choices while retaining the menu shell.
void MenuDialog::clear_choices()
{
	if (m_list)
	{
		m_list->clear();
	}
	if (m_grid)
	{
		m_grid->clear();
	}
	m_choices.clear();
}

// Return the widget associated with a stable choice ID.
Widget* MenuDialog::choice_widget(uint32_t id) const
{
	Widget* result = nullptr;
	for (uint32_t index = 0; index < m_choices.size(); index++)
	{
		if (m_choices[(int32_t)index].id == id)
		{
			result = m_choices[(int32_t)index].widget;
			break;
		}
	}
	return result;
}

// Return to the previous page or publish cancellation at the root.
void MenuDialog::navigate_back()
{
	if (m_visible)
	{
		publish_result(MenuDialogResult::CANCELLED, NO_CHOICE_ID);
		MenuDialogBase::navigate_back();
	}
}

// Create a choice widget and optionally bind menu result handling.
Widget* MenuDialog::create_choice(uint32_t id, const String& text, const String& icon_filename,
	uint32_t background_color, bool bind_selection)
{
	Widget* result = nullptr;
	bool id_is_unique = true;
	for (uint32_t index = 0; index < m_choices.size(); index++)
	{
		if (m_choices[(int32_t)index].id == id)
		{
			id_is_unique = false;
			break;
		}
	}

	if (id_is_unique)
	{
		if (m_list)
		{
			ListItem* item = m_list->append(text);
			if (item && icon_filename.size() > 0)
			{
				String leading;
				uint32_t icon_color = background_color;
				if (icon_color == Color::TRANSPARENT)
				{
					icon_color = UIManager::colors()->color(Color::BLACK);
				}
				leading.print(
					"$<'sketch':'%s',"
					"'size':{'width':40,'height':40},"
					"'align':'center',"
					"'color':%d>", icon_filename.c_str(), icon_color);
				item->leading(leading);
			}
			result = item;
		}
		else if (m_grid)
		{
			Icon* icon = new Icon(m_grid);
			icon->text(text);
			icon->font_size(15);
			icon->text_align(Align::CENTER);
			icon->filename(icon_filename);
			icon->icon_color(Color::WHITE);
			if (background_color != Color::TRANSPARENT)
			{
				icon->color(background_color);
			}
			icon->thickness(0);
			icon->radius(200);
			icon->icon_padding(20);
			icon->icon_frame_size(80, 80);
			icon->margin(5);
			result = icon;
		}

		if (result)
		{
			Choice choice;
			choice.id = id;
			choice.widget = result;
			m_choices.push_back(choice);
			if (bind_selection)
			{
				result->bind(this, &MenuDialog::on_choice_click);
			}
		}
	}
	return result;
}

// Publish a selected choice and close the current menu session.
void MenuDialog::on_choice_click(Widget* widget, const ClickEvent& event)
{
	(void)event;
	if (m_visible)
	{
		for (uint32_t index = 0; index < m_choices.size(); index++)
		{
			if (m_choices[(int32_t)index].widget == widget)
			{
				publish_result(MenuDialogResult::SELECTED, m_choices[(int32_t)index].id, event.position());
				close();
				break;
			}
		}
	}
}

// Send the selected choice or cancellation to the requesting window.
void MenuDialog::publish_result(MenuDialogResult result, uint32_t choice_id, const Point& position)
{
	if (m_owner)
	{
		UIManager::notifier()->push_event(new MenuDialogEvent(result, choice_id, position, m_owner));
	}
}
