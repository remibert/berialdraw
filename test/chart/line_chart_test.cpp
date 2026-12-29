#include "berialdraw_imp.hpp"
using namespace berialdraw;

/** Test 1: two series with title, legend and axes titles */
void LineChart::test1()
{
	MemoryLeakLog
	uint32_t palette_size = (uint32_t)(Color::LAST_PALETTE_COLOR - Color::FIRST_PALETTE_COLOR + 1);
	assert(Chart::palette_color(0) == Color::FIRST_PALETTE_COLOR);
	assert(Chart::palette_color(palette_size - 1) == Color::LAST_PALETTE_COLOR);
	assert(Chart::palette_color(palette_size) == Color::FIRST_PALETTE_COLOR);

	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());
		canvas->color(Color::YELLOW,32);

	set_rand(1);
	LineChart * chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		Size expected_title_size;
		assert(UIManager::fonts()->font_size("medium", expected_title_size));
		assert(chart->font_size() == expected_title_size);
		Size expected_label_size;
		assert(UIManager::fonts()->font_size("small", expected_label_size));
		assert(chart->label_font_role() == "small");
		assert(chart->label_font() == expected_label_size);
		chart->title("Line chart");
		chart->x_axis().title("Sample");
		chart->y_axis().title("Value");

	ChartSeries * data1 = chart->add_series("Data set 1", Color::DARK_GREEN);
	ChartSeries * data2 = chart->add_series("Data set 2", Color::ROSY_BROWN);
	for (int i = 0; i < 100; i++)
	{
		data1->add(get_rand(-100,100));
		data2->add(get_rand(-100,100));
	}
	assert(chart->series_count() == 2);
	assert(chart->series(0) == data1);
	assert(chart->series(2) == 0);
	assert(data1->count() == 100);

	int32_t value = 0;
	assert(data2->value(99, value));
	assert(data2->value(100, value) == false);

	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart1.svg");

	String formatted;
	ChartValue::format(formatted, 1234);
	assert(formatted == "1.234");
	ChartValue::format(formatted, -1200);
	assert(formatted == "-1.2");
	ChartValue::format(formatted, 2000);
	assert(formatted == "2");

	ChartSeries * fractional = chart->add_series("Fractional");
	assert(fractional->add(1.234f));
	assert(fractional->add(-0.125f));
	float fractional_value = 0;
	assert(fractional->value(0, fractional_value));
	assert(fractional_value > 1.233f && fractional_value < 1.235f);
	float minimum = 0;
	float maximum = 0;
	assert(fractional->range(minimum, maximum));
	assert(minimum == -0.125f && maximum > 1.233f && maximum < 1.235f);
	assert(fractional->set(2, 0.333));
	assert(fractional->value(2, fractional_value) && fractional_value > 0.332f && fractional_value < 0.334f);
	assert(fractional->add(2147483648.0) == false);

	assert(chart->y_axis().range(-1.25, 2.75));
	assert(chart->y_axis().range_min() == -1);
	assert(chart->y_axis().range_min_f() == -1.25f);
	assert(chart->y_axis().tick_step_f(0.125));
	assert(chart->y_axis().tick_step_f() == 0.125f);
	assert(chart->y_axis().range(2.0, 1.0) == false);
}

/** Test 2: negative values, constant values, missing values, single point and empty chart */
void LineChart::test2()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	// Only negative values
	LineChart * chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Negative values");
	ChartSeries * negative = chart->add_series("Negative");
	negative->add(-300);
	negative->add(-120);
	negative->add(-250);
	negative->add(-80);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart2_1.svg");
	delete chart;

	// Constant values must not divide by zero
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Constant values");
	ChartSeries * constant = chart->add_series("Constant");
	for (int i = 0; i < 5; i++)
	{
		constant->add(42);
	}
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart2_2.svg");
	delete chart;

	// Missing values interrupt the line, markers are displayed on the points
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Missing values");
		chart->category("Mon");
		chart->category("Tue");
		chart->category("Wed");
		chart->category("Thu");
		chart->category("Fri");
		chart->category("Sat");
		chart->category("Sun");
	ChartSeries * gaps = chart->add_series("Gaps");
		gaps->marker_size(6);
		gaps->add(10);
		gaps->add(30);
		gaps->add_missing();
		gaps->add(20);
		gaps->add(40);
		gaps->add_missing();
		gaps->add(25);
	int32_t value = 0;
	assert(gaps->value(2, value) == false);
	assert(gaps->value(3, value) && value == 20);
	int32_t minimum = 0;
	int32_t maximum = 0;
	assert(gaps->range(minimum, maximum) && minimum == 10 && maximum == 40);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart2_3.svg");
	delete chart;

	// Single point
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Single point");
	chart->add_series("Single")->add(7);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart2_4.svg");
	delete chart;

	// Empty chart and very small chart
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,200);
		chart->title("Empty chart");
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart2_5.svg");
	delete chart;

	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(60,40);
		chart->add_series("Tiny")->add(1);
		chart->series(0)->add(5);
		chart->series(0)->add(3);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart2_6.svg");
}

/** Test 3: legend positions, manual range and hidden axes */
void LineChart::test3()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	set_rand(2);
	LineChart * chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Legend position");
		chart->y_axis().range(-200, 200);
		chart->y_axis().grid(true);
		chart->x_axis().grid(true);
	for (int s = 0; s < 4; s++)
	{
		String name;
		name.print("Series number %d", s + 1);
		ChartSeries * series = chart->add_series(name);
		for (int i = 0; i < 12; i++)
		{
			series->add(get_rand(-150,150));
		}
	}

	ChartLegendPosition positions[4] = { CHART_LEGEND_TOP, CHART_LEGEND_BOTTOM, CHART_LEGEND_LEFT, CHART_LEGEND_RIGHT };
	for (int p = 0; p < 4; p++)
	{
		String name;
		name.print("$(ui.tests)/out/linechart3_%d.svg", p + 1);
		chart->legend_position(positions[p]);
		UIManager::desktop()->dispatch(name);
	}

	// Without legend, without axes
	chart->legend_visible(false);
	chart->x_axis().visible(false);
	chart->y_axis().visible(false);
	chart->y_axis().auto_range();
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart3_5.svg");
}

/** Test 4: values outside a manual range and long labels clipped by the borders of the chart */
void LineChart::test4()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	// Values below and above the manual range are limited to the plot
	LineChart * chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,300);
		chart->y_axis().range(0, 100);
	ChartSeries * outside = chart->add_series("Outside");
	outside->add(-50);
	outside->add(30);
	outside->add(150);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_1.svg");
	delete chart;

	// Wide labels on a narrow chart without Y axis: first and last labels overflow
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(140,200);
		chart->legend_visible(false);
		chart->y_axis().visible(false);
		chart->category("A very long first label");
		chart->category("Middle");
		chart->category("Another very long last label");
	ChartSeries * wide = chart->add_series("Wide");
	wide->add(1);
	wide->add(3);
	wide->add(2);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_2.svg");
	delete chart;

	// Legend with long entries: rows wrap, extra rows are dropped, thin and thick line swatches
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(240,240);
		chart->font_familly("Cerial");
		chart->title("Legend overflow");
		chart->x_axis().title("Samples");
		chart->y_axis().title("Values");
	for (int s = 0; s < 8; s++)
	{
		String name;
		if (s == 0)
		{
			name = "A very very very long legend entry that does not fit in the chart";
		}
		else
		{
			name.print("Legend entry number %d", s);
		}
		ChartSeries * series = chart->add_series(name);
		series->add(s);
		series->add(s + 2);
	}
	chart->series(1)->thickness(1);
	chart->series(2)->thickness(40);
	assert(chart->title() == "Legend overflow");
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_3.svg");

	chart->legend_position(CHART_LEGEND_TOP);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_4.svg");

	// Legend in a column: entries wider than a third of the chart are clipped
	chart->legend_position(CHART_LEGEND_RIGHT);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_5.svg");
	chart->legend_position(CHART_LEGEND_LEFT);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_6.svg");

	// Removing a series, then everything
	chart->remove_series(100);
	assert(chart->series_count() == 8);
	chart->remove_series(0);
	assert(chart->series_count() == 7);
	chart->category("One");
	chart->clear();
	assert(chart->series_count() == 0);
	assert(chart->category_count() == 0);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_7.svg");
	delete chart;

	// Chart shorter than one line of legend, legend in a column
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(200,20);
		chart->legend_position(CHART_LEGEND_RIGHT);
	chart->add_series("Short")->add(1);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_8.svg");
	delete chart;

	// Isolated points drawn with a thin line
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(460,200);
	ChartSeries * isolated = chart->add_series("Isolated");
		isolated->thickness(1);
		isolated->add(5);
		isolated->add_missing();
		isolated->add(7);
		isolated->add_missing();
		isolated->add(3);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_9.svg");

	// Style setters and series setters
	chart->background_color(Color::LIGHT_GRAY);
	chart->label_font_size(12);
	chart->chart_padding(4);
	isolated->name("Renamed");
	isolated->color(Color::RED);
	isolated->thickness_q6(96);
	isolated->marker_size_q6(192);
	isolated->set(7, 9);
	int32_t value = 0;
	assert(isolated->count() == 8);
	assert(isolated->value(7, value) && value == 9);
	assert(isolated->value(6, value) == false);
	assert(isolated->name() == "Renamed");
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_10.svg");

	isolated->clear();
	assert(isolated->count() == 0);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_11.svg");
	delete chart;

	// Two labels wider than a third of the chart but short enough to be all displayed: both overflow the borders
	chart = new LineChart(canvas);
		chart->position(10,10);
		chart->size(140,200);
		chart->legend_visible(false);
		chart->y_axis().visible(false);
		chart->category("Left label");
		chart->category("Right label");
	ChartSeries * two = chart->add_series("Two");
		two->add(1);
		two->add(2);
	UIManager::desktop()->dispatch("$(ui.tests)/out/linechart4_12.svg");
}

void LineChart::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test4();
		test3();
		test2();
		test1();
	}
}
