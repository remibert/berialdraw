#include "samples/samples.hpp"

using namespace berialdraw;

class SampleLineChart : public SampleScreen                                  // Line chart that grows each time a month is added.
{
public:
	SampleLineChart() :
		SampleScreen(ContentMode::PLAIN)                                     // Use the available window area without scrolling.
	{
		Column * content = new Column(m_content);                      // Stack the chart and the button vertically.
		content->size_policy(SizePolicy::ENLARGE_ALL);
		content->extend(Extend::EXTEND_ALL);
		content->margin(8);                                            // Add space around the sample content.

		Canvas * canvas = new Canvas(content);                         // Charts are shapes drawn in a canvas.
		canvas->size_policy(SizePolicy::ENLARGE_ALL);
		canvas->extend(Extend::EXTEND_ALL);

		m_chart = new LineChart(canvas);                               // Create the chart in the canvas.
		m_chart->title("Average temperature");                         // Title displayed above the plot.
		m_chart->x_axis().title("Month");                              // Title of the axis of categories.
		m_chart->y_axis().title("Celsius");                            // Title of the axis of values.
		m_chart->legend_position(CHART_LEGEND_BOTTOM);                 // Legend below the plot.

		static const char * months[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun" };
		static const float paris[] = { 4.5f, 5.25f, 9.5f, 12.25f, 16.75f, 20.5f }; // Fractional values of the first series.
		static const int oslo[]  = { -4, -3, 1, 6, 12, 16 };           // Values of the second series.
		m_paris = m_chart->add_series("Paris");                        // The color comes from the default palette.
		m_oslo = m_chart->add_series("Oslo");                          // Negative values are supported.
		m_oslo->marker_size(6);                                        // Display a marker on each point.
		for (int i = 0; i < 6; i++)
		{
			m_chart->category(months[i]);                              // Label of the X axis.
			m_paris->add(paris[i]);                                    // One value per category.
			m_oslo->add(oslo[i]);
		}

		Button * add = new Button(content);                            // Button appending a new month.
		add->text("Add a month");
		add->bind(this, &SampleLineChart::on_add);                     // Update the chart on click.
	}

private:
	void on_add(Widget * widget, const ClickEvent & evt)
	{
		(void)widget;                                                  // The button is not needed here.
		(void)evt;                                                     // The click details are not needed.
		uint32_t index = m_chart->category_count();                    // Index of the new category.
		String label;
		label.print("M%u", (unsigned int)(index + 1));                 // Name of the new category.
		m_chart->category(label);
		m_paris->add(10 + (int)((index * 7) % 15));                    // Values of the new category.
		m_oslo->add((int)((index * 5) % 12) - 4);
	}

	LineChart   * m_chart = nullptr;                                   // Chart displayed.
	ChartSeries * m_paris = nullptr;                                   // First series.
	ChartSeries * m_oslo = nullptr;                                    // Second series.
};

class SampleBarChart : public SampleScreen                                   // Grouped bar chart.
{
public:
	SampleBarChart() :
		SampleScreen(ContentMode::PLAIN)                                     // Use the available window area without scrolling.
	{
		Column * content = new Column(m_content);                      // Stack the chart vertically.
		content->size_policy(SizePolicy::ENLARGE_ALL);
		content->extend(Extend::EXTEND_ALL);
		content->margin(8);                                            // Add space around the sample content.

		Canvas * canvas = new Canvas(content);                         // Charts are shapes drawn in a canvas.
		canvas->size_policy(SizePolicy::ENLARGE_ALL);
		canvas->extend(Extend::EXTEND_ALL);

		BarChart * chart = new BarChart(canvas);                       // Create the chart in the canvas.
		chart->title("Revenue by quarter");                            // Title displayed above the plot.
		chart->x_axis().title("Quarter");                              // Title of the axis of categories.
		chart->y_axis().title("Million");                              // Title of the axis of values.
		chart->legend_position(CHART_LEGEND_RIGHT);                    // Legend on the right of the plot.
		chart->group_spacing(30);                                      // Space between two groups of bars (percent).

		chart->category("Q1");                                         // One label per group of bars.
		chart->category("Q2");
		chart->category("Q3");
		chart->category("Q4");

		static const int values[3][4] =                                // One line per series.
		{
			{ 120, 150, 90, 200 },
			{  80, 110, 140, 60 },
			{  50,  70, 30, -40 }                                      // A negative bar goes under the zero line.
		};
		static const char * names[] = { "North", "South", "West" };
		for (int s = 0; s < 3; s++)
		{
			ChartSeries * series = chart->add_series(names[s]);        // The color comes from the default palette.
			for (int i = 0; i < 4; i++)
			{
				series->add(values[s][i]);
			}
		}
		chart->series(2)->add_missing();                               // A missing value displays no bar.
	}
};

class SamplePieChart : public SampleScreen                                   // Pie chart with percentages.
{
public:
	SamplePieChart() :
		SampleScreen(ContentMode::PLAIN)                                     // Use the available window area without scrolling.
	{
		Column * content = new Column(m_content);                      // Stack the chart vertically.
		content->size_policy(SizePolicy::ENLARGE_ALL);
		content->extend(Extend::EXTEND_ALL);
		content->margin(8);                                            // Add space around the sample content.

		Canvas * canvas = new Canvas(content);                         // Charts are shapes drawn in a canvas.
		canvas->size_policy(SizePolicy::ENLARGE_ALL);
		canvas->extend(Extend::EXTEND_ALL);

		PieChart * chart = new PieChart(canvas);                       // Create the chart in the canvas.
		chart->title("Market share");                                  // Title displayed above the plot.
		chart->legend_position(CHART_LEGEND_RIGHT);                    // Legend on the right of the pie.
		chart->percent_labels(true);                                   // Display the percentage in the slices.

		chart->add("Alpha", 40);                                       // Name and value of each slice.
		chart->add("Beta", 25);
		chart->add("Gamma", 20);
		chart->add("Delta", 10);
		chart->add("Epsilon", 5, Color::GRAY);                         // A color can be forced.
	}
};

void sample_line_chart(Widget * widget, const ClickEvent & evt)
{
	(void)widget;                                                      // The menu widget is not needed by this sample.
	(void)evt;                                                         // The menu click details are not needed.
	SampleLineChart sample;                                            // Create the line chart dialog.
	sample.title("Line chart");                                        // Set the dialog title.
	sample.add_back_button("Back");                                    // Add a button to return to the samples menu.
	sample.exec();                                                     // Run the dialog.
}

void sample_bar_chart(Widget * widget, const ClickEvent & evt)
{
	(void)widget;                                                      // The menu widget is not needed by this sample.
	(void)evt;                                                         // The menu click details are not needed.
	SampleBarChart sample;                                             // Create the bar chart dialog.
	sample.title("Bar chart");                                         // Set the dialog title.
	sample.add_back_button("Back");                                    // Add a button to return to the samples menu.
	sample.exec();                                                     // Run the dialog.
}

void sample_pie_chart(Widget * widget, const ClickEvent & evt)
{
	(void)widget;                                                      // The menu widget is not needed by this sample.
	(void)evt;                                                         // The menu click details are not needed.
	SamplePieChart sample;                                             // Create the pie chart dialog.
	sample.title("Pie chart");                                         // Set the dialog title.
	sample.add_back_button("Back");                                    // Add a button to return to the samples menu.
	sample.exec();                                                     // Run the dialog.
}
