#include "samples/samples.hpp"

using namespace berialdraw;

class SampleEntryDialog : public SampleScreen
{
public:
	SampleEntryDialog() :
		SampleScreen(ContentMode::PLAIN),
		m_entry_dialog(&m_window)
	{
		Column* content = new Column(m_content);

		Button* show_button = new Button(content);
		show_button->text("Enter a name...");
		show_button->bind(this, &SampleEntryDialog::on_show_click);
		show_button->extend(Extend::EXTEND_WIDTH);
		show_button->size_policy(SizePolicy::SHRINK_HEIGHT);

		m_result = new Label(content);
		m_result->text("No value entered.");
		m_result->text_align(Align::ALIGN_LEFT);

		Label* spacer = new Label(content);
		spacer->size_policy(SizePolicy::ENLARGE_ALL);

		m_entry_dialog.title("Entry");
		m_entry_dialog.prompt("Enter your name:");
		m_entry_dialog.max_length(80);
		m_window.bind(this, &SampleEntryDialog::on_entry_result);
	}

private:
	// Open the text-entry dialog.
	void on_show_click(Widget* widget, const ClickEvent& event)
	{
		(void)widget;
		(void)event;
		m_entry_dialog.text("");
		m_entry_dialog.show();
	}

	// Display the entered text or cancellation state.
	void on_entry_result(Widget* widget, const TextInputDialogEvent& event)
	{
		(void)widget;
		String result;
		if (event.accepted())
		{
			result = "Entered: ";
			result += event.text();
		}
		else
		{
			result = "Input cancelled.";
		}
		m_result->text(result);
	}

	Label* m_result = nullptr;
	TextInputDialog m_entry_dialog;
};

// Open the TextInputDialog sample page.
void sample_entry_dialog(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleEntryDialog sample;
	sample.title("Entry dialog sample");
	sample.add_back_button("Back");
	sample.exec();
}