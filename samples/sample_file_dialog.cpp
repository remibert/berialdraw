#include "samples/samples.hpp"

using namespace berialdraw;

class SampleFileDialog : public Dialog
{
public:
	SampleFileDialog() :
		Dialog(ContentMode::PLAIN),
		m_file_dialog(&m_window)
	{
		Column* content = new Column(m_content);

		Label* description = new Label(content);
		description->text("Open one or more files");
		description->size_policy(SizePolicy::SHRINK_HEIGHT);

		Button* open_button = new Button(content);
		open_button->text("Open files...");
		open_button->bind(this, &SampleFileDialog::on_open_click);

		m_result = new Label(content);
		m_result->text("No files selected.");
		m_result->text_align(Align::ALIGN_LEFT);
		m_result->extend(Extend::EXTEND_NONE);

		m_file_dialog.multiple_selection(true);
		m_window.bind(this, &SampleFileDialog::on_file_dialog_result);
	}

private:
	void on_open_click(Widget* widget, const ClickEvent& event)
	{
		(void)widget;
		(void)event;
		m_file_dialog.show();
	}

	void on_file_dialog_result(Widget* widget, const FileDialogEvent& event)
	{
		(void)widget;
		String text;
		if (event.accepted())
		{
			const Vector<String>& paths = event.paths();
			if (paths.empty())
			{
				text = "No files selected.";
			}
			else
			{
				for (uint32_t index = 0; index < paths.size(); index++)
				{
					if (index > 0)
					{
						text += "\n";
					}
					text += paths[(int32_t)index];
				}
			}
		}
		else
		{
			text = "Selection cancelled.";
		}
		m_result->text(text);
	}

	Label* m_result = nullptr;
	FileDialog m_file_dialog;
};

// Open the minimal FileDialog sample.
void sample_file_dialog(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleFileDialog sample;
	sample.title("File dialog sample");
	sample.add_back_button("Back");
	sample.exec();
}
