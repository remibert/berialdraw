#include "samples/samples.hpp"

using namespace berialdraw;

// Create the sample page using the shared menu-style ScreenBase shell.
SampleScreenPage::SampleScreenPage(Window* owner, SampleScreen* host) :
	ScreenBase(owner, StyleNames::TYPE_MENU_DIALOG, "menu_dialog_title"),
	m_host(host)
{
}

// Close the sample loop only when the root sample screen is dismissed.
void SampleScreenPage::navigate_back()
{
	ScreenBase::navigate_back();
	if (m_host)
	{
		m_host->on_screen_back();
	}
}

// Preserve the existing sample content API while building it in a navigated screen.
SampleScreen::SampleScreen(ContentMode content_mode) :
	m_navigator(&m_owner_window),
	m_screen(&m_owner_window, this),
	m_window(m_screen)
{
	m_main_layout = m_screen.content();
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

// Return to the caller's menu loop when the root sample screen was popped.
void SampleScreen::on_screen_back()
{
	if (m_navigator.depth() == 0)
	{
		m_selected = "<quit>";
		UIManager::desktop()->quit();
	}
}

// Notify derived samples after the page is pushed and before dispatch begins.
void SampleScreen::on_screen_shown()
{
}

// Return the next color from the active palette.
uint32_t SampleScreen::next_backcolor()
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
void SampleScreen::title(const String& title)
{
	m_screen.title(title);
}

// Set the label of the shared screen's Back action.
void SampleScreen::add_back_button(const String& text)
{
	m_screen.back_text(text);
}

// Run the sample loop with this screen pushed onto its Navigator.
const String& SampleScreen::exec()
{
	m_selected = "";
	if (m_navigator.push(&m_screen))
	{
		on_screen_shown();
		UIManager::desktop()->mainloop();
	}
	return m_selected;
}