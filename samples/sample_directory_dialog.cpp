#include "samples/samples.hpp"

using namespace berialdraw;

class SampleDirectoryDialog : public Dialog
{
public:
	SampleDirectoryDialog() :
		Dialog(ContentMode::PLAIN),
		m_directory_dialog(&m_window)
	{
		Column* content = new Column(m_content);

		Label* description = new Label(content);
		description->text("Choose a folder or create a new one.");
		description->size_policy(SizePolicy::SHRINK_HEIGHT);

		Button* browse_button = new Button(content);
		browse_button->text("Choose folder...");
		browse_button->bind(this, &SampleDirectoryDialog::on_browse_click);

		m_result = new Label(content);
		m_result->text("No folder selected.");
		m_result->text_align(Align::ALIGN_LEFT);
		m_result->extend(Extend::EXTEND_NONE);

		m_directory_dialog.allow_create_directory(true);
		m_window.bind(this, &SampleDirectoryDialog::on_directory_dialog_result);
	}

private:
	void on_browse_click(Widget* widget, const ClickEvent& event)
	{
		(void)widget;
		(void)event;
		m_directory_dialog.show();
	}

	void on_directory_dialog_result(Widget* widget, const DirectoryDialogEvent& event)
	{
		(void)widget;
		String text;
		if (event.accepted())
		{
			text = event.path();
		}
		else
		{
			text = "Selection cancelled.";
		}
		m_result->text(text);
	}

	Label* m_result = nullptr;
	DirectoryDialog m_directory_dialog;
};

// Open the directory picker sample.
void sample_directory_dialog(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleDirectoryDialog sample;
	sample.title("Directory dialog sample");
	sample.add_back_button("Back");
	sample.exec();
}
