#include "samples/samples.hpp" // Includes sample components for graphical elements

using namespace berialdraw; // Uses the berialdraw namespace to simplify calls to classes and functions

// Declaration of the SampleWindow class, representing overlapping windows
class SampleWindow : public Dialog
{
public:
	/** Constructor initializes three overlapping windows and one bottom-aligned window. */
	SampleWindow() :
		Dialog(),    // Initializes the base Dialog
		m_window1(), // First sub-window
		m_window2(), // Second sub-window
		m_window3(), // Third sub-window
		m_bottom_window() // Bottom-aligned window
	{
		// Configure the first window
		{
			m_window1.size(280, 190);                      // Sets the size of the first window
			m_window1.position(40, 70);                    // Positions the window at (40, 70)

			// Adds a pane container inside the first window
			Pane * pane = new Pane(&m_window1);
				pane->radius(15);                          // Rounded corners with a radius of 15
				pane->thickness(1);                        // Border thickness of 1
				pane->color(Color::WHITE_GRAY);            // Sets the pane background color
				pane->border_color(Color::PALETTE_BACK_COLOR_LIGHT_7); // Sets the border color
				pane->margin(5);                           // Adds a margin around the pane

				// Adds a column layout inside the pane
				Column * column = new Column(pane);
				
					// Adds a label inside the column
					Label * label = new Label(column);
						label->text("1");                   // Sets the label text
						label->margin(5);                     // Adds a margin around the label

					// Adds a button inside the column
					Button * button = new Button(column);
						button->text("Front");               // Sets the button text
						button->margin(5);                    // Adds a margin around the button
		}

		// Configure the second window
		{
			m_window2.size(280, 190);                      // Sets the size of the second window
			m_window2.position(100, 130);                  // Positions the window at (100, 130)

			// Adds a pane container inside the second window
			Pane * pane = new Pane(&m_window2);
				pane->radius(15);                          // Rounded corners with a radius of 15
				pane->thickness(1);                        // Border thickness of 1
				pane->color(Color::WHITE_GRAY);            // Sets the pane background color
				pane->border_color(Color::PALETTE_BACK_COLOR_LIGHT_7); // Sets the border color
				pane->margin(5);                           // Adds a margin around the pane

				// Adds a column layout inside the pane
				Column * column = new Column(pane);
				
					// Adds a label inside the column
					Label * label = new Label(column);
						label->text("2");                   // Sets the label text
						label->margin(5);                     // Adds a margin around the label

					// Adds a button inside the column
					Button * button = new Button(column);
						button->text("Front");               // Sets the button text
						button->margin(5);                    // Adds a margin around the button
		}

		// Configure the third window
		{
			m_window3.size(280, 190);                      // Sets the size of the third window
			m_window3.position(160, 190);                  // Positions the window at (160, 190)

			// Adds a pane container inside the third window
			Pane * pane = new Pane(&m_window3);
				pane->radius(15);                          // Sets rounded corners with a radius of 15
				pane->thickness(1);                        // Sets border thickness to 1
				pane->color(Color::WHITE_GRAY);            // Sets the pane background color
				pane->border_color(Color::PALETTE_BACK_COLOR_LIGHT_7); // Sets the border color
				pane->margin(5);                           // Adds a margin around the pane

				// Adds a column layout inside the pane
				Column * column = new Column(pane);

					// Adds a label inside the column
					Label * label = new Label(column);
						label->text("3");                   // Sets the label text
						label->margin(5);                     // Adds a margin around the label

					// Adds a button inside the column
					Button * button = new Button(column);
						button->text("Front");               // Sets the button text
						button->margin(5);                    // Adds a margin around the button
		}

		// Configure the bottom-aligned window
		{
			m_bottom_window.size(100, 90);                 // Sets the initial size of the bottom window
			m_bottom_window.align(Align::ALIGN_BOTTOM);    // Aligns the window to the bottom
			m_bottom_window.extend(Extend::EXTEND_WIDTH);  // Extends the window across the screen

			// Adds a pane container inside the bottom window
			Pane * pane = new Pane(&m_bottom_window);
				pane->radius(15);                          // Sets rounded corners with a radius of 15
				pane->thickness(1);                        // Sets border thickness to 1
				pane->color(Color::WHITE_GRAY);            // Sets the pane background color
				pane->border_color(Color::PALETTE_BACK_COLOR_LIGHT_7); // Sets the border color
				pane->margin(5);                           // Adds a margin around the pane

				// Adds a column layout inside the pane
				Column * column = new Column(pane);

					// Adds a label inside the column
					Label * label = new Label(column);
						label->text("Bottom");               // Sets the label text
						label->margin(5);                     // Adds a margin around the label

					// Adds a button inside the column
					Button * button = new Button(column);
						button->text("Front");               // Sets the button text
						button->margin(5);                    // Adds a margin around the button
		}

		m_window1.bind(this, &SampleWindow::on_window_click);
		m_window2.bind(this, &SampleWindow::on_window_click);
		m_window3.bind(this, &SampleWindow::on_window_click);
		m_bottom_window.bind(this, &SampleWindow::on_window_click);
	}

protected:
	// Bring the clicked top-level window to the foreground.
	void on_window_click(Widget * widget, const ClickEvent & evt)
	{
		(void)evt;
		Window * window = widget ? dynamic_cast<Window *>(widget->root()) : 0;
		if (window)
		{
			window->front();
			UIManager::invalidator()->dirty(window, Invalidator::REDRAW);
		}
	}

	Window m_window1; // First sub-window
	Window m_window2; // Second sub-window
	Window m_window3; // Third sub-window
	Window m_bottom_window; // Bottom-aligned window
};


// Sample function to show Window widget
void sample_window(Widget * widget, const ClickEvent & evt)
{
	(void)(widget);
	(void)(evt);
	SampleWindow sample;   // Creates a SampleWindow 
	sample.title("Window sample");  // Add dialog title
	sample.add_back_button("Back"); // Add back button
	sample.exec();                  // Starts the interface and its main loop
}
