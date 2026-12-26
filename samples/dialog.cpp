#include "samples/samples.hpp"

using namespace berialdraw;

// Create a reusable helper window for widget samples.
Dialog::Dialog(ContentMode content_mode)
{
	m_main_layout = new Column(&m_window);
	m_header = new Pane(m_main_layout);
	m_header->color(Color::HEADER_COLOR);
	m_header->size_policy(SizePolicy::SHRINK_HEIGHT);

	if (content_mode == ContentMode::SCROLLABLE)
	{
		ScrollView* scroll = new ScrollView(m_main_layout);
		scroll->scroll_direction(SCROLL_VERTICAL);
		m_content = scroll;
		m_content->align(Align::ALIGN_TOP);
	}
	else
	{
		Column* content = new Column(m_main_layout);
		content->size_policy(SizePolicy::ENLARGE_ALL);
		m_content = content;
	}
}

// Stop the sample loop when the Back button is clicked.
void Dialog::on_menu_quit(Widget* widget, const ClickEvent& event)
{
	(void)event;
	Button* button = dynamic_cast<Button*>(widget);
	if (button)
	{
		m_selected = "<quit>";
	}
	UIManager::desktop()->quit();
}

// Return the next color from the active palette.
uint32_t Dialog::next_backcolor()
{
	uint32_t color = UIManager::colors()->color(m_backcolor);
	m_backcolor++;
	if (m_backcolor > Color::LAST_PALETTE_COLOR)
	{
		m_backcolor = Color::FIRST_PALETTE_COLOR;
	}
	return color;
}

// Add a title to the sample header.
void Dialog::title(const String& title)
{
	Label* label = new Label(m_header);
	label->text(title);
	label->text_color(Color::HEADER_TEXT_COLOR);
}

// Add a button that exits the sample loop.
void Dialog::add_back_button(const String& text)
{
	Button* button = new Button(m_header);
	button->text("< %s", text.c_str());
	button->text_color(Color::HEADER_TEXT_COLOR);
	button->text_align(Align::ALIGN_LEFT);
	button->border_color(Color::TRANSPARENT);
	button->color(Color::TRANSPARENT);
	button->thickness(0);
	button->align(Align::ALIGN_LEFT);
	button->extend(Extend::EXTEND_HEIGHT);
	button->bind(this, &Dialog::on_menu_quit);
	button->focusable(false);
}

// Run the sample event loop and return its selected value.
const String& Dialog::exec()
{
	m_selected = "";
	UIManager::desktop()->mainloop();
	return m_selected;
}
