#include "samples/samples.hpp"

using namespace berialdraw;

class SampleTreeGrid : public Dialog
{
public:
	SampleTreeGrid():
		Dialog()
	{
		Column* column = new Column(m_content);
		m_tree = new TreeGrid(column);
		m_tree->margin(10);
		uint64_t id_column = m_tree->add_column("ID", 70, 50, 120);
		uint64_t kind_column = m_tree->add_column("Type", 110, 70, 200);
		uint64_t name_column = m_tree->add_column("Name", 240, 120, 420);
		m_tree->hierarchy_column(name_column);

		TreeItem* source = m_tree->append("src");
		source->cell(id_column, "1");
		source->cell(kind_column, "Folder");
		TreeItem* widget = source->append_child("widget");
		widget->cell(id_column, "2");
		widget->cell(kind_column, "Folder");
		TreeItem* table = widget->append_child("tree_grid.cpp");
		table->cell(id_column, "3");
		table->cell(kind_column, "Source");
		TreeItem* styles = m_tree->append("styles");
		styles->cell(id_column, "4");
		styles->cell(kind_column, "Folder");
	}

protected:
	TreeGrid* m_tree = nullptr;
};

void sample_treegrid(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleTreeGrid sample;
	sample.title("TreeGrid sample");
	sample.add_back_button("Back");
	sample.exec();
}
