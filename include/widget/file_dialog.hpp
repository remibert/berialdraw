#pragma once
namespace berialdraw
{
	class Button;
	class Checkbox;
	class Combo;
	class Directory;
	class Edit;
	class Label;
	class Pane;
	class TreeGrid;
	class TreeItem;

	/** A BerialDraw file picker presented as a top-level modal window. */
	class FileDialog : public Window
	{
	public:
		/** Create a file picker owned by a window. The owner receives the result event. */
		FileDialog(Window* owner);

		/** Destroy the file picker. */
		virtual ~FileDialog();

		/** Set or get the initial directory. */
		void initial_directory(const String& path);
		const String& initial_directory() const { return m_initial_directory; }

		/** Enable or disable selecting several files. */
		void multiple_selection(bool enabled);
		bool multiple_selection() const { return m_multiple_selection; }

		/** Add a named extension filter, e.g. "Images" and "*.png;*.jpg". */
		void add_filter(const String& label, const String& patterns);

		/** Remove custom filters and restore the all-files filter. */
		void clear_filters();

		/** Show or hide hidden files in the browser. Hidden files are hidden by default. */
		void show_hidden_files(bool show);
		bool show_hidden_files() const { return m_show_hidden_files; }

		/** Open the file picker. Results are delivered through FileDialogEvent. */
		bool show();

		/** Close the file picker without accepting a selection. */
		void close();

		/** Accept the selected files or the filename entered by the user. */
		void accept();

		/** Cancel the dialog and emit a cancelled result. */
		void cancel();

		/** Get the paths from the most recent accepted result. */
		const Vector<String>& selected_files() const { return m_selected_files; }

		/** Get whether the most recent result was accepted. */
		bool accepted() const { return m_accepted; }

		/** Serialize the dialog window. */
		void serialize(JsonIterator& it) override;

		/** Restore the dialog window style and children. */
		void unserialize(JsonIterator& it) override;

		/** Exclude this transient dialog window from persistent UI serialization. */
		bool is_transient() const override { return true; }

#ifdef _DEBUG
		/** Run FileDialog unit tests. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
		static void test5();
#endif

	protected:
		/** Fit the modal window and panel to the current screen size. */
		void place() override;

	private:
		struct Filter
		{
			String label;
			String patterns;
		};

		struct FileEntry
		{
			uint64_t node_id = 0;
			String path;
			bool directory = false;
		};

		void bind_widgets();
		void populate_locations();
		void populate_files();
		void navigate_to(const String& path);
		void go_to_path();
		void refresh_selection();
		void update_open_button();
		void publish_result(bool accepted);
		void on_key(Widget* widget, const KeyEvent& event);
		String translate(const char* message_id) const;
		String current_filter_patterns() const;
		bool matches_filter(Directory& directory, const String& patterns) const;
		FileEntry* find_file_entry(uint64_t node_id);

		void on_open_click(Widget* widget, const ClickEvent& event);
		void on_cancel_click(Widget* widget, const ClickEvent& event);
		void on_filter_selection(Widget* widget, const SelectionEvent& event);
		void on_hidden_files_check(Widget* widget, const CheckEvent& event);
		void on_path_key(Widget* widget, const KeyEvent& event);
		void on_file_key(Widget* widget, const KeyEvent& event);
		void on_filename_key(Widget* widget, const KeyEvent& event);
		void on_file_selection(Widget* widget, const TreeSelectionEvent& event);
		void on_location_selection(Widget* widget, const TreeSelectionEvent& event);
		void update_location_icons();

		Pane* m_panel = nullptr;
		Window* m_owner = nullptr;
		Label* m_title = nullptr;
		TreeGrid* m_location_grid = nullptr;
		TreeGrid* m_file_grid = nullptr;
		Edit* m_path_edit = nullptr;
		Edit* m_filename_edit = nullptr;
		Combo* m_filter_combo = nullptr;
		Checkbox* m_hidden_files_checkbox = nullptr;
		Button* m_open_button = nullptr;
		Button* m_cancel_button = nullptr;

		Vector<String> m_location_paths;
		Vector<uint64_t> m_location_node_ids;
		Vector<FileEntry> m_file_entries;
		Vector<Filter> m_filters;
		Vector<String> m_selected_files;
		String m_initial_directory;
		String m_current_directory;
		bool m_multiple_selection = false;
		bool m_accepted = false;
		bool m_filename_overrides_selection = false;
		bool m_show_hidden_files = false;
		bool m_visible = false;
		uint32_t m_filter_index = 0;

		static constexpr Dim PANEL_ID = 7001;
		static constexpr Dim TITLE_ID = 7004;
		static constexpr Dim PATH_EDIT_ID = 7008;
		static constexpr Dim LOCATION_GRID_ID = 7011;
		static constexpr Dim FILE_GRID_ID = 7012;
		static constexpr Dim FILENAME_LABEL_ID = 7014;
		static constexpr Dim FILENAME_EDIT_ID = 7015;
		static constexpr Dim FILTER_LABEL_ID = 7017;
		static constexpr Dim FILTER_COMBO_ID = 7018;
		static constexpr Dim HIDDEN_FILES_CHECKBOX_ID = 7022;
		static constexpr Dim CANCEL_BUTTON_ID = 7020;
		static constexpr Dim OPEN_BUTTON_ID = 7021;
	};
}
