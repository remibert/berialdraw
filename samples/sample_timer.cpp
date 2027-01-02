#include "samples/samples.hpp"

using namespace berialdraw;

// Display a counter updated by a recurring one-second timer.
class SampleTimer : public SampleScreen
{
public:
	SampleTimer() :
		SampleScreen(ContentMode::PLAIN)
	{
		m_counter = new Label(m_content);
		m_counter->align(Align::CENTER);
		m_counter->text("Time elapsed: 0 s");

		m_timer = new Timer(&m_window);
		m_timer->interval(1000);
		m_timer->recurring(true);
		m_timer->bind(this, &SampleTimer::on_timer);
		m_timer->start();
	}

private:
	// Update the displayed count for every elapsed timer period.
	void on_timer(Widget* widget, const TimerEvent& event)
	{
		(void)widget;
		m_seconds += event.elapsed_ticks();
		String text;
		text.print("Time elapsed: %u s", (unsigned int)m_seconds);
		m_counter->text(text);
	}

	Label* m_counter = nullptr;
	Timer* m_timer = nullptr;
	uint32_t m_seconds = 0;
};

// Open the Timer sample.
void sample_timer(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleTimer sample;
	sample.title("Timer sample");
	sample.add_back_button("Back");
	sample.exec();
}