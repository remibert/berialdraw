#include "berialdraw_imp.hpp"

using namespace berialdraw;

namespace
{
	// Set an optional action's text and participation in the shared footer layout.
	static void set_dialog_action_button(Button* button, bool visible, const String& text)
	{
		if (button)
		{
			if (visible)
			{
				button->text(text);
				button->collapsed(false);
			}
			else
			{
				button->text("");
				button->collapsed(true);
			}
		}
	}

}

// Create the shared dialog shell and load its concrete content layout.
DialogBase::DialogBase(Window* owner, const char* style_name, const char* title_id) :
	Window(),
	m_owner(owner)
{
	m_classname = "dialog";
	UIManager::styles()->apply(this, (CommonStyle*)this);
	UIManager::styles()->apply(this, (WidgetStyle*)this);
	UIManager::styles()->apply_widget_layout(this);

	m_panel = dynamic_cast<Pane*>(search(PANEL_ID));
	m_title_bar = dynamic_cast<Pane*>(search(TITLE_BAR_ID));
	m_title = dynamic_cast<Label*>(search(TITLE_ID));
	m_content = dynamic_cast<Column*>(search(CONTENT_ID));
	m_footer = dynamic_cast<Row*>(search(FOOTER_ID));
	m_cancel_button = dynamic_cast<Button*>(search(CANCEL_BUTTON_ID));
	m_accept_button = dynamic_cast<Button*>(search(ACCEPT_BUTTON_ID));
	m_retry_button = dynamic_cast<Button*>(search(RETRY_BUTTON_ID));
	m_other_button = dynamic_cast<Button*>(search(OTHER_BUTTON_ID));
	color(Color::TRANSPARENT);
	m_enabled_shadow_color = shadow_color();
	m_enabled_shadow_thickness = shadow_thickness();

	m_classname = style_name;
	if (m_content)
	{
		UIManager::styles()->apply_widget_layout(this, m_content, "dialog_content");
	}
	if (m_title)
	{
		m_title->text(translate(title_id));
	}
	if (m_cancel_button)
	{
		m_cancel_button->text(translate("dialog_cancel"));
		m_cancel_button->bind(this, &DialogBase::on_cancel_click);
	}
	if (m_accept_button)
	{
		m_accept_button->text(translate("dialog_ok"));
		m_accept_button->bind(this, &DialogBase::on_accept_click);
	}
	if (m_retry_button)
	{
		m_retry_label = translate("dialog_retry");
		set_dialog_action_button(m_retry_button, false, m_retry_label);
		m_retry_button->bind(this, &DialogBase::on_retry_click);
	}
	if (m_other_button)
	{
		m_other_label = translate("dialog_other");
		set_dialog_action_button(m_other_button, false, m_other_label);
		m_other_button->bind(this, &DialogBase::on_other_click);
	}

	bind(this, &DialogBase::on_key);
	position(0, 0);
	size(0, 0);
	Window::back();
}

// Destroy the shared dialog shell.
DialogBase::~DialogBase()
{
}

// Open the dialog and place it above its owner.
bool DialogBase::show()
{
	bool result = false;
	if (m_owner && common_shell_ready())
	{
		m_accepted = false;
		m_visible = true;
		Window::front();
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		focus_to(m_accept_button);
		result = true;
	}
	return result;
}

// Hide the dialog and restore its owner to the front.
void DialogBase::close()
{
	if (m_visible)
	{
		m_visible = false;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		Window::back();
		if (m_owner)
		{
			m_owner->front();
		}
	}
}

// Accept the dialog and close its current session.
void DialogBase::accept()
{
	if (m_visible)
	{
		m_accepted = true;
		close();
	}
}

// Cancel the dialog and close its current session.
void DialogBase::cancel()
{
	if (m_visible)
	{
		m_accepted = false;
		close();
	}
}

// Default retry action intentionally leaves the dialog open.
void DialogBase::retry()
{
}

// Accept the dialog through its optional secondary action by default.
void DialogBase::other()
{
	accept();
}

// Set the title text.
void DialogBase::title(const String& text)
{
	if (m_title)
	{
		m_title->text(text);
	}
}

// Return the current title text.
const String& DialogBase::title() const
{
	return m_title ? m_title->text() : String::empty;
}

// Show or hide the shared title bar and relayout the panel.
void DialogBase::title_visible(bool visible)
{
	if (m_title_bar && m_title_bar->collapsed() != !visible)
	{
		m_title_bar->collapsed(!visible);
		UIManager::invalidator()->dirty(m_panel, Invalidator::GEOMETRY);
	}
}

// Return whether the title bar is visible.
bool DialogBase::title_visible() const
{
	return m_title_bar && !m_title_bar->collapsed();
}

// Enable or disable modal input blocking outside the dialog panel.
void DialogBase::modal(bool enabled)
{
	if (m_modal != enabled)
	{
		m_modal = enabled;
	}
}

// Use a screen-sized panel or the configured compact panel size.
void DialogBase::full_screen(bool enabled)
{
	if (m_full_screen != enabled)
	{
		m_full_screen = enabled;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	}
}

// Enable or disable the themed window shadow.
void DialogBase::shadow(bool enabled)
{
	if (m_shadow_enabled != enabled)
	{
		m_shadow_enabled = enabled;
		shadow_color(enabled ? m_enabled_shadow_color : 0);
		shadow_thickness(enabled ? m_enabled_shadow_thickness : 0);
	}
}

// Set the compact panel size.
void DialogBase::panel_size(const Size& size)
{
	m_panel_size = size;
	m_panel_size_explicit = true;
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
}

// Set the Cancel button text.
void DialogBase::cancel_text(const String& text)
{
	if (m_cancel_button)
	{
		m_cancel_button->text(text);
	}
}

// Set the primary action button text.
void DialogBase::accept_text(const String& text)
{
	if (m_accept_button)
	{
		m_accept_button->text(text);
	}
}

// Set the Retry button text.
void DialogBase::retry_text(const String& text)
{
	m_retry_label = text;
	if (retry_visible())
	{
		m_retry_button->text(m_retry_label);
	}
}

// Set the optional secondary action text.
void DialogBase::other_text(const String& text)
{
	m_other_label = text;
	if (other_visible())
	{
		m_other_button->text(m_other_label);
	}
}

// Show or hide the optional Retry button and relayout the footer.
void DialogBase::retry_visible(bool visible)
{
	if (m_retry_button && m_retry_button->collapsed() == visible)
	{
		set_dialog_action_button(m_retry_button, visible, m_retry_label);
		UIManager::invalidator()->dirty(m_footer, Invalidator::GEOMETRY);
	}
}

// Return whether the optional Retry button is visible.
bool DialogBase::retry_visible() const
{
	return m_retry_button && !m_retry_button->collapsed();
}

// Show or hide the optional secondary action and relayout the footer.
void DialogBase::other_visible(bool visible)
{
	if (m_other_button && m_other_button->collapsed() == visible)
	{
		set_dialog_action_button(m_other_button, visible, m_other_label);
		UIManager::invalidator()->dirty(m_footer, Invalidator::GEOMETRY);
	}
}

// Return whether the optional secondary action is visible.
bool DialogBase::other_visible() const
{
	return m_other_button && !m_other_button->collapsed();
}

// Serialize the transient window representation.
void DialogBase::serialize(JsonIterator& it)
{
	Window::serialize(it);
}

// Restore the transient window representation.
void DialogBase::unserialize(JsonIterator& it)
{
	Window::unserialize(it);
}

// Place the backdrop and center the dialog panel within the screen.
void DialogBase::place()
{
	Size available = UIManager::renderer()->size();
	if (m_visible)
	{
		Size panel;
		if (m_full_screen)
		{
			panel = available;
		}
		else
		{
			if (m_panel_size_explicit)
			{
				panel = m_panel_size;
			}
			else if (m_panel)
			{
				m_panel->size(Size());
				Widget* panel_widget = m_panel;
				panel = panel_widget->marged_size();
			}
			else
			{
				panel = Size(280, 160);
			}

			Dim maximum_width = available.width_q6() > (32u << 6) ?
				available.width_q6() - (32u << 6) : available.width_q6();
			Dim maximum_height = available.height_q6() > (32u << 6) ?
				available.height_q6() - (32u << 6) : available.height_q6();
			if (maximum_width > (720u << 6))
			{
				maximum_width = 720u << 6;
			}
			if (maximum_height > (600u << 6))
			{
				maximum_height = 600u << 6;
			}
			Dim minimum_width = maximum_width < (280u << 6) ? maximum_width : (280u << 6);
			if (panel.width_q6() < minimum_width)
			{
				panel.width_q6(minimum_width);
			}
			if (panel.width_q6() > maximum_width)
			{
				panel.width_q6(maximum_width);
			}
			if (panel.height_q6() > maximum_height)
			{
				panel.height_q6(maximum_height);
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

// Capture pointer input outside a modal dialog without painting over windows behind it.
Widget* DialogBase::hovered(const Region& parent_region, const Point& position)
{
	Widget* result = Window::hovered(parent_region, position);
	if (!result && m_visible && m_modal && parent_region.is_inside(position) == Overlap::OUT)
	{
		result = this;
	}
	return result;
}

// Check the shell controls loaded from dialog.sty.
bool DialogBase::common_shell_ready() const
{
	return m_panel && m_title_bar && m_title && m_content && m_footer &&
		m_cancel_button && m_accept_button;
}

// Translate a message using the active UI language.
String DialogBase::translate(const char* message_id) const
{
	Language* language = UIManager::language();
	String result = language ? language->translate(message_id) : String(message_id);
	return result;
}

// Close the dialog when Escape is pressed.
void DialogBase::on_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ESCAPE)
	{
		cancel();
	}
}

// Cancel the dialog from its shared footer button.
void DialogBase::on_cancel_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	cancel();
}

// Accept the dialog from its shared footer button.
void DialogBase::on_accept_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	accept();
}

// Run the optional retry action without closing the dialog.
void DialogBase::on_retry_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	retry();
}

// Run the optional secondary action.
void DialogBase::on_other_click(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	other();
}