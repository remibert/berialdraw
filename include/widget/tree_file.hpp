#pragma once

#include "widget/tree_grid.hpp"

namespace berialdraw
{
	class Directory;
	class TreeActivationEvent;
	class TreeExpansionEvent;
	class TreeItem;

	/**
	 * @brief Lazy filesystem tree for browsing files and directories.
	 *
	 * TreeFile displays the current directory and loads child entries only when
	 * a directory is expanded. Double-clicking a directory makes it the new root.
	 * Optional columns with IDs 2, 3, and 4 display extension, date, and size.
	 */
	class TreeFile : public TreeGrid
	{
	public:
		/** Create an empty filesystem tree under parent. */
		explicit TreeFile(Widget* parent);

		/** Destroy the tree and its filesystem entry index. */
		~TreeFile() override;

		/** Configure the root and display options, then rebuild the visible tree. */
		bool configure(const String& directory, bool show_files, bool show_hidden_files,
			const String& file_filter);

		/** Set the root directory and rebuild the tree. */
		bool directory(const String& path);

		/** Return the current root directory. */
		const String& directory() const { return m_directory; }

		/** Show or hide files while always retaining directories. */
		void show_files(bool show);

		/** Return whether files are shown. */
		bool show_files() const { return m_show_files; }

		/** Show or hide hidden filesystem entries. */
		void show_hidden_files(bool show);

		/** Return whether hidden filesystem entries are shown. */
		bool show_hidden_files() const { return m_show_hidden_files; }

		/** Set semicolon-separated wildcard filters for files. */
		void file_filter(const String& patterns);

		/** Return the current file filter. */
		const String& file_filter() const { return m_file_filter; }

		/** Re-read the current directory and reset its loaded descendants. */
		bool refresh();

		/** Resolve a visible or loaded node ID to its path and directory flag. */
		bool entry(uint64_t node_id, String& path, bool& is_directory) const;

		/** Return the number of indexed filesystem entries. */
		size_t entry_count() const { return m_entries.size(); }

		/** Clear tree rows and their filesystem index while keeping configuration. */
		void clear() override;

		/** Serialize TreeGrid state and filesystem configuration. */
		void serialize(JsonIterator& it) override;

		/** Restore TreeGrid style and rebuild the filesystem tree from its root path. */
		void unserialize(JsonIterator& it) override;

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
#endif

	private:
		struct Entry
		{
			uint64_t node_id = 0;
			String path;
			bool is_directory = false;
			bool children_loaded = true;
		};

		bool append_directory_entries(TreeItem* parent_item, const String& path);
		bool matches_filter(Directory& directory, const String& patterns) const;
		bool has_column(uint64_t column_id) const;
		void set_cell(TreeItem* item, uint64_t column_id, const String& value) const;
		Entry* find_entry(uint64_t node_id);
		const Entry* find_entry(uint64_t node_id) const;
		TreeItem* find_item(uint64_t node_id) const;
		void load_directory_children(uint64_t node_id);
		void on_tree_expansion(Widget* widget, const TreeExpansionEvent& event);
		void on_tree_activation(Widget* widget, const TreeActivationEvent& event);

		String m_directory;
		String m_file_filter = "*";
		Vector<Entry> m_entries;
		bool m_show_files = true;
		bool m_show_hidden_files = false;
	/// @endcond
	};
}
