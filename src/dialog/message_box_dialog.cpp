#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a message box and bind the message-specific text widgets.
MessageBoxDialog::MessageBoxDialog(Window* owner) :
	DialogBase(owner, StyleNames::TYPE_MESSAGE_BOX_DIALOG, "message_box_title")
{
	m_message = dynamic_cast<Label*>(search(MESSAGE_ID));
	m_details = dynamic_cast<Label*>(search(DETAILS_ID));
	if (m_message)
	{
		m_message_text = m_message->text();
	}
	if (m_details)
	{
		m_details_text = m_details->text();
	}
	accept_text(translate("dialog_ok"));
	cancel_text(translate("dialog_cancel"));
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

// Apply a screen-constrained width to the message and details before panel sizing.
void MessageBoxDialog::update_wrapped_text()
{
	if (m_message || m_details)
	{
		Size available = UIManager::renderer()->size();
		Dim panel_width = available.width_q6() > (32u << 6) ?
			available.width_q6() - (32u << 6) : available.width_q6();
		if (panel_width > (720u << 6))
		{
			panel_width = 720u << 6;
		}
		Dim content_width = panel_width > (80u << 6) ? panel_width - (80u << 6) : panel_width;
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