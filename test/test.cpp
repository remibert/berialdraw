#include "berialdraw_imp.hpp"
#include "samples/samples.hpp"
#include "test.hpp"
#define ALL_TESTS
namespace berialdraw
{
	void test_all()
	{
#if defined(_DEBUG) && defined(ALL_TESTS)
		// Starts the user event logger, useful if you want to script user interface tests
		//UIManager::notifier()->log();

		MemoryLeakLog

		UIManager::device()->idle_wait_optimization(false);
		UIManager::styles()->style("pearl");
		UIManager::colors()->appearance("light");
		UIManager::colors()->palette(Color::PALETTE_LIME);

		// Disable window shadows for regular test snapshots.
		Window::test_shadows(false);

		// Roller::test();

		// test_dialog();
		// test_samples();

		test_widget();
		test_dialog();
		test_samples();
#endif
	}

	void test_widget()
	{
#if defined(_DEBUG) && defined(ALL_TESTS)
		static bool done = false;
		if (done == false)
		{
			MemoryLeakLog
			// Widget
			Button::test();
			Calendar::test();
			ColorSelector::test();
			ColorPicker::test();
			DateEntry::test();
			Canvas::test();
			Checkbox::test();
			Column::test();
			Combo::test();
			Edit::test();
			Grid::test();
			Icon::test();
			Label::test();
			LinearGradient::test();
			Keyboard::test();
			List::test();
			Pane::test();
			Popup::test();
			Picture::test();
			ProgressBar::test();
			Radio::test();
			Roller::test();
			Row::test();
			ScrollView::test();
			Separator::test();
			Spacer::test();
			Slider::test();
			Switch::test();
			Timer::test();
			TableView::test();
			TreeFile::test();
			TreeGrid::test();
			TabView::test();
			Widget::test();
			Window::test();

			// Shape
			BarChart::test();
			Colors::test();
			Compass::test();
			Font::test();
			Image::test();
			GridShape::test();
			Line::test();
			Linear::test();
			LineChart::test();
			Marker::test();
			Outline::test();
			Pie::test();
			PieChart::test();
			Polygon::test();
			PolyLines::test();
			Rect::test();
			Region::test();
			Sketch::test();
			Styles::test();
			Text::test();

			tools_test2();
		}
#endif
	}

	void test_dialog()
	{
#if defined(_DEBUG) && defined(ALL_TESTS)
		static bool done = false;
		if (done == false)
		{
			MemoryLeakLog
			done = true;
			MenuDialog::test();
			Navigator::test();
			MenuDialogBase::test();
			DialogBase::test();
			TextInputDialog::test();
			MessageBoxDialog::test();
			DirectoryDialog::test();
			FileDialog::test();
		}
#endif
	}

	void test_samples()
	{
#if defined(_DEBUG) && defined(ALL_TESTS)
		static bool done = false;
		if (done == false)
		{
			MemoryLeakLog
			done = true;
			String script("[");
			String enter_test = 
				"{'type':'key','key':10,'state':'down','modifier':''     ,'character':'\n'},"
				"{'type':'key','key':10,'state':'up'  ,'modifier':''     ,'character':'\n'},";

			auto focus_on = [](const char * text)
			{
				String event;
				event.print("{'type':'focus-on','text':'%s'},", text);
				return event;
			};

			String exit_test = 
				"{'type':'touch','x': 57,'y': 28,'state':'down'},"
				"{'type':'touch','x': 57,'y': 28,'state':'up'},"
				;

			String icon_list_test =
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_icon_list_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String button_test =
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_buton_%d.svg'},"
				"{'type':'touch','x':229,'y':134,'state':'down'},"
				"{'type':'touch','x':229,'y':134,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String canvas_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_canvas_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String pie_chart_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_pie_chart_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String line_chart_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_line_chart_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String bar_chart_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_bar_chart_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String calendar_test =
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_calendar_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String column_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_column_%d.svg'},"
				"{'type':'touch','x':296,'y': 68,'state':'down'},"
				"{'type':'touch','x':296,'y': 68,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':335,'y':456,'state':'down'},"
				"{'type':'touch','x':333,'y':440,'state':'move'},"
				"{'type':'touch','x':315,'y':372,'state':'move'},"
				"{'type':'touch','x':299,'y':278,'state':'move'},"
				"{'type':'touch','x':293,'y':199,'state':'move'},"
				"{'type':'touch','x':288,'y':159,'state':'move'},"
				"{'type':'touch','x':284,'y':135,'state':'move'},"
				"{'type':'touch','x':284,'y':128,'state':'move'},"
				"{'type':'touch','x':285,'y':124,'state':'move'},"
				"{'type':'touch','x':285,'y':120,'state':'move'},"
				"{'type':'touch','x':287,'y':111,'state':'move'},"
				"{'type':'touch','x':289,'y': 99,'state':'move'},"
				"{'type':'touch','x':289,'y': 95,'state':'move'},"
				"{'type':'touch','x':289,'y': 95,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String edit_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_edit_%d.svg'},"
				"{'type':'touch','x':401,'y': 90,'state':'down'},"
				"{'type':'touch','x':401,'y': 90,'state':'up'},"
				"{'type':'key','key': 72,'state':'down','modifier':'shift','character':'H'},"
				"{'type':'key','key': 72,'state':'up'  ,'modifier':'shift','character':'H'},"
				"{'type':'key','key':101,'state':'down','modifier':''     ,'character':'e'},"
				"{'type':'key','key':101,'state':'up'  ,'modifier':''     ,'character':'e'},"
				"{'type':'key','key':108,'state':'down','modifier':''     ,'character':'l'},"
				"{'type':'key','key':108,'state':'up'  ,'modifier':''     ,'character':'l'},"
				"{'type':'key','key':108,'state':'down','modifier':''     ,'character':'l'},"
				"{'type':'key','key':108,'state':'up'  ,'modifier':''     ,'character':'l'},"
				"{'type':'key','key':111,'state':'down','modifier':''     ,'character':'o'},"
				"{'type':'key','key':111,'state':'up'  ,'modifier':''     ,'character':'o'},"
				"{'type':'key','key': 32,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key': 32,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'key','key': 87,'state':'down','modifier':'shift','character':'W'},"
				"{'type':'key','key':119,'state':'up'  ,'modifier':''     ,'character':'w'},"
				"{'type':'key','key':111,'state':'down','modifier':''     ,'character':'o'},"
				"{'type':'key','key':111,'state':'up'  ,'modifier':''     ,'character':'o'},"
				"{'type':'key','key':114,'state':'down','modifier':''     ,'character':'r'},"
				"{'type':'key','key':114,'state':'up'  ,'modifier':''     ,'character':'r'},"
				"{'type':'key','key':108,'state':'down','modifier':''     ,'character':'l'},"
				"{'type':'key','key':108,'state':'up'  ,'modifier':''     ,'character':'l'},"
				"{'type':'key','key':100,'state':'down','modifier':''     ,'character':'d'},"
				"{'type':'key','key':100,'state':'up'  ,'modifier':''     ,'character':'d'},"
				"{'type':'touch','x':261,'y': 92,'state':'down'},"
				"{'type':'touch','x':241,'y': 90,'state':'move'},"
				"{'type':'touch','x':141,'y': 88,'state':'move'},"
				"{'type':'touch','x': 53,'y': 89,'state':'move'},"
				"{'type':'touch','x': 27,'y': 93,'state':'move'},"
				"{'type':'touch','x':32764,'y': 93,'state':'move'},"
				"{'type':'touch','x':32764,'y': 93,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':151,'y': 87,'state':'down'},"
				"{'type':'touch','x':144,'y': 87,'state':'move'},"
				"{'type':'touch','x': 92,'y': 87,'state':'move'},"
				"{'type':'touch','x': 26,'y': 87,'state':'move'},"
				"{'type':'touch','x':  3,'y': 90,'state':'move'},"
				"{'type':'touch','x':32765,'y': 89,'state':'move'},"
				"{'type':'touch','x':  1,'y': 87,'state':'move'},"
				"{'type':'touch','x':  4,'y': 85,'state':'move'},"
				"{'type':'touch','x':  8,'y': 83,'state':'move'},"
				"{'type':'touch','x': 12,'y': 81,'state':'move'},"
				"{'type':'touch','x': 11,'y': 82,'state':'move'},"
				"{'type':'touch','x': 11,'y': 82,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
				"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 50,'state':'down','modifier':''     ,'character':'2'},"
				"{'type':'key','key': 50,'state':'up'  ,'modifier':''     ,'character':'2'},"
				"{'type':'key','key': 51,'state':'down','modifier':''     ,'character':'3'},"
				"{'type':'key','key': 51,'state':'up'  ,'modifier':''     ,'character':'3'},"
				"{'type':'key','key': 52,'state':'down','modifier':''     ,'character':'4'},"
				"{'type':'key','key': 52,'state':'up'  ,'modifier':''     ,'character':'4'},"
				"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
				"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
				"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
				"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
				"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
				"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
				"{'type':'key','key': 45,'state':'down','modifier':''     ,'character':'-'},"
				"{'type':'key','key': 45,'state':'up'  ,'modifier':''     ,'character':'-'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 48,'state':'down','modifier':''     ,'character':'0'},"
				"{'type':'key','key': 48,'state':'up'  ,'modifier':''     ,'character':'0'},"
				"{'type':'key','key': 46,'state':'down','modifier':'shift','character':'.'},"
				"{'type':'key','key': 46,'state':'up'  ,'modifier':''     ,'character':'.'},"
				"{'type':'key','key': 50,'state':'down','modifier':''     ,'character':'2'},"
				"{'type':'key','key': 50,'state':'up'  ,'modifier':''     ,'character':'2'},"
				"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
				"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
				"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
				"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
				"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
				"{'type':'key','key': 50,'state':'down','modifier':''     ,'character':'2'},"
				"{'type':'key','key': 50,'state':'up'  ,'modifier':''     ,'character':'2'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
				"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
				"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
				"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
				"{'type':'key','key': 46,'state':'down','modifier':'shift','character':'.'},"
				"{'type':'key','key': 46,'state':'up'  ,'modifier':''     ,'character':'.'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 46,'state':'down','modifier':'shift','character':'.'},"
				"{'type':'key','key': 46,'state':'up'  ,'modifier':'shift','character':'.'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
				"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String grid_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_grid_%d.svg'},"
				"{'type':'touch','x':360,'y':453,'state':'down'},"
				"{'type':'touch','x':358,'y':447,'state':'move'},"
				"{'type':'touch','x':313,'y':318,'state':'move'},"
				"{'type':'touch','x':313,'y':193,'state':'move'},"
				"{'type':'touch','x':317,'y':158,'state':'move'},"
				"{'type':'touch','x':319,'y':143,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String icon_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_icon_%d.svg'},"
				"{'type':'touch','x':196,'y':211,'state':'down'},"
				"{'type':'touch','x':196,'y':211,'state':'up'},"
				"{'type':'touch','x':248,'y': 77,'state':'down'},"
				"{'type':'touch','x':248,'y': 77,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String keyboard_test =
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_keyboard_%d.svg'},"
				"{'type':'touch','x':322,'y':214,'state':'down'},"
				"{'type':'touch','x':322,'y':214,'state':'up'},"
				"{'type':'touch','x':251,'y':351,'state':'down'},"
				"{'type':'touch','x':251,'y':351,'state':'up'},"
				"{'type':'touch','x':120,'y':298,'state':'down'},"
				"{'type':'touch','x':120,'y':298,'state':'up'},"
				"{'type':'touch','x':412,'y':344,'state':'down'},"
				"{'type':'touch','x':412,'y':345,'state':'up'},"
				"{'type':'touch','x':412,'y':345,'state':'down'},"
				"{'type':'touch','x':412,'y':345,'state':'up'},"
				"{'type':'touch','x':412,'y':292,'state':'down'},"
				"{'type':'touch','x':412,'y':292,'state':'up'},"
				"{'type':'touch','x':325,'y':458,'state':'down'},"
				"{'type':'touch','x':325,'y':458,'state':'up'},"
				"{'type':'touch','x':450,'y':437,'state':'down'},"
				"{'type':'touch','x':450,'y':437,'state':'up'},"
				"{'type':'touch','x': 94,'y':113,'state':'down'},"
				"{'type':'touch','x': 94,'y':113,'state':'up'},"
				"{'type':'touch','x': 94,'y':113,'state':'down'},"
				"{'type':'touch','x': 92,'y':113,'state':'move'},"
				"{'type':'touch','x': 81,'y':113,'state':'move'},"
				"{'type':'touch','x': 69,'y':111,'state':'move'},"
				"{'type':'touch','x': 46,'y': 97,'state':'move'},"
				"{'type':'touch','x': 33,'y': 88,'state':'move'},"
				"{'type':'touch','x': 22,'y': 80,'state':'move'},"
				"{'type':'touch','x': 18,'y': 79,'state':'move'},"
				"{'type':'touch','x': 11,'y': 78,'state':'move'},"
				"{'type':'touch','x': 11,'y': 78,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String label_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_label_%d.svg'},"
				"{'type':'touch','x':388,'y':231,'state':'down'},"
				"{'type':'touch','x':388,'y':230,'state':'up'},"
				"{'type':'touch','x':379,'y':230,'state':'down'},"
				"{'type':'touch','x':379,'y':230,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String pane_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_pane_%d.svg'},"
				"{'type':'touch','x': 62,'y':339,'state':'down'},"
				"{'type':'touch','x': 62,'y':339,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
				"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
				"{'type':'key','key':  9,'state':'down','modifier':''     ,'character':'I'},"
				"{'type':'key','key':  9,'state':'up'  ,'modifier':''     ,'character':'I'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String progress_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_progress_%d.svg'},"
				"{'type':'touch','x':197,'y':327,'state':'down'},"
				"{'type':'touch','x':197,'y':327,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':164,'y':453,'state':'down'},"
				"{'type':'touch','x':167,'y':452,'state':'move'},"
				"{'type':'touch','x':222,'y':448,'state':'move'},"
				"{'type':'touch','x':305,'y':442,'state':'move'},"
				"{'type':'touch','x':365,'y':442,'state':'move'},"
				"{'type':'touch','x':369,'y':443,'state':'move'},"
				"{'type':'touch','x':368,'y':443,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String row_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_row_%d.svg'},"
				"{'type':'touch','x':315,'y':332,'state':'down'},"
				"{'type':'touch','x':315,'y':332,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':459,'y':321,'state':'down'},"
				"{'type':'touch','x':458,'y':321,'state':'move'},"
				"{'type':'touch','x':237,'y':319,'state':'move'},"
				"{'type':'touch','x': 61,'y':318,'state':'move'},"
				"{'type':'touch','x': 38,'y':318,'state':'move'},"
				"{'type':'touch','x': 37,'y':319,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String scroll_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_scroll_%d.svg'},"
				"{'type':'touch','x':424,'y':379,'state':'down'},"
				"{'type':'touch','x':423,'y':378,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':456,'y':200,'state':'down'},"
				"{'type':'touch','x':435,'y':200,'state':'move'},"
				"{'type':'touch','x':164,'y':199,'state':'move'},"
				"{'type':'touch','x': 50,'y':196,'state':'move'},"
				"{'type':'touch','x': 17,'y':193,'state':'move'},"
				"{'type':'touch','x': 15,'y':193,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':259,'y':428,'state':'down'},"
				"{'type':'touch','x':260,'y':344,'state':'move'},"
				"{'type':'touch','x':265,'y':143,'state':'move'},"
				"{'type':'touch','x':266,'y': 74,'state':'move'},"
				"{'type':'touch','x':266,'y': 68,'state':'move'},"
				"{'type':'touch','x':265,'y': 69,'state':'move'},"
				"{'type':'touch','x':265,'y': 69,'state':'up'},"
				"{'type':'touch','x':265,'y': 69,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String slider_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_slider_%d.svg'},"
				"{'type':'touch','x': 69,'y':429,'state':'down'},"
				"{'type':'touch','x': 69,'y':429,'state':'up'},"
				"{'type':'touch','x':114,'y':196,'state':'down'},"
				"{'type':'touch','x':114,'y':197,'state':'move'},"
				"{'type':'touch','x':114,'y':214,'state':'move'},"
				"{'type':'touch','x':116,'y':279,'state':'move'},"
				"{'type':'touch','x':119,'y':296,'state':'move'},"
				"{'type':'touch','x':123,'y':313,'state':'move'},"
				"{'type':'touch','x':126,'y':318,'state':'move'},"
				"{'type':'touch','x':126,'y':318,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String switch_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_switch_%d.svg'},"
				"{'type':'touch','x':181,'y':450,'state':'down'},"
				"{'type':'touch','x':181,'y':450,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':246,'y': 86,'state':'down'},"
				"{'type':'touch','x':246,'y': 86,'state':'up'},"
				"{'type':'touch','x':273,'y':191,'state':'down'},"
				"{'type':'touch','x':273,'y':191,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String window_test =
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_window_%d.svg'},"
				"{'type':'touch','x':298,'y':460,'state':'down'},"
				"{'type':'touch','x':298,'y':460,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String speed_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_speed_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 32,'y':451,'state':'down'},"
				"{'type':'touch','x': 46,'y':451,'state':'move'},"
				"{'type':'touch','x':126,'y':447,'state':'move'},"
				"{'type':'touch','x':253,'y':447,'state':'move'},"
				"{'type':'touch','x':285,'y':453,'state':'move'},"
				"{'type':'touch','x':292,'y':452,'state':'move'},"
				"{'type':'touch','x':297,'y':452,'state':'move'},"
				"{'type':'touch','x':317,'y':452,'state':'move'},"
				"{'type':'touch','x':319,'y':452,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String palette_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_palette_%d.svg'},"
				"{'type':'touch','x': 10,'y': 84,'state':'down'},"
				"{'type':'touch','x': 10,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 36,'y': 83,'state':'down'},"
				"{'type':'touch','x': 36,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 60,'y': 84,'state':'down'},"
				"{'type':'touch','x': 60,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 85,'y': 83,'state':'down'},"
				"{'type':'touch','x': 85,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':107,'y': 84,'state':'down'},"
				"{'type':'touch','x':107,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':133,'y': 84,'state':'down'},"
				"{'type':'touch','x':133,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':156,'y': 84,'state':'down'},"
				"{'type':'touch','x':156,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':180,'y': 84,'state':'down'},"
				"{'type':'touch','x':180,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':205,'y': 84,'state':'down'},"
				"{'type':'touch','x':205,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':229,'y': 85,'state':'down'},"
				"{'type':'touch','x':229,'y': 85,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':251,'y': 82,'state':'down'},"
				"{'type':'touch','x':251,'y': 82,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':275,'y': 84,'state':'down'},"
				"{'type':'touch','x':275,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':301,'y': 84,'state':'down'},"
				"{'type':'touch','x':301,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':326,'y': 83,'state':'down'},"
				"{'type':'touch','x':326,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':347,'y': 84,'state':'down'},"
				"{'type':'touch','x':347,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':371,'y': 82,'state':'down'},"
				"{'type':'touch','x':371,'y': 82,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':397,'y': 84,'state':'down'},"
				"{'type':'touch','x':397,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':421,'y': 84,'state':'down'},"
				"{'type':'touch','x':421,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':445,'y': 82,'state':'down'},"
				"{'type':'touch','x':445,'y': 82,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':468,'y': 83,'state':'down'},"
				"{'type':'touch','x':468,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':341,'y': 54,'state':'down'},"
				"{'type':'touch','x':341,'y': 54,'state':'up'},"
				"{'type':'touch','x': 12,'y': 84,'state':'down'},"
				"{'type':'touch','x': 12,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 36,'y': 85,'state':'down'},"
				"{'type':'touch','x': 36,'y': 85,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 60,'y': 83,'state':'down'},"
				"{'type':'touch','x': 60,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 83,'y': 84,'state':'down'},"
				"{'type':'touch','x': 83,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':108,'y': 84,'state':'down'},"
				"{'type':'touch','x':108,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':133,'y': 83,'state':'down'},"
				"{'type':'touch','x':133,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':156,'y': 85,'state':'down'},"
				"{'type':'touch','x':156,'y': 85,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':180,'y': 83,'state':'down'},"
				"{'type':'touch','x':180,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':205,'y': 83,'state':'down'},"
				"{'type':'touch','x':205,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':230,'y': 83,'state':'down'},"
				"{'type':'touch','x':230,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':254,'y': 83,'state':'down'},"
				"{'type':'touch','x':254,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':276,'y': 84,'state':'down'},"
				"{'type':'touch','x':276,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':299,'y': 85,'state':'down'},"
				"{'type':'touch','x':299,'y': 85,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':324,'y': 84,'state':'down'},"
				"{'type':'touch','x':324,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':349,'y': 84,'state':'down'},"
				"{'type':'touch','x':349,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':372,'y': 84,'state':'down'},"
				"{'type':'touch','x':372,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':397,'y': 83,'state':'down'},"
				"{'type':'touch','x':397,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':420,'y': 83,'state':'down'},"
				"{'type':'touch','x':420,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':442,'y': 84,'state':'down'},"
				"{'type':'touch','x':442,'y': 84,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':466,'y': 83,'state':'down'},"
				"{'type':'touch','x':466,'y': 83,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String table_view_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_table_view_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String tab_view_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_tab_view_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String picture_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_picture_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String combo_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_combo_%d.svg'},"
				"{'type':'touch','x':177,'y':413,'state':'down'},"
				"{'type':'touch','x':177,'y':413,'state':'up'},"
				"{'type':'touch','x':153,'y':121,'state':'down'},"
				"{'type':'touch','x':153,'y':121,'state':'up'},"
				"{'type':'touch','x': 69,'y':240,'state':'down'},"
				"{'type':'touch','x': 69,'y':240,'state':'up'},"
				"{'type':'touch','x':291,'y':126,'state':'down'},"
				"{'type':'touch','x':291,'y':126,'state':'up'},"
				"{'type':'touch','x':255,'y':252,'state':'down'},"
				"{'type':'touch','x':255,'y':252,'state':'up'},"
				"{'type':'touch','x':386,'y':114,'state':'down'},"
				"{'type':'touch','x':386,'y':114,'state':'up'},"
				"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
				"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
				"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
				"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
				"{'type':'key','key': 52,'state':'down','modifier':''     ,'character':'4'},"
				"{'type':'key','key': 52,'state':'up'  ,'modifier':''     ,'character':'4'},"
				"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
				"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
				"{'type':'key','key': 10,'state':'down','modifier':''     ,'character':'J'},"
				"{'type':'key','key': 10,'state':'up'  ,'modifier':''     ,'character':'J'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String list_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_list_%d.svg'},"
				"{'type':'touch','x':265,'y':268,'state':'down'},"
				"{'type':'touch','x':265,'y':268,'state':'up'},"
				"{'type':'touch','x':265,'y':268,'state':'down'},"
				"{'type':'touch','x':265,'y':268,'state':'up'},"
				"{'type':'touch','x':265,'y':268,'state':'down'},"
				"{'type':'touch','x':265,'y':268,'state':'up'},"
				"{'type':'touch','x':254,'y':272,'state':'down'},"
				"{'type':'touch','x':254,'y':272,'state':'up'},"
				"{'type':'touch','x':229,'y':221,'state':'down'},"
				"{'type':'touch','x':228,'y':214,'state':'move'},"
				"{'type':'touch','x':228,'y':198,'state':'move'},"
				"{'type':'touch','x':227,'y':177,'state':'move'},"
				"{'type':'touch','x':224,'y':159,'state':'move'},"
				"{'type':'touch','x':222,'y':150,'state':'move'},"
				"{'type':'touch','x':222,'y':138,'state':'move'},"
				"{'type':'touch','x':221,'y':129,'state':'move'},"
				"{'type':'touch','x':221,'y':127,'state':'move'},"
				"{'type':'touch','x':221,'y':127,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;
	
			String popup_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_popup_%d.svg'},"
				"{'type':'touch','x':159,'y':202,'state':'down'},"
				"{'type':'touch','x':159,'y':202,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':191,'y':214,'state':'down'},"
				"{'type':'touch','x':191,'y':214,'state':'up'},"
				"{'type':'touch','x':312,'y':342,'state':'down'},"
				"{'type':'touch','x':312,'y':342,'state':'up'},"
				"{'type':'touch','x':346,'y':376,'state':'down'},"
				"{'type':'touch','x':346,'y':376,'state':'up'},"
				"{'type':'touch','x':305,'y':174,'state':'down'},"
				"{'type':'touch','x':305,'y':174,'state':'up'},"
				"{'type':'touch','x':336,'y':214,'state':'down'},"
				"{'type':'touch','x':336,'y':214,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String tree_grid_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_tree_grid_%d.svg'},"
				"{'type':'touch','x':159,'y':202,'state':'down'},"
				"{'type':'touch','x':159,'y':202,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':'ctrl' ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':'ctrl' ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':'ctrl' ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':'ctrl' ,'character':' '},"
				"{'type':'key','key':8595,'state':'down','modifier':'alt'  ,'character':' '},"
				"{'type':'key','key':8595,'state':'up'  ,'modifier':'alt'  ,'character':' '},"
				"{'type':'key','key':9196,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':9196,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'key','key':9195,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':9195,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x': 22,'y':303,'state':'down'},"
				"{'type':'touch','x': 22,'y':303,'state':'up'},"
				"{'type':'touch','x':247,'y': 65,'state':'down'},"
				"{'type':'touch','x':225,'y': 65,'state':'move'},"
				"{'type':'touch','x':207,'y': 61,'state':'move'},"
				"{'type':'touch','x':190,'y': 57,'state':'move'},"
				"{'type':'touch','x':174,'y': 54,'state':'move'},"
				"{'type':'touch','x':156,'y': 54,'state':'move'},"
				"{'type':'touch','x':140,'y': 56,'state':'move'},"
				"{'type':'touch','x':124,'y': 58,'state':'move'},"
				"{'type':'touch','x':115,'y': 59,'state':'move'},"
				"{'type':'touch','x':106,'y': 59,'state':'move'},"
				"{'type':'touch','x':101,'y': 60,'state':'move'},"
				"{'type':'touch','x': 99,'y': 61,'state':'move'},"
				"{'type':'touch','x': 97,'y': 61,'state':'move'},"
				"{'type':'touch','x': 93,'y': 62,'state':'move'},"
				"{'type':'touch','x': 88,'y': 62,'state':'move'},"
				"{'type':'touch','x': 86,'y': 62,'state':'move'},"
				"{'type':'touch','x': 84,'y': 62,'state':'up'},"
				"{'type':'touch','x':102,'y': 62,'state':'move'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'touch','x':212,'y': 66,'state':'down'},"
				"{'type':'touch','x':245,'y': 61,'state':'move'},"
				"{'type':'touch','x':286,'y': 56,'state':'move'},"
				"{'type':'touch','x':315,'y': 55,'state':'move'},"
				"{'type':'touch','x':334,'y': 55,'state':'move'},"
				"{'type':'touch','x':350,'y': 57,'state':'move'},"
				"{'type':'touch','x':359,'y': 59,'state':'move'},"
				"{'type':'touch','x':362,'y': 59,'state':'move'},"
				"{'type':'touch','x':364,'y': 60,'state':'move'},"
				"{'type':'touch','x':366,'y': 61,'state':'move'},"
				"{'type':'touch','x':370,'y': 61,'state':'move'},"
				"{'type':'touch','x':374,'y': 62,'state':'move'},"
				"{'type':'touch','x':376,'y': 63,'state':'move'},"
				"{'type':'touch','x':377,'y': 64,'state':'move'},"
				"{'type':'touch','x':378,'y': 66,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'touch','x':366,'y': 68,'state':'move'},"
				"{'type':'touch','x':176,'y': 71,'state':'down'},"
				"{'type':'touch','x':176,'y': 71,'state':'up'},"
				"{'type':'touch','x':176,'y': 71,'state':'down'},"
				"{'type':'touch','x':176,'y': 71,'state':'up'},"
				"{'type':'touch','x': 70,'y': 60,'state':'down'},"
				"{'type':'touch','x': 70,'y': 60,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'touch','x': 70,'y': 60,'state':'down'},"
				"{'type':'touch','x': 70,'y': 60,'state':'up'},"
				"{'type':'touch','x': 72,'y': 59,'state':'down'},"
				"{'type':'touch','x': 72,'y': 59,'state':'up'},"
				"{'type':'touch','x': 55,'y': 61,'state':'down'},"
				"{'type':'touch','x': 55,'y': 61,'state':'up'},"
				"{'type':'touch','x': 55,'y': 61,'state':'down'},"
				"{'type':'touch','x': 55,'y': 61,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String date_entry_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_date_entry_%d.svg'},"

				"{'type':'key','key': 48,'state':'down','modifier':''     ,'character':'0'},"
				"{'type':'key','key': 48,'state':'up'  ,'modifier':''     ,'character':'0'},"
				"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
				"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'down','modifier':''     ,'character':'1'},"
				"{'type':'key','key': 49,'state':'up'  ,'modifier':''     ,'character':'1'},"
				"{'type':'key','key': 57,'state':'down','modifier':''     ,'character':'9'},"
				"{'type':'key','key': 57,'state':'up'  ,'modifier':''     ,'character':'9'},"
				"{'type':'key','key': 54,'state':'down','modifier':''     ,'character':'6'},"
				"{'type':'key','key': 54,'state':'up'  ,'modifier':''     ,'character':'6'},"
				"{'type':'key','key': 53,'state':'down','modifier':''     ,'character':'5'},"
				"{'type':'key','key': 53,'state':'up'  ,'modifier':''     ,'character':'5'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'touch','x':446,'y':161,'state':'down'},"
				"{'type':'touch','x':446,'y':161,'state':'up'},"
				"{'type':'touch','x':117,'y':209,'state':'down'},"
				"{'type':'touch','x':117,'y':209,'state':'up'},"
				"{'type':'touch','x': 90,'y':325,'state':'down'},"
				"{'type':'touch','x': 90,'y':325,'state':'up'},"
				"{'type':'touch','x':201,'y':209,'state':'down'},"
				"{'type':'touch','x':201,'y':209,'state':'up'},"
				"{'type':'touch','x':186,'y':365,'state':'down'},"
				"{'type':'touch','x':186,'y':365,'state':'up'},"
				"{'type':'touch','x':114,'y':213,'state':'down'},"
				"{'type':'touch','x':114,'y':213,'state':'up'},"
				"{'type':'touch','x': 92,'y':366,'state':'down'},"
				"{'type':'touch','x': 92,'y':366,'state':'up'},"
				"{'type':'touch','x':120,'y':383,'state':'down'},"
				"{'type':'touch','x':120,'y':383,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'touch','x':448,'y':170,'state':'down'},"
				"{'type':'touch','x':448,'y':170,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String msg_dialog_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_msg_dialog_%d.svg'},"

				"{'type':'touch','x':239,'y': 62,'state':'down'},"
				"{'type':'touch','x':239,'y': 62,'state':'up'},"
				"{'type':'key','key': 10,'state':'down','modifier':''     ,'character':'J'},"
				"{'type':'key','key': 10,'state':'up'  ,'modifier':''     ,'character':'J'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				
				"{'type':'touch','x':239,'y': 62,'state':'down'},"
				"{'type':'touch','x':239,'y': 62,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'key','key': 27,'state':'down','modifier':''     ,'character':'['},"
				"{'type':'key','key': 27,'state':'up'  ,'modifier':''     ,'character':'['},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'key','key': 10,'state':'down','modifier':''     ,'character':'J'},"
				"{'type':'key','key': 10,'state':'up'  ,'modifier':''     ,'character':'J'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'touch','x':323,'y':379,'state':'down'},"
				"{'type':'touch','x':323,'y':379,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				
				;

			String entry_dialog_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_entry_dialog_%d.svg'},"
				"{'type':'touch','x':225,'y': 64,'state':'down'},"
				"{'type':'touch','x':225,'y': 64,'state':'up'},"
				"{'type':'key','key':104,'state':'down','modifier':''     ,'character':'h'},"
				"{'type':'key','key':104,'state':'up'  ,'modifier':''     ,'character':'h'},"
				"{'type':'key','key':101,'state':'down','modifier':''     ,'character':'e'},"
				"{'type':'key','key':101,'state':'up'  ,'modifier':''     ,'character':'e'},"
				"{'type':'key','key':107,'state':'down','modifier':''     ,'character':'k'},"
				"{'type':'key','key':107,'state':'up'  ,'modifier':''     ,'character':'k'},"
				"{'type':'key','key':107,'state':'down','modifier':''     ,'character':'k'},"
				"{'type':'key','key':107,'state':'up'  ,'modifier':''     ,'character':'k'},"
				"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
				"{'type':'key','key':108,'state':'down','modifier':''     ,'character':'l'},"
				"{'type':'key','key':108,'state':'up'  ,'modifier':''     ,'character':'l'},"
				"{'type':'key','key':108,'state':'down','modifier':''     ,'character':'l'},"
				"{'type':'key','key':108,'state':'up'  ,'modifier':''     ,'character':'l'},"
				"{'type':'key','key':111,'state':'down','modifier':''     ,'character':'o'},"
				"{'type':'key','key':111,'state':'up'  ,'modifier':''     ,'character':'o'},"
				"{'type':'key','key': 32,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key': 32,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'key','key':119,'state':'down','modifier':''     ,'character':'w'},"
				"{'type':'key','key':119,'state':'up'  ,'modifier':''     ,'character':'w'},"
				"{'type':'key','key':111,'state':'down','modifier':''     ,'character':'o'},"
				"{'type':'key','key':111,'state':'up'  ,'modifier':''     ,'character':'o'},"
				"{'type':'key','key':114,'state':'down','modifier':''     ,'character':'r'},"
				"{'type':'key','key':114,'state':'up'  ,'modifier':''     ,'character':'r'},"
				"{'type':'key','key':108,'state':'down','modifier':''     ,'character':'l'},"
				"{'type':'key','key':107,'state':'down','modifier':''     ,'character':'k'},"
				"{'type':'key','key':107,'state':'up'  ,'modifier':''     ,'character':'k'},"
				"{'type':'key','key':108,'state':'up'  ,'modifier':''     ,'character':'l'},"
				"{'type':'key','key':  8,'state':'down','modifier':''     ,'character':'H'},"
				"{'type':'key','key':  8,'state':'up'  ,'modifier':''     ,'character':'H'},"
				"{'type':'key','key':100,'state':'down','modifier':''     ,'character':'d'},"
				"{'type':'key','key':100,'state':'up'  ,'modifier':''     ,'character':'d'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':435,'y':301,'state':'down'},"
				"{'type':'touch','x':435,'y':301,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;


			String color_picker_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_color_picker_%d.svg'},"
				"{'type':'touch','x':446,'y':108,'state':'down'},"
				"{'type':'touch','x':446,'y':108,'state':'up'},"
				"{'type':'touch','x':193,'y':177,'state':'down'},"
				"{'type':'touch','x':193,'y':177,'state':'up'},"
				"{'type':'touch','x':248,'y':232,'state':'down'},"
				"{'type':'touch','x':241,'y':233,'state':'move'},"
				"{'type':'touch','x':212,'y':235,'state':'move'},"
				"{'type':'touch','x':188,'y':234,'state':'move'},"
				"{'type':'touch','x':176,'y':232,'state':'move'},"
				"{'type':'touch','x':172,'y':232,'state':'move'},"
				"{'type':'touch','x':168,'y':233,'state':'move'},"
				"{'type':'touch','x':166,'y':233,'state':'move'},"
				"{'type':'touch','x':164,'y':233,'state':'move'},"
				"{'type':'touch','x':163,'y':234,'state':'move'},"
				"{'type':'touch','x':161,'y':234,'state':'move'},"
				"{'type':'touch','x':160,'y':234,'state':'up'},"
				"{'type':'touch','x':206,'y':291,'state':'down'},"
				"{'type':'touch','x':226,'y':298,'state':'move'},"
				"{'type':'touch','x':238,'y':297,'state':'move'},"
				"{'type':'touch','x':246,'y':296,'state':'move'},"
				"{'type':'touch','x':248,'y':296,'state':'move'},"
				"{'type':'touch','x':248,'y':296,'state':'move'},"
				"{'type':'touch','x':248,'y':296,'state':'up'},"
				"{'type':'touch','x':201,'y':348,'state':'down'},"
				"{'type':'touch','x':187,'y':344,'state':'move'},"
				"{'type':'touch','x':185,'y':344,'state':'move'},"
				"{'type':'touch','x':182,'y':344,'state':'move'},"
				"{'type':'touch','x':182,'y':344,'state':'move'},"
				"{'type':'touch','x':171,'y':344,'state':'move'},"
				"{'type':'touch','x':171,'y':344,'state':'move'},"
				"{'type':'touch','x':177,'y':343,'state':'move'},"
				"{'type':'touch','x':177,'y':343,'state':'move'},"
				"{'type':'touch','x':177,'y':343,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'key','key': 10,'state':'down','modifier':''     ,'character':'J'},"
				"{'type':'key','key': 10,'state':'up'  ,'modifier':''     ,'character':'J'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;


			String file_dialog_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_file_dialog_%d.svg'},"

				"{'type':'touch','x':426,'y':341,'state':'down'},"
				"{'type':'touch','x':426,'y':341,'state':'up'},"
				"{'type':'touch','x':269,'y': 65,'state':'down'},"
				"{'type':'touch','x':269,'y': 65,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"

				"{'type':'touch','x':367,'y':424,'state':'down'},"
				"{'type':'touch','x':367,'y':424,'state':'up'},"
				;

			String dir_dialog_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_dir_dialog_%d.svg'},"

				"{'type':'touch','x':235,'y': 66,'state':'down'},"
				"{'type':'touch','x':235,'y': 66,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				"{'type':'touch','x':158,'y':434,'state':'down'},"
				"{'type':'touch','x':158,'y':434,'state':'up'},"
				;


			String roller_test = 
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_roller_%d.svg'},"

				"{'type':'touch','x':176,'y':135,'state':'down'},"
				"{'type':'touch','x':176,'y':135,'state':'up'},"
				"{'type':'touch','x':176,'y':135,'state':'down'},"
				"{'type':'touch','x':173,'y':126,'state':'move'},"
				"{'type':'touch','x':170,'y':112,'state':'move'},"
				"{'type':'touch','x':170,'y':101,'state':'move'},"
				"{'type':'touch','x':170,'y': 95,'state':'move'},"
				"{'type':'touch','x':170,'y': 89,'state':'move'},"
				"{'type':'touch','x':170,'y': 87,'state':'move'},"
				"{'type':'touch','x':171,'y': 84,'state':'move'},"
				"{'type':'touch','x':171,'y': 81,'state':'move'},"
				"{'type':'touch','x':174,'y': 74,'state':'move'},"
				"{'type':'touch','x':177,'y': 65,'state':'move'},"
				"{'type':'touch','x':178,'y': 61,'state':'move'},"
				"{'type':'touch','x':178,'y': 57,'state':'move'},"
				"{'type':'touch','x':178,'y': 54,'state':'move'},"
				"{'type':'touch','x':179,'y': 49,'state':'move'},"
				"{'type':'touch','x':179,'y': 46,'state':'move'},"
				"{'type':'touch','x':179,'y': 44,'state':'move'},"
				"{'type':'touch','x':179,'y': 41,'state':'move'},"
				"{'type':'touch','x':179,'y': 41,'state':'move'},"
				"{'type':'touch','x':179,'y': 41,'state':'up'},"
				"{'type':'touch','x':178,'y': 48,'state':'down'},"
				"{'type':'touch','x':178,'y': 48,'state':'up'},"
				"{'type':'touch','x':244,'y':129,'state':'down'},"
				"{'type':'touch','x':244,'y':129,'state':'up'},"
				"{'type':'touch','x':244,'y':129,'state':'down'},"
				"{'type':'touch','x':244,'y':129,'state':'up'},"
				"{'type':'touch','x':244,'y':129,'state':'down'},"
				"{'type':'touch','x':244,'y':119,'state':'move'},"
				"{'type':'touch','x':244,'y':118,'state':'move'},"
				"{'type':'touch','x':244,'y':117,'state':'move'},"
				"{'type':'touch','x':247,'y':114,'state':'move'},"
				"{'type':'touch','x':248,'y':117,'state':'move'},"
				"{'type':'touch','x':248,'y':116,'state':'move'},"
				"{'type':'touch','x':248,'y':113,'state':'move'},"
				"{'type':'touch','x':248,'y':111,'state':'move'},"
				"{'type':'touch','x':248,'y':100,'state':'move'},"
				"{'type':'touch','x':245,'y': 49,'state':'move'},"
				"{'type':'touch','x':249,'y':-63,'state':'move'},"
				"{'type':'touch','x':259,'y':-63,'state':'move'},"
				"{'type':'touch','x':267,'y':-63,'state':'move'},"
				"{'type':'touch','x':267,'y':-61,'state':'move'},"
				"{'type':'touch','x':266,'y':-59,'state':'move'},"
				"{'type':'touch','x':266,'y':-58,'state':'move'},"
				"{'type':'touch','x':261,'y':-53,'state':'move'},"
				"{'type':'touch','x':251,'y':-20,'state':'move'},"
				"{'type':'touch','x':248,'y': 39,'state':'move'},"
				"{'type':'touch','x':253,'y': 76,'state':'move'},"
				"{'type':'touch','x':261,'y':115,'state':'move'},"
				"{'type':'touch','x':267,'y':141,'state':'move'},"
				"{'type':'touch','x':274,'y':162,'state':'move'},"
				"{'type':'touch','x':276,'y':168,'state':'up'},"
				"{'type':'touch','x':258,'y':156,'state':'down'},"
				"{'type':'touch','x':258,'y':156,'state':'up'},"
				"{'type':'touch','x':258,'y':156,'state':'down'},"
				"{'type':'touch','x':258,'y':156,'state':'up'},"
				"{'type':'touch','x':247,'y':132,'state':'down'},"
				"{'type':'touch','x':247,'y':132,'state':'up'},"
				"{'type':'touch','x':247,'y':132,'state':'down'},"
				"{'type':'touch','x':247,'y':132,'state':'up'},"
				"{'type':'touch','x':299,'y':137,'state':'context-menu'},"
				"{'type':'touch','x':299,'y':137,'state':'down'},"
				"{'type':'touch','x':299,'y':137,'state':'up'},"
				"{'type':'touch','x':299,'y':137,'state':'down'},"
				"{'type':'touch','x':299,'y':137,'state':'up'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

			String timer_test =
				"{'type':'snapshot','filename':'$(ui.tests)/out/sample_timer_%d.svg'},"
				"{'type':'key','key':128248,'state':'down','modifier':''     ,'character':' '},"
				"{'type':'key','key':128248,'state':'up'  ,'modifier':''     ,'character':' '},"
				;

				script += icon_list_test;
				script += focus_on("Timer")       + enter_test + timer_test        + exit_test;
				script += focus_on("Roller")      + enter_test + roller_test       + exit_test;
				script += focus_on("DirDlg")      + enter_test + dir_dialog_test   + exit_test;
				script += focus_on("FileDlg")     + enter_test + file_dialog_test  + exit_test;
				script += focus_on("ColorPicker") + enter_test + color_picker_test + exit_test;
				script += focus_on("DateEntry")   + enter_test + date_entry_test   + exit_test;
				script += focus_on("EntryDlg")    + enter_test + entry_dialog_test + exit_test;
				script += focus_on("MessageDlg")  + enter_test + msg_dialog_test   + exit_test;
				script += focus_on("BarChart")    + enter_test + bar_chart_test    + exit_test;
				script += focus_on("Button")      + enter_test + button_test       + exit_test;
				script += focus_on("Canvas")      + enter_test + canvas_test       + exit_test;
				script += focus_on("Calendar")    + enter_test + calendar_test     + exit_test;
				script += focus_on("Column")      + enter_test + column_test       + exit_test;
				script += focus_on("Combo")       + enter_test + combo_test        + exit_test;
				script += focus_on("Edit")        + enter_test + edit_test         + exit_test;
				script += focus_on("Grid")        + enter_test + grid_test         + exit_test;
				script += focus_on("Icon")        + enter_test + icon_test         + exit_test;
				script += focus_on("LineChart")   + enter_test + line_chart_test   + exit_test;
				script += focus_on("List")        + enter_test + list_test         + exit_test;
				script += focus_on("Keyboard")    + enter_test + keyboard_test     + exit_test;
				script += focus_on("Label")       + enter_test + label_test        + exit_test;
				script += focus_on("Pane")        + enter_test + pane_test         + exit_test;
				script += focus_on("Picture")     + enter_test + picture_test      + exit_test;
				script += focus_on("PieChart")    + enter_test + pie_chart_test    + exit_test;
				script += focus_on("Popup")       + enter_test + popup_test        + exit_test;
				script += focus_on("ProgressBar") + enter_test + progress_test     + exit_test;
				script += focus_on("Row")         + enter_test + row_test          + exit_test;
				script += focus_on("ScrollView")  + enter_test + scroll_test       + exit_test;
				script += focus_on("Slider")      + enter_test + slider_test       + exit_test;
				script += focus_on("Switch")      + enter_test + switch_test       + exit_test;
				script += focus_on("Window")      + enter_test + window_test       + exit_test;
				script += focus_on("Speedometer") + enter_test + speed_test        + exit_test;
				script += focus_on("TableView")   + enter_test + table_view_test   + exit_test;
				script += focus_on("TabView")     + enter_test + tab_view_test     + exit_test;
				script += focus_on("TreeGrid")    + enter_test + tree_grid_test    + exit_test;
				script += focus_on("Theme")       + enter_test + palette_test      + exit_test;

				// Exit all
				script += exit_test + "]";
			Window::test_shadows(true);

			UIManager::notifier()->start_script(script, "$(ui.tests)/out/sample_%d.svg");
			{
				UIManager::styles()->style("pearl");
				UIManager::colors()->appearance("light");
				sample_icon_menu();
			}
			Window::test_shadows(false);
		}
#endif
	}

	void test_unitary()
	{
#if defined(_DEBUG) && defined(ALL_TESTS)
		static bool done = false;

		if (done == false)
		{
			MemoryLeakLog
			done = true;
			File::test();
			Directory::test();
			MaskValidator::test();
			Entry::test(); 
			String::test();
			Settings::test();
			TextStream::test();
			Json::test();
			WidgetStyle::test();
		}
#endif
	}
}
