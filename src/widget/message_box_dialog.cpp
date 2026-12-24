#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a message box and bind the message-specific text widgets.
MessageBoxDialog::MessageBoxDialog(Window* owner) :
	DialogBase(owner, "message_box", "message_box_title")
{
	m_message = dynamic_cast<Label*>(search(MESSAGE_ID));
	m_details = dynamic_cast<Label*>(search(DETAILS_ID));
	accept_text(translate("dialog_ok"));
	cancel_text(translate("dialog_cancel"));
}

// Set the main message.
void MessageBoxDialog::message(const String& text)
{
	if (m_message)
	{
		m_message->text(text);
	}
}

// Return the main message.
const String& MessageBoxDialog::message() const
{
	static const String empty;
	return m_message ? m_message->text() : empty;
}

// Set the optional explanation.
void MessageBoxDialog::details(const String& text)
{
	if (m_details)
	{
		m_details->text(text);
		m_details->collapsed(text.size() == 0);
		UIManager::invalidator()->dirty(m_content, Invalidator::GEOMETRY);
	}
}

// Return the optional explanation.
const String& MessageBoxDialog::details() const
{
	static const String empty;
	return m_details ? m_details->text() : empty;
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