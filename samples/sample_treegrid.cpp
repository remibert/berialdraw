#include "samples/samples.hpp" // Includes sample components for graphical elements

using namespace berialdraw; // Uses the berialdraw namespace to simplify calls to classes and functions

// Demonstrates a hierarchical table with the tree column placed after two data columns.
class SampleTreeGrid : public Dialog
{
public:
	/** Create a TreeGrid sample with folders and file rows. */
	SampleTreeGrid():
		Dialog()
	{
		// Add the TreeGrid to the dialog's content layout.
		Column* column = new Column(m_content);
		m_tree = new TreeGrid(column);
		m_tree->margin(10);

		// Define data columns first, then designate the third column as the hierarchy.
		uint64_t id_column = m_tree->add_column("ID", 70, 50, 120);
		uint64_t kind_column = m_tree->add_column("Type", 110, 70, 200);
		uint64_t name_column = m_tree->add_column("Name", 240, 120, 420);
		m_tree->hierarchy_column(name_column);

		// Create a small source tree and populate its data cells.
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
	TreeGrid* m_tree = nullptr; // The hierarchical table shown by this dialog.
};

// Sample function to show the TreeGrid widget.
void sample_treegrid(Widget* widget, const ClickEvent& event)
{
	(void)widget;
	(void)event;
	SampleTreeGrid sample;             // Creates the sample dialog.
	sample.title("TreeGrid sample");  // Sets the dialog title.
	sample.add_back_button("Back");   // Adds a button to return to the sample menu.
	sample.exec();                    // Starts the interface and its main loop.
}
