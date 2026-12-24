#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a text input dialog and bind its prompt and editor.
TextInputDialog::TextInputDialog(Window* owner) :
	DialogBase(owner, "text_input_dialog", "text_input_dialog_title")
{
	m_prompt = dynamic_cast<Label*>(search(PROMPT_ID));
	m_edit = dynamic_cast<Edit*>(search(INPUT_ID));
	if (m_edit)
	{
		m_edit->bind(this, &TextInputDialog::on_input_key);
	}
}

// Open the dialog and focus the editor.
bool TextInputDialog::show()
{
	bool result = DialogBase::show();
	if (result && m_edit)
	{
		focus_to(m_edit);
	}
	return result;
}

// Set the input prompt.
void TextInputDialog::prompt(const String& text)
{
	if (m_prompt)
	{
		m_prompt->text(text);
	}
}

// Return the input prompt.
const String& TextInputDialog::prompt() const
{
	static const String empty;
	return m_prompt ? m_prompt->text() : empty;
}

// Set the editor text.
void TextInputDialog::text(const String& text)
{
	if (m_edit)
	{
		m_edit->text(text);
	}
}

// Return the editor text.
const String& TextInputDialog::text() const
{
	static const String empty;
	return m_edit ? m_edit->input() : empty;
}

// Set the editor's maximum length.
void TextInputDialog::max_length(uint32_t length)
{
	if (m_edit)
	{
		m_edit->max_length(length);
	}
}

// Accept the editor text and publish it to the owner.
void TextInputDialog::accept()
{
	if (m_visible && m_edit && m_edit->input().size() > 0)
	{
		publish_result(true);
		DialogBase::accept();
	}
}

// Cancel the input and publish a cancelled result.
void TextInputDialog::cancel()
{
	if (m_visible)
	{
		publish_result(false);
		DialogBase::cancel();
	}
}

// Send the current text and completion state to the requesting window.
void TextInputDialog::publish_result(bool accepted)
{
	if (m_owner)
	{
		String value = accepted && m_edit ? m_edit->input() : String();
		UIManager::notifier()->push_event(new TextInputDialogEvent(accepted, value, m_owner));
	}
}

// Accept the input when Enter is pressed in the editor.
void TextInputDialog::on_input_key(Widget* widget, const KeyEvent& event)
{
	(void)widget;
	if (event.state() == KeyEvent::KEY_DOWN && event.key() == (wchar_t)ReservedKey::KEY_ENTER)
	{
		accept();
	}
}