#include "samples/samples.hpp"

using namespace berialdraw;

class SampleSpacer : public SampleScreen
{
public:
	SampleSpacer() :
		SampleScreen(SampleScreen::ContentMode::PLAIN)
	{
		Column * content = dynamic_cast<Column*>(m_content);

		Label * horizontal_title = new Label(content);
		horizontal_title->text("Horizontal");

		Row * toolbar = new Row(content);
		Button * back = new Button(toolbar);
		back->text("Cancel");
		new Spacer(toolbar, SpacerDirection::HORIZONTAL);
		Button * apply = new Button(toolbar);
		apply->text("Apply");

		Label * vertical_title = new Label(content);
		vertical_title->text("Vertical");

		Row * upper_row = new Row(content);
		Button * first = new Button(upper_row);
		first->text("Top action");

		new Spacer(content, SpacerDirection::VERTICAL);

		Row * lower_row = new Row(content);
		Button * last = new Button(lower_row);
		last->text("Bottom action");
	}
};

/** Sample function to demonstrate horizontal and vertical spacers. */
void sample_spacer(Widget * widget, const ClickEvent & event)
{
	(void)widget;
	(void)event;
	SampleSpacer sample;
	sample.title("Spacer");
	sample.add_back_button("Back");
	sample.exec();
}
