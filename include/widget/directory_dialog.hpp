#pragma once
#include "widget/file_system_dialog.hpp"
namespace berialdraw
{
	class Button;
	class TextInputDialog;
	class TextInputDialogEvent;
	class TreeSelectionEvent;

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
		bool show() override;

		/** Enable or disable the optional Create action that opens a folder-name prompt.
		@param enabled True to show the Create action. */
		void allow_create_directory(bool enabled);

		/** Return whether folder creation is available. */
		bool allow_create_directory() const { return m_allow_create_directory; }

		/** Create the most recently submitted folder name under the current directory.
		@return True when the directory was created successfully. */
		bool create_directory();

		/** Create a named folder under the currently browsed directory.
		@param name Folder name without path separators.
		@return True when the directory was created successfully. */
		bool create_directory(const String& name);

		/** Accept the selected directory, or the current directory if none is selected. */
		void accept() override;

		/** Cancel the dialog and emit a cancelled result. */
		void cancel() override;

		/** Close the dialog and dismiss any open text prompt. */
		void close() override;

		/** Open the folder-name prompt from the shared secondary action. */
		void other() override;

		/** Return the selected path from the latest accepted result, or an empty string after cancellation. */
		const String& selected_directory() const { return m_selected_directory; }

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		/** Run DirectoryDialog unit tests. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
#endif

	private:
		void bind_widgets();
		void rebuild_entries() override;
		void publish_result(bool accepted);
		void on_select_click(Widget* widget, const ClickEvent& event);
		void on_directory_key(Widget* widget, const KeyEvent& event);
		void on_directory_selection(Widget* widget, const TreeSelectionEvent& event);
		void on_create_directory_result(Widget* widget, const TextInputDialogEvent& event);

		TextInputDialog* m_create_directory_dialog = nullptr;
		Button* m_select_button = nullptr;
		String m_selected_directory;
		String m_selection_directory;
		String m_pending_directory_name;
		bool m_allow_create_directory = false;

		static constexpr Dim SELECT_BUTTON_ID = 7021;
	/// @endcond
	};
}
