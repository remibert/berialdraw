#pragma once
#include "widget/file_system_dialog.hpp"
namespace berialdraw
{
	class Button;
	class Edit;
	class Row;
	class TreeItem;

	/** A top-level modal dialog for selecting a directory. */
	class DirectoryDialog : public FileSystemDialog
	{
	public:
		/** Create a directory picker owned by a window. The owner receives the result event. */
		DirectoryDialog(Window* owner);

		/** Destroy the directory picker. */
		virtual ~DirectoryDialog();

		/** Open the picker and clear the previous result.
		@return True when the dialog was opened successfully. */
		bool show();

		/** Enable or disable the optional create-directory controls.
		@param enabled True to show the new-folder field and Create button. */
		void allow_create_directory(bool enabled);

		/** Return whether folder creation is available. */
		bool allow_create_directory() const { return m_allow_create_directory; }

		/** Create the entered folder under the currently browsed directory.
		@return True when the directory was created successfully. */
		bool create_directory();

		/** Accept the selected directory, or the current directory if none is selected. */
		void accept();

		/** Cancel the dialog and emit a cancelled result. */
		void cancel() override;

		/** Return the selected path from the latest accepted result, or an empty string after cancellation. */
		const String& selected_directory() const { return m_selected_directory; }

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		/** Run DirectoryDialog unit tests. */
		static void test();
		static void test1();
		static void test2();
#endif

	private:
		struct DirectoryEntry
		{
			uint64_t node_id = 0;
			String path;
		};

		void bind_widgets();
		void rebuild_entries() override;
		DirectoryEntry* find_directory_entry(uint64_t node_id);
		void publish_result(bool accepted);
		void on_select_click(Widget* widget, const ClickEvent& event);
		void on_create_directory_click(Widget* widget, const ClickEvent& event);
		void on_new_directory_key(Widget* widget, const KeyEvent& event);
		void on_directory_key(Widget* widget, const KeyEvent& event);
		void on_directory_selection(Widget* widget, const TreeSelectionEvent& event);
		void on_directory_click(Widget* widget, const ClickEvent& event);

		Row* m_create_directory_row = nullptr;
		Edit* m_new_directory_edit = nullptr;
		Button* m_create_directory_button = nullptr;
		Button* m_select_button = nullptr;
		Vector<DirectoryEntry> m_directory_entries;
		String m_selected_directory;
		String m_selection_directory;
		bool m_allow_create_directory = false;
		uint64_t m_last_click_time = 0;
		uint64_t m_last_clicked_node_id = 0;

		static constexpr Dim CREATE_DIRECTORY_ROW_ID = 7023;
		static constexpr Dim NEW_DIRECTORY_EDIT_ID = 7024;
		static constexpr Dim CREATE_DIRECTORY_BUTTON_ID = 7025;
		static constexpr Dim SELECT_BUTTON_ID = 7021;
		static constexpr uint64_t DOUBLE_CLICK_INTERVAL_MS = 500;
	/// @endcond
	};
}
