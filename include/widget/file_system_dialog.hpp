#pragma once
namespace berialdraw
{
	class Button;
	class Checkbox;
	class ClickEvent;
	class Edit;
	class KeyEvent;
	class Label;
	class Pane;
	class TreeGrid;
	class TreeFile;
	class TreeActivationEvent;
	class TreeSelectionEvent;
	class Widget;

	/** Shared top-level directory browser behavior for file and folder dialogs. */
	class FileSystemDialog : public Window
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
		bool show();

		/** Close the dialog without accepting a selection. */
		void close();

		/** Cancel the dialog and notify its owner. */
		virtual void cancel() = 0;

		/** Return whether the most recent result was accepted. */
		bool accepted() const { return m_accepted; }

		/** Serialize the base transient-window representation.
		@param it JSON iterator receiving the window properties. */
		void serialize(JsonIterator& it) override;

		/** Restore the base transient-window representation.
		@param it JSON iterator containing the window properties. */
		void unserialize(JsonIterator& it) override;

		/** Exclude this transient dialog from persistent UI serialization. */
		bool is_transient() const override { return true; }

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

		/** Resize and place the modal browser over the current screen. */
		void place() override;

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

		Pane* m_panel = nullptr;
		Window* m_owner = nullptr;
		Label* m_title = nullptr;
		TreeGrid* m_location_grid = nullptr;
		TreeFile* m_file_grid = nullptr;
		Edit* m_path_edit = nullptr;
		Checkbox* m_hidden_files_checkbox = nullptr;
		Button* m_cancel_button = nullptr;
		Vector<String> m_location_paths;
		Vector<uint64_t> m_location_node_ids;
		String m_initial_directory;
		String m_current_directory;
		bool m_accepted = false;
		bool m_show_hidden_files = false;
		bool m_visible = false;

		static constexpr Dim PANEL_ID = 7001;
		static constexpr Dim TITLE_ID = 7004;
		static constexpr Dim PATH_EDIT_ID = 7008;
		static constexpr Dim LOCATION_GRID_ID = 7011;
		static constexpr Dim FILE_GRID_ID = 7012;
		static constexpr Dim HIDDEN_FILES_CHECKBOX_ID = 7022;
		static constexpr Dim CANCEL_BUTTON_ID = 7020;

		/** Close the dialog when Escape is pressed. */
		void on_key(Widget* widget, const KeyEvent& event);
		/** Cancel the dialog from its Cancel button. */
		void on_cancel_click(Widget* widget, const ClickEvent& event);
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
		void bind_common_widgets(const char* title_id, const char* entry_column_title_id,
			const char* hidden_entries_label_id);
		/** Populate the standard user-directory shortcuts. */
		void populate_locations();
		/** Update the open-folder state of location shortcuts. */
		void update_location_icons();
		/** Navigate using the current path field value. */
		void go_to_path();
	/// @endcond
	};
}
