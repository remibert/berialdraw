#include "samples/samples.hpp"

using namespace berialdraw;

class SampleMessageDialog : public SampleScreen
{
public:
	SampleMessageDialog() :
		SampleScreen(ContentMode::PLAIN),
		m_message_box(&m_window)
	{
		Column* content = new Column(m_content);

		Button* show_button = new Button(content);
		show_button->text("Show confirmation...");
		show_button->bind(this, &SampleMessageDialog::on_show_click);
		show_button->extend(Extend::EXTEND_WIDTH);
		show_button->size_policy(SizePolicy::SHRINK_HEIGHT);

		m_result = new Label(content);
		m_result->text("No response yet.");
		m_result->text_align(Align::ALIGN_LEFT);

		Label* spacer = new Label(content);
		spacer->size_policy(SizePolicy::ENLARGE_ALL);

		m_message_box.title("Confirmation");
		m_message_box.icon(MessageBoxIcon::ERROR);
		m_message_box.message("The document could not be saved because the destination folder is read-only. Check the folder permissions and try saving again.");
		m_message_box.details("Error: ACCESS_DENIED. The operating system refused the write request for the selected destination.");
		m_message_box.cancel_text("Cancel");
		m_message_box.other_text("Keep");
		m_message_box.other_visible(true);
		m_message_box.accept_text("Delete");
		m_window.bind(this, &SampleMessageDialog::on_message_result);
	}

private:
	// Open the confirmation message box.
	void on_show_click(Widget* widget, const ClickEvent& event)
	{
		(void)widget;
		(void)event;
		m_message_box.show();
	}

	// Display the response returned by the message box.
	void on_message_result(Widget* widget, const MessageBoxDialogEvent& event)
	{
		(void)widget;
		String result;
		switch (event.result())
		{
		case MessageBoxResult::ACCEPTED:
			result = "Delete selected.";
			break;
		case MessageBoxResult::CANCELLED:
			result = "Cancelled.";
			break;
		case MessageBoxResult::OTHER:
			result = "Kept the document.";
			break;
		case MessageBoxResult::RETRY:
			result = "Retry requested.";
			break;
		}
		m_result->text(result);
	}

	Label* m_result = nullptr;
	MessageBoxDialog m_message_box;
};

// Open the MessageBoxDialog sample page.
void sample_message_dialog(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleMessageDialog sample;
	sample.title("Message dialog sample");
	sample.add_back_button("Back");
	sample.exec();
}