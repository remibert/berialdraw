#include "berialdraw_imp.hpp"
using namespace berialdraw;

void Edit::test1()
{
	Window window;
		window.position(160,0);
		window.size(320,480);

		Grid * grid = new Grid(&window);
			grid->id(60001);
		int row = 0;

		Label * name = new Label(grid);
			name->cell(row++,0);
			name->text("First name");
			name->text_align(Align::ALIGN_LEFT);
			name->margin(10,10,0,10);
			name->id(60002);

		Edit * edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,0);
			edit->text_align(Align::ALIGN_LEFT);
			edit->margin(10,5);
			edit->max_lines(3);
			edit->typing_mode(TypingMode::REPLACEMENT);
			edit->id(60003);

		name = new Label(grid);
			name->cell(row++,0);
			name->text("Last name");
			name->text_align(Align::ALIGN_LEFT);
			name->margin(10,10,0,10);
			name->id(60004);

		edit = new Edit(grid);
			edit->text("BERTHILOT");
			edit->cell(row++,0);
			edit->text_align(Align::ALIGN_LEFT);
			edit->margin(10,5);
			edit->id(60005);

		Button * button = new Button(grid);
			button->text("Register\nEncore\nune\nligne");
			button->cell(row++,0);
			button->id(60006);
			button->extend(Extend::EXTEND_NONE);
			button->margin(20,20);
			button->align(Align::ALIGN_RIGHT);
			button->text_align(Align::ALIGN_LEFT);

		Label * spacer = new Label(grid);
			spacer->text("eee");
			spacer->font_size(4);
			spacer->color(RED);
			spacer->cell(row++,0);
			spacer->size_policy(SizePolicy::ENLARGE_HEIGHT);
			spacer->id(60007);

		Keyboard * keyboard = new Keyboard(grid);
			keyboard->cell(row++,0);
			keyboard->size_policy(SizePolicy::ENLARGE_ALL);
			keyboard->id(60008);

	int i = 1;
	int id = 0;
	for (i = 0; i < 180; i+= 18)
	{
		spacer->font_size(i);
		String name;
		name.print("$(ui.tests)/out/edit1_%d.svg", ++id);
		UIManager::desktop()->dispatch(name);
	}
}

void Edit::test2()
{
//UIManager::notifier()->log();
	Window window;
		window.position(0,0);
		window.size(480,480);

		Grid * grid = new Grid(&window);
		int row = 0;
		int column = 0;
		Label * label;
		Edit  * edit;

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Left insert");
			label->text_align(Align::ALIGN_LEFT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_LEFT);
			edit->typing_mode(TypingMode::INSERTION);
			edit->max_lines(2);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Center insert");
			label->text_align(Align::CENTER);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::CENTER);
			edit->typing_mode(TypingMode::INSERTION);
			edit->max_lines(2);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Right insert");
			label->text_align(Align::ALIGN_RIGHT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_RIGHT);
			edit->typing_mode(TypingMode::INSERTION);
			edit->max_lines(2);

		row = 0;
		column++;

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Left replace");
			label->text_align(Align::ALIGN_LEFT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_LEFT);
			edit->typing_mode(TypingMode::REPLACEMENT);
			edit->max_lines(2);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Center replace");
			label->text_align(Align::CENTER);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::CENTER);
			edit->typing_mode(TypingMode::REPLACEMENT);
			edit->max_lines(2);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Right replace");
			label->text_align(Align::ALIGN_RIGHT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_RIGHT);
			edit->typing_mode(TypingMode::REPLACEMENT);
			edit->max_lines(2);
//UIManager::desktop()->mainloop();
	String script(
	"["
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':'shift','character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':'shift','character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':127,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':127,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':127,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':127,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':127,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':127,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':127,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':127,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':127,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':127,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':127,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':127,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':275,'y':  4,'state':'move'},"
		"{'type':'touch','x':246,'y': 52,'state':'move'},"
		"{'type':'touch','x':243,'y': 72,'state':'move'},"
		"{'type':'touch','x':243,'y': 78,'state':'move'},"
		"{'type':'touch','x':305,'y':138,'state':'move'},"
		"{'type':'touch','x':475,'y':264,'state':'move'},"
	"]");
	UIManager::notifier()->play_script(script, "$(ui.tests)/out/edit2_%d.svg");
}

void Edit::test3()
{
	Window window;
		window.position(0,0);
		window.size(480,480);
		window.id(123);

		Grid * grid = new Grid(&window);
		int row = 0;
		int column = 0;
		Label * label;
		Edit  * edit;

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Left insert");
			label->text_align(Align::ALIGN_LEFT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_LEFT);
			edit->typing_mode(TypingMode::INSERTION);
			edit->max_lines(2);
			edit->id(1);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Center insert");
			label->text_align(Align::CENTER);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::CENTER);
			edit->typing_mode(TypingMode::INSERTION);
			edit->max_lines(2);
			edit->id(2);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Right insert");
			label->text_align(Align::ALIGN_RIGHT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_RIGHT);
			edit->typing_mode(TypingMode::INSERTION);
			edit->max_lines(2);
			edit->id(3);

		row = 0;
		column++;

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Left replace");
			label->text_align(Align::ALIGN_LEFT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_LEFT);
			edit->typing_mode(TypingMode::REPLACEMENT);
			edit->max_lines(2);
			edit->id(4);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Center replace");
			label->text_align(Align::CENTER);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::CENTER);
			edit->typing_mode(TypingMode::REPLACEMENT);
			edit->max_lines(2);
			edit->id(5);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Right replace");
			label->text_align(Align::ALIGN_RIGHT);

		edit = new Edit(grid);
			edit->text("Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit,\n sed do eiusmod tempor incididunt ut labore\n et dolore magna aliqua.");
			edit->cell(row++,column);
			edit->text_align(Align::ALIGN_RIGHT);
			edit->typing_mode(TypingMode::REPLACEMENT);
			edit->max_lines(2);
			edit->id(6);

	String script(
	"["
		"{'type':'touch','x':163,'y': 87,'state':'down'},"
		"{'type':'touch','x':163,'y': 87,'state':'up'},"
		"{'type':'touch','x': 20,'y': 23,'state':'down'},"
		"{'type':'touch','x': 20,'y': 23,'state':'up'},"
		"{'type':'touch','x':225,'y': 25,'state':'down'},"
		"{'type':'touch','x':225,'y': 25,'state':'up'},"
		"{'type':'touch','x':231,'y':113,'state':'down'},"
		"{'type':'touch','x':231,'y':113,'state':'up'},"
		"{'type':'touch','x': 21,'y':112,'state':'down'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'touch','x': 21,'y':112,'state':'up'},"
		"{'type':'touch','x':246,'y': 24,'state':'down'},"
		"{'type':'touch','x':246,'y': 24,'state':'up'},"
		"{'type':'touch','x':459,'y':116,'state':'down'},"
		"{'type':'touch','x':459,'y':116,'state':'up'},"
		"{'type':'touch','x': 17,'y':128,'state':'down'},"
		"{'type':'touch','x': 17,'y':128,'state':'up'},"
		"{'type':'touch','x':230,'y':220,'state':'down'},"
		"{'type':'touch','x':230,'y':220,'state':'up'},"
		"{'type':'touch','x':241,'y':131,'state':'down'},"
		"{'type':'touch','x':241,'y':131,'state':'up'},"
		"{'type':'touch','x':458,'y':331,'state':'down'},"
		"{'type':'touch','x':458,'y':331,'state':'up'},"
		"{'type':'touch','x':309,'y':177,'state':'down'},"
		"{'type':'touch','x':309,'y':177,'state':'up'},"
		"{'type':'touch','x':427,'y':175,'state':'down'},"
		"{'type':'touch','x':427,'y':175,'state':'up'},"
		"{'type':'touch','x':273,'y':176,'state':'down'},"
		"{'type':'touch','x':273,'y':176,'state':'up'},"
		"{'type':'touch','x':128,'y':293,'state':'down'},"
		"{'type':'touch','x':128,'y':293,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'touch','x':117,'y':124,'state':'down'},"
		"{'type':'touch','x':117,'y':124,'state':'up'},"
		"{'type':'touch','x':111,'y':290,'state':'down'},"
		"{'type':'touch','x':111,'y':290,'state':'up'},"
		"{'type':'touch','x':115,'y':451,'state':'down'},"
		"{'type':'touch','x':115,'y':451,'state':'up'},"
		"{'type':'touch','x':354,'y':132,'state':'down'},"
		"{'type':'touch','x':354,'y':132,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'touch','x':354,'y':294,'state':'down'},"
		"{'type':'touch','x':354,'y':294,'state':'up'},"
		"{'type':'touch','x':356,'y':454,'state':'down'},"
		"{'type':'touch','x':356,'y':454,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'touch','x': 10,'y':109,'state':'down'},"
		"{'type':'touch','x':187,'y':136,'state':'up'},"
		"{'type':'touch','x':299,'y':107,'state':'down'},"
		"{'type':'touch','x':381,'y':131,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		"{'type':'touch','x': 57,'y':268,'state':'down'},"
		"{'type':'touch','x':153,'y':298,'state':'up'},"
		"{'type':'touch','x':299,'y':270,'state':'down'},"
		"{'type':'touch','x':397,'y':293,'state':'up'},"
		"{'type':'touch','x': 64,'y':427,'state':'down'},"
		"{'type':'touch','x':143,'y':449,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'touch','x':300,'y':425,'state':'down'},"
		"{'type':'touch','x':363,'y':451,'state':'up'},"
		"{'type':'touch','x':202,'y':129,'state':'down'},"
		"{'type':'touch','x': 78,'y':111,'state':'up'},"
		"{'type':'touch','x':184,'y':294,'state':'down'},"
		"{'type':'touch','x': 36,'y':268,'state':'up'},"
		"{'type':'touch','x':183,'y':450,'state':'down'},"
		"{'type':'touch','x': 42,'y':426,'state':'up'},"
		"{'type':'touch','x':409,'y':130,'state':'down'},"
		"{'type':'touch','x':282,'y':106,'state':'up'},"
		"{'type':'touch','x':417,'y':291,'state':'down'},"
		"{'type':'touch','x':281,'y':265,'state':'up'},"
		"{'type':'touch','x':392,'y':451,'state':'down'},"
		"{'type':'touch','x':277,'y':424,'state':'up'},"
		"{'type':'touch','x':182,'y':111,'state':'down'},"
		"{'type':'touch','x':182,'y':111,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8676,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8676,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8676,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8676,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8676,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8676,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x': 39,'y':433,'state':'down'},"
		"{'type':'touch','x': 39,'y':433,'state':'up'},"
		"{'type':'touch','x':177,'y':291,'state':'down'},"
		"{'type':'touch','x':177,'y':291,'state':'up'},"
		"{'type':'key','key':8677,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8677,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':209,'y':271,'state':'down'},"
		"{'type':'touch','x':209,'y':271,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
	"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/edit3_%d.svg");
}

void Edit::test4()
{
	Window window;
		window.size(480,480);
		Grid * grid = new Grid(&window);
		int row = 0;
		int column = 0;
		Label * label;
		Edit  * edit;
		window.color(Color::WHITE);

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Time");
			label->text_align(Align::ALIGN_LEFT);

		edit = new Edit(grid);
			edit->text("00:00:00");
			edit->cell(row++,column);
			edit->mask("%02[0..23]d:%02[0..59]d:%02[0..59]d");

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Temperature");
			label->text_align(Align::ALIGN_LEFT);

		edit = new Edit(grid);
			edit->text("-100");
			edit->cell(row++,column);
			edit->mask("%[-99..99]d.%02[0..99]d");

		label = new Label(grid);
			label->cell(row++,column);
			label->text("Ip address");
			label->text_align(Align::ALIGN_LEFT);

		edit = new Edit(grid);
			edit->text("0.0.0.0");
			edit->cell(row++,column);
			edit->mask("(%3[0..255]d.%3[0..255]d.%3[0..255]d.%3[0..255]d)");
		
		Label * spacer = new Label(grid);
			spacer->text("");
			spacer->font_size(4);
			spacer->color(RED);
			spacer->cell(row++,0);
			spacer->size_policy(SizePolicy::ENLARGE_HEIGHT);
	String script(
	"["
		"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
		"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
		"{'type':'key','key': 56,'state':'down','modifier':''     ,'character':'8'},"
		"{'type':'key','key': 56,'state':'up'  ,'modifier':''     ,'character':'8'},"
		"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
		"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
		"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
		"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
		"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key': 45,'state':'down','modifier':''     ,'character':'-'},"
		"{'type':'key','key': 45,'state':'up'  ,'modifier':''     ,'character':'-'},"
		"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
		"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
		"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
		"{'type':'key','key': 48,'state':'down','modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'up'  ,'modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'down','modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'up'  ,'modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'down','modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'up'  ,'modifier':''     ,'character':'0'},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
		"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
		"{'type':'key','key': 50,'state':'down','modifier':''     ,'character':'2'},"
		"{'type':'key','key': 50,'state':'up'  ,'modifier':''     ,'character':'2'},"
		"{'type':'key','key': 56,'state':'down','modifier':''     ,'character':'8'},"
		"{'type':'key','key': 56,'state':'up'  ,'modifier':''     ,'character':'8'},"
		"{'type':'key','key': 48,'state':'down','modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'up'  ,'modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'down','modifier':''     ,'character':'0'},"
		"{'type':'key','key': 48,'state':'up'  ,'modifier':''     ,'character':'0'},"
		"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
		"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"

		"{'type':'key','key': 50,'state':'down','modifier':''     ,'character':'2'},"
		"{'type':'key','key': 50,'state':'up'  ,'modifier':''     ,'character':'2'},"
		"{'type':'key','key': 52,'state':'down','modifier':''     ,'character':'4'},"
		"{'type':'key','key': 52,'state':'up'  ,'modifier':''     ,'character':'4'},"
		"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
		"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
		"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
		"{'type':'key','key': 50,'state':'down','modifier':''     ,'character':'2'},"
		"{'type':'key','key': 50,'state':'up'  ,'modifier':''     ,'character':'2'},"
		"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
		"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
		"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
		"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
		"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
		"{'type':'key','key': 51,'state':'down','modifier':''     ,'character':'3'},"
		"{'type':'key','key': 51,'state':'up'  ,'modifier':''     ,'character':'3'},"
		"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
		"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
		"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
		"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
	"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/edit4_%d.svg");
}

void Edit::test5()
{
	Window window;
		window.size(160,180);
		window.color(Color::TRANSPARENT);
		Label * label;
		Edit  * edit;

		Pane * pane = new Pane(&window);
			pane->border_color(Color::ASH_GRAY);
			pane->thickness(2);
			pane->radius(8);
			pane->color(Color::WHITE_GRAY);
			pane->margin(2);
		
		Column * grid = new Column(pane);

		label = new Label(grid);
			label->text("Login");
			label->text_color(Color::GRAY_DOLPHIN);

		edit = new Edit(grid);
			edit->text("");
			edit->id(123);
			edit->margin(2,10,2,10);

		label = new Label(grid);
			label->text("Password");
			label->text_color(Color::GRAY_DOLPHIN);

		edit = new Edit(grid);
			edit->text("");
			edit->password(true);
			edit->margin(2,10,2,10);

		Label * spacer = new Label(grid);
			spacer->text("");
			spacer->font_size(4);
			spacer->size_policy(SizePolicy::ENLARGE_HEIGHT);

		Button * connect = new Button(grid);
			connect->text("Connect");
			connect->color(Color::DARK_GAINSBORO);
			connect->border_color(Color::BLACK_CAT);
			connect->margin(2,30,10,30);

	#define TOUCH_EVT 1
	#define KEY_EVT 2
	const struct Event
	{
		uint32_t type;
		uint32_t par1;
		uint32_t par2;
		uint32_t par3;
		uint32_t par4;
	} events [] =
	{
		{KEY_EVT,  'R',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'R',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'e',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'e',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'm',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'm',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'i',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'i',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,   9,KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,   9,KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'B',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'B',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'E',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'E',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'R',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'R',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'T',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'T',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,  'H',KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,  'H',KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,   9,KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,   9,KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{KEY_EVT,128248,KeyEvent::KEY_DOWN,KeyEvent::MODIFIER_NONE },{KEY_EVT,128248,KeyEvent::KEY_UP,KeyEvent::MODIFIER_NONE },
		{0}
	};

	int i =0;
	int id = 0;
//while(true)
	//UIManager::desktop()->mainloop();
	UIManager::desktop()->dispatch();
	String test_name;
	while (events[i].type != 0)
	{
		test_name = "";
		if (events[i].type == KEY_EVT)
		{
			if (events[i].par1 != (wchar_t) ReservedKey::KEY_SNAPSHOT)
			{
				UIManager::notifier()->key(events[i].par1, (KeyEvent::KeyState)events[i].par2, (KeyEvent::Modifier)events[i].par3);
			}
			else
			{
				if (events[i].par2 == KeyEvent::KEY_DOWN)
				{
					test_name.print("$(ui.tests)/out/edit5_%d.svg", ++id);
				}
			}
		}
		else if (events[i].type == TOUCH_EVT)
		{
			UIManager::notifier()->touch(events[i].par1, events[i].par2, (TouchEvent::TouchState)events[i].par3);
		}
		UIManager::desktop()->dispatch(test_name);
		i++;
	}
	assert(edit->text() == "BERTH");
}

void Edit::test6()
{
	//UIManager::notifier()->log();
	Window window;
		window.position(80,150);
		window.size(320,180);

	Dim row = 0;
	Grid * scroll_layout = new Grid(&window);
		Edit * edit = new Edit(scroll_layout);
			edit->cell(row++,0);
			edit->text("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed non risus. Suspendisse lectus tortor, dignissim sit amet, adipiscing nec, ultricies sed, dolor. Cras elementum ultrices diam. Maecenas ligula massa, varius a, semper congue, euismod non, mi.");
			edit->place_holder("Enter text");

		edit = new Edit(scroll_layout);
			edit->cell(row++,0);
			edit->text("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed non risus. Suspendisse lectus tortor, dignissim sit amet, adipiscing nec, ultricies sed, dolor. Cras elementum ultrices diam. Maecenas ligula massa, varius a, semper congue, euismod non, mi.");
			edit->place_holder("Enter text");
		
		String script(
		"["
			"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
			"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
			"{'type':'touch','x':220,'y':  4,'state':'move'},"
			"{'type':'touch','x':241,'y': 73,'state':'move'},"
			"{'type':'touch','x':257,'y':141,'state':'move'},"
			"{'type':'touch','x':258,'y':149,'state':'move'},"
			"{'type':'touch','x':253,'y':147,'state':'move'},"
			"{'type':'touch','x':247,'y':160,'state':'move'},"
			"{'type':'touch','x':244,'y':170,'state':'move'},"
			"{'type':'touch','x':238,'y':178,'state':'move'},"
			"{'type':'touch','x':238,'y':194,'state':'move'},"
			"{'type':'touch','x':243,'y':201,'state':'move'},"
			"{'type':'touch','x':247,'y':203,'state':'move'},"
			"{'type':'touch','x':247,'y':200,'state':'down'},"
			"{'type':'touch','x':246,'y':200,'state':'move'},"
			"{'type':'touch','x':239,'y':200,'state':'move'},"
			"{'type':'touch','x':229,'y':199,'state':'move'},"
			"{'type':'touch','x':219,'y':198,'state':'move'},"
			"{'type':'touch','x':209,'y':198,'state':'move'},"
			"{'type':'touch','x':199,'y':198,'state':'move'},"
			"{'type':'touch','x':189,'y':196,'state':'move'},"
			"{'type':'touch','x':181,'y':196,'state':'move'},"
			"{'type':'touch','x':167,'y':196,'state':'move'},"
			"{'type':'touch','x':147,'y':196,'state':'move'},"
			"{'type':'touch','x':128,'y':197,'state':'move'},"
			"{'type':'touch','x':121,'y':197,'state':'move'},"
			"{'type':'touch','x':115,'y':197,'state':'move'},"
			"{'type':'touch','x':107,'y':197,'state':'move'},"
			"{'type':'touch','x': 97,'y':199,'state':'move'},"
			"{'type':'touch','x': 90,'y':200,'state':'move'},"
			"{'type':'touch','x': 86,'y':200,'state':'move'},"
			"{'type':'touch','x': 80,'y':200,'state':'move'},"
			"{'type':'touch','x': 76,'y':200,'state':'move'},"
			"{'type':'touch','x': 74,'y':200,'state':'move'},"
			"{'type':'touch','x': 78,'y':198,'state':'move'},"
			"{'type':'touch','x': 81,'y':197,'state':'move'},"
			"{'type':'touch','x': 85,'y':197,'state':'move'},"
			"{'type':'touch','x': 90,'y':197,'state':'move'},"
			"{'type':'touch','x':114,'y':200,'state':'move'},"
			"{'type':'touch','x':132,'y':202,'state':'move'},"
			"{'type':'touch','x':138,'y':202,'state':'move'},"
			"{'type':'touch','x':142,'y':202,'state':'move'},"
			"{'type':'touch','x':146,'y':202,'state':'move'},"
			"{'type':'touch','x':150,'y':202,'state':'move'},"
			"{'type':'touch','x':156,'y':202,'state':'move'},"
			"{'type':'touch','x':163,'y':202,'state':'move'},"
			"{'type':'touch','x':174,'y':202,'state':'move'},"
			"{'type':'touch','x':182,'y':202,'state':'move'},"
			"{'type':'touch','x':190,'y':202,'state':'move'},"
			"{'type':'touch','x':195,'y':202,'state':'move'},"
			"{'type':'touch','x':199,'y':202,'state':'move'},"
			"{'type':'touch','x':207,'y':201,'state':'move'},"
			"{'type':'touch','x':233,'y':199,'state':'move'},"
			"{'type':'touch','x':264,'y':199,'state':'move'},"
			"{'type':'touch','x':291,'y':199,'state':'move'},"
			"{'type':'touch','x':308,'y':200,'state':'move'},"
			"{'type':'touch','x':316,'y':200,'state':'move'},"
			"{'type':'touch','x':333,'y':200,'state':'move'},"
			"{'type':'touch','x':350,'y':200,'state':'move'},"
			"{'type':'touch','x':360,'y':201,'state':'move'},"
			"{'type':'touch','x':372,'y':202,'state':'move'},"
			"{'type':'touch','x':383,'y':202,'state':'move'},"
			"{'type':'touch','x':389,'y':201,'state':'move'},"
			"{'type':'touch','x':393,'y':200,'state':'move'},"
			"{'type':'touch','x':402,'y':200,'state':'move'},"
			"{'type':'touch','x':407,'y':200,'state':'move'},"
			"{'type':'touch','x':403,'y':200,'state':'move'},"
			"{'type':'touch','x':397,'y':200,'state':'move'},"
			"{'type':'touch','x':391,'y':200,'state':'move'},"
			"{'type':'touch','x':365,'y':200,'state':'move'},"
			"{'type':'touch','x':341,'y':198,'state':'move'},"
			"{'type':'touch','x':320,'y':197,'state':'move'},"
			"{'type':'touch','x':299,'y':196,'state':'move'},"
			"{'type':'touch','x':254,'y':190,'state':'move'},"
			"{'type':'touch','x':220,'y':184,'state':'move'},"
			"{'type':'touch','x':200,'y':181,'state':'move'},"
			"{'type':'touch','x':191,'y':179,'state':'move'},"
			"{'type':'touch','x':191,'y':178,'state':'move'},"
			"{'type':'touch','x':191,'y':178,'state':'move'},"
			"{'type':'touch','x':182,'y':178,'state':'move'},"
			"{'type':'touch','x':159,'y':180,'state':'move'},"
			"{'type':'touch','x':135,'y':184,'state':'move'},"
			"{'type':'touch','x':124,'y':187,'state':'move'},"
			"{'type':'touch','x':120,'y':187,'state':'move'},"
			"{'type':'touch','x':116,'y':187,'state':'move'},"
			"{'type':'touch','x':110,'y':188,'state':'move'},"
			"{'type':'touch','x':106,'y':188,'state':'move'},"
			"{'type':'touch','x': 99,'y':188,'state':'move'},"
			"{'type':'touch','x': 91,'y':189,'state':'move'},"
			"{'type':'touch','x': 83,'y':189,'state':'move'},"
			"{'type':'touch','x': 75,'y':189,'state':'move'},"
			"{'type':'touch','x': 73,'y':189,'state':'move'},"
			"{'type':'touch','x': 77,'y':189,'state':'move'},"
			"{'type':'touch','x': 91,'y':190,'state':'move'},"
			"{'type':'touch','x':122,'y':196,'state':'move'},"
			"{'type':'touch','x':151,'y':201,'state':'move'},"
			"{'type':'touch','x':177,'y':205,'state':'move'},"
			"{'type':'touch','x':180,'y':205,'state':'move'},"
			"{'type':'touch','x':175,'y':205,'state':'move'},"
			"{'type':'touch','x':170,'y':204,'state':'move'},"
			"{'type':'touch','x':166,'y':204,'state':'move'},"
			"{'type':'touch','x':163,'y':203,'state':'move'},"
			"{'type':'touch','x':160,'y':201,'state':'move'},"
			"{'type':'touch','x':160,'y':201,'state':'up'},"
			"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
			"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
			"{'type':'touch','x':162,'y':205,'state':'move'},"
			"{'type':'touch','x':167,'y':216,'state':'move'},"
			"{'type':'touch','x':174,'y':231,'state':'move'},"
			"{'type':'touch','x':175,'y':236,'state':'move'},"
			"{'type':'touch','x':175,'y':246,'state':'move'},"
			"{'type':'touch','x':173,'y':253,'state':'move'},"
			"{'type':'touch','x':173,'y':258,'state':'move'},"
			"{'type':'touch','x':173,'y':264,'state':'move'},"
			"{'type':'touch','x':173,'y':277,'state':'move'},"
			"{'type':'touch','x':173,'y':284,'state':'move'},"
			"{'type':'touch','x':174,'y':287,'state':'move'},"
			"{'type':'touch','x':176,'y':287,'state':'move'},"
			"{'type':'touch','x':178,'y':286,'state':'down'},"
			"{'type':'touch','x':178,'y':286,'state':'up'},"
			"{'type':'touch','x':178,'y':286,'state':'down'},"
			"{'type':'touch','x':179,'y':286,'state':'move'},"
			"{'type':'touch','x':191,'y':286,'state':'move'},"
			"{'type':'touch','x':208,'y':286,'state':'move'},"
			"{'type':'touch','x':222,'y':286,'state':'move'},"
			"{'type':'touch','x':232,'y':286,'state':'move'},"
			"{'type':'touch','x':247,'y':286,'state':'move'},"
			"{'type':'touch','x':267,'y':284,'state':'move'},"
			"{'type':'touch','x':297,'y':284,'state':'move'},"
			"{'type':'touch','x':323,'y':287,'state':'move'},"
			"{'type':'touch','x':344,'y':291,'state':'move'},"
			"{'type':'touch','x':360,'y':292,'state':'move'},"
			"{'type':'touch','x':367,'y':292,'state':'move'},"
			"{'type':'touch','x':371,'y':292,'state':'move'},"
			"{'type':'touch','x':376,'y':292,'state':'move'},"
			"{'type':'touch','x':384,'y':292,'state':'move'},"
			"{'type':'touch','x':392,'y':292,'state':'move'},"
			"{'type':'touch','x':398,'y':292,'state':'move'},"
			"{'type':'touch','x':402,'y':293,'state':'move'},"
			"{'type':'touch','x':406,'y':294,'state':'move'},"
			"{'type':'touch','x':408,'y':295,'state':'move'},"
			"{'type':'touch','x':403,'y':295,'state':'move'},"
			"{'type':'touch','x':401,'y':295,'state':'move'},"
			"{'type':'touch','x':401,'y':295,'state':'move'},"
			"{'type':'touch','x':393,'y':295,'state':'move'},"
			"{'type':'touch','x':379,'y':295,'state':'move'},"
			"{'type':'touch','x':356,'y':295,'state':'move'},"
			"{'type':'touch','x':326,'y':294,'state':'move'},"
			"{'type':'touch','x':278,'y':293,'state':'move'},"
			"{'type':'touch','x':225,'y':287,'state':'move'},"
			"{'type':'touch','x':205,'y':287,'state':'move'},"
			"{'type':'touch','x':193,'y':287,'state':'move'},"
			"{'type':'touch','x':178,'y':287,'state':'move'},"
			"{'type':'touch','x':151,'y':287,'state':'move'},"
			"{'type':'touch','x':120,'y':287,'state':'move'},"
			"{'type':'touch','x': 91,'y':287,'state':'move'},"
			"{'type':'touch','x': 75,'y':287,'state':'move'},"
			"{'type':'touch','x': 73,'y':286,'state':'move'},"
			"{'type':'touch','x': 85,'y':286,'state':'move'},"
			"{'type':'touch','x':112,'y':286,'state':'move'},"
			"{'type':'touch','x':170,'y':290,'state':'move'},"
			"{'type':'touch','x':190,'y':293,'state':'move'},"
			"{'type':'touch','x':194,'y':294,'state':'move'},"
			"{'type':'touch','x':198,'y':294,'state':'move'},"
			"{'type':'touch','x':202,'y':294,'state':'move'},"
			"{'type':'touch','x':207,'y':294,'state':'move'},"
			"{'type':'touch','x':215,'y':294,'state':'move'},"
			"{'type':'touch','x':219,'y':294,'state':'move'},"
			"{'type':'touch','x':223,'y':294,'state':'move'},"
			"{'type':'touch','x':227,'y':294,'state':'move'},"
			"{'type':'touch','x':231,'y':294,'state':'move'},"
			"{'type':'touch','x':229,'y':294,'state':'move'},"
			"{'type':'touch','x':225,'y':294,'state':'move'},"
			"{'type':'touch','x':222,'y':294,'state':'up'},"
			"{'type':'touch','x':223,'y':294,'state':'move'},"
			"{'type':'key','key':127,'state':'down','modifier':''     ,'character':''},"
			"{'type':'key','key':127,'state':'up'  ,'modifier':''     ,'character':''},"
			"{'type':'touch','x':223,'y':294,'state':'down'},"
			"{'type':'touch','x':228,'y':294,'state':'move'},"
			"{'type':'touch','x':240,'y':293,'state':'move'},"
			"{'type':'touch','x':273,'y':289,'state':'move'},"
			"{'type':'touch','x':302,'y':289,'state':'move'},"
			"{'type':'touch','x':319,'y':292,'state':'move'},"
			"{'type':'touch','x':331,'y':292,'state':'move'},"
			"{'type':'touch','x':354,'y':293,'state':'move'},"
			"{'type':'touch','x':385,'y':296,'state':'move'},"
			"{'type':'touch','x':407,'y':300,'state':'move'},"
			"{'type':'touch','x':413,'y':301,'state':'move'},"
			"{'type':'touch','x':415,'y':301,'state':'move'},"
			"{'type':'touch','x':411,'y':300,'state':'move'},"
			"{'type':'touch','x':397,'y':299,'state':'move'},"
			"{'type':'touch','x':371,'y':298,'state':'move'},"
			"{'type':'touch','x':348,'y':298,'state':'move'},"
			"{'type':'touch','x':333,'y':297,'state':'move'},"
			"{'type':'touch','x':309,'y':297,'state':'move'},"
			"{'type':'touch','x':288,'y':297,'state':'move'},"
			"{'type':'touch','x':286,'y':297,'state':'move'},"
			"{'type':'touch','x':290,'y':296,'state':'move'},"
			"{'type':'touch','x':291,'y':296,'state':'up'},"
			"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
			"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
			"{'type':'key','key':8676,'state':'down','modifier':''     ,'character':' '},"
			"{'type':'key','key':8676,'state':'up'  ,'modifier':''     ,'character':' '},"
			"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
			"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
			"{'type':'touch','x':327,'y':295,'state':'move'},"
			"{'type':'touch','x':485,'y':484,'state':'move'},"
		"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/edit6_%d.svg");
}

void Edit::test7()
{
	Window window;
		window.position(0,0);
		window.size(480,100);
		Edit  * edit;
			edit = new Edit(&window);
			edit->max_columns(10);
			edit->max_lines(3);
			edit->text("0\n1\n");

		String script(
		"["
			"{'type':'key','key':0x2192,'state':'down','modifier':''     ,'character':' '},"
			"{'type':'key','key':0x2192,'state':'up'  ,'modifier':''     ,'character':' '},"
			"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
			"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/edit7_%d.svg");
}

void Edit::test8()
{
	//UIManager::notifier()->log();
	// Test clipboard functionality: copy, cut, paste
	Window window;
		window.position(0, 0);
		window.size(480, 100);
		Edit * edit;
		edit = new Edit(&window);
		edit->max_columns(20);
		edit->max_lines(3);
		edit->text("Hello World");

	UIManager::desktop()->dispatch(0);

	UIManager::clipboard()->text("toto");
	assert(UIManager::clipboard()->text() == "toto");

	String pasted;
	UIManager::clipboard()->paste_text(pasted);
	assert(pasted == "toto");

	UIManager::clipboard()->clear();
	assert(UIManager::clipboard()->text() == "");
	

	String script(
	"["
		// Step 1: Screenshot initial state with text "Hello World"
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 2: Move to beginning of text using HOME
		"{'type':'key','key':0x21E4,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x21E4,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 3: Select word "Hello" with Shift+Right Arrow (5 times)
		"{'type':'key','key':0x2B06,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2B06,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 4: Screenshot with "Hello" selected
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 5: Cut the selected word (Ctrl+X)
		"{'type':'key','key':0x2702,'state':'down','modifier':'ctrl'     ,'character':' '},"
		"{'type':'key','key':0x2702,'state':'up'  ,'modifier':'ctrl'     ,'character':' '},"
		
		// Step 6: Screenshot after cut
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 7: Move to middle of remaining text " World" (3 right arrows to position after "Wor")
		"{'type':'key','key':0x2192,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 8: Screenshot at middle position
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 9: Paste the cut word (Ctrl+V)
		"{'type':'key','key':0x1F4CB,'state':'down','modifier':'ctrl'     ,'character':' '},"
		"{'type':'key','key':0x1F4CB,'state':'up'  ,'modifier':'ctrl'     ,'character':' '},"
		
		// Step 10: Screenshot after paste
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 11: Move to near end of text (End key)
		"{'type':'key','key':0x21E5,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x21E5,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 12: Move left 2 positions to position before last character
		"{'type':'key','key':0x2190,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2190,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2190,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x2190,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 13: Screenshot at position near end
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 14: Select word at end with Shift+Right Arrow (3 times to select "rld" or similar)
		"{'type':'key','key':0x2B06,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'down','modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2192,'state':'up'  ,'modifier':'shift'     ,'character':' '},"
		"{'type':'key','key':0x2B06,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 15: Screenshot with word selected
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 16: Copy the selected word (Ctrl+C)
		"{'type':'key','key':0x2398,'state':'down','modifier':'ctrl'     ,'character':' '},"
		"{'type':'key','key':0x2398,'state':'up'  ,'modifier':'ctrl'     ,'character':' '},"
		
		// Step 17: Screenshot after copy
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 18: Move to beginning of text (Home key)
		"{'type':'key','key':0x21E4,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x21E4,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 19: Screenshot at beginning
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '},"
		
		// Step 20: Paste the copied word (Ctrl+V)
		"{'type':'key','key':0x1F4CB,'state':'down','modifier':'ctrl'     ,'character':' '},"
		"{'type':'key','key':0x1F4CB,'state':'up'  ,'modifier':'ctrl'     ,'character':' '},"
		
		// Step 21: Final screenshot with pasted content at beginning
		"{'type':'key','key':0x23F8,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':0x23F8,'state':'up'  ,'modifier':''     ,'character':' '}"
	"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/edit9_%d.svg");
}

void Edit::test9()
{
	//UIManager::notifier()->log();
	Window window;
		window.position(0, 0);
		window.size(480, 480);

		Edit* edit;

		edit = new Edit(&window);
			edit->text(
				"0Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"1Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"2Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"3Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"4Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"5Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"6Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"7Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"8Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"9Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ALorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"BLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"CLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"DLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ELorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"FLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"

				"0Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"1Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"2Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"3Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"4Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"5Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"6Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"7Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"8Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"9Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ALorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"BLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"CLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"DLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ELorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"FLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"

				"0Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"1Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"2Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"3Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"4Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"5Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"6Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"7Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"8Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"9Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ALorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"BLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"CLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"DLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ELorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"FLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"

				"0Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"1Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"2Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"3Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"4Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"5Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"6Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"7Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"8Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"9Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ALorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"BLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"CLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"DLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ELorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"FLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"

				"0Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"1Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"2Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"3Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"4Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"5Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"6Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"7Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"8Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"9Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ALorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"BLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"CLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"DLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ELorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"FLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"

				"0Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"1Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"2Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"3Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"4Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"5Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"6Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"7Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"8Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"9Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ALorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"BLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"CLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"DLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ELorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"FLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"

				"0Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"1Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"2Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"3Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"4Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"5Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"6Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"7Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"8Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"9Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ALorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"BLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"CLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"DLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"ELorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"
				"FLorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.\n"

			);
			edit->max_lines(10);

	UIManager::desktop()->mainloop();
}

void Edit::test10()
{
	Window window;
		Edit * edit = new Edit(&window);
			edit->max_columns(20);
			edit->max_lines(3);
			edit->text("You are beautiful");

	UIManager::desktop()->dispatch("$(ui.tests)/out/edit10_0.svg");
		edit->text("Bonjour");
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit10_1.svg");
		edit->move_cursor(0,3,false);
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit10_2.svg");
		edit->font_size(30);
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit10_3.svg");
}

// Test cursor positioning at the end, beginning, and middle
void Edit::test11()
{
	Window window;
	Edit * edit = new Edit(&window);
	edit->text("Hello World");
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_1.svg");
	edit->cursor_position(-1, false);
	assert(edit->cursor_position() == 11);
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_2.svg");

	edit->cursor_position(0, false);
	assert(edit->cursor_position() == 0);
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_3.svg");

	edit->cursor_position(5, false);
	assert(edit->cursor_position() == 5);
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_4.svg");

	edit->cursor_position(-1, true);
	assert(edit->cursor_position() == 11);
	assert(edit->selection_start() == 5);
	assert(edit->selection_end() == 11);
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_5.svg");

	edit->cursor_position(0, true);
	assert(edit->cursor_position() == 0);
	assert(edit->selection_start() == 0);
	assert(edit->selection_end() == 5);
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_6.svg");

	edit->select_all();
	edit->text("Short");
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_7.svg");
	assert(edit->cursor_position() == 0);
	assert(edit->selection_start() == 0);
	assert(edit->selection_end() == 5);

	edit->text("Much longer text");
	UIManager::desktop()->dispatch("$(ui.tests)/out/edit11_8.svg");
	assert(edit->cursor_position() == 0);
	assert(edit->selection_start() == 0);
	assert(edit->selection_end() == 5);

	{
		Window cursor_window;
		cursor_window.size(240, 80);
		Edit * cursor_edit = new Edit(&cursor_window);
		cursor_edit->max_columns(4);
		cursor_edit->text("2026");
		cursor_edit->select_font();
		Dim expected_width = cursor_edit->m_font->char_size(' ').width_q6() * 4 +
			(TextBox::INSERTION_CURSOR_WIDTH << 6);
		UIManager::desktop()->dispatch();
		assert(cursor_edit->m_text_size.width_q6() == expected_width);
		cursor_edit->cursor_position(-1, false);
		UIManager::desktop()->dispatch();
		assert(cursor_edit->m_cursor_shift.x() == 0);

		Edit * read_only_edit = new Edit(&cursor_window);
		read_only_edit->typing_mode(Entry::TypingMode::READ_ONLY);
		read_only_edit->max_columns(4);
		read_only_edit->text("2026");
		read_only_edit->select_font();
		Dim read_only_width = read_only_edit->m_font->char_size(' ').width_q6() * 4;
		UIManager::desktop()->dispatch();
		assert(read_only_edit->m_text_size.width_q6() == read_only_width);
		read_only_edit->cursor_position(-1, false);
		UIManager::desktop()->dispatch();
		assert(read_only_edit->m_cursor_shift.x() == 0);
	}

	{
		Window multiline_window;
		multiline_window.size(240,80);
		Edit * multiline_read_only = new Edit(&multiline_window);
		multiline_read_only->typing_mode(Entry::TypingMode::READ_ONLY);
		multiline_read_only->max_columns(20);
		multiline_read_only->max_lines(2);
		multiline_read_only->text("first line\nsecond line\nthird line\nfourth line");
		UIManager::desktop()->dispatch();
		assert(multiline_read_only->m_cursor_shift.y() == 0);

		multiline_read_only->cursor_position(-1, false);
		UIManager::desktop()->dispatch();
		assert(multiline_read_only->m_cursor_shift.y() < 0);

		multiline_read_only->cursor_position(0, false);
		UIManager::desktop()->dispatch();
		assert(multiline_read_only->m_cursor_shift.y() == 0);
	}

	{
		Window resize_window;
		resize_window.size(100,80);
		Edit * resized_edit = new Edit(&resize_window);
		resized_edit->max_columns(100);
		resized_edit->text("This is a long input text that extends beyond the field width");
		UIManager::desktop()->dispatch();
		resized_edit->cursor_position(-1, false);
		UIManager::desktop()->dispatch();
		Coord narrow_shift = resized_edit->m_cursor_shift.x();

		resize_window.size(250,80);
		UIManager::desktop()->dispatch();
		assert(resized_edit->m_cursor_shift.x() > narrow_shift);
	}
}

void Edit::test12()
{
	struct TextEventCapture
	{
		uint32_t count = 0;
		String previous_text;
		String text;

		void on_text_changed(Widget * widget, const TextEvent & evt)
		{
			(void)widget;
			count++;
			previous_text = evt.previous_text();
			text = evt.text();
		}
	};

	TextEventCapture text_event_capture;
	Window window;
	Column * layout = new Column(&window);
	List * tasks = new List(layout);
		tasks->selection_mode(ListSelectionMode::LIST_MULTI_SELECTION);
		tasks->size_policy(SizePolicy::ENLARGE_HEIGHT);
		tasks->focusable(false);

	Edit * edit = new Edit(layout);
		edit->text("");
		edit->max_lines(1000);
		edit->max_columns(1000);
		edit->font_size(14);
		edit->bind(&text_event_capture, &TextEventCapture::on_text_changed);
		edit->text("before");
		UIManager::notifier()->dispatch();
		assert(text_event_capture.count == 1);
		assert(text_event_capture.previous_text == String());
		assert(text_event_capture.text == "before");
		edit->text("before");
		UIManager::notifier()->dispatch();
		assert(text_event_capture.count == 1);
		edit->text("after");
		UIManager::notifier()->dispatch();
		assert(text_event_capture.count == 2);
		assert(text_event_capture.previous_text == "before");
		assert(text_event_capture.text == "after");
		edit->focusable(true);
		window.focus_to(edit);
		KeyEvent typed_key('x', KeyEvent::KEY_DOWN);
		edit->on_key(edit, typed_key);
		UIManager::notifier()->dispatch();
		assert(text_event_capture.count == 3);
		assert(text_event_capture.previous_text == "after");
		assert(text_event_capture.text == "xafter");

	Button * button = new Button(layout);
		button->text("Build");

	for (int i = 0; i < 7; i++)
	{
		tasks->append("Build");
	}
	UIManager::desktop()->dispatch();

	assert(button->backclip().y_q6() + button->backclip().height_q6() ==
		window.backclip().y_q6() + window.backclip().height_q6());
}

void Edit::test13()
{
	Window window;
	window.size(240,80);
	Edit * edit = new Edit(&window);
	edit->max_columns(20);
	edit->max_lines(2);
	edit->text("first line\nsecond line\nthird line\nfourth line");
	Button * focus_button = new Button(&window);
	focus_button->position(180, 50);
	focus_button->size(50, 20);
	UIManager::desktop()->dispatch();
	window.focus_to(focus_button);
	assert(focus_button->focused());

	Point wheel_position(edit->m_foreclip.position());
	wheel_position.move_q6(edit->m_foreclip.size().width_q6() / 2, edit->m_foreclip.size().height_q6() / 2);

	UIManager::notifier()->wheel(1, wheel_position);
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(edit->m_cursor_shift.y_q6() < 0);

	window.focus_to(edit);
	edit->max_lines(5);
	edit->text("first line\nsecond line");
	UIManager::desktop()->dispatch();
	assert(edit->m_text_box.content_size().height_q6() <= edit->m_text_foreclip.size().height_q6());

	wheel_position = edit->m_foreclip.position();
	wheel_position.move_q6(edit->m_foreclip.size().width_q6() / 2, edit->m_foreclip.size().height_q6() / 2);
	UIManager::notifier()->wheel(1, wheel_position);
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(edit->m_cursor_shift.y_q6() == 0);

	edit->max_lines(2);
	edit->text("first line\nsecond line\nthird line\nfourth line");
	UIManager::desktop()->dispatch();
	edit->select_text(2, 8);
	UIManager::desktop()->dispatch();
	wheel_position = edit->m_foreclip.position();
	wheel_position.move_q6(edit->m_foreclip.size().width_q6() / 2, edit->m_foreclip.size().height_q6() / 2);
	uint32_t cursor_position = edit->cursor_position();
	uint32_t selection_start = edit->selection_start();
	uint32_t selection_end = edit->selection_end();

	UIManager::notifier()->wheel(1, wheel_position);
	UIManager::notifier()->dispatch();
	UIManager::desktop()->dispatch();
	assert(edit->m_cursor_shift.y_q6() < 0);
	assert(edit->cursor_position() == cursor_position);
	assert(edit->selection_start() == selection_start);
	assert(edit->selection_end() == selection_end);

	int64_t content_height = (int64_t)edit->m_text_box.content_size().height_q6();
	int64_t viewport_height = (int64_t)edit->m_text_foreclip.size().height_q6();
	Coord max_scroll = (Coord)(content_height - viewport_height);
	for (int i = 0; i < 10; i++)
	{
		UIManager::notifier()->wheel(1, wheel_position);
		UIManager::notifier()->dispatch();
	}
	assert(edit->m_cursor_shift.y_q6() == -max_scroll);

	for (int i = 0; i < 10; i++)
	{
		UIManager::notifier()->wheel(-1, wheel_position);
		UIManager::notifier()->dispatch();
	}
	assert(edit->m_cursor_shift.y_q6() == 0);
}

// Verify a single vertical drag starts and updates multiline text selection.
void Edit::test14()
{
	Window window;
	window.size(240,120);
	Edit * edit = new Edit(&window);
	edit->max_lines(2);
	edit->text("first line\nsecond line\nthird line");
	UIManager::desktop()->dispatch();

	Point start(edit->m_text_foreclip.position());
	start.move(3, 3);
	int32_t end_y = start.y() + (int32_t)edit->m_font->real_size().height() + 2;

	UIManager::notifier()->touch(start.x(), start.y(), TouchEvent::TOUCH_DOWN);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(start.x(), end_y, TouchEvent::TOUCH_MOVE);
	UIManager::notifier()->dispatch();
	UIManager::notifier()->touch(start.x(), end_y, TouchEvent::TOUCH_UP);
	UIManager::notifier()->dispatch();

	assert(edit->selection_start() != edit->selection_end());
}

void Edit::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test14();
		test13();
		test12();
		test11();
		test10();
		//test9();
		test8();
		test7();
		test6();
		test5();
		test4();
		test3();
		test2();
		test1();
	}
}
