#pragma once
#include "widget/file_system_dialog.hpp"
namespace berialdraw
{
	class Combo;
	class Directory;
	class Label;
	class TreeItem;
	class TreeSelectionEvent;

	/** A BerialDraw file picker presented as a top-level modal window. */
	class FileDialog : public FileSystemDialog
	{
	public:
		/** Create a file picker owned by a window. The owner receives the result event. */
		FileDialog(Window* owner);

		/** Destroy the file picker. */
		virtual ~FileDialog();

		/** Enable or disable selecting several files. */
		void multiple_selection(bool enabled);

		/** Return whether multiple-file selection is enabled. */
		bool multiple_selection() const { return m_multiple_selection; }

		/** Add a named extension filter.
		@param label Text displayed in the filter selector.
		@param patterns Semicolon-separated wildcard patterns, e.g. "*.png;*.jpg".
		The first custom filter becomes the default selection. */
		void add_filter(const String& label, const String& patterns);

		/** Remove custom filters and restore the all-files filter. */
		void clear_filters();

		/** Open the file picker and clear any previous selection.
		@return True when the dialog was opened successfully. */
		bool show();

		/** Accept the selected files or the filename entered by the user. */
		void accept();

		/** Cancel the dialog and emit a cancelled result. */
		void cancel() override;

		/** Return the paths from the most recent accepted result. */
		const Vector<String>& selected_files() const { return m_selected_files; }

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		/** Run FileDialog unit tests. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
		static void test5();
#endif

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
		void rebuild_entries() override;
		void refresh_selection();
		void update_open_button();
		void publish_result(bool accepted);
		String current_filter_patterns() const;
		bool matches_filter(Directory& directory, const String& patterns) const;
		FileEntry* find_file_entry(uint64_t node_id);

		void on_open_click(Widget* widget, const ClickEvent& event);
		void on_filter_selection(Widget* widget, const SelectionEvent& event);
		void on_file_key(Widget* widget, const KeyEvent& event);
		void on_filename_key(Widget* widget, const KeyEvent& event);
		void on_file_selection(Widget* widget, const TreeSelectionEvent& event);

		Edit* m_filename_edit = nullptr;
		Combo* m_filter_combo = nullptr;
		Button* m_open_button = nullptr;

		Vector<FileEntry> m_file_entries;
		Vector<Filter> m_filters;
		Vector<String> m_selected_files;
		bool m_multiple_selection = false;
		bool m_filename_overrides_selection = false;
		uint32_t m_filter_index = 0;

		static constexpr Dim FILENAME_LABEL_ID = 7014;
		static constexpr Dim FILENAME_EDIT_ID = 7015;
		static constexpr Dim FILTER_LABEL_ID = 7017;
		static constexpr Dim FILTER_COMBO_ID = 7018;
		static constexpr Dim OPEN_BUTTON_ID = 7021;
	/// @endcond
	};
}
