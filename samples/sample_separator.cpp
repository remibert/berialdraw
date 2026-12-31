#include "samples/samples.hpp"

using namespace berialdraw;

class SampleSeparator : public SampleScreen
{
public:
	SampleSeparator() :
		SampleScreen(SampleScreen::ContentMode::PLAIN)
	{
		Column * content = dynamic_cast<Column*>(m_content);

		Row * first_row = new Row(content);
		Button * first_left = new Button(first_row);
		first_left->text("A");
		Separator * first_separator = new Separator(first_row, SeparatorDirection::VERTICAL);
		first_separator->thickness(2);
		first_separator->border_color(Color::RED);
		Button * first_right = new Button(first_row);
		first_right->text("B");

		Separator * horizontal_separator = new Separator(content, SeparatorDirection::HORIZONTAL);
		horizontal_separator->thickness(4);
		horizontal_separator->border_color(Color::BLUE);

		Row * second_row = new Row(content);
		Button * second_left = new Button(second_row);
		second_left->text("C");
		Separator * second_separator = new Separator(second_row, SeparatorDirection::VERTICAL);
		second_separator->thickness(6);
		second_separator->border_color(Color::GREEN);
		Button * second_right = new Button(second_row);
		second_right->text("D");
	}
};

/** Sample function to demonstrate horizontal and vertical separators. */
void sample_separator(Widget * widget, const ClickEvent & event)
{
	(void)widget;
	(void)event;
	SampleSeparator sample;
	sample.title("Separator");
	sample.add_back_button("Back");
	sample.exec();
}
