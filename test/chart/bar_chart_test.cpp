#include "berialdraw_imp.hpp"
using namespace berialdraw;

/** Test 1: grouped bars with categories, title, legend and axes titles */
void BarChart::test1()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	BarChart * chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Revenue by quarter");
		chart->x_axis().title("Quarter");
		chart->y_axis().title("Million");
		chart->category("Q1");
		chart->category("Q2");
		chart->category("Q3");
		chart->category("Q4");

	ChartSeries * north = chart->add_series("North");
	ChartSeries * south = chart->add_series("South");
	ChartSeries * west  = chart->add_series("West");
	int32_t values[3][4] = { {120, 150, 90, 200}, {80, 110, 140, 60}, {50, 70, 30, 100} };
	for (int i = 0; i < 4; i++)
	{
		north->add(values[0][i]);
		south->add(values[1][i]);
		west->add(values[2][i]);
	}
	assert(chart->series_count() == 3);
	assert(chart->category_count() == 4);
	assert(chart->group_spacing() == 20);

	String label;
	assert(chart->category_label(1, label) && label == "Q2");
	assert(chart->category_label(4, label) == false);

	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart1.svg");
}

/** Test 2: negative values, missing values, constant values, single category and empty chart */
void BarChart::test2()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	// Positive and negative values
	BarChart * chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Positive and negative");
	ChartSeries * profit = chart->add_series("Profit");
	ChartSeries * loss = chart->add_series("Loss");
	int32_t profits[5] = { 40, -20, 60, -80, 10 };
	for (int i = 0; i < 5; i++)
	{
		profit->add(profits[i]);
		loss->add(-profits[i] / 2);
	}
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart2_1.svg");
	delete chart;

	// Only negative values: the range includes zero
	chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Only negative");
	ChartSeries * negative = chart->add_series("Negative");
	negative->add(-30);
	negative->add(-90);
	negative->add(-10);
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart2_2.svg");
	delete chart;

	// Missing values do not shift the next categories
	chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Missing values");
		chart->group_spacing(40);
		chart->bar_spacing(4);
	ChartSeries * first = chart->add_series("First");
	ChartSeries * second = chart->add_series("Second");
	first->add(10);
	first->add_missing();
	first->add(30);
	second->add_missing();
	second->add(25);
	second->add(15);
	int32_t value = 0;
	assert(first->value(1, value) == false);
	assert(second->value(1, value) && value == 25);
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart2_3.svg");
	delete chart;

	// Constant values and single category
	chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Constant");
	chart->add_series("Constant")->add(5);
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart2_4.svg");
	delete chart;

	// Empty chart
	chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,300);
		chart->title("Empty chart");
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart2_5.svg");
}

/** Test 3: manual range, tick step, legend positions and grid */
void BarChart::test3()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	BarChart * chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Manual range");
		chart->y_axis().range(0, 100);
		chart->y_axis().tick_step(25);
		chart->x_axis().grid(true);
	set_rand(3);
	for (int s = 0; s < 3; s++)
	{
		String name;
		name.print("Series %d", s + 1);
		ChartSeries * series = chart->add_series(name);
		for (int i = 0; i < 8; i++)
		{
			series->add(get_rand(0,150));
		}
	}
	assert(chart->y_axis().range_set());

	ChartLegendPosition positions[4] = { CHART_LEGEND_TOP, CHART_LEGEND_BOTTOM, CHART_LEGEND_LEFT, CHART_LEGEND_RIGHT };
	for (int p = 0; p < 4; p++)
	{
		String name;
		name.print("$(ui.tests)/out/barchart3_%d.svg", p + 1);
		chart->legend_position(positions[p]);
		UIManager::desktop()->dispatch(name);
	}
	delete chart;

	// Many series in a chart narrower than one bar per series: bars are limited to the minimum width
	chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(8,100);
		chart->group_spacing(90);
		chart->legend_visible(false);
	for (int s = 0; s < 30; s++)
	{
		chart->add_series("Narrow")->add(10 + s);
	}
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart3_5.svg");
	delete chart;

	// A value much smaller than the range is drawn with a minimum height
	chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(460,300);
		chart->font_familly("Cerial");
	ChartSeries * range = chart->add_series("Range");
		range->add(100000);
		range->add(1);
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart3_6.svg");
	delete chart;

	// Many categories in a very narrow chart: groups are limited to the minimum width
	chart = new BarChart(canvas);
		chart->position(10,10);
		chart->size(8,100);
		chart->group_spacing(90);
		chart->legend_visible(false);
	ChartSeries * many = chart->add_series("Many");
	for (int i = 0; i < 30; i++)
	{
		many->add(10 + i);
	}
	UIManager::desktop()->dispatch("$(ui.tests)/out/barchart3_7.svg");
}

void BarChart::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test3();
		test2();
		test1();
	}
}
