#include "samples/samples.hpp" // Includes sample components for graphical elements

using namespace berialdraw; // Uses the berialdraw namespace to simplify calls to classes and functions

class SampleTreeGrid : public Dialog // Shows a scrollable hierarchical file listing
{
public:
	SampleTreeGrid(): Dialog() // Creates a TreeGrid sample with enough rows and columns to exercise scrolling
	{
		Column* column = new Column(m_content); // Adds the TreeGrid to the dialog's content layout
		m_tree = new TreeGrid(column);
		m_tree->size(320, 360); // Sets a fixed viewport so both scrollbars are visible
		m_tree->scroll_direction(SCROLL_ALL_DIRECTIONS);
		m_tree->scrollbar_visible(true);

		uint64_t name_column = m_tree->add_column("Folder / File", 270, 200, 360); // Keeps the hierarchy in the first column
		uint64_t size_column = m_tree->add_column("Size", 90, 70, 140);
		uint64_t date_column = m_tree->add_column("Date", 140, 110, 180);
		m_tree->hierarchy_column(name_column);

		const char* folder_names[] = { "alpha", "beta", "gamma", "delta", "epsilon" }; // Names five folder rows
		const char* file_names[] = { "README.md", "main.cpp", "config.json", "data.csv", "notes.txt" };
		const char* file_sizes[] = { "12 KB", "28 KB", "4 KB", "36 KB", "8 KB" };
		const char* dates[] = { "2026-03-01", "2026-03-05", "2026-03-09", "2026-03-12", "2026-03-16" };

		for (uint32_t folder_index = 0; folder_index < 5; folder_index++) // Adds five folders and their file rows
		{
			TreeItem* folder = m_tree->append(folder_names[folder_index]);
			folder->cell(size_column, "-");
			folder->cell(date_column, dates[folder_index % 5]);
			folder->show_icons(true);

			for (uint32_t file_index = 0; file_index < 5; file_index++)
			{
				uint32_t value_index = (folder_index + file_index) % 5;
				TreeItem* file = folder->append_child(file_names[file_index]);
				file->cell(size_column, file_sizes[value_index]);
				file->cell(date_column, dates[value_index]);
				file->show_icons(true);
			}
		}
		m_tree->auto_size_columns(); // Fits columns to their content within configured limits
	}

protected:
	TreeGrid* m_tree = nullptr; // Holds the hierarchical table shown by this dialog
};

void sample_treegrid(Widget* widget, const ClickEvent& event) // Opens the TreeGrid sample
{
	(void)widget; // Ignores the calling menu widget
	(void)event; // Ignores the menu click event
	SampleTreeGrid sample;
	sample.title("TreeGrid sample");
	sample.add_back_button("Back");
	sample.exec();
}
