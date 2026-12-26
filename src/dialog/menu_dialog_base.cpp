#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create the full-screen menu shell and load its concrete content layout.
MenuDialogBase::MenuDialogBase(Window* owner, const char* classname, const char* title_id) :
	OverlayBase(owner)
{
	m_classname = StyleNames::TYPE_MENU_DIALOG;
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply_widget_layout(this);

	m_panel = dynamic_cast<Pane*>(search(PANEL_ID));
	m_header = dynamic_cast<Pane*>(search(HEADER_ID));
	m_back_button = dynamic_cast<Button*>(search(BACK_BUTTON_ID));
	m_title = dynamic_cast<Label*>(search(TITLE_ID));
	m_content = dynamic_cast<Column*>(search(CONTENT_ID));
	color(Color::TRANSPARENT);

	m_classname = classname;
	if (m_content)
	{
		UIManager::styles()->apply_widget_layout(this, m_content, "menu_content");
	}
	if (m_title)
	{
		m_title->text(translate(title_id));
	}
	if (m_back_button)
	{
		back_text(translate("menu_dialog_back"));
		m_back_button->bind(this, &MenuDialogBase::on_back_click);
	}

	bind(this, &MenuDialogBase::on_key);
	full_screen(true);
	position(0, 0);
	size(0, 0);
}

// Destroy the shared menu shell.
MenuDialogBase::~MenuDialogBase()
{
}

// Open the menu when its owner and shared shell are available.
bool MenuDialogBase::show()
{
	bool result = false;
	if (menu_shell_ready())
	{
		result = OverlayBase::show();
	}
	return result;
}

// Return to the previous menu page, or close the menu at its root.
void MenuDialogBase::navigate_back()
{
	close();
}

// Set the menu title.
void MenuDialogBase::title(const String& text)
{
	if (m_title)
	{
		m_title->text(text);
	}
}

// Return the current menu title.
const String& MenuDialogBase::title() const
{
	return m_title ? m_title->text() : String::empty;
}

// Set the visible label of the back action.
void MenuDialogBase::back_text(const String& text)
{
	if (m_back_button)
	{
		String label;
		label.print(
			"$<'sketch':'$(ui.icons)/arrow_back.icn',"
			"'size':{'width':20,'height':20},"
			"'align':'center',"
			"'color':%d> %s", UIManager::colors()->color(Color::HEADER_TEXT_COLOR), text.c_str());
		m_back_button->text(label);
	}
}

// Fill the screen with the menu panel while visible.
void MenuDialogBase::place()
{
	if (m_visible)
	{
		Size available = UIManager::renderer()->size();
		Size panel = available;
		if (!m_full_screen && m_panel)
		{
			m_panel->size(Size());
			panel = m_panel->marged_size();
			if (panel.width_q6() > available.width_q6())
			{
				panel.width_q6(available.width_q6());
			}
			if (panel.height_q6() > available.height_q6())
			{
				panel.height_q6(available.height_q6());
			}
		}
		size(panel);
		position((available.width() - panel.width()) / 2, (available.height() - panel.height()) / 2);
		if (m_panel)
		{
			m_panel->size(panel);
			m_panel->position(0, 0);
		}
	}
	else
	{
		size(0, 0);
		position(0, 0);
	}
	Window::place();
}

// Check the controls loaded from menu_dialog.sty.
bool MenuDialogBase::menu_shell_ready() const
{
	return m_owner && m_panel && m_header && m_back_button && m_title && m_content;
}

// Translate a message using the active UI language.
String MenuDialogBase::translate(const char* message_id) const
{
	Language* language = UIManager::language();
	String result = language ? language->translate(message_id) : String(message_id);
	return result;
}

// Return to the previous menu page when Escape is pressed.
void MenuDialogBase::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ESCAPE)
	{
		navigate_back();
	}
}

// Return to the previous menu page from the header action.
void MenuDialogBase::on_back_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	navigate_back();
}
