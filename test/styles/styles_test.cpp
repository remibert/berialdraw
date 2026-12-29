#include "berialdraw_imp.hpp"
using namespace berialdraw;

void Styles::test1()
{
	// Create initial window with a button
	Window window;
		window.size(200, 150);
		window.color(Color::ALICE_BLUE);

	Column * column = new Column(&window);
		Button * button = new Button(column);
			button->text("button");
			button->margin(30);
			button->id(1);

	// Display the window before style application
	UIManager::desktop()->dispatch("$(ui.tests)/out/styles1_1.svg");

	// Now create a JSON style with custom properties
	String style_properties = 
		"{"
			"'text_color':0xFFD5D6EA,"
			"'font_size':30,"
			"'text':'-$<\"font_size\":80,\"text_color\":0xFFFF0000>S$$tyle',"
			"'radius':100,"
			"'border_color':0xFFCD5C5C,"
			"'thickness':8,"
			"'color':0xFF7D0552"
		"}";

	UIManager::styles()->add_style("button_style",style_properties);
	Json style = UIManager::styles()->get_style("button_style")->properties();
	JsonIterator style_it(style);

	// Apply the style properties to the button
	button->unserialize(style_it);

	// Display the window after style application
	UIManager::desktop()->dispatch("$(ui.tests)/out/styles1_2.svg");
}

void Styles::test2()
{
}

void Styles::test3()
{
	TextStyle text_style;
	Json named_size_json("{'font_size':'small'}");
	JsonIterator named_size_it(named_size_json);
	text_style.unserialize(named_size_it);
	assert(text_style.font_size().width() == 16);
	assert(text_style.font_size().height() == 18);

	Json explicit_size_json("{'font_size':{'width':20,'height':22}}");
	JsonIterator explicit_size_it(explicit_size_json);
	text_style.unserialize(explicit_size_it);
	assert(text_style.font_size().width() == 20);
	assert(text_style.font_size().height() == 22);
}

void Styles::test()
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
