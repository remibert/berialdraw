#include "berialdraw_imp.hpp"
using namespace berialdraw;

void Button::test1()
{
	Window window;
		window.position(11,19);
		window.size(117,219);
		window.color(Color::BLONDE);

	Button * button = new Button(&window);
	Button * button1 = new Button(&window);
	Button * button2 = new Button(button1);
	new Button(button1);
	new Button(button2);
	new Button(button1);
	new Button(button2);
	Button * button3 = new Button(button2);
	new Button(button1);
	new Button(button3);
	UIManager::desktop()->dispatch();;
}

void Button::test2()
{
	Window window;
		window.position(11,19);
		window.size(117,219);
		window.color(Color::BROWN);

	Button * button = new Button(&window);
	Button * button1 = new Button(&window);
	Button * button2 = new Button(button1);
	new Button(button1);
	new Button(button2);
	new Button(button1);
	new Button(button2);
	Button * button3 = new Button(button2);
	new Button(button1);
	new Button(button3);
	delete button1;

	UIManager::desktop()->dispatch();;
}

void Button::test3()
{
	Window window;
		window.position(11,19);
		window.size(117,219);
		window.color(Color::BROWN);

	Button * button = new Button(&window);
	Button * button1 = new Button(&window);
	Button * button2 = new Button(&window);
	Button * button3 = new Button(&window);
	Button * button4 = new Button(&window);
	Button * button5 = new Button(&window);

	UIManager::desktop()->dispatch();

	delete button1;
	delete button3;
	delete button5;
	delete button4;
	delete button2;
}

void Button::test4()
{
	Button * button;

	uint32_t s = sizeof(Button);

	Window window;
		window.position(0,400);
		window.size(480,80);
		window.color(Color::YELLOW_ORANGE);

		button = new Button(&window);
		 	button->text("Bottom Right");
		 	button->position(245,5);
		  	button->min_size(230,70);
			button->padding(3,3,3,3);
			button->margin(5,5,5,5);
			button->text_align(Align::ALIGN_BOTTOM_RIGHT);
			button->color(Color::DODGER_BLUE, 32);

		button = new Button(&window);
		 	button->text("Bottom Left");
			button->position(245, 5);
			button->min_size(230,70);
			button->padding(3,3,3,3);
			button->margin(5,5,5,5);
			button->text_align(Align::ALIGN_BOTTOM_LEFT);
			button->color(Color::DODGER_BLUE, 32);

		button = new Button(&window);
		 	button->text("Center");
			button->position(245, 5);
			button->min_size(230,70);
			button->padding(3,3,3,3);
			button->margin(5,5,5,5);
			button->color(Color::DODGER_BLUE, 32);

		button = new Button(&window);
		 	button->text("Top Left");
			button->position(245, 5);
			button->min_size(230,70);
			button->padding(3,3,3,3);
			button->margin(5,5,5,5);
			button->text_align(Align::ALIGN_TOP_LEFT);
			button->color(Color::DODGER_BLUE, 32);

		button = new Button(&window);
		 	button->text("Top Right");
			button->position(245, 5);
			button->min_size(230,70);
			button->padding(3,3,3,3);
			button->margin(5,5,5,5);
			button->text_align(Align::ALIGN_TOP_RIGHT);
			button->color(Color::DODGER_BLUE, 32);

		button = new Button(&window);
			button->position(30,30);
			button->text("Press key");
			button->id(124);

	Window window2;
		window2.color(Color::RED_BLOOD);
		window2.position(0,0);
		window2.size(480,400);

		Grid * grid = new Grid(&window2);
			button = new Button(grid);
				button->id(0);
				button->text("%d",button->id());
				button->cell(0,0);
				button->text_align(Align::CENTER);
				button->extend(Extend::EXTEND_ALL);

			button = new Button(grid);
				button->id(1);
				button->text("%d",button->id());
				button->cell(0,1);
				button->text_align(Align::ALIGN_BOTTOM_RIGHT);
				button->extend(Extend::EXTEND_ALL);

			button = new Button(grid);
				button->id(2);
				button->text("%d",button->id());
				button->cell(0,2);
				button->text_align(Align::ALIGN_BOTTOM_LEFT);
				button->extend(Extend::EXTEND_ALL);

			button = new Button(grid);
				button->id(3);
				button->text("%d",button->id());
				button->cell(1,0);
				button->text_align(Align::CENTER);
				button->extend(Extend::EXTEND_HEIGHT);

			button = new Button(grid);
				button->id(4);
				button->text("%d",button->id());
				button->cell(1,1);
				button->text_align(Align::ALIGN_BOTTOM_RIGHT);
				button->extend(Extend::EXTEND_WIDTH);

			button = new Button(grid);
				button->id(5);
				button->text("%d",button->id());
				button->cell(1,2);
				button->text_align(Align::ALIGN_BOTTOM_LEFT);
				button->extend(Extend::EXTEND_NONE);

			button = new Button(grid);
				button->id(6);
				button->text("%d",button->id());
				button->cell(2,0);
				button->text_align(Align::CENTER);
				button->extend(Extend::EXTEND_ALL);

			button = new Button(grid);
				button->id(7);
				button->text("%d",button->id());
				button->cell(2,1);
				button->text_align(Align::ALIGN_TOP_RIGHT);
				button->extend(Extend::EXTEND_ALL);

			button = new Button(grid);
				button->id(8);
				button->text("%d",button->id());
				button->cell(2,2);
				button->text_align(Align::ALIGN_TOP_LEFT);
				button->extend(Extend::EXTEND_ALL);

			button = new Button(grid);
				button->id(9);
				button->text("%d",button->id());
				button->cell(3,0);
				button->text_align(Align::CENTER);
				button->extend(Extend::EXTEND_WIDTH);

			button = new Button(grid);
				button->id(10);
				button->text("%d",button->id());
				button->cell(3,1);
				button->text_align(Align::ALIGN_TOP_RIGHT);
				button->extend(Extend::EXTEND_HEIGHT);

			button = new Button(grid);
				button->id(11);
				button->text("%d",button->id());
				button->cell(3,2);
				button->text_align(Align::ALIGN_TOP_LEFT);
				button->extend(Extend::EXTEND_NONE);
	UIManager::desktop()->dispatch("$(ui.tests)/out/button4.svg");
}

void Button::test5()
{
	Button * button;
	Window window;
		window.position(0,0);
		window.size(200,200);
		window.color(Color::WHITE);

		button = new Button(&window);
			button->position(30,30);
			button->text("Press key");
			button->id(123);

		UIManager::desktop()->dispatch("$(ui.tests)/out/button5_1.svg");
		button->text("Press");
		UIManager::desktop()->dispatch("$(ui.tests)/out/button5_2.svg");
		button->font_size(30);
		UIManager::desktop()->dispatch("$(ui.tests)/out/button5_3.svg");
		button->pressed(true);
		UIManager::desktop()->dispatch("$(ui.tests)/out/button5_4.svg");

		button->color(Color::GREEN);
		button->border_color(Color::BOTTLE_GREEN);
		button->text_color(Color::YELLOW);
		button->thickness(5);
		button->radius(10);
		button->align(Align::CENTER);
		button->padding(25,25,25,25);

	button = dynamic_cast<Button*>(window.search(123));
	if(button)
	{
		button->text("Casted");
		button->color(Color::RED);
		button->border_color(Color::RED_BLOOD);
	}
	UIManager::desktop()->dispatch("$(ui.tests)/out/button5_5.svg");
	UIManager::desktop()->dispatch();
}

void Button::test6()
{
	Window window;
		window.position(0,0);
		window.size(UIManager::renderer()->size());
		Grid * grid = new Grid(&window);
			Pane * rect;
				uint16_t row = 0, column = 0;
				for (uint16_t hue = 0; hue < 360; hue += 15)
				{
					for (uint16_t light = 0; light < 100; light += 5)
					{
						uint32_t color  = Hsl::to_rgb(hue,100,light);
						rect = new Pane(grid);
						rect->cell(row, column);
						rect->color(color);
						rect = new Pane(grid);
						rect->cell(row+1, column);
						rect->color(window.pressed_color(color,true));
						column ++;
					}
					row += 2;
					column = 0;
				}
	UIManager::desktop()->dispatch("$(ui.tests)/out/button6.svg");
}

void test_keyboard(Grid * grid, String & keyboard)
{
#define KEY_LETTER      "\x01"
#define KEY_NUMERIC     "\x02"
#define KEY_SHIFT       "\xE2\xAC\x86" // 0x2B06
#define KEY_ENTER       "\xE2\x86\xA9" // 0x21A9
#define KEY_BACKSPACE   "\xE2\x8C\xAB" // 0x232B
#define KEY_ARROW_LEFT  "\xE2\x86\x90" // 0x2190
#define KEY_ARROW_UP    "\xE2\x86\x91" // 0x2191
#define KEY_ARROW_RIGHT "\xE2\x86\x92" // 0x2192
#define KEY_ARROW_DOWN  "\xE2\x86\x93" // 0x2193
#define KEY_EURO        "\xE2\x82\xAC" // 0x20AC
#define KEY_POUND       "\xC2\xA3"     // 0xA3
#define KEY_YEN         "\xC2\xA5"     // 0xA5
	Grid * keyline;
	Button * button;
	int line = 0;
	int column = 0;
	
	wchar_t key;
	keyline = new Grid(grid);
	keyline->cell(0,0);
	for(int i = 0; i < (int)keyboard.count(); i++)
	{
		key = keyboard.get(i);

		if(key == 0x1F)
		{
			Label * label = new Label(keyline);
			label->cell(0, column);
			column ++;
		}
		else if(key == '\n')
		{
			line++;
			keyline = new Grid(grid);
			keyline->cell(line, 0);
			column = 0;
		}
		else
		{
			button = new Button(keyline);
			button->font_size(28);
			//button->font_size(18);
			if      (key == Utf8::to_int(KEY_LETTER))
			{
				button->font_size(18);
				button->text(" ABC ");
			}
			else if (key == Utf8::to_int(KEY_NUMERIC))
			{
				button->font_size(18);
				button->text(" 123 ");
			}
			else if ( key == Utf8::to_int(KEY_ENTER))
			{
				button->text(" %s ",KEY_ENTER);
			}
			else if (key ==  ' ')
			{
				//button->font_size(28);
				button->text(" ");
				button->size_policy(SizePolicy::ENLARGE_WIDTH);
			}
			else
			{
				button->text(key);
			}
			button->cell(0, column);
			button->radius(7);
			button->thickness_q6(32);
			button->margin(3, 3, 3, 3);
			button->border_color(0xFF7ABBE8);
			button->color(0xFFE7FCFF);
			button->text_color(0xFF0060AF);
			column ++;
		}
	}
}

void Button::test7()
{
	const char * keymap = 
		"{\n"
			"'keys':\n"
			"{\n"
				"'radius':7,\n"
				"'thickness':1,\n"
				"'margins':[3,3,3,3],\n"
				"'font':{'size':28},\n"
				"'colors':\n"
				"{\n"
					"'border'    :0xFF7ABBE8,\n"
					"'background':0xFFE7FCFF,\n"
					"'text'      :0xFF0060AF,\n"
				"}\n"
			"},\n"
			"'specialtkeys':\n"
			"{\n"
				"'radius':7,\n"
				"'thickness':1,\n"
				"'margins':[3,3,3,3],\n"
				"'font':{'size':40},\n"
				"'keys':'\x01\x02',\n"
				"'colors':\n"
				"{\n"
					"'border'    :0xFF7ABBE8,\n"
					"'background':0xFFE7FCFF,\n"
					"'text'      :0xFF0060AF,\n"
				"}\n"
			"},\n"
			"'mappings':\n"
			"[\n"
				"{'shift':{'text':null, 'goto':1}, 'caps':{'text':'123', 'goto':3}, 'mapping':'qwertyuiop\\nasdfghjkl\\'\\n\\u2B06zxcvbnm\\u232B\\n\x02 \\u21A9'},\n"
				"{'shift':{'text':null, 'goto':0}, 'caps':{'text':'123', 'goto':3}, 'mapping':'QWERTYUIOP\\nASDFGHJKL\\'\\n\\u2B06ZXCVBNM\\u232B\\n\x02 \\u21A9'},\n"
				"{'shift':{'text':null, 'goto':3}, 'caps':{'text':'ABC', 'goto':0}, 'mapping':'1234567890\\n-/:;()\\u20AC&@\"\\n\\u2B06.,?!\\'\\u232B\\n\x01 \\u21A9'},\n"
				"{'shift':{'text':null, 'goto':2}, 'caps':{'text':'ABC', 'goto':0}, 'mapping':'[]{}#\x25^*+=\\n_\\\\|~<>$\\u00A3\\u00A5\"\\n\\u2B06.,?!\\'\\u232B\\n\x01 \\u21A9'}\n"
			"]\n"
		"}";
/*


	01234567
	89ABCDEF
	X  <  O


	01234
	56789
	X < O
*/
	Json json;
	json.unserialize(keymap);

	String keyboard_minus(json["mappings"][0]["mapping"]);
	String keyboard_caps (json["mappings"][1]["mapping"]);
	String keyboardNum1 (json["mappings"][2]["mapping"]);
	String keyboardNum2 (json["mappings"][3]["mapping"]);
	String keyboard_digit("123\n456\n789\n" KEY_BACKSPACE "0" KEY_ENTER);

	String keyboard_hexa("123AB\n456CD\n789EF\n" KEY_BACKSPACE "0" KEY_ENTER);

	String keyboard_arrow("\x1F" KEY_ARROW_UP "\x1F" "\n" KEY_ARROW_LEFT KEY_ARROW_DOWN KEY_ARROW_RIGHT);

	String & keyboard = keyboard_minus;
	Window window;
		window.position(0,0);
		window.size(480,240);
		Grid * grid = new Grid(&window);

	//while(1)
	{
		test_keyboard(grid, keyboard_minus);
		UIManager::desktop()->dispatch("$(ui.tests)/out/button7_1.svg");

		{
			Json json;
			
			JsonIterator win(json);
			window.serialize(win);
			{
				File out;
				out.open("$(ui.tests)/out/button7_1.json","w");
				json.serialize(out,1);
			}
		}

		grid->clear(); 
		test_keyboard(grid, keyboard_caps);
		UIManager::desktop()->dispatch("$(ui.tests)/out/button7_2.svg");
		grid->clear(); 

		test_keyboard(grid, keyboardNum1);
		UIManager::desktop()->dispatch("$(ui.tests)/out/button7_3.svg");
		grid->clear(); 

		test_keyboard(grid, keyboardNum2);
		UIManager::desktop()->dispatch("$(ui.tests)/out/button7_4.svg");
		grid->clear(); 
	}
}

class TestButton
{
public:
	
	void on_key(Widget * widget, const KeyEvent & evt)
	{
		bd_printf("Key %c %d\n",evt.key(),(int)evt.state());
	}

	void on_event(Widget * widget, const TouchEvent & evt)
	{
		Label * label = dynamic_cast<Label*>(widget->root()->search(1));
		label->text("%s %d,%d:%d touch",widget->classname(), evt.position().x(),evt.position().y(),evt.state());
	}

	void on_pane(Widget* widget, const TouchEvent& evt)
	{
		Label* label = dynamic_cast<Label*>(widget->root()->search(1));
		label->text("%s %d,%d:%d touch", widget->classname(), evt.position().x(), evt.position().y(), evt.state());
	}

	void on_click(Widget * widget, const ClickEvent & evt)
	{
		Label * label = dynamic_cast<Label*>(widget->root()->search(1));
		label->text("%s clicked",widget->classname());
	}

	void on_quit(Widget * widget, const ClickEvent & evt)
	{
		m_quit = true;
	}

	bool m_quit = false;
};

void Button::test8()
{
	TestButton t;
	Window window;
		window.bind(&t, &TestButton::on_key);
		window.position(13,17);
		window.size(450,319);
		window.color(Color::BROWN,32);
		window.bind(&t, &TestButton::on_event);

	Grid * grid = new Grid(&window);

		Button * button = new Button(grid);
			button->text("Hello");
			//button->position(19,23);
			button->cell(0,0);
			button->bind(&t, &TestButton::on_event);
			button->bind(&t, &TestButton::on_click);
			button->radius(8);
			button->margin(2);
			button->focus_thickness(2);
			button->font_size(15, 20);

		Canvas * canvas = new Canvas(grid);
			// canvas->size(40,40);
			canvas->extend(EXTEND_ALL);
			//canvas->position(20,20);
			canvas->color(Color::LIGHT_BEIGE);
			canvas->cell(0,1);
			canvas->bind(&t, &TestButton::on_event);
			
			Point center(10, 10);

			{
				Cross * cross = new Cross(canvas);
				cross->color(Color::BLACK);
				cross->thickness(3);
				cross->position(center);
				cross->radius(10);
			}

		berialdraw::Pane * pane = new berialdraw::Pane(grid);
			pane->cell(1,0);
			pane->color(Color::GREEN);
			pane->bind(&t, &TestButton::on_pane);

		Label * label = new Label(grid);
			label->cell(1,1);
			label->text_color(Color::ORANGE);
			label->text("label");
			//label->font_size(10);
			label->bind(&t, &TestButton::on_event);
			label->id(1);
			label->font_size(15, 20);

		Button * quit = new Button(grid);
			quit->text("quit");
			quit->cell(2,0);
			quit->bind(&t, &TestButton::on_quit);
			quit->radius(8);
			quit->margin(2);
			quit->focus_thickness(2);
			quit->font_size(15, 20);

	const struct Key
	{
	Coord x;
	Coord y;
	TouchEvent::TouchState state;
	} events [] =
	{
		{163,87,TouchEvent::TOUCH_DOWN},
		{163,87,TouchEvent::TOUCH_UP},
		{20,23,TouchEvent::TOUCH_DOWN},
		{20,23,TouchEvent::TOUCH_UP},
		{225,25,TouchEvent::TOUCH_DOWN},
		{225,25,TouchEvent::TOUCH_UP},
		{231,113,TouchEvent::TOUCH_DOWN},
		{231,113,TouchEvent::TOUCH_UP},
		{21,112,TouchEvent::TOUCH_DOWN},
		{21,112,TouchEvent::TOUCH_UP},
		{246,24,TouchEvent::TOUCH_DOWN},
		{246,24,TouchEvent::TOUCH_UP},
		{459,116,TouchEvent::TOUCH_DOWN},
		{459,116,TouchEvent::TOUCH_UP},
		{17,128,TouchEvent::TOUCH_DOWN},
		{17,128,TouchEvent::TOUCH_UP},
		{230,220,TouchEvent::TOUCH_DOWN},
		{230,220,TouchEvent::TOUCH_UP},
		{241,131,TouchEvent::TOUCH_DOWN},
		{241,131,TouchEvent::TOUCH_UP},
		{458,331,TouchEvent::TOUCH_DOWN},
		{458,331,TouchEvent::TOUCH_UP},
		{309,177,TouchEvent::TOUCH_DOWN},
		{309,177,TouchEvent::TOUCH_UP},
		{427,175,TouchEvent::TOUCH_DOWN},
		{427,175,TouchEvent::TOUCH_UP},
		{273,176,TouchEvent::TOUCH_DOWN},
		{273,176,TouchEvent::TOUCH_UP},

		{128,293,TouchEvent::TOUCH_DOWN},
		{128,293,TouchEvent::TOUCH_UP},
		{0,0,TouchEvent::TOUCH_DOWN},
	};

	int i = 0;	
	const char * label_control[] = 
	{
		"",
		"label",
		"button 163,87:1 touch",
		"button clicked",
		"button 20,23:1 touch",
		"button clicked",
		"button 225,25:1 touch",
		"button clicked",
		"button 231,113:1 touch",
		"button clicked",
		"button 21,112:1 touch",
		"button clicked",
		"canvas 246,24:1 touch",
		"canvas 246,24:0 touch",
		"canvas 459,116:1 touch",
		"canvas 459,116:0 touch",
		"pane 17,128:1 touch",
		"pane 17,128:0 touch",
		"pane 230,220:1 touch",
		"pane 230,220:0 touch",
		"window 241,131:1 touch",
		"window 241,131:0 touch",
		"window 458,331:1 touch",
		"window 458,331:0 touch",
		"label 309,177:1 touch",
		"label 309,177:0 touch",
		"label 427,175:1 touch",
		"label 427,175:0 touch",
		"label 273,176:1 touch",
		"label 273,176:0 touch",
		"label 273,176:0 touch",
		"label 273,176:0 touch",
		"",
	};
	while (t.m_quit == false)
	{
		if (label->text() != "")
		{
			if (events[i].x != 0 && events[i].y != 0)
			{
				if (i>=16)
					i = i;
				UIManager::notifier()->touch(events[i].x, events[i].y, events[i].state);			i++;
				//bd_printf("%d,\"%s\",\n",i, label->text().c_str());
				assert(label->text() == label_control[i]);
			}
		}
		UIManager::desktop()->dispatch();
	}
}

void Button::test9()
{
	Window window;
		window.position(13,17);
		window.size(450,319);
		window.color(Color::BROWN,32);

	Grid * grid = new Grid(&window);
		Button * button = new Button(grid);
			button->cell(0,0);
			button->text("Hello\nWorld\nHave a nice day");
			button->extend(Extend::EXTEND_NONE);

		button = new Button(grid);
			button->cell(0,1);
			button->text("Hello\nWorld\nHave a nice day");
			button->text_align(Align::ALIGN_LEFT);
			button->extend(Extend::EXTEND_NONE);

		button = new Button(grid);
			button->cell(1,0);
			button->text("Hello\nWorld\nHave a nice day");
			button->text_align(Align::ALIGN_RIGHT);
			button->extend(Extend::EXTEND_NONE);

		button = new Button(grid);
			button->cell(1,1);
			button->text("Hello\nWorld\nHave a nice day");
			button->text_align(Align::CENTER);
			button->extend(Extend::EXTEND_NONE);

	UIManager::desktop()->dispatch("$(ui.tests)/out/button9_1.svg");
}

static Button * new_menu_item(Widget * parent, uint32_t hue, const char * menu, const char * icon = 0)
{
	Button * button;
	Label * label;
	Icon * icn;

	uint32_t color = Hsl::to_balanced_color(hue % 360, 100, 90);
	

	button = new Button(parent);
		//button->text("%d",hue);
		button->text(menu);
		button->text_color(Color::GRAY);
		button->text_align(Align::ALIGN_LEFT);
		button->font_size(20);

		button->color(Color::WHITE);
		button->border_color(Color::GRAY);
		button->borders(BOTTOM_BORDER);
		button->extend(Extend::EXTEND_WIDTH);

		button->margin(1);
		// button->padding(15);
		button->thickness(1);
		button->focus_thickness(0);

		button->radius(0);
		if (icon)
		{
			//button->padding(50,0);
			icn = new Icon(button);
				icn->filename(icon);
				icn->align(Align::ALIGN_LEFT);
				icn->color(color);
				icn->icon_color(Color::WHITE);
				icn->margin(3);
				//icn->padding(10);
				icn->radius(100);
				//icn->zoom_q6((64+64));
				Size icon_size = icn->content_size();
				button->padding(0,icon_size.width()+5,0,0);
		}
		label = new Label(button);
			label->text(">");
			label->text_color(Color::GRAY);
			label->text_align(Align::ALIGN_RIGHT);
			label->font_size(button->font_size());
			
	return button;
}

void Button::test10()
{
	//UIManager::notifier()->log();
	Window window;
		window.size(480,480);

	ScrollView * scroll = new ScrollView(&window);
		scroll->align(Align::ALIGN_TOP);
		scroll->scroll_direction(ScrollDirection::SCROLL_VERTICAL);

	Column * main = new Column(scroll);

	uint32_t hue = 0;

	for (Directory directory("$(ui.icons)"); directory.exist(); directory.next())
	{
		if (directory.match("*.icn"))
		{
			Button * button = new_menu_item(main, hue, directory.filename(), directory.full_path());
			hue += 23;
		}
	}

	String script(
	"["
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':'shift','character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':'shift','character':'I'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
	"]");
	UIManager::notifier()->play_script(script, "$(ui.tests)/out/button10_%d.svg");
}

void Button::test11()
{
	Button * button;
	Window window;
		Grid * grid = new Grid(&window);

	for (uint16_t line = 0; line < 4; line ++)
	{
		for (uint16_t column = 0; column < 4; column++)
		{
			button = new Button(grid);
			button->cell(line, column);
			button->color(Color::BISQUE);
			button->border_color(Color::RED);
			button->thickness(line+1);
			button->focus_thickness(1);
			button->focus_color(Color::RED);
			button->radius(10);
			button->focus_gap(column);
			button->focus_color(Color::BROWN);
			button->text("thickness=%d\ngap=%d",line+1,column);
			button->size_policy(SizePolicy::SHRINK_ALL);
			button->text_color(Color::RED_BLOOD);
			button->margin(10);
		}
	}
	
	String script(
	"["
		"{'type':'snapshot','filename':'$(ui.tests)/out/button11_%d.svg'},"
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

	"]");
	UIManager::notifier()->play_script(script, "");
}

void Button::test12()
{
	Button * button;
	Window window;
		window.position(0,0);
		window.size(300,300);
		window.color(Color::WHITE);

		button = new Button(&window);
			button->position(120,120);
			button->text("Press");
			button->id(123);
			button->font_size(40);
			button->color(Color::LIGHT_DAY_BLUE,128);
			button->focus_color(Color::RED);
			button->border_color(Color::OCEAN_BLUE,128);
			button->text_color(Color::NEW_MIDNIGHT_BLUE);
			button->thickness(3);
			button->radius(20);
			button->align(Align::CENTER);
			button->margin(10);
			button->padding(10);

	int id = 0;
	String name;

	for (Dim gap = 0; gap <= 3; gap ++)
	{
		for (Dim thickness = 0; thickness <= 3; thickness ++)
		{
			button->focus_gap(gap);
			button->focus_thickness(thickness);

			button->borders(ALL_BORDERS);
			name.print("$(ui.tests)/out/button12_%d.svg", ++id);
			UIManager::desktop()->dispatch(name);

			button->borders(BOTTOM_BORDER|RIGHT_BORDER|ROUNDED_END);
			name.print("$(ui.tests)/out/button12_%d.svg", ++id);
			UIManager::desktop()->dispatch(name);
		}
	}
}

// Event on dark or light changed
void test13_on_page(Widget * widget, const FocusEvent & focus_event)
{
	Widget * window = widget->root();

	if (window)
	{
		uint16_t id;
		for (id = 100; id < 110; id++)
		{
			Widget * page = window->search(id);
			if (page)
			{
				if (widget->id() + 100 == page->id())
				{
					page->hidden(false);
				}
				else
				{
					page->hidden(true);
				}
			}
		}
	}
}


void Button::test13()
{
	Window window;
	//UIManager::notifier()->log(Notifier::LOG_KEY);

		Column * column = new Column(&window);
		Row * row = new Row(column);
			Button * buttonRef;
			Button * button;
	
			buttonRef = new Button(row);
				buttonRef->text("One");
				buttonRef->borders(Borders::LEFT_BORDER|BOTTOM_BORDER|RIGHT_BORDER | Borders::RIGHT_ANGLE_END);
				buttonRef->color(Color::LIGHT_DAY_BLUE,128);
				buttonRef->border_color(Color::OCEAN_BLUE,128);
				buttonRef->text_color(Color::NEW_MIDNIGHT_BLUE);
				buttonRef->thickness_q6(1);
				buttonRef->radius(11);
				buttonRef->align(Align::CENTER);
				buttonRef->margin(20);

				buttonRef->focus_color(Color::OCEAN_BLUE);
				buttonRef->focus_gap(0);
				buttonRef->focus_thickness(7);


			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Two");
				button->borders(Borders::LEFT_BORDER|TOP_BORDER|RIGHT_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Three");
				button->borders(Borders::LEFT_BORDER|BOTTOM_BORDER|TOP_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Four");
				button->borders(Borders::RIGHT_BORDER|BOTTOM_BORDER|TOP_BORDER | Borders::RIGHT_ANGLE_END);

			row = new Row(column);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Five");
				button->borders(LEFT_BORDER|BOTTOM_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Six");
				button->borders(Borders::LEFT_BORDER|TOP_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Seven");
				button->borders(Borders::RIGHT_BORDER|TOP_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Height");
				button->borders(Borders::RIGHT_BORDER|BOTTOM_BORDER | Borders::RIGHT_ANGLE_END);


			row = new Row(column);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Nine");
				button->borders(BOTTOM_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Ten");
				button->borders(TOP_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Eleven");
				button->borders(RIGHT_BORDER | Borders::RIGHT_ANGLE_END);

			button = new Button(row);
				button->copy(*buttonRef);
				button->text("Thirteen");
				button->borders(LEFT_BORDER | Borders::RIGHT_ANGLE_END);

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
	"]");
	UIManager::notifier()->play_script(script, "$(ui.tests)/out/button13_%d.svg");
}

void Button::test14()
{
	Window window;
		window.color(0xFFF4F4F4);
			Button * button = new Button(&window);
			button->font_size(160);
			button->text("A|$<'path':'.486,682;.597,571;.597,571;.708,682;.708,682;.768,622;.768,622;.657,512;.657,512;.768,401;.768,401;.708,341;.708,341;.597,452;.597,452;.486,341;.486,341;.426,401;.426,401;.537,512;.537,512;.426,622;.426,622;.486,682;~;.384,853;^363,853;.345,844;.345,844;^327,835;.315,819;.315,819;.85,512;.85,512;.315,204;.315,204;^327,188;.345,179;.345,179;^363,170;.384,170;.384,170;.853,170;.853,170;^888,170;.913,195;.913,195;^938,221;.938,256;.938,256;.938,768;.938,768;^938,802;.913,828;.913,828;^888,853;.853,853;.853,853;.384,853;~;.192,512;.384,768;.384,768;.853,768;.853,768;.853,256;.853,256;.384,256;.384,256;.192,512;~;', 'size':{'width':160,'height':160},'color':0xFFFF0000, 'align':'center'>|");
		UIManager::desktop()->dispatch("$(ui.tests)/out/button14_1.svg");

		button->font_size(16);
		button->text("$<'path':'.486,682;.597,571;.597,571;.708,682;.708,682;.768,622;.768,622;.657,512;.657,512;.768,401;.768,401;.708,341;.708,341;.597,452;.597,452;.486,341;.486,341;.426,401;.426,401;.537,512;.537,512;.426,622;.426,622;.486,682;~;.384,853;^363,853;.345,844;.345,844;^327,835;.315,819;.315,819;.85,512;.85,512;.315,204;.315,204;^327,188;.345,179;.345,179;^363,170;.384,170;.384,170;.853,170;.853,170;^888,170;.913,195;.913,195;^938,221;.938,256;.938,256;.938,768;.938,768;^938,802;.913,828;.913,828;^888,853;.853,853;.853,853;.384,853;~;.192,512;.384,768;.384,768;.853,768;.853,768;.853,256;.853,256;.384,256;.384,256;.192,512;~;', 'size':{'width':200,'height':200},'color':0xFFFF0000, 'align':'center'>");
		UIManager::desktop()->dispatch("$(ui.tests)/out/button14_2.svg");
		button->size(400, 400);
		button->size_policy(SizePolicy::NORMAL_SIZE);
		button->extend(Extend::EXTEND_NONE);
}

void Button::test15()
{
	Window window;
		Column * column = new Column(&window);
		Row * row = new Row(column);
			Button * button;
		String name;
		int id = 0;

		for (Borders border = TOP_BORDER; border <= LEFT_BORDER; border = (Borders)(border << 1))
		{ 
			button = new Button(row);
				button->color(Color::LIGHT_DAY_BLUE,128);
				button->border_color(Color::RED,128);
				button->text_color(Color::NEW_MIDNIGHT_BLUE);
				button->thickness(5);
				button->radius(60);
				button->align(Align::CENTER);
				button->margin(100);
				button->focus_color(Color::OCEAN_BLUE);
				button->focus_gap(0);
				button->focus_thickness(10);
				button->text("ROUNDED_END \n RIGHT_ANGLE_WITHOUT_BORDER");
				button->borders(border | ROUNDED_END | RIGHT_ANGLE_WITHOUT_BORDER);
				name.print("$(ui.tests)/out/button15_%d.svg", ++id);
				UIManager::desktop()->dispatch(name);
				delete button;
		}
}

void Button::test16()
{
	Window window;
		Column * column = new Column(&window);
		Row * row = new Row(column);
			Button * button;
		String name;
		int id = 0;

		for (Borders border = TOP_BORDER; border <= LEFT_BORDER; border = (Borders)(border << 1))
		{ 
			button = new Button(row);
				button->color(Color::LIGHT_DAY_BLUE,128);
				button->border_color(Color::RED,128);
				button->text_color(Color::NEW_MIDNIGHT_BLUE);
				button->thickness(5);
				button->radius(60);
				button->align(Align::CENTER);
				button->margin(100);
				button->focus_color(Color::OCEAN_BLUE);
				button->focus_gap(0);
				button->focus_thickness(10);
				button->text("RIGHT_ANGLE_END \n RIGHT_ANGLE_WITHOUT_BORDER");
				button->borders(border | RIGHT_ANGLE_END | RIGHT_ANGLE_WITHOUT_BORDER);
				name.print("$(ui.tests)/out/button16_%d.svg", ++id);
				UIManager::desktop()->dispatch(name);
				delete button;
		}
}

void Button::test17()
{
	Window window;
		Column * column = new Column(&window);
		Row * row = new Row(column);
			Button * button;
		String name;
		int id = 0;

		for (Borders border = TOP_BORDER; border <= LEFT_BORDER; border = (Borders)(border << 1))
		{ 
			button = new Button(row);
				button->text("One");

				button->borders(Borders::LEFT_BORDER|BOTTOM_BORDER|RIGHT_BORDER | Borders::RIGHT_ANGLE_END);
				button->color(Color::LIGHT_DAY_BLUE,128);
				button->border_color(Color::RED,128);
				button->text_color(Color::NEW_MIDNIGHT_BLUE);
				button->thickness(5);
				button->radius(60);
				button->align(Align::CENTER);
				button->margin(100);
				button->focus_color(Color::OCEAN_BLUE);
				button->focus_gap(0);
				button->focus_thickness(10);
				button->text("RIGHT_ANGLE_WITHOUT_BORDER");
				button->borders(border | RIGHT_ANGLE_WITHOUT_BORDER);
				name.print("$(ui.tests)/out/button17_%d.svg", ++id);
				UIManager::desktop()->dispatch(name);
				delete button;
		}
}

void Button::test18()
{
	Button * button;
	Window window;
		window.position(0,0);
		window.size(200,200);
		window.color(Color::WHITE);

		button = new Button(&window);
			button->position(0,0);

		button->color(Color::GREEN);
		button->border_color(Color::BOTTLE_GREEN);
		button->text_color(Color::YELLOW);
		button->thickness(5);
		button->radius(10);
		button->align(Align::CENTER);

		button->text("Casted");
		button->color(Color::RED);
		button->border_color(Color::RED_BLOOD);

	int id = 0;
	String name;
	int size[] = {
		0, 1, 2, 3, 5, 7, 11
	};
	for (int i = 0; i < sizeof(size)/sizeof(int); i++)
	{
		button->thickness(size[i]);
		button->padding(size[i]);
		button->focus_gap(size[i]);
		button->focus_thickness(size[i]);
		name.print("$(ui.tests)/out/button18_%d.svg", ++id);
		UIManager::desktop()->dispatch(name);
	}
}

void Button::test19()
{
	Window window;
	window.color(Color::LIGHT_BEIGE);
	Button* button = new Button(&window);
		button->font_size(32);
		button->text(
			"One|\v|\n\n"
			"|\v|Two|\v|\n\n"
			"|\v|Three|\v|\v|\n\n"
			"|\v|\v|Four|\v|\v|\n\n"
			"|\v|\v|Five|\v|\v|\v|\n\n"
			"|\v|\v|\v|Six|\v|\v|\v|"
		);
	UIManager::desktop()->dispatch("$(ui.tests)/out/button19_1.svg");
}

void Button::test20()
{
	MemoryLeakLog
	Window window;
	Button * button = new Button(&window);
	button->size(24, 38);
	button->thickness(1);
	button->text_align(Align::CENTER);
	button->text("$<'path':'.512,640;.298,426;.298,426;.725,426;.725,426;.512,640;~;','size':{'width':32,'height':32},'align':'center'>");

	Area area;
	area.size().set(24, 38);
	bool in_layout = false;
	button->place(area, in_layout);

	Coord overflow = (Coord)(button->m_text_size.width_q6() - button->m_contentclip.width_q6());
	//assert(button->m_text_foreclip.x_q6() == button->m_contentclip.x_q6() - overflow);
}

class ButtonEventProbe
{
public:
	void on_click(Widget *, const ClickEvent &)
	{
		click_count++;
	}

	void on_key(Widget *, const KeyEvent &)
	{
		key_count++;
	}

	uint32_t click_count = 0;
	uint32_t key_count = 0;
};

void Button::test21()
{
	const uint32_t colors[] =
	{
		Hsl::to_rgb(0, 85, 58),
		Hsl::to_rgb(115, 75, 52),
		Hsl::to_rgb(220, 85, 58),
		Hsl::to_rgb(35, 90, 58)
	};
	int id = 1;
	String name;

	for (int theme = 0; theme < 2; theme++)
	{
		bool dark = theme == 1;
		bool appearance_loaded = UIManager::colors()->appearance(dark ? "dark" : "light");
		if (appearance_loaded == false)
		{
			bd_printf("Unable to load %s appearance for button21 test\n", dark ? "dark" : "light");
		}
		assert(appearance_loaded);

		ButtonEventProbe event_probe;
		Window window;
		window.size(600, 280);
		Column * column = new Column(&window);
		Row * active_row = new Row(column);
		Row * disabled_row = new Row(column);
		Row * normal_row = new Row(column);
		Button * normal_button = nullptr;
		Button * normal_disabled = nullptr;

		for (int index = 0; index < 4; index++)
		{
			Button * active = new Button(active_row);
			active->text("Actif");
			active->color(colors[index]);
			active->focusable(false);
			assert(active->stated_color(colors[index], 0) == colors[index]);

			Button * disabled = new Button(disabled_row);
			disabled->text("Désactivé");
			disabled->color(colors[index]);
			disabled->enabled(false);
			disabled->focusable(false);

			uint32_t gray = Hsl::to_gray(colors[index]);
			uint32_t tint = dark ? Color::BLACK : Color::WHITE;
			uint32_t expected = (Hsl::add_color(gray, tint, 40) & 0x00FFFFFF) | (colors[index] & 0xFF000000);
			assert(disabled->stated_color(colors[index], 0) == expected);

			uint32_t text_color = UIManager::colors()->color(Color::BUTTON_TEXT_COLOR);
			uint32_t expected_text = Hsl::add_color(Hsl::to_gray(text_color), tint, 40);
			assert(disabled->stated_color(text_color, 0) == expected_text);
		}

		normal_button = new Button(normal_row);
		normal_button->text("Normal");
		normal_button->focusable(true);

		normal_disabled = new Button(normal_row);
		normal_disabled->text("Désactivé");
		normal_disabled->focusable(true);
		normal_disabled->enabled(false);
		normal_disabled->bind(&event_probe, &ButtonEventProbe::on_click);
		normal_disabled->bind(&event_probe, &ButtonEventProbe::on_key);

		name.print("$(ui.tests)/out/button21_%d.svg",id++);
		UIManager::desktop()->dispatch(name);

		normal_button->focus_to(normal_button);
		assert(normal_button->focused());
		normal_disabled->focus_to(normal_disabled);
		assert(normal_disabled->focused() == false);
		normal_button->enabled(false);
		assert(normal_button->focused() == false);

		UIManager::notifier()->click(0, 0, normal_disabled);
		UIManager::notifier()->key('x', KeyEvent::KEY_DOWN);
		UIManager::notifier()->dispatch();
		assert(event_probe.click_count == 0);
		assert(event_probe.key_count == 0);

		normal_button->enabled(true);
		assert(normal_button->focused());
		normal_disabled->enabled(true);
		assert(normal_button->focused());
		normal_button->enabled(false);
		assert(normal_disabled->focused());
	}

	UIManager::colors()->appearance("light");
}

void Button::test22()
{
	MemoryLeakLog
	Window window;
	Spacer * spacer;
	Row * row;
	Button * button;
	Column * column = new Column(&window);
		row = new Row(column);
		button = new Button(row);
			button->text("$<'path':'.512,640;.298,426;.298,426;.725,426;.725,426;.512,640;~','size':{'width':32,'height':32},'align':'center'>");
			spacer = new Spacer(row);
			spacer->direction(SpacerDirection::HORIZONTAL);

		row = new Row(column);
		button = new Button(row);
			button->text("$<'path': '.512,938;^424,938;.346,904;.346,904;^268,871;.210,813;.210,813;^152,755;.119,677;.119,677;^85,599;.85,512;.85,512;^85,423;.119,345;.119,345;^154,267;.213,210;.213,210;^273,152;.352,119;.352,119;^430,85;.520,85;.520,85;^605,85;.681,114;.681,114;^757,144;.814,195;.814,195;^871,247;.905,318;.905,318;^938,389;.938,471;.938,471;^938,594;.864,659;.864,659;^789,724;.682,725;.682,725;.603,725;.603,725;^594,725;.590,730;.590,730;^586,736;.586,742;.586,742;^586,755;.602,779;.602,779;^619,802;.619,834;.619,834;^619,887;.589,913;.589,913;^560,938;.512,938;~;.323,536;^341,518;.341,490;.341,490;^341,462;.323,445;.323,445;^305,427;.277,426;.277,426;^249,426;.231,445;.231,445;^214,463;.213,490;.213,490;^212,517;.231,536;.231,536;^250,555;.277,554;.277,554;^303,554;.323,536;.323,536;.323,536;~;.451,366;^469,347;.469,320;.469,320;^469,292;.451,274;.451,274;^433,256;.405,256;.405,256;^377,255;.359,274;.359,274;^342,293;.341,320;.341,320;^340,346;.359,365;.359,365;^378,384;.405,384;.405,384;^431,383;.451,365;.451,365;.451,366;~;.664,366;^682,347;.682,320;.682,320;^682,292;.664,274;.664,274;^646,256;.618,256;.618,256;^590,255;.573,274;.573,274;^555,293;.554,320;.554,320;^553,346;.573,365;.573,365;^592,384;.618,384;.618,384;^645,383;.664,365;.664,365;.664,366;~;.792,536;^810,518;.810,490;.810,490;^810,462;.792,444;.792,444;^773,426;.746,426;.746,426;^719,427;.701,444;.701,444;^682,462;.682,490;.682,490;^682,519;.701,536;.701,536;^719,553;.746,554;.746,554;^773,555;.792,536;.792,536;.792,536;~;.512,853;^521,853;.527,847;.527,847;^532,842;.533,834;.533,834;^533,819;.517,799;.517,799;^500,779;.501,738;.501,738;^501,693;.532,666;.532,666;^563,639;.608,640;.608,640;.682,640;.682,640;^753,640;.802,599;.802,599;^852,558;.853,471;.853,471;^853,342;.754,256;.754,256;^656,170;.520,170;.520,170;^375,170;.273,269;.273,269;^170,368;.170,512;.170,512;^170,653;.270,753;.270,753;^370,853;.512,853;~','size':{'width':32,'height':32},'align':'center'>");
			spacer = new Spacer(row);
			spacer->direction(SpacerDirection::HORIZONTAL);

		row = new Row(column);
		button = new Button(row);
			button->text("$<'path': '.308,673;^277,642;.277,597;.277,597;^277,552;.308,521;.308,521;^339,490;.384,490;.384,490;^428,491;.459,521;.459,521;^491,551;.490,597;.490,597;^489,642;.459,673;.459,673;^430,703;.384,704;.384,704;^337,704;.308,673;~;.213,938;^177,938;.153,913;.153,913;^128,888;.128,853;.128,853;.128,256;.128,256;^128,221;.153,195;.153,195;^178,170;.213,170;.213,170;.256,170;.256,170;.256,85;.256,85;.341,85;.341,85;.341,170;.341,170;.682,170;.682,170;.682,85;.682,85;.768,85;.768,85;.768,170;.768,170;.810,170;.810,170;^846,170;.870,195;.870,195;^896,221;.896,256;.896,256;.896,853;.896,853;^896,888;.870,913;.870,913;^845,938;.810,938;.810,938;.213,938;~;.213,853;.810,853;.810,853;.810,426;.810,426;.213,426;.213,426;.213,853;~;.213,341;.810,341;.810,341;.810,256;.810,256;.213,256;.213,256;.213,341;.213,341;.213,256;.213,256;.213,341;~','size':{'width':32,'height':32},'align':'center'>");
			spacer = new Spacer(row);
			spacer->direction(SpacerDirection::HORIZONTAL);

		spacer = new Spacer(column);
		spacer->direction(SpacerDirection::VERTICAL);

	UIManager::desktop()->dispatch("$(ui.tests)/out/button22_1.svg");
}

void Button::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test22();
		test21();
		test20();
		test19();
		test18();
		test17();
		test16();
		test15();
		test14();
		test13();
		test12();
		test11();
		test10();
		test9();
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

