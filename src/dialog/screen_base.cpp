#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create the standard screen shell used by the samples and simple pages.
ScreenBase::ScreenBase(Window* owner) :
	ScreenBase(owner, StyleNames::TYPE_MENU_DIALOG, "menu_dialog_title")
{
}

// Create the full-screen page shell and load its concrete content layout.
ScreenBase::ScreenBase(Window* owner, const char* content_classname, const char* title_id) :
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

	m_classname = content_classname;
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
		m_back_button->bind(this, &ScreenBase::on_back_click);
	}

	bind(this, &ScreenBase::on_key);
	full_screen(true);
	position(0, 0);
	size(0, 0);
}

// Destroy the shared screen shell.
ScreenBase::~ScreenBase()
{
	if (m_navigator)
	{
		m_navigator->remove(this);
	}
}

// Show the screen when its owner and shared shell are available.
bool ScreenBase::show()
{
	bool result = false;
	if (screen_shell_ready())
	{
		result = OverlayBase::show();
	}
	return result;
}

// Return to the previous screen, or close the screen at the root.
void ScreenBase::navigate_back()
{
	if (m_navigator)
	{
		m_navigator->pop_current();
	}
	else
	{
		close();
	}
}

// Pop this screen when it is managed by a navigator; otherwise close the overlay.
void ScreenBase::close()
{
	if (m_navigator)
	{
		m_navigator->remove(this);
	}
	else
	{
		OverlayBase::close();
	}
}

// Set the screen title.
void ScreenBase::title(const String& text)
{
	if (m_title)
	{
		m_title->text(text);
	}
}

// Return the current title text.
const String& ScreenBase::title() const
{
	return m_title ? m_title->text() : String::empty;
}

// Set the visible label of the back action.
void ScreenBase::back_text(const String& text)
{
	if (m_back_button)
	{
		m_back_button->text("< %s", text.c_str());
	}
}

// Return the header's back button, if the shell defines one.
Button* ScreenBase::back_button() const
{
	return m_back_button;
}

// Return the screen's content column.
Column* ScreenBase::content() const
{
	return m_content;
}

// Return the window that owns this screen.
Window* ScreenBase::owner_window() const
{
	return m_owner;
}

// Fill the screen with the page panel while visible.
void ScreenBase::place()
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

// Check the controls loaded from the shared screen shell.
bool ScreenBase::screen_shell_ready() const
{
	return m_owner && m_panel && m_header && m_back_button && m_title && m_content;
}

// Translate a message using the active UI language.
String ScreenBase::translate(const char* message_id) const
{
	Language* language = UIManager::language();
	String result = language ? language->translate(message_id) : String(message_id);
	return result;
}

// Return to the previous screen when Escape is pressed.
void ScreenBase::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ESCAPE)
	{
		navigate_back();
	}
}

// Return to the previous screen from the header action.
void ScreenBase::on_back_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	navigate_back();
}
