#include "berialdraw_imp.hpp"
using namespace berialdraw;

/** Test 1: slices with legend and percentages */
void PieChart::test1()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	PieChart * chart = new PieChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Market share");
		chart->percent_labels(true);

	bool added = chart->add("Alpha", 40);
	assert(added);
	added = chart->add("Beta", 25);
	assert(added);
	added = chart->add("Gamma", 20);
	assert(added);
	added = chart->add("Delta", 10);
	assert(added);
	added = chart->add("Epsilon", 5, Color::GRAY);
	assert(added);
	assert(chart->category_count() == 5);
	assert(chart->series_count() == 1);
	assert(chart->category_color(4) == Color::GRAY);
	assert(chart->category_color(0) == Chart::palette_color(0));

	UIManager::desktop()->dispatch("$(ui.tests)/out/piechart1.svg");
	assert(chart->add("Fraction", 0.125f));
	double fractional_value = 0;
	assert(chart->series(0)->value(5, fractional_value));
	assert(fractional_value == 0.125);
	assert(chart->add("Out of range", 2147483648.0) == false);
}

/** Test 2: zero, negative, empty, single and very unequal values */
void PieChart::test2()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	// A negative value is rejected, a null value has no slice
	PieChart * chart = new PieChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Zero and negative");
		chart->percent_labels(true);
	bool added = chart->add("One", 3);
	assert(added);
	added = chart->add("Negative", -5);
	assert(added == false);
	added = chart->add("Zero", 0);
	assert(added);
	added = chart->add("Two", 1);
	assert(added);
	assert(chart->category_count() == 3);
	UIManager::desktop()->dispatch("$(ui.tests)/out/piechart2_1.svg");
	delete chart;

	// Single slice: full circle
	chart = new PieChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Single slice");
	chart->add("All", 100);
	UIManager::desktop()->dispatch("$(ui.tests)/out/piechart2_2.svg");
	delete chart;

	// Very unequal values
	chart = new PieChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Unequal");
		chart->percent_labels(true);
	chart->add("Huge", 100000);
	chart->add("Small", 40);
	chart->add("Tiny", 1);
	UIManager::desktop()->dispatch("$(ui.tests)/out/piechart2_3.svg");
	delete chart;

	// Empty chart
	chart = new PieChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Empty chart");
	UIManager::desktop()->dispatch("$(ui.tests)/out/piechart2_4.svg");
	delete chart;

	// All values null
	chart = new PieChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("All null");
	chart->add("A", 0);
	chart->add("B", 0);
	UIManager::desktop()->dispatch("$(ui.tests)/out/piechart2_5.svg");
}

/** Test 3: legend positions and hidden legend */
void PieChart::test3()
{
	MemoryLeakLog
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.color(Color::WHITE);

	Canvas * canvas = new Canvas(&window);
		canvas->position(0,0);
		canvas->size(window.size());

	PieChart * chart = new PieChart(canvas);
		chart->position(10,10);
		chart->size(460,460);
		chart->title("Legend position");
	chart->add("First slice", 30);
	chart->add("Second slice", 25);
	chart->add("Third slice", 25);
	chart->add("Fourth slice", 20);

	ChartLegendPosition positions[4] = { CHART_LEGEND_TOP, CHART_LEGEND_BOTTOM, CHART_LEGEND_LEFT, CHART_LEGEND_RIGHT };
	for (int p = 0; p < 4; p++)
	{
		String name;
		name.print("$(ui.tests)/out/piechart3_%d.svg", p + 1);
		chart->legend_position(positions[p]);
		UIManager::desktop()->dispatch(name);
	}

	chart->legend_visible(false);
	UIManager::desktop()->dispatch("$(ui.tests)/out/piechart3_5.svg");
}

void PieChart::test()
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
