#pragma once

namespace berialdraw
{
	// Forward declaration of implementation class
	class DeviceCocoaImpl;

	/** Cocoa implementation of the Device class */
	class DeviceCocoa : public Device
	{
	public:
		/** Constructor
		@param title window title
		@param width The width of the window
		@param height The height of the window
		@param x The x position of the window
		@param y The y position of the window */
		DeviceCocoa(const char * title, Dim width=0, Dim height=0, Coord x=0, Coord y=0);

		/** Destructor */
		virtual ~DeviceCocoa();

		/** Dispatch events
		@param blocking If true, the call blocks until an event is dispatched
		@return True if an event was dispatched, false otherwise */
		virtual bool dispatch(bool blocking = true) override;

		/** Get whether adaptive idle waiting is enabled. */
		bool idle_wait_optimization() const override;

		/** Enable or disable adaptive idle waiting. */
		void idle_wait_optimization(bool enabled) override;

		/** Enter the main event loop */
		virtual void mainloop() override;

		/** Get the size of screen device in pixels 
		@return the size */
		virtual Size size() const override;

		/** Set the size of screen device in pixels
		@param s size of screen */
		virtual void size(const Size & s) override;

		virtual void window_mode(WindowMode mode) override;

		virtual void window_state(WindowState state) override;

		using Device::title;

		/** Set the window title
		@param t new window title */
		virtual void title(const String & t) override;

		/** Resize the window
		@param width The new width of the window
		@param height The new height of the window */
		virtual void size(Dim width, Dim height) override;

		/** Get the position of the window
		@return the position as a Point */
		virtual Point position() const override;

		/** Set the position of the window
		@param p position of the window */
		virtual void position(const Point & p) override;

		/** Move the window
		@param x The x position of the window
		@param y The y position of the window */
		virtual void position(Coord x, Coord y) override;

		/** Clear the window */
		virtual void clear() override;

		/** Copy a buffer to the window
		@param buffer The buffer to copy from
		@param width The width of the buffer
		@param height The height of the buffer */
		virtual void copy(const uint8_t* buffer = 0, Dim width = 0, Dim height = 0) override;

		/** Refresh the window display */
		virtual void refresh() override;

		/** Blit the buffer to the window */
		virtual void blit();

		/** Quit the application */
		virtual void quit();

		/** Show the console */
		static void show_console() {}

	private:
/// @cond DOXYGEN_IGNORE
		DeviceCocoaImpl* m_impl;  /**< PIMPL pointer to hide Cocoa implementation */
/// @endcond
	};

/// @cond DOXYGEN_IGNORE
	/** Get the current clock time
	@return The current clock time nano second */
	uint64_t get_clock();

	/** Get the elapsed time in milliseconds
	@param begin The start time
	@param end The end time
	@return The elapsed time in milliseconds */
	uint32_t get_elapsed_ms(uint64_t begin, uint64_t end);
/// @endcond
}