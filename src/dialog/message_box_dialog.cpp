#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a message box and bind the message-specific text widgets.
MessageBoxDialog::MessageBoxDialog(Window* owner) :
	DialogBase(owner, StyleNames::TYPE_MESSAGE_BOX_DIALOG, "message_box_title")
{
	m_message = dynamic_cast<Label*>(search(MESSAGE_ID));
	m_details = dynamic_cast<Label*>(search(DETAILS_ID));
	m_icon = dynamic_cast<Picture*>(search(ICON_ID));
	if (m_message)
	{
		m_message_text = m_message->text();
		m_message->bind(this, &MessageBoxDialog::on_message_touch);
	}
	if (m_details)
	{
		m_details_text = m_details->text();
		m_details->bind(this, &MessageBoxDialog::on_message_touch);
	}
	accept_text(translate("dialog_ok"));
	cancel_text(translate("dialog_cancel"));
}

// Close the context popup and unregister callbacks before its widgets are destroyed.
MessageBoxDialog::~MessageBoxDialog()
{
	if (m_context_menu)
	{
		m_context_menu->close();
	}
	if (m_context_menu_list && UIManager::notifier())
	{
		for (int index = 0; index < (int)m_context_menu_list->count(); index++)
		{
			UIManager::notifier()->remove(m_context_menu_list->at(index));
		}
	}
}

// Set the main message.
void MessageBoxDialog::message(const String& text)
{
	if (m_message)
	{
		m_message_text = text;
		update_wrapped_text();
	}
}

// Return the main message.
const String& MessageBoxDialog::message() const
{
	return m_message ? m_message_text : String::empty;
}

// Set the optional explanation.
void MessageBoxDialog::details(const String& text)
{
	if (m_details)
	{
		m_details_text = text;
		m_details->collapsed(m_details_text.size() == 0);
		update_wrapped_text();
		UIManager::invalidator()->dirty(m_content, Invalidator::GEOMETRY);
	}
}

// Return the optional explanation.
const String& MessageBoxDialog::details() const
{
	return m_details ? m_details_text : String::empty;
}

// Set the optional status icon.
void MessageBoxDialog::icon(MessageBoxIcon value)
{
	const char* filename = nullptr;
	switch (value)
	{
	case MessageBoxIcon::ERROR:
		filename = "$(ui.icons)/error.icn";
		break;
	case MessageBoxIcon::WARNING:
		filename = "$(ui.icons)/warning.icn";
		break;
	case MessageBoxIcon::HELP:
		filename = "$(ui.icons)/help.icn";
		break;
	case MessageBoxIcon::INFO:
		filename = "$(ui.icons)/info.icn";
		break;
	case MessageBoxIcon::NONE:
	default:
		value = MessageBoxIcon::NONE;
		break;
	}
	m_icon_type = value;
	if (m_icon)
	{
		m_icon->filename(filename ? UIManager::settings()->resolve(filename) : String::empty);
		m_icon->collapsed(filename == nullptr);
	}
	update_wrapped_text();
	UIManager::invalidator()->dirty(m_content, Invalidator::GEOMETRY);
}

// Return the selected status icon.
MessageBoxIcon MessageBoxDialog::icon() const
{
	return m_icon_type;
}

// Rewrap message text after the shared dialog panel is resized.
void MessageBoxDialog::on_panel_size_changed()
{
	update_wrapped_text();
}

// Recalculate wrapping whenever the display width or text changes.
bool MessageBoxDialog::show()
{
	update_wrapped_text();
	return DialogBase::show();
}

// Accept the message box and publish its result.
void MessageBoxDialog::accept()
{
	publish_result(MessageBoxResult::ACCEPTED);
	DialogBase::accept();
}

// Cancel the message box and publish its result.
void MessageBoxDialog::cancel()
{
	publish_result(MessageBoxResult::CANCELLED);
	DialogBase::cancel();
}

// Publish a retry response without dismissing the message box.
void MessageBoxDialog::retry()
{
	if (m_visible)
	{
		publish_result(MessageBoxResult::RETRY);
	}
}

// Publish the optional secondary response and close the message box.
void MessageBoxDialog::other()
{
	if (m_visible)
	{
		publish_result(MessageBoxResult::OTHER);
		DialogBase::accept();
	}
}

// Send the selected response to the requesting window.
void MessageBoxDialog::publish_result(MessageBoxResult result)
{
	if (m_visible && m_owner)
	{
		UIManager::notifier()->push_event(new MessageBoxDialogEvent(result, m_owner));
	}
}

// Open the Copy All popup when either message text area receives a context click.
void MessageBoxDialog::on_message_touch(Widget* widget, const TouchEvent& event)
{
	if ((widget == m_message || widget == m_details) &&
		event.state() == TouchEvent::TOUCH_CONTEXT_MENU)
	{
		show_context_menu(event.position());
	}
}

// Create or reuse the one-action context popup and position it at the pointer.
bool MessageBoxDialog::show_context_menu(const Point& position)
{
	bool result = false;
	if (m_message && (m_message_text.size() > 0 || m_details_text.size() > 0))
	{
		if (m_context_menu && m_context_menu->is_open())
		{
			m_context_menu->close();
		}
		if (m_context_menu == nullptr)
		{
			m_context_menu = new Popup(this);
			m_context_menu_list = new List(m_context_menu);
			m_context_menu_list->extend(Extend::EXTEND_ALL);
			m_context_menu_list->margin(0);
			m_context_menu_list->thickness(0);
			m_context_menu_list->selection_mode(ListSelectionMode::LIST_NO_SELECTION);
		}
		m_context_menu_list->clear();
		ListItem* copy_all = m_context_menu_list->append(translate("edit_copy_all"));
		copy_all->bind(this, &MessageBoxDialog::on_context_menu_item_click);
		copy_all->borders((uint16_t)(copy_all->borders() & ~(uint16_t)Borders::BOTTOM_BORDER));
		result = m_context_menu->open_at(position);
	}
	return result;
}

// Copy the complete message and optional details, then dismiss the popup.
void MessageBoxDialog::on_context_menu_item_click(Widget* widget, const ClickEvent& event)
{
	(void)event;
	ListItem* item = dynamic_cast<ListItem*>(widget);
	if (item && m_context_menu_list && item == m_context_menu_list->at(0))
	{
		String text = m_message_text;
		if (m_details_text.size() > 0)
		{
			text += "\n\n";
			text += m_details_text;
		}
		if (UIManager::clipboard())
		{
			UIManager::clipboard()->copy_text(text);
		}
	}
	if (m_context_menu)
	{
		m_context_menu->close();
	}
}

// Wrap the message and details to the current panel width.
void MessageBoxDialog::update_wrapped_text()
{
	if (m_message || m_details)
	{
		Size available = UIManager::renderer()->size();
		Dim panel_width = m_panel_size_explicit && m_panel && m_panel->size().width_q6() > 0 ?
			m_panel->size().width_q6() :
			(available.width_q6() > (32u << 6) ? available.width_q6() - (32u << 6) : available.width_q6());
		if (panel_width > (720u << 6))
		{
			panel_width = 720u << 6;
		}
		Dim content_width = panel_width > (80u << 6) ? panel_width - (80u << 6) : panel_width;
		if (m_icon_type != MessageBoxIcon::NONE && m_icon)
		{
			Dim icon_space = m_icon->size().width_q6() + m_icon->margin().right_q6();
			content_width = content_width > icon_space ? content_width - icon_space : (1u << 6);
		}
		if (m_message)
		{
			FontPtr font = UIManager::fonts()->select(m_message->font_familly(), m_message->font_size());
			set_wrapped_text(m_message, m_message_text, content_width, font.get());
		}
		if (m_details)
		{
			FontPtr font = UIManager::fonts()->select(m_details->font_familly(), m_details->font_size());
			set_wrapped_text(m_details, m_details_text, content_width, font.get());
			m_details->collapsed(m_details_text.size() == 0);
		}
	}
}

// Wrap text when a font is available, otherwise preserve the original string.
void MessageBoxDialog::set_wrapped_text(Label* label, const String& text, Dim width, Font* font)
{
	if (label)
	{
		if (font)
		{
			label->text(TextBox::wrap(*font, text, width));
		}
		else
		{
			label->text(text);
		}
	}
}