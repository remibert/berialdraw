#pragma once
#include "dialog/dialog_base.hpp"
namespace berialdraw
{
	class Checkbox;
	class Edit;
	class TreeGrid;
	class TreeFile;
	class TreeActivationEvent;
	class TreeSelectionEvent;
	class Widget;

	/** Shared top-level directory browser behavior for file and folder dialogs. */
	class FileSystemDialog : public DialogBase
	{
	public:
		/** Destroy the directory browser. */
		virtual ~FileSystemDialog();

		/** Set the directory opened by the next show() call, or navigate immediately while visible.
		@param path Existing directory path. */
		void initial_directory(const String& path);

		/** Return the configured starting directory. */
		const String& initial_directory() const { return m_initial_directory; }

		/** Show or hide hidden filesystem entries in the browser.
		@param show True to include hidden entries. */
		void show_hidden_files(bool show);

		/** Return whether hidden directories are included in the browser. */
		bool show_hidden_files() const { return m_show_hidden_files; }

		/** Open the dialog and browse its initial directory.
		@return True when the dialog was opened, false if it has no owner or required controls. */
		bool show() override;

		/** Cancel the dialog and notify its owner. */
		void cancel() override = 0;

		/** Restore the shared window representation and current directory. */
		void unserialize(JsonIterator& it) override;

	/// @cond DOXYGEN_IGNORE
	protected:
		/** Initialize shared controls and load the dialog-specific style.
		@param owner Window receiving the result event.
		@param classname Style resource name.
		@param title_id Translation key for the title.
		@param entry_column_title_id Translation key for the browser column.
		@param hidden_entries_label_id Translation key for the hidden-entry checkbox. */
		FileSystemDialog(Window* owner, const char* classname, const char* title_id,
			const char* entry_column_title_id, const char* hidden_entries_label_id);

		/** Rebuild the main listing after navigation or browser-option changes. */
		virtual void rebuild_entries() = 0;

		/** Check that all controls shared by the browser styles were loaded. */
		bool common_widgets_ready() const;

		/** Navigate to an existing directory and rebuild the listing.
		@param path Directory to open. */
		void navigate_to(const String& path);

		/** Translate a message using the active UI language.
		@param message_id Translation key.
		@return Translated text, or the key if no language catalog is available. */
		String translate(const char* message_id) const;

		/** Normalize filesystem text for display without changing stored paths.
		@param text Filesystem text to normalize.
		@return Display-safe text. */
		static String normalize_display_text(const String& text);

		TreeGrid* m_location_grid = nullptr;
		TreeFile* m_file_grid = nullptr;
		Edit* m_path_edit = nullptr;
		Checkbox* m_hidden_files_checkbox = nullptr;
		Vector<String> m_location_paths;
		Vector<uint64_t> m_location_node_ids;
		String m_initial_directory;
		String m_current_directory;
		bool m_show_hidden_files = false;

		static constexpr Dim PATH_EDIT_ID = 7008;
		static constexpr Dim LOCATION_GRID_ID = 7011;
		static constexpr Dim FILE_GRID_ID = 7012;
		static constexpr Dim HIDDEN_FILES_CHECKBOX_ID = 7022;

		/** Rebuild the listing when the hidden-entry checkbox changes. */
		void on_hidden_files_check(Widget* widget, const CheckEvent& event);
		/** Navigate to the path field value when Enter is pressed. */
		void on_path_key(Widget* widget, const KeyEvent& event);
		/** Navigate to the selected location shortcut. */
		void on_location_selection(Widget* widget, const TreeSelectionEvent& event);
		/** Synchronize the dialog after TreeFile activates a directory. */
		void on_tree_file_activation(Widget* widget, const TreeActivationEvent& event);

	private:
		/** Bind shared controls to the browser callbacks. */
		void bind_common_widgets(const char* entry_column_title_id, const char* hidden_entries_label_id);
		/** Populate the standard user-directory shortcuts. */
		void populate_locations();
		/** Update the open-folder state of location shortcuts. */
		void update_location_icons();
		/** Navigate using the current path field value. */
		void go_to_path();
	/// @endcond
	};
}
