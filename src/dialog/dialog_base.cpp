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
	OverlayBase(owner)
{
	m_classname = StyleNames::TYPE_DIALOG;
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
	m_resize_handle = dynamic_cast<Picture*>(search(RESIZE_HANDLE_ID));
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
		m_title->bind(this, &DialogBase::on_dialog_touch);
	}
	if (m_title_bar)
	{
		m_title_bar->bind(this, &DialogBase::on_dialog_touch);
	}
	if (m_resize_handle)
	{
		m_resize_handle->bind(this, &DialogBase::on_dialog_touch);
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
	bind(this, &DialogBase::on_dialog_touch);
	position(0, 0);
	size(0, 0);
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
		result = OverlayBase::show();
		if (result)
		{
			focus_to(m_accept_button);
		}
	}
	return result;
}

// Hide the dialog and restore its owner to the front.
void DialogBase::close()
{
	if (m_interaction_widget)
	{
		UIManager::notifier()->release_touch(m_interaction_widget);
		m_interaction_widget = nullptr;
		m_interaction = Interaction::NONE;
	}
	OverlayBase::close();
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
	OverlayBase::modal(enabled);
}

// Use a screen-sized panel or the configured compact panel size.
void DialogBase::full_screen(bool enabled)
{
	OverlayBase::full_screen(enabled);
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

// Set the maximum panel size, still constrained by the available screen area.
void DialogBase::panel_max_size(const Size& size)
{
	m_panel_max_size = size;
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
}

// Enable or disable title-bar dragging.
void DialogBase::movable(bool enabled)
{
	m_movable = enabled;
}

// Enable or disable resizing and update the shared resize affordance.
void DialogBase::resizable(bool enabled)
{
	m_resizable = enabled;
	if (m_resize_handle)
	{
		m_resize_handle->collapsed(!enabled || m_full_screen);
	}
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

// Place the backdrop and constrain the dialog panel to the screen.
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
			if (maximum_width > m_panel_max_size.width_q6())
			{
				maximum_width = m_panel_max_size.width_q6();
			}
			if (maximum_height > m_panel_max_size.height_q6())
			{
				maximum_height = m_panel_max_size.height_q6();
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
			Dim minimum_height = maximum_height < (160u << 6) ? maximum_height : (160u << 6);
			if (m_interaction == Interaction::RESIZE && panel.height_q6() < minimum_height)
			{
				panel.height_q6(minimum_height);
			}

			Coord maximum_x = available.width_q6() > panel.width_q6() ?
				(Coord)(available.width_q6() - panel.width_q6()) : 0;
			Coord maximum_y = available.height_q6() > panel.height_q6() ?
				(Coord)(available.height_q6() - panel.height_q6()) : 0;
			if (!m_panel_position_user_set)
			{
				m_panel_position.set_q6(maximum_x / 2, maximum_y / 2);
			}
			if (m_panel_position.x_q6() < 0)
			{
				m_panel_position.x_q6(0);
			}
			if (m_panel_position.y_q6() < 0)
			{
				m_panel_position.y_q6(0);
			}
			if (m_panel_position.x_q6() > maximum_x)
			{
				m_panel_position.x_q6(maximum_x);
			}
			if (m_panel_position.y_q6() > maximum_y)
			{
				m_panel_position.y_q6(maximum_y);
			}
		}
		size(panel);
		if (m_full_screen)
		{
			position_q6(0, 0);
		}
		else
		{
			position_q6(m_panel_position.x_q6(), m_panel_position.y_q6());
		}
		if (m_panel)
		{
			m_panel->size(panel);
			m_panel->position(0, 0);
		}
		if (m_resize_handle)
		{
			Size handle_size = m_resize_handle->size();
			Coord handle_x = panel.width_q6() > handle_size.width_q6() ?
				(Coord)(panel.width_q6() - handle_size.width_q6()) : 0;
			Coord handle_y = panel.height_q6() > handle_size.height_q6() ?
				(Coord)(panel.height_q6() - handle_size.height_q6()) : 0;
			m_resize_handle->position_q6(handle_x, handle_y);
			m_resize_handle->collapsed(m_full_screen || !m_resizable);
		}
		if (m_last_placed_panel_size.width_q6() != panel.width_q6() ||
			m_last_placed_panel_size.height_q6() != panel.height_q6())
		{
			m_last_placed_panel_size = panel;
			on_panel_size_changed();
		}
	}
	else
	{
		size(0, 0);
		position(0, 0);
	}
	Window::place();
}

// Base dialogs need no extra work when their panel size changes.
void DialogBase::on_panel_size_changed()
{
}

// Give the resize affordance hit-test priority over the panel's full-size content tree.
Widget* DialogBase::hovered(const Region& parent_region, const Point& touch_position)
{
	Widget* result = nullptr;
	if (m_resize_handle && !m_resize_handle->collapsed())
	{
		Region handle_region(parent_region);
		handle_region.intersect(m_resize_handle->foreclip());
		if (handle_region.is_inside(touch_position) != Overlap::OUT)
		{
			result = m_resize_handle;
		}
	}
	if (!result)
	{
		result = OverlayBase::hovered(parent_region, touch_position);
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

// Move the dialog from its title bar or resize it from the lower-right handle.
void DialogBase::on_dialog_touch(Widget* widget, const TouchEvent& event)
{
	if (event.state() == TouchEvent::TOUCH_DOWN && !m_full_screen)
	{
		if (widget == m_resize_handle && m_resizable)
		{
			m_interaction = Interaction::RESIZE;
			m_interaction_start_size = m_last_placed_panel_size;
		}
		else if ((widget == m_title || widget == m_title_bar) && m_movable)
		{
			m_interaction = Interaction::MOVE;
			m_interaction_start_position = m_panel_position;
		}
		if (m_interaction != Interaction::NONE)
		{
			m_interaction_widget = this;
			m_interaction_start = event.position();
			UIManager::notifier()->capture_touch(this);
		}
	}
	else if ((event.state() == TouchEvent::TOUCH_MOVE || event.state() == TouchEvent::TOUCH_UP) &&
		m_interaction_widget == widget)
	{
		Coord delta_x = event.position().x_q6() - m_interaction_start.x_q6();
		Coord delta_y = event.position().y_q6() - m_interaction_start.y_q6();
		if (m_interaction == Interaction::MOVE)
		{
			m_panel_position.set_q6(m_interaction_start_position.x_q6() + delta_x,
				m_interaction_start_position.y_q6() + delta_y);
			m_panel_position_user_set = true;
			UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		}
		else if (m_interaction == Interaction::RESIZE)
		{
			Size available = UIManager::renderer()->size();
			Dim maximum_width = available.width_q6() > (32u << 6) ?
				available.width_q6() - (32u << 6) : available.width_q6();
			Dim maximum_height = available.height_q6() > (32u << 6) ?
				available.height_q6() - (32u << 6) : available.height_q6();
			if (maximum_width > m_panel_max_size.width_q6())
			{
				maximum_width = m_panel_max_size.width_q6();
			}
			if (maximum_height > m_panel_max_size.height_q6())
			{
				maximum_height = m_panel_max_size.height_q6();
			}
			Dim minimum_width = maximum_width < (280u << 6) ? maximum_width : (280u << 6);
			Dim minimum_height = maximum_height < (160u << 6) ? maximum_height : (160u << 6);
			int64_t requested_width = (int64_t)m_interaction_start_size.width_q6() + delta_x;
			int64_t requested_height = (int64_t)m_interaction_start_size.height_q6() + delta_y;
			if (requested_width < minimum_width)
			{
				requested_width = minimum_width;
			}
			if (requested_height < minimum_height)
			{
				requested_height = minimum_height;
			}
			if (requested_width > maximum_width)
			{
				requested_width = maximum_width;
			}
			if (requested_height > maximum_height)
			{
				requested_height = maximum_height;
			}
			m_panel_size = Size();
			m_panel_size.width_q6((Dim)requested_width);
			m_panel_size.height_q6((Dim)requested_height);
			m_panel_size_explicit = true;
			m_panel_position_user_set = true;
			UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		}
		if (event.state() == TouchEvent::TOUCH_UP)
		{
			UIManager::notifier()->release_touch(widget);
			m_interaction_widget = nullptr;
			m_interaction = Interaction::NONE;
		}
	}
}