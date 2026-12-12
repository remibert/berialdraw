#include "samples/samples.hpp" // Includes sample components for graphical elements

using namespace berialdraw; // Uses the berialdraw namespace to simplify calls to classes and functions

class SampleTreeGrid : public Dialog // Shows a scrollable hierarchical file listing
{
public:
	SampleTreeGrid(): Dialog(ContentMode::PLAIN) // Creates a TreeGrid sample with enough rows and columns to exercise scrolling
	{
		Column* column = new Column(m_content); // Adds the TreeGrid to the dialog's content layout
		m_tree = new TreeGrid(column);
		m_tree->scroll_direction(SCROLL_ALL_DIRECTIONS);
		m_tree->scrollbar_visible(true);
		m_tree->show_icons(true);

		uint64_t name_column = m_tree->add_column("Folder / File", 270, 200, 360); // Keeps the hierarchy in the first column
		uint64_t size_column = m_tree->add_column("Size", 90, 70, 140);
		uint64_t date_column = m_tree->add_column("Date", 140, 110, 180);
		m_tree->hierarchy_column(name_column);

		const char* file_sizes[] = { "12 KB", "28 KB", "4 KB", "36 KB", "8 KB" };
		const char* dates[] = { "2026-03-01", "2026-03-05", "2026-03-09", "2026-03-12", "2026-03-16" };

		const uint32_t folder_count = 1000;
		const uint32_t files_per_folder = 50;
		uint32_t file_index = 0;
		Chronometer chrono;

		for (uint32_t folder_index = 0; folder_index < folder_count; folder_index++) // Creates exactly 10,200 TreeItems
		{
			String folder_name;
			folder_name.print("folder_%03u", (unsigned int)(folder_index + 1));
			TreeItem* folder = m_tree->append(folder_name);
			folder->cell(size_column, "-");
			folder->cell(date_column, dates[folder_index % 5]);

			for (uint32_t child_index = 0; child_index < files_per_folder; child_index++)
			{
				String file_name;
				file_name.print("file_%04u.dat", (unsigned int)(file_index + 1));
				TreeItem* file = folder->append_child(file_name);
				file->cell(size_column, file_sizes[file_index % 5]);
				file->cell(date_column, dates[file_index % 5]);
				file_index++;
			}
		}
		printf("TreeGrid data creation: %s\n", chrono.elapsed().c_str());
		Chronometer sizing_chrono;
		m_tree->auto_size_columns(); // Fits columns to their content within configured limits
		printf("TreeGrid column sizing: %s\n", sizing_chrono.elapsed().c_str());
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
