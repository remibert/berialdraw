#pragma once
namespace berialdraw
{
	/** Non-owning stack that shows one ScreenBase at a time for a Window.
	The owner must outlive the navigator, and stacked screens must share that owner. */
	class Navigator
	{
	public:
		explicit Navigator(Window* owner);
		~Navigator();

		/** Push and show a screen. The caller retains ownership of the screen.
		@return False if the screen is null, belongs to another window, is already stacked, or cannot show. */
		bool push(ScreenBase* screen);

		/** Request back navigation from the current screen, which may intercept or defer it.
		@return False if the stack is empty, otherwise true once a screen handles the request. */
		bool back();

		/** Close and detach every screen from this navigator. */
		void clear();

		/** Return the current screen, or nullptr when the stack is empty. */
		ScreenBase* current() const;

		/** Return the number of screens on the navigation stack. */
		uint32_t depth() const;

		/** Set a callback invoked when a back operation empties the stack. */
		void on_empty(std::function<void()> callback);

#ifdef _DEBUG
		static void test();
		static void test1();
#endif

	private:
		friend class ScreenBase;
		bool pop_current();
		void remove(ScreenBase* screen);

		Window* m_owner = nullptr;
		Vector<ScreenBase*> m_screens;
		bool m_transitioning = false;
		std::function<void()> m_on_empty;
	};
}
