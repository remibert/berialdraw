#pragma once
namespace berialdraw
{
	class SampleScreen;

	/** ScreenBase adapter that returns from the sample loop after the root page closes. */
	class SampleScreenPage : public ScreenBase
	{
	public:
		SampleScreenPage(Window* owner, SampleScreen* host);
		void navigate_back() override;

	private:
		SampleScreen* m_host = nullptr;
	};

	/** Sample host that runs a ScreenBase page through a Navigator. */
	class SampleScreen
	{
	public:
		enum class ContentMode
		{
			SCROLLABLE,
			PLAIN
		};

		/** Create a sample screen with scrollable or plain content. */
		explicit SampleScreen(ContentMode content_mode = ContentMode::SCROLLABLE);

		/** Add a title to the sample header. */
		void title(const String& title);

		/** Add a button that exits the sample loop. */
		void add_back_button(const String& text);

		/** Push the sample screen and run the sample event loop. */
		const String& exec();
	protected:
		/** Return the next color from the active palette. */
		uint32_t next_backcolor();

		/** Notify derived samples after their page is on screen and before the event loop starts. */
		virtual void on_screen_shown();

		friend class SampleScreenPage;
		void on_screen_back();

		Window m_owner_window;
		Navigator m_navigator;
		String m_selected;
		SampleScreenPage m_screen;
		Window& m_window;
		Widget* m_main_layout = nullptr;
		Widget* m_content = nullptr;
		uint32_t m_backcolor = Color::FIRST_PALETTE_COLOR;
	};
}