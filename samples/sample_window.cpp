#include "samples/samples.hpp" // Includes sample components for graphical elements

using namespace berialdraw; // Uses the berialdraw namespace to simplify calls to classes and functions

// Declaration of the SampleWindow class, representing four draggable windows
class SampleWindow : public SampleScreen
{
public:
	/** Constructor initializes three overlapping windows and one bottom-aligned window. */
	SampleWindow()
	{
		// Initial positions for the overlapping windows
		static const Coord positions[3][2] =
		{
			{40, 70},
			{90, 110},
			{140, 150}
		};

		// Labels for the overlapping windows
		static const char * labels[3] = {"1", "2", "3"};

		// Create and configure the three overlapping windows and the bottom-aligned window
		for (uint32_t index = 0; index < 4; index++)
		{
			Window * window = &m_windows[index];
			if (index < 3)
			{
				window->size(280, 190); // Sets the size of the overlapping window
				window->position(positions[index][0], positions[index][1]); // Positions the window
			}
			else
			{
				window->size(100, 90); // Sets the initial size of the bottom window
				window->align(Align::ALIGN_BOTTOM); // Aligns the window to the bottom
				window->extend(Extend::EXTEND_WIDTH); // Extends the window across the screen
			}

			// Add a pane container inside the window
			Pane * pane = new Pane(window);
			pane->radius(15); // Sets rounded corners with a radius of 15
			pane->thickness(1); // Sets border thickness to 1
			pane->color(Color::WHITE_GRAY); // Sets the pane background color
			pane->border_color(Color::PALETTE_BACK_COLOR_LIGHT_7); // Sets the border color
			pane->margin(5); // Adds a margin around the pane

			// Add a column layout inside the pane
			Column * column = new Column(pane);

			// Add a label inside the column
			Label * label = new Label(column);
			label->text(index < 3 ? labels[index] : "Bottom"); // Sets the label text
			label->margin(5); // Adds a margin around the label
			if (index < 3)
			{
				m_counter_labels[index] = label;
			}

			// Add a button inside the column
			Button * button = new Button(column);
			button->text("Front"); // Sets the button text
			button->margin(5); // Adds a margin around the button

			// Bind window activation and drag handlers
			window->bind(this, &SampleWindow::on_window_click);
			bind_drag_handlers(window);
		}

		m_timer = new Timer(&m_windows[1]);
		m_timer->interval(1000);
		m_timer->recurring(true);
		m_timer->bind(this, &SampleWindow::on_timer);
		m_timer->start();
	}

protected:
	// Raise the sample's floating windows after the full-screen sample page is shown.
	void on_screen_shown() override
	{
		for (uint32_t index = 0; index < 4; index++)
		{
			m_windows[index].front();
		}
	}

	// Increment all overlapping window labels once per timer period.
	void on_timer(Widget * widget, const TimerEvent & event)
	{
		(void)widget;
		for (uint32_t index = 0; index < 3; index++)
		{
			m_counters[index] += event.elapsed_ticks();
			String text;
			text.print("%u", (unsigned int)m_counters[index]);
			m_counter_labels[index]->text(text);
		}
	}

	// Bind touch handling to a widget and all of its descendants
	void bind_drag_handlers(Widget * widget)
	{
		if (widget)
		{
			widget->bind(this, &SampleWindow::on_window_touch);
			Widget * child = widget->children();
			while (child)
			{
				bind_drag_handlers(child);
				child = child->next();
			}
		}
	}

	// Bring the clicked top-level window to the foreground.
	void on_window_click(Widget * widget, const ClickEvent & event)
	{
		(void)event;
		Window * window = widget ? dynamic_cast<Window *>(widget->root()) : 0;
		if (window)
		{
			window->front();
			UIManager::invalidator()->dirty(window, Invalidator::REDRAW);
		}
	}

	// Move the selected window while touch is held, then release the touch capture.
	void on_window_touch(Widget * widget, const TouchEvent & event)
	{
		if (event.state() == TouchEvent::TOUCH_DOWN)
		{
			// Capture the visible window geometry so aligned windows can be dragged without jumping
			Window * window = widget ? dynamic_cast<Window *>(widget->root()) : 0;
			bool belongs_to_sample = false;
			for (uint32_t index = 0; index < 4; index++)
			{
				if (window == &m_windows[index])
				{
					belongs_to_sample = true;
				}
			}
			if (belongs_to_sample)
			{
				// Raise the touched window and begin tracking the drag
				window->front();
				UIManager::invalidator()->dirty(window, Invalidator::REDRAW);
				m_drag_window = window;
				m_last_touch_position = event.position();
				m_drag_window_position = window->backclip().position();
				m_drag_window_size = window->backclip().size();
				m_drag_started = false;
				UIManager::notifier()->capture_touch(widget);
			}
		}
		else if (m_drag_window && event.state() == TouchEvent::TOUCH_MOVE)
		{
			// Apply the pointer movement to the window's current drag position
			Coord delta_x = event.position().x_q6() - m_last_touch_position.x_q6();
			Coord delta_y = event.position().y_q6() - m_last_touch_position.y_q6();
			m_drag_window_position.x_q6(m_drag_window_position.x_q6() + delta_x);
			m_drag_window_position.y_q6(m_drag_window_position.y_q6() + delta_y);
			if (!m_drag_started)
			{
				m_drag_window->size(m_drag_window_size);
				m_drag_started = true;
			}
			m_drag_window->position(m_drag_window_position);
			m_last_touch_position = event.position();
		}
		else if (m_drag_window && event.state() == TouchEvent::TOUCH_UP)
		{
			// Stop moving the window when the pointer is released
			UIManager::notifier()->release_touch(widget);
			m_drag_window = 0;
			m_drag_started = false;
		}
	}

	Window m_windows[4]; // Three overlapping windows and one bottom-aligned window
	Timer * m_timer = 0; // Timer that updates the overlapping window labels
	Label * m_counter_labels[3] = { 0, 0, 0 }; // Labels displaying elapsed seconds
	uint32_t m_counters[3] = { 1, 2, 3 }; // Incrementing values for the three windows
	Window * m_drag_window = 0; // Window currently being dragged
	Point m_last_touch_position; // Last pointer position during dragging
	Point m_drag_window_position; // Current window position during dragging
	Size m_drag_window_size; // Visible size captured when dragging starts
	bool m_drag_started = false; // Whether the window has been detached from its initial alignment
};

// Sample function to show Window widget
void sample_window(Widget * widget, const ClickEvent & event)
{
	(void)widget;
	(void)event;
	SampleWindow sample; // Creates a SampleWindow
	sample.title("Window sample"); // Adds the dialog title
	sample.add_back_button("Back"); // Adds a back button
	sample.exec(); // Starts the interface and its main loop
}
