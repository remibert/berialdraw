#include "berialdraw_imp.hpp"
using namespace berialdraw;

class KeyboardTest1
{
public:
	KeyboardTest1() : 
		m_window(),
		m_grid(&m_window),
		m_label(&m_grid),
		m_keyboard(&m_grid)
	{
		m_window.size(480,240);
		m_window.position(0,0);
		m_keyboard.cell(1,0);
		m_label.cell(0,0);
		m_label.size_policy(SizePolicy::SHRINK_HEIGHT);
		m_label.text("");
		m_label.id(123);
		m_label.align(Align::ALIGN_LEFT);
		m_keyboard.bind(this, &KeyboardTest1::on_key);
	}

	void on_key(Widget * widget, const KeyEvent & evt)
	{
		if (evt.state() == KeyEvent::KEY_DOWN)
		{
			if (evt.key() == (wchar_t)ReservedKey::KEY_BACKSPACE)
			{
				m_string.remove(-1);
			}
			else
			{
				m_string += evt.key();
			}
		}
		m_label.text(m_string);
		m_received = true;
	}

	bool received()
	{
		bool result = m_received;
		m_received = false;
		return result;
	}

	const String & get_string()
	{
		return m_string;
	}

	Window   m_window;
	Grid     m_grid;
	Keyboard m_keyboard;
	Label    m_label;
	String   m_string;
	bool     m_received = true;
};

void Keyboard::test1()
{
	// MemoryLeakTracer::stat();
	KeyboardTest1 t1;


	UIManager::desktop()->dispatch();
	//int i = 0;
	//uint32_t length = 0;


	UIManager::desktop()->dispatch();

	


	String script(
	"["
		"{'type':'touch','x': 15,'y':170,'state':'down'},"
		"{'type':'touch','x': 15,'y':170,'state':'up'},"
		"{'type':'touch','x':289,'y':162,'state':'down'},"
		"{'type':'touch','x':289,'y':162,'state':'up'},"
		"{'type':'touch','x': 18,'y':174,'state':'down'},"
		"{'type':'touch','x': 18,'y':174,'state':'up'},"
		"{'type':'touch','x':410,'y': 46,'state':'down'},"
		"{'type':'touch','x':410,'y': 47,'state':'up'},"
		"{'type':'touch','x':410,'y': 47,'state':'up'},"
		"{'type':'touch','x':338,'y':170,'state':'down'},"
		"{'type':'touch','x':338,'y':170,'state':'up'},"
		"{'type':'touch','x':315,'y':114,'state':'down'},"
		"{'type':'touch','x':315,'y':114,'state':'up'},"
		"{'type':'touch','x':407,'y': 57,'state':'down'},"
		"{'type':'touch','x':407,'y': 57,'state':'up'},"
		"{'type':'touch','x':316,'y': 58,'state':'down'},"
		"{'type':'touch','x':316,'y': 58,'state':'up'},"
		"{'type':'touch','x':163,'y': 61,'state':'down'},"
		"{'type':'touch','x':163,'y': 61,'state':'up'},"
		"{'type':'touch','x': 55,'y':228,'state':'down'},"
		"{'type':'touch','x': 55,'y':228,'state':'up'},"
		"{'type':'touch','x':157,'y':158,'state':'down'},"
		"{'type':'touch','x':157,'y':158,'state':'up'},"
		"{'type':'touch','x':183,'y':204,'state':'down'},"
		"{'type':'touch','x':183,'y':204,'state':'up'},"
		"{'type':'touch','x': 45,'y':204,'state':'down'},"
		"{'type':'touch','x': 45,'y':204,'state':'up'},"
		"{'type':'touch','x':221,'y': 54,'state':'down'},"
		"{'type':'touch','x':221,'y': 54,'state':'up'},"
		"{'type':'touch','x':309,'y': 51,'state':'down'},"
		"{'type':'touch','x':309,'y': 51,'state':'up'},"
		"{'type':'touch','x':137,'y':206,'state':'down'},"
		"{'type':'touch','x':137,'y':206,'state':'up'},"
		"{'type':'touch','x':238,'y':156,'state':'down'},"
		"{'type':'touch','x':238,'y':156,'state':'up'},"
		"{'type':'touch','x': 27,'y':106,'state':'down'},"
		"{'type':'touch','x': 27,'y':106,'state':'up'},"
		"{'type':'touch','x': 72,'y':108,'state':'down'},"
		"{'type':'touch','x': 72,'y':108,'state':'up'},"
		"{'type':'touch','x':170,'y':207,'state':'down'},"
		"{'type':'touch','x':170,'y':207,'state':'up'},"
		"{'type':'touch','x':292,'y':164,'state':'down'},"

		"{'type':'touch','x':292,'y':164,'state':'up'},"
		"{'type':'touch','x':363,'y': 48,'state':'down'},"
		"{'type':'touch','x':363,'y': 48,'state':'up'},"
		"{'type':'touch','x':117,'y': 51,'state':'down'},"
		"{'type':'touch','x':117,'y': 51,'state':'up'},"
		"{'type':'touch','x':347,'y':155,'state':'down'},"
		"{'type':'touch','x':347,'y':155,'state':'up'},"
		"{'type':'touch','x':279,'y':212,'state':'down'},"
		"{'type':'touch','x':277,'y':215,'state':'up'},"
		"{'type':'touch','x':277,'y':215,'state':'up'},"
		"{'type':'touch','x': 36,'y':217,'state':'down'},"
		"{'type':'touch','x': 36,'y':217,'state':'up'},"
		"{'type':'touch','x':214,'y':160,'state':'down'},"
		"{'type':'touch','x':214,'y':160,'state':'up'},"
		"{'type':'touch','x':214,'y':160,'state':'up'},"
	"]");
	UIManager::notifier()->play_script(script, "$(ui.tests)/out/keyboard_%d.svg");
}

void Keyboard::test2()
{
}

void Keyboard::test3()
{
}

void Keyboard::test4()
{
}

void Keyboard::test5()
{
}

void Keyboard::test6()
{
}

void Keyboard::test7()
{
}

void Keyboard::test8()
{
}

void Keyboard::test()
{
	static bool done = false;
	if (done == false)
	{
		MemoryLeakLog
		done = true;
		test7();
		test6();
		test5();
		test4();
		test3();
		test2();
		test1();
	}
}
