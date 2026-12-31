#include "samples/samples.hpp"

using namespace berialdraw;

class SampleTreeFile : public SampleScreen
{
public:
	SampleTreeFile() : SampleScreen(ContentMode::PLAIN)
	{
		Column* content = new Column(m_content);
		m_tree = new TreeFile(content);
		m_tree->show_icons(true);

		uint64_t name_column = m_tree->add_column("Name", 230, 150, 360);
		m_tree->add_column("Extension", 90, 60, 120);
		m_tree->add_column("Date", 140, 110, 180);
		m_tree->add_column("Size", 90, 70, 120);
		m_tree->hierarchy_column(name_column);

		if (!m_tree->configure(FileTools::home_directory(), true, false, "*"))
		{
			//bd_printf("TreeFile sample: unable to open the home directory\n");
		}
	}

protected:
	TreeFile* m_tree = nullptr;
};

// Open the lazy filesystem TreeFile sample.
void sample_treefile(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleTreeFile sample;
	sample.title("TreeFile sample");
	sample.add_back_button("Back");
	sample.exec();
}
