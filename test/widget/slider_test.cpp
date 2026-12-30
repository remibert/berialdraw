#include "berialdraw_imp.hpp"
using namespace berialdraw;


void Slider::test1()
{
	//UIManager::notifier()->log();
	Window window;
		window.position(43,37);
		window.size(240,240);

	Grid * main_layout = new Grid(&window);
	Slider * slider;
	int id = 0;

	{
		Grid * row_layout = new Grid(main_layout);
		row_layout->cell(0,0);
		for (int row = 0; row < 3; row ++)
		{
			slider = new Slider(row_layout);
				slider->cell(row,0);
				slider->id(++id);
				slider->extend(Extend::EXTEND_WIDTH);
				slider->value(45+(4*row));
				slider->min_value(0);
				slider->max_value(100);
				slider->step_value(10);
				switch(row)
				{
				case 0 : slider->align(Align::ALIGN_TOP);break;
				case 1 : slider->align(Align::CENTER);break;
				case 2 : slider->align(Align::ALIGN_BOTTOM);break;
				}
		}
	}
	{
		Grid * column_layout = new Grid(main_layout);
		column_layout->cell(0,1);
		for (int column = 0; column < 3; column ++)
		{
			slider = new Slider(column_layout);
				slider->cell(0,column);
				slider->extend(Extend::EXTEND_HEIGHT);
				slider->id(++id);
				slider->value(45+(4*column));
				slider->min_value(0);
				slider->max_value(100);
				slider->step_value(10);
				switch(column)
				{
				case 0 : slider->align(Align::ALIGN_LEFT);break;
				case 1 : slider->align(Align::CENTER);break;
				case 2 : slider->align(Align::ALIGN_RIGHT);break;
				}
		}
	}

//UIManager::desktop()->mainloop();
	
	String script(
	"["
		"{'type':'touch','x':360,'y':  6,'state':'move'},"
		"{'type':'touch','x':325,'y': 15,'state':'move'},"
		"{'type':'touch','x':304,'y': 11,'state':'move'},"
		"{'type':'touch','x':294,'y':  4,'state':'move'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':175,'y': 17,'state':'move'},"
		"{'type':'touch','x':126,'y': 30,'state':'move'},"
		"{'type':'touch','x': 94,'y': 39,'state':'move'},"
		"{'type':'touch','x': 79,'y': 46,'state':'move'},"
		"{'type':'touch','x': 80,'y': 49,'state':'move'},"
		"{'type':'touch','x': 89,'y': 49,'state':'move'},"
		"{'type':'touch','x': 91,'y': 49,'state':'down'},"
		"{'type':'touch','x': 93,'y': 49,'state':'move'},"
		"{'type':'touch','x':100,'y': 49,'state':'move'},"
		"{'type':'touch','x':111,'y': 50,'state':'move'},"
		"{'type':'touch','x':120,'y': 51,'state':'move'},"
		"{'type':'touch','x':128,'y': 51,'state':'move'},"
		"{'type':'touch','x':137,'y': 51,'state':'move'},"
		"{'type':'touch','x':149,'y': 51,'state':'move'},"
		"{'type':'touch','x':160,'y': 51,'state':'move'},"
		"{'type':'touch','x':165,'y': 52,'state':'move'},"
		"{'type':'touch','x':169,'y': 52,'state':'move'},"
		"{'type':'touch','x':171,'y': 52,'state':'move'},"
		"{'type':'touch','x':164,'y': 51,'state':'move'},"
		"{'type':'touch','x':144,'y': 51,'state':'move'},"
		"{'type':'touch','x':107,'y': 51,'state':'move'},"
		"{'type':'touch','x': 62,'y': 50,'state':'move'},"
		"{'type':'touch','x': 29,'y': 50,'state':'move'},"
		"{'type':'touch','x':  3,'y': 50,'state':'move'},"
		"{'type':'touch','x':  5,'y': 53,'state':'up'},"
		"{'type':'touch','x': 21,'y': 66,'state':'move'},"
		"{'type':'touch','x': 34,'y': 84,'state':'move'},"
		"{'type':'touch','x': 41,'y':102,'state':'move'},"
		"{'type':'touch','x': 47,'y':121,'state':'move'},"
		"{'type':'touch','x': 52,'y':131,'state':'move'},"
		"{'type':'touch','x': 54,'y':133,'state':'move'},"
		"{'type':'touch','x': 57,'y':135,'state':'move'},"
		"{'type':'touch','x': 60,'y':140,'state':'move'},"
		"{'type':'touch','x': 63,'y':147,'state':'move'},"
		"{'type':'touch','x': 66,'y':154,'state':'move'},"
		"{'type':'touch','x': 68,'y':156,'state':'move'},"
		"{'type':'touch','x': 72,'y':160,'state':'move'},"
		"{'type':'touch','x': 73,'y':161,'state':'down'},"
		"{'type':'touch','x': 80,'y':161,'state':'move'},"
		"{'type':'touch','x':111,'y':161,'state':'move'},"
		"{'type':'touch','x':136,'y':161,'state':'move'},"
		"{'type':'touch','x':150,'y':161,'state':'move'},"
		"{'type':'touch','x':159,'y':161,'state':'move'},"
		"{'type':'touch','x':159,'y':161,'state':'move'},"
		"{'type':'touch','x':150,'y':161,'state':'move'},"
		"{'type':'touch','x':120,'y':160,'state':'move'},"
		"{'type':'touch','x': 63,'y':156,'state':'move'},"
		"{'type':'touch','x': 32,'y':154,'state':'move'},"
		"{'type':'touch','x': 14,'y':153,'state':'move'},"
		"{'type':'touch','x':  5,'y':153,'state':'move'},"
		"{'type':'touch','x':  2,'y':154,'state':'up'},"
		"{'type':'touch','x':  3,'y':154,'state':'move'},"
		"{'type':'touch','x': 75,'y':153,'state':'move'},"
		"{'type':'touch','x':110,'y':154,'state':'move'},"
		"{'type':'touch','x':125,'y':154,'state':'move'},"
		"{'type':'touch','x':133,'y':154,'state':'move'},"
		"{'type':'touch','x':139,'y':150,'state':'move'},"
		"{'type':'touch','x':158,'y':140,'state':'move'},"
		"{'type':'touch','x':172,'y':132,'state':'move'},"
		"{'type':'touch','x':173,'y':130,'state':'down'},"
		"{'type':'touch','x':173,'y':129,'state':'move'},"
		"{'type':'touch','x':173,'y':121,'state':'move'},"
		"{'type':'touch','x':173,'y':102,'state':'move'},"
		"{'type':'touch','x':173,'y': 89,'state':'move'},"
		"{'type':'touch','x':173,'y': 77,'state':'move'},"
		"{'type':'touch','x':174,'y': 65,'state':'move'},"
		"{'type':'touch','x':174,'y': 55,'state':'move'},"
		"{'type':'touch','x':174,'y': 47,'state':'move'},"
		"{'type':'touch','x':174,'y': 43,'state':'move'},"
		"{'type':'touch','x':173,'y': 43,'state':'move'},"
		"{'type':'touch','x':173,'y': 47,'state':'move'},"
		"{'type':'touch','x':173,'y': 62,'state':'move'},"
		"{'type':'touch','x':171,'y':110,'state':'move'},"
		"{'type':'touch','x':171,'y':141,'state':'move'},"
		"{'type':'touch','x':171,'y':159,'state':'move'},"
		"{'type':'touch','x':171,'y':188,'state':'move'},"
		"{'type':'touch','x':171,'y':223,'state':'move'},"
		"{'type':'touch','x':172,'y':247,'state':'move'},"
		"{'type':'touch','x':173,'y':253,'state':'move'},"
		"{'type':'touch','x':174,'y':258,'state':'move'},"
		"{'type':'touch','x':174,'y':270,'state':'move'},"
		"{'type':'touch','x':174,'y':277,'state':'move'},"
		"{'type':'touch','x':175,'y':280,'state':'move'},"
		"{'type':'touch','x':176,'y':278,'state':'move'},"
		"{'type':'touch','x':178,'y':265,'state':'move'},"
		"{'type':'touch','x':184,'y':241,'state':'move'},"
		"{'type':'touch','x':188,'y':209,'state':'move'},"
		"{'type':'touch','x':190,'y':186,'state':'move'},"
		"{'type':'touch','x':191,'y':171,'state':'move'},"
		"{'type':'touch','x':190,'y':165,'state':'move'},"
		"{'type':'touch','x':190,'y':163,'state':'move'},"
		"{'type':'touch','x':190,'y':150,'state':'move'},"
		"{'type':'touch','x':190,'y':136,'state':'move'},"
		"{'type':'touch','x':188,'y':128,'state':'move'},"
		"{'type':'touch','x':188,'y':124,'state':'move'},"
		"{'type':'touch','x':188,'y':120,'state':'move'},"
		"{'type':'touch','x':186,'y':120,'state':'move'},"
		"{'type':'touch','x':186,'y':120,'state':'up'},"
		"{'type':'touch','x':186,'y':120,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':207,'y':114,'state':'move'},"
		"{'type':'touch','x':223,'y':111,'state':'move'},"
		"{'type':'touch','x':226,'y':108,'state':'move'},"
		"{'type':'touch','x':223,'y':106,'state':'move'},"
		"{'type':'touch','x':223,'y':105,'state':'down'},"
		"{'type':'touch','x':223,'y':105,'state':'up'},"
		"{'type':'touch','x':229,'y':103,'state':'move'},"
		"{'type':'touch','x':235,'y':102,'state':'move'},"
		"{'type':'touch','x':241,'y':108,'state':'move'},"
		"{'type':'touch','x':243,'y':131,'state':'move'},"
		"{'type':'touch','x':229,'y':181,'state':'move'},"
		"{'type':'touch','x':225,'y':210,'state':'move'},"
		"{'type':'touch','x':225,'y':213,'state':'move'},"
		"{'type':'touch','x':235,'y':217,'state':'move'},"
		"{'type':'touch','x':246,'y':219,'state':'move'},"
		"{'type':'touch','x':255,'y':219,'state':'move'},"
		"{'type':'touch','x':259,'y':219,'state':'move'},"
		"{'type':'touch','x':263,'y':222,'state':'move'},"
		"{'type':'touch','x':266,'y':225,'state':'move'},"
		"{'type':'touch','x':268,'y':228,'state':'move'},"
		"{'type':'touch','x':270,'y':230,'state':'move'},"
		"{'type':'touch','x':270,'y':230,'state':'down'},"
		"{'type':'touch','x':270,'y':230,'state':'up'},"
		"{'type':'touch','x':224,'y':222,'state':'move'},"
		"{'type':'touch','x':182,'y':213,'state':'move'},"
		"{'type':'touch','x':171,'y':211,'state':'move'},"
		"{'type':'touch','x':163,'y':206,'state':'move'},"
		"{'type':'touch','x':150,'y':195,'state':'move'},"
		"{'type':'touch','x':144,'y':187,'state':'move'},"
		"{'type':'touch','x':137,'y':178,'state':'move'},"
		"{'type':'touch','x':135,'y':170,'state':'move'},"
		"{'type':'touch','x':135,'y':166,'state':'move'},"
		"{'type':'touch','x':134,'y':160,'state':'move'},"
		"{'type':'touch','x':134,'y':157,'state':'down'},"
		"{'type':'touch','x':134,'y':157,'state':'up'},"
		"{'type':'touch','x':134,'y':154,'state':'move'},"
		"{'type':'touch','x':134,'y':135,'state':'move'},"
		"{'type':'touch','x':130,'y': 93,'state':'move'},"
		"{'type':'touch','x':128,'y': 83,'state':'move'},"
		"{'type':'touch','x':127,'y': 77,'state':'move'},"
		"{'type':'touch','x':124,'y': 67,'state':'move'},"
		"{'type':'touch','x':122,'y': 58,'state':'move'},"
		"{'type':'touch','x':121,'y': 53,'state':'move'},"
		"{'type':'touch','x':121,'y': 48,'state':'move'},"
		"{'type':'touch','x':121,'y': 47,'state':'down'},"
		"{'type':'touch','x':121,'y': 47,'state':'up'},"
		"{'type':'touch','x':121,'y': 76,'state':'move'},"
		"{'type':'touch','x': 76,'y':222,'state':'move'},"
		"{'type':'touch','x': 22,'y':348,'state':'move'},"
		"{'type':'touch','x': 14,'y':378,'state':'move'},"
		"{'type':'touch','x': 14,'y':377,'state':'move'},"
		"{'type':'touch','x': 18,'y':364,'state':'move'},"
		"{'type':'touch','x': 52,'y':311,'state':'move'},"
		"{'type':'touch','x': 77,'y':277,'state':'move'},"
		"{'type':'touch','x': 81,'y':270,'state':'move'},"
		"{'type':'touch','x': 80,'y':268,'state':'move'},"
		"{'type':'touch','x': 75,'y':266,'state':'move'},"
		"{'type':'touch','x': 69,'y':265,'state':'move'},"
		"{'type':'touch','x': 65,'y':265,'state':'move'},"
		"{'type':'touch','x': 65,'y':265,'state':'down'},"
		"{'type':'touch','x': 65,'y':265,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':111,'y':300,'state':'move'},"
		"{'type':'touch','x':144,'y':331,'state':'move'},"
		"{'type':'touch','x':172,'y':378,'state':'move'},"
		"{'type':'touch','x':175,'y':389,'state':'move'},"
		"{'type':'touch','x':175,'y':397,'state':'move'},"
		"{'type':'touch','x':181,'y':399,'state':'move'},"
		"{'type':'touch','x':211,'y':422,'state':'move'},"
		"{'type':'touch','x':255,'y':465,'state':'move'},"
		"{'type':'touch','x':270,'y':483,'state':'move'},"
	"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/slider1_%d.svg");
}

void Slider::test2()
{
	//UIManager::notifier()->log();
	Window window;
		window.position(43,37);
		window.size(240,240);

	Grid * main_layout = new Grid(&window);
	Slider * slider;
	int id = 0;

	{
		Grid * row_layout = new Grid(main_layout);
		row_layout->cell(0,0);
		for (int row = 0; row < 3; row ++)
		{
			slider = new Slider(row_layout);
				slider->cell(row,0);
				slider->id(++id);
				slider->extend(Extend::EXTEND_WIDTH);
				slider->value(45+(4*row));
				slider->radius(0);
				slider->track_size(20);
				slider->handle_size(16);
				slider->track_color(Color::LIGHT_JADE);
				slider->handle_color(Color::GREEN_PEPPER);
				slider->min_value(0);
				slider->max_value(100);
				slider->step_value(10);
				switch(row)
				{
				case 0 : slider->align(Align::ALIGN_TOP);break;
				case 1 : slider->align(Align::CENTER);break;
				case 2 : slider->align(Align::ALIGN_BOTTOM);break;
				}
		}
	}
	{
		Grid * column_layout = new Grid(main_layout);
		column_layout->cell(0,1);
		for (int column = 0; column < 3; column ++)
		{
			slider = new Slider(column_layout);
				slider->cell(0,column);
				slider->extend(Extend::EXTEND_HEIGHT);
				slider->id(++id);
				slider->value(45+(4*column));
				slider->min_value(0);
				slider->max_value(100);
				slider->step_value(10);

				slider->radius(10);
				slider->track_size(20);
				slider->handle_size(16);
				slider->track_color(Color::WATER);
				slider->handle_color(Color::CRYSTAL_BLUE);

				switch(column)
				{
				case 0 : slider->align(Align::ALIGN_LEFT);break;
				case 1 : slider->align(Align::CENTER);break;
				case 2 : slider->align(Align::ALIGN_RIGHT);break;
				}
		}
	}

	//UIManager::desktop()->mainloop();
	
	String script(
	"["
		"{'type':'touch','x':360,'y':  6,'state':'move'},"
		"{'type':'touch','x':325,'y': 15,'state':'move'},"
		"{'type':'touch','x':304,'y': 11,'state':'move'},"
		"{'type':'touch','x':294,'y':  4,'state':'move'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8592,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8593,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
		"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':175,'y': 17,'state':'move'},"
		"{'type':'touch','x':126,'y': 30,'state':'move'},"
		"{'type':'touch','x': 94,'y': 39,'state':'move'},"
		"{'type':'touch','x': 79,'y': 46,'state':'move'},"
		"{'type':'touch','x': 80,'y': 49,'state':'move'},"
		"{'type':'touch','x': 89,'y': 49,'state':'move'},"
		"{'type':'touch','x': 91,'y': 49,'state':'down'},"
		"{'type':'touch','x': 93,'y': 49,'state':'move'},"
		"{'type':'touch','x':100,'y': 49,'state':'move'},"
		"{'type':'touch','x':111,'y': 50,'state':'move'},"
		"{'type':'touch','x':120,'y': 51,'state':'move'},"
		"{'type':'touch','x':128,'y': 51,'state':'move'},"
		"{'type':'touch','x':137,'y': 51,'state':'move'},"
		"{'type':'touch','x':149,'y': 51,'state':'move'},"
		"{'type':'touch','x':160,'y': 51,'state':'move'},"
		"{'type':'touch','x':165,'y': 52,'state':'move'},"
		"{'type':'touch','x':169,'y': 52,'state':'move'},"
		"{'type':'touch','x':171,'y': 52,'state':'move'},"
		"{'type':'touch','x':164,'y': 51,'state':'move'},"
		"{'type':'touch','x':144,'y': 51,'state':'move'},"
		"{'type':'touch','x':107,'y': 51,'state':'move'},"
		"{'type':'touch','x': 62,'y': 50,'state':'move'},"
		"{'type':'touch','x': 29,'y': 50,'state':'move'},"
		"{'type':'touch','x':  3,'y': 50,'state':'move'},"
		"{'type':'touch','x':  5,'y': 53,'state':'up'},"
		"{'type':'touch','x': 21,'y': 66,'state':'move'},"
		"{'type':'touch','x': 34,'y': 84,'state':'move'},"
		"{'type':'touch','x': 41,'y':102,'state':'move'},"
		"{'type':'touch','x': 47,'y':121,'state':'move'},"
		"{'type':'touch','x': 52,'y':131,'state':'move'},"
		"{'type':'touch','x': 54,'y':133,'state':'move'},"
		"{'type':'touch','x': 57,'y':135,'state':'move'},"
		"{'type':'touch','x': 60,'y':140,'state':'move'},"
		"{'type':'touch','x': 63,'y':147,'state':'move'},"
		"{'type':'touch','x': 66,'y':154,'state':'move'},"
		"{'type':'touch','x': 68,'y':156,'state':'move'},"
		"{'type':'touch','x': 72,'y':160,'state':'move'},"
		"{'type':'touch','x': 73,'y':161,'state':'down'},"
		"{'type':'touch','x': 80,'y':161,'state':'move'},"
		"{'type':'touch','x':111,'y':161,'state':'move'},"
		"{'type':'touch','x':136,'y':161,'state':'move'},"
		"{'type':'touch','x':150,'y':161,'state':'move'},"
		"{'type':'touch','x':159,'y':161,'state':'move'},"
		"{'type':'touch','x':159,'y':161,'state':'move'},"
		"{'type':'touch','x':150,'y':161,'state':'move'},"
		"{'type':'touch','x':120,'y':160,'state':'move'},"
		"{'type':'touch','x': 63,'y':156,'state':'move'},"
		"{'type':'touch','x': 32,'y':154,'state':'move'},"
		"{'type':'touch','x': 14,'y':153,'state':'move'},"
		"{'type':'touch','x':  5,'y':153,'state':'move'},"
		"{'type':'touch','x':  2,'y':154,'state':'up'},"
		"{'type':'touch','x':  3,'y':154,'state':'move'},"
		"{'type':'touch','x': 75,'y':153,'state':'move'},"
		"{'type':'touch','x':110,'y':154,'state':'move'},"
		"{'type':'touch','x':125,'y':154,'state':'move'},"
		"{'type':'touch','x':133,'y':154,'state':'move'},"
		"{'type':'touch','x':139,'y':150,'state':'move'},"
		"{'type':'touch','x':158,'y':140,'state':'move'},"
		"{'type':'touch','x':172,'y':132,'state':'move'},"
		"{'type':'touch','x':173,'y':130,'state':'down'},"
		"{'type':'touch','x':173,'y':129,'state':'move'},"
		"{'type':'touch','x':173,'y':121,'state':'move'},"
		"{'type':'touch','x':173,'y':102,'state':'move'},"
		"{'type':'touch','x':173,'y': 89,'state':'move'},"
		"{'type':'touch','x':173,'y': 77,'state':'move'},"
		"{'type':'touch','x':174,'y': 65,'state':'move'},"
		"{'type':'touch','x':174,'y': 55,'state':'move'},"
		"{'type':'touch','x':174,'y': 47,'state':'move'},"
		"{'type':'touch','x':174,'y': 43,'state':'move'},"
		"{'type':'touch','x':173,'y': 43,'state':'move'},"
		"{'type':'touch','x':173,'y': 47,'state':'move'},"
		"{'type':'touch','x':173,'y': 62,'state':'move'},"
		"{'type':'touch','x':171,'y':110,'state':'move'},"
		"{'type':'touch','x':171,'y':141,'state':'move'},"
		"{'type':'touch','x':171,'y':159,'state':'move'},"
		"{'type':'touch','x':171,'y':188,'state':'move'},"
		"{'type':'touch','x':171,'y':223,'state':'move'},"
		"{'type':'touch','x':172,'y':247,'state':'move'},"
		"{'type':'touch','x':173,'y':253,'state':'move'},"
		"{'type':'touch','x':174,'y':258,'state':'move'},"
		"{'type':'touch','x':174,'y':270,'state':'move'},"
		"{'type':'touch','x':174,'y':277,'state':'move'},"
		"{'type':'touch','x':175,'y':280,'state':'move'},"
		"{'type':'touch','x':176,'y':278,'state':'move'},"
		"{'type':'touch','x':178,'y':265,'state':'move'},"
		"{'type':'touch','x':184,'y':241,'state':'move'},"
		"{'type':'touch','x':188,'y':209,'state':'move'},"
		"{'type':'touch','x':190,'y':186,'state':'move'},"
		"{'type':'touch','x':191,'y':171,'state':'move'},"
		"{'type':'touch','x':190,'y':165,'state':'move'},"
		"{'type':'touch','x':190,'y':163,'state':'move'},"
		"{'type':'touch','x':190,'y':150,'state':'move'},"
		"{'type':'touch','x':190,'y':136,'state':'move'},"
		"{'type':'touch','x':188,'y':128,'state':'move'},"
		"{'type':'touch','x':188,'y':124,'state':'move'},"
		"{'type':'touch','x':188,'y':120,'state':'move'},"
		"{'type':'touch','x':186,'y':120,'state':'move'},"
		"{'type':'touch','x':186,'y':120,'state':'up'},"
		"{'type':'touch','x':186,'y':120,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':207,'y':114,'state':'move'},"
		"{'type':'touch','x':223,'y':111,'state':'move'},"
		"{'type':'touch','x':226,'y':108,'state':'move'},"
		"{'type':'touch','x':223,'y':106,'state':'move'},"
		"{'type':'touch','x':223,'y':105,'state':'down'},"
		"{'type':'touch','x':223,'y':105,'state':'up'},"
		"{'type':'touch','x':229,'y':103,'state':'move'},"
		"{'type':'touch','x':235,'y':102,'state':'move'},"
		"{'type':'touch','x':241,'y':108,'state':'move'},"
		"{'type':'touch','x':243,'y':131,'state':'move'},"
		"{'type':'touch','x':229,'y':181,'state':'move'},"
		"{'type':'touch','x':225,'y':210,'state':'move'},"
		"{'type':'touch','x':225,'y':213,'state':'move'},"
		"{'type':'touch','x':235,'y':217,'state':'move'},"
		"{'type':'touch','x':246,'y':219,'state':'move'},"
		"{'type':'touch','x':255,'y':219,'state':'move'},"
		"{'type':'touch','x':259,'y':219,'state':'move'},"
		"{'type':'touch','x':263,'y':222,'state':'move'},"
		"{'type':'touch','x':266,'y':225,'state':'move'},"
		"{'type':'touch','x':268,'y':228,'state':'move'},"
		"{'type':'touch','x':270,'y':230,'state':'move'},"
		"{'type':'touch','x':270,'y':230,'state':'down'},"
		"{'type':'touch','x':270,'y':230,'state':'up'},"
		"{'type':'touch','x':224,'y':222,'state':'move'},"
		"{'type':'touch','x':182,'y':213,'state':'move'},"
		"{'type':'touch','x':171,'y':211,'state':'move'},"
		"{'type':'touch','x':163,'y':206,'state':'move'},"
		"{'type':'touch','x':150,'y':195,'state':'move'},"
		"{'type':'touch','x':144,'y':187,'state':'move'},"
		"{'type':'touch','x':137,'y':178,'state':'move'},"
		"{'type':'touch','x':135,'y':170,'state':'move'},"
		"{'type':'touch','x':135,'y':166,'state':'move'},"
		"{'type':'touch','x':134,'y':160,'state':'move'},"
		"{'type':'touch','x':134,'y':157,'state':'down'},"
		"{'type':'touch','x':134,'y':157,'state':'up'},"
		"{'type':'touch','x':134,'y':154,'state':'move'},"
		"{'type':'touch','x':134,'y':135,'state':'move'},"
		"{'type':'touch','x':130,'y': 93,'state':'move'},"
		"{'type':'touch','x':128,'y': 83,'state':'move'},"
		"{'type':'touch','x':127,'y': 77,'state':'move'},"
		"{'type':'touch','x':124,'y': 67,'state':'move'},"
		"{'type':'touch','x':122,'y': 58,'state':'move'},"
		"{'type':'touch','x':121,'y': 53,'state':'move'},"
		"{'type':'touch','x':121,'y': 48,'state':'move'},"
		"{'type':'touch','x':121,'y': 47,'state':'down'},"
		"{'type':'touch','x':121,'y': 47,'state':'up'},"
		"{'type':'touch','x':121,'y': 76,'state':'move'},"
		"{'type':'touch','x': 76,'y':222,'state':'move'},"
		"{'type':'touch','x': 22,'y':348,'state':'move'},"
		"{'type':'touch','x': 14,'y':378,'state':'move'},"
		"{'type':'touch','x': 14,'y':377,'state':'move'},"
		"{'type':'touch','x': 18,'y':364,'state':'move'},"
		"{'type':'touch','x': 52,'y':311,'state':'move'},"
		"{'type':'touch','x': 77,'y':277,'state':'move'},"
		"{'type':'touch','x': 81,'y':270,'state':'move'},"
		"{'type':'touch','x': 80,'y':268,'state':'move'},"
		"{'type':'touch','x': 75,'y':266,'state':'move'},"
		"{'type':'touch','x': 69,'y':265,'state':'move'},"
		"{'type':'touch','x': 65,'y':265,'state':'move'},"
		"{'type':'touch','x': 65,'y':265,'state':'down'},"
		"{'type':'touch','x': 65,'y':265,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':111,'y':300,'state':'move'},"
		"{'type':'touch','x':144,'y':331,'state':'move'},"
		"{'type':'touch','x':172,'y':378,'state':'move'},"
		"{'type':'touch','x':175,'y':389,'state':'move'},"
		"{'type':'touch','x':175,'y':397,'state':'move'},"
		"{'type':'touch','x':181,'y':399,'state':'move'},"
		"{'type':'touch','x':211,'y':422,'state':'move'},"
		"{'type':'touch','x':255,'y':465,'state':'move'},"
		"{'type':'touch','x':270,'y':483,'state':'move'},"
	"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/slider2_%d.svg");
}

class TestSlider
{
public:

	TestSlider(Label * label)
	{
		m_label = label;
	}
	
	void on_slide(Widget * widget, const SlideEvent & evt)
	{
		if (m_label)
		{
			m_label->text("%d",evt.value());
		}
		m_slide_count++;
		m_last_value = evt.value();
	}

	Label * m_label = 0;
	uint32_t m_slide_count = 0;
	int32_t m_last_value = 0;
};


void Slider::test3()
{
	//UIManager::notifier()->log();
	Window window;
		window.position(43,37);
		window.size(240,100);

	Grid * main_layout = new Grid(&window);
	int row = 0;
	Slider * slider = new Slider(main_layout);
		slider->cell(row++,0);
		slider->align(Align::ALIGN_BOTTOM);

	
	Label * label = new Label(main_layout);
		label->cell(row++,0);
		label->align(Align::ALIGN_TOP);
		label->text("label");

	TestSlider test_slider(label);
		slider->bind(&test_slider, &TestSlider::on_slide);

	//UIManager::desktop()->mainloop();
	
	String script(
	"["
		"{'type':'touch','x':169,'y':  2,'state':'move'},"
		"{'type':'touch','x':201,'y':  7,'state':'move'},"
		"{'type':'touch','x':203,'y':  4,'state':'move'},"
		"{'type':'touch','x':202,'y':  0,'state':'move'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':8594,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':233,'y': 29,'state':'move'},"
		"{'type':'touch','x':243,'y': 46,'state':'move'},"
		"{'type':'touch','x':247,'y': 53,'state':'move'},"
		"{'type':'touch','x':251,'y': 58,'state':'move'},"
		"{'type':'touch','x':261,'y': 70,'state':'move'},"
		"{'type':'touch','x':268,'y': 78,'state':'move'},"
		"{'type':'touch','x':271,'y': 82,'state':'move'},"
		"{'type':'touch','x':272,'y': 85,'state':'move'},"
		"{'type':'touch','x':271,'y': 82,'state':'move'},"
		"{'type':'touch','x':271,'y': 81,'state':'down'},"
		"{'type':'touch','x':265,'y': 81,'state':'move'},"
		"{'type':'touch','x':244,'y': 81,'state':'move'},"
		"{'type':'touch','x':223,'y': 81,'state':'move'},"
		"{'type':'touch','x':211,'y': 79,'state':'move'},"
		"{'type':'touch','x':203,'y': 79,'state':'move'},"
		"{'type':'touch','x':196,'y': 79,'state':'move'},"
		"{'type':'touch','x':192,'y': 79,'state':'move'},"
		"{'type':'touch','x':193,'y': 79,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':189,'y': 79,'state':'move'},"
		"{'type':'touch','x':176,'y': 76,'state':'move'},"
		"{'type':'touch','x':152,'y': 73,'state':'move'},"
		"{'type':'touch','x':142,'y': 72,'state':'move'},"
		"{'type':'touch','x':148,'y': 73,'state':'move'},"
		"{'type':'touch','x':159,'y': 74,'state':'move'},"
		"{'type':'touch','x':172,'y': 75,'state':'move'},"
		"{'type':'touch','x':178,'y': 75,'state':'move'},"
		"{'type':'touch','x':182,'y': 76,'state':'move'},"
		"{'type':'touch','x':186,'y': 76,'state':'move'},"
		"{'type':'touch','x':187,'y': 76,'state':'down'},"
		"{'type':'touch','x':181,'y': 76,'state':'move'},"
		"{'type':'touch','x':152,'y': 76,'state':'move'},"
		"{'type':'touch','x': 92,'y': 76,'state':'move'},"
		"{'type':'touch','x': 68,'y': 76,'state':'move'},"
		"{'type':'touch','x': 67,'y': 76,'state':'move'},"
		"{'type':'touch','x': 71,'y': 76,'state':'move'},"
		"{'type':'touch','x': 76,'y': 76,'state':'move'},"
		"{'type':'touch','x': 78,'y': 76,'state':'move'},"
		"{'type':'touch','x': 78,'y': 76,'state':'up'},"
		"{'type':'touch','x': 78,'y': 76,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x': 78,'y': 76,'state':'down'},"
		"{'type':'touch','x': 71,'y': 76,'state':'move'},"
		"{'type':'touch','x': 56,'y': 76,'state':'move'},"
		"{'type':'touch','x': 43,'y': 76,'state':'move'},"
		"{'type':'touch','x': 37,'y': 76,'state':'move'},"
		"{'type':'touch','x': 33,'y': 76,'state':'move'},"
		"{'type':'touch','x': 29,'y': 76,'state':'move'},"
		"{'type':'touch','x': 29,'y': 76,'state':'move'},"
		"{'type':'touch','x': 29,'y': 76,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x': 34,'y': 75,'state':'move'},"
		"{'type':'touch','x': 44,'y': 74,'state':'move'},"
		"{'type':'touch','x': 52,'y': 74,'state':'move'},"
		"{'type':'touch','x': 54,'y': 74,'state':'down'},"
		"{'type':'touch','x': 59,'y': 77,'state':'move'},"
		"{'type':'touch','x': 77,'y': 98,'state':'move'},"
		"{'type':'touch','x':112,'y':146,'state':'move'},"
		"{'type':'touch','x':155,'y':188,'state':'move'},"
		"{'type':'touch','x':190,'y':212,'state':'move'},"
		"{'type':'touch','x':212,'y':229,'state':'move'},"
		"{'type':'touch','x':232,'y':242,'state':'move'},"
		"{'type':'touch','x':245,'y':243,'state':'move'},"
		"{'type':'touch','x':236,'y':231,'state':'move'},"
		"{'type':'touch','x':155,'y':151,'state':'move'},"
		"{'type':'touch','x':102,'y': 99,'state':'move'},"
		"{'type':'touch','x': 87,'y': 83,'state':'move'},"
		"{'type':'touch','x': 83,'y': 80,'state':'up'},"
		"{'type':'touch','x': 80,'y': 80,'state':'move'},"
		"{'type':'touch','x': 74,'y': 80,'state':'move'},"
		"{'type':'touch','x': 67,'y': 81,'state':'move'},"
		"{'type':'touch','x': 61,'y': 80,'state':'move'},"
		"{'type':'touch','x': 58,'y': 76,'state':'move'},"
		"{'type':'touch','x': 56,'y': 74,'state':'move'},"
		"{'type':'touch','x': 56,'y': 74,'state':'down'},"
		"{'type':'touch','x': 63,'y': 74,'state':'move'},"
		"{'type':'touch','x': 75,'y': 74,'state':'move'},"
		"{'type':'touch','x': 91,'y': 74,'state':'move'},"
		"{'type':'touch','x':100,'y': 74,'state':'move'},"
		"{'type':'touch','x':104,'y': 78,'state':'move'},"
		"{'type':'touch','x':119,'y': 85,'state':'move'},"
		"{'type':'touch','x':132,'y': 88,'state':'move'},"
		"{'type':'touch','x':133,'y': 94,'state':'move'},"
		"{'type':'touch','x':138,'y':111,'state':'move'},"
		"{'type':'touch','x':160,'y':133,'state':'move'},"
		"{'type':'touch','x':181,'y':153,'state':'move'},"
		"{'type':'touch','x':198,'y':179,'state':'move'},"
		"{'type':'touch','x':217,'y':203,'state':'move'},"
		"{'type':'touch','x':232,'y':211,'state':'move'},"
		"{'type':'touch','x':237,'y':211,'state':'move'},"
		"{'type':'touch','x':240,'y':213,'state':'move'},"
		"{'type':'touch','x':244,'y':213,'state':'move'},"
		"{'type':'touch','x':247,'y':214,'state':'move'},"
		"{'type':'touch','x':254,'y':214,'state':'move'},"
		"{'type':'touch','x':260,'y':215,'state':'move'},"
		"{'type':'touch','x':265,'y':216,'state':'move'},"
		"{'type':'touch','x':271,'y':217,'state':'move'},"
		"{'type':'touch','x':275,'y':217,'state':'move'},"
		"{'type':'touch','x':280,'y':218,'state':'move'},"
		"{'type':'touch','x':283,'y':218,'state':'up'},"
		"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
		"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
		"{'type':'touch','x':288,'y':227,'state':'move'},"
		"{'type':'touch','x':339,'y':345,'state':'move'},"

	"]");

	UIManager::notifier()->play_script(script, "$(ui.tests)/out/slider3_%d.svg");
}

void Slider::test4()
{
	Window window;

	Column * column = new Column(&window);

	Slider * horizontal[5];

	Column * layer_top = new Column(column);
	for (int i = 0; i < 5; i++)
	{
		horizontal[i] = new Slider(layer_top);
			horizontal[i]->extend(Extend::EXTEND_WIDTH);
			//horizontal[i]->value(45);
			horizontal[i]->radius(0);
			horizontal[i]->track_size(20);
			horizontal[i]->handle_size(14);
			horizontal[i]->thickness(i);
			horizontal[i]->track_color(Color::LIGHT_ORANGE);
			horizontal[i]->handle_color(Color::ORANGE);
			horizontal[i]->min_value(0);
			horizontal[i]->max_value(100);
			horizontal[i]->margin(i*2);
			horizontal[i]->value(i*25);
	}



	Row * layer_bottom = new Row(column);
	Slider * vertical[5];
	for (int i = 0; i < 5; i++)
	{
		vertical[i] = new Slider(layer_bottom);
			vertical[i]->extend(Extend::EXTEND_HEIGHT);
			//vertical[i]->value(45);
			vertical[i]->radius(0);
			vertical[i]->track_size(20);
			vertical[i]->handle_size(14);
			vertical[i]->thickness(i);
			vertical[i]->track_color(Color::LIGHT_ORANGE);
			vertical[i]->handle_color(Color::ORANGE);
			vertical[i]->min_value(0);
			vertical[i]->max_value(100);
			vertical[i]->margin(i*2);
			vertical[i]->value(i*25);
	}

	UIManager::desktop()->dispatch("$(ui.tests)/out/slider4_1.svg");

	for (int i = 0; i < 5; i++)
	{
		horizontal[i]->track_size(4);
		horizontal[i]->handle_size(20);
		vertical[i]->track_size(4);
		vertical[i]->handle_size(20);
	}
	UIManager::desktop()->dispatch("$(ui.tests)/out/slider4_2.svg");
}

void Slider::test5()
{
	Window window;
	window.position(0, 0);
	window.size(360, 100);
	Slider* slider = new Slider(&window);
	slider->min_value(0);
	slider->max_value(100);
	slider->value(10);
	TestSlider test_slider(nullptr);
	slider->bind(&test_slider, &TestSlider::on_slide);
	UIManager::desktop()->dispatch();

	Area handle = slider->handle_area();
	Area track = slider->foreclip();
	Coord start_x = handle.x() + (Coord)(handle.width() / 2);
	Coord drag_y = handle.y() + (Coord)(handle.height() / 2);
	Coord target_x = track.x() + (Coord)track.width() - 2;
	UIManager::notifier()->touch(start_x, drag_y, TouchEvent::TOUCH_DOWN);
	for (int32_t index = 1; index <= 32; index++)
	{
		Coord move_x = start_x + (Coord)(((int64_t)(target_x - start_x) * index) / 32);
		UIManager::notifier()->touch(move_x, drag_y, TouchEvent::TOUCH_MOVE);
	}
	UIManager::notifier()->touch(target_x, drag_y, TouchEvent::TOUCH_UP);
	UIManager::desktop()->dispatch();

	assert(slider->value() >= 95);
	assert(test_slider.m_last_value >= 95);
	assert(test_slider.m_slide_count <= 2);
}

void Slider::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test5();
		test4();
		test3();
		test2();
		test1();
	}
}
