#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Create a filesystem tree and listen for lazy expansion and activation.
TreeFile::TreeFile(Widget* parent) :
	TreeGrid(parent, sizeof(TreeFile))
{
	m_classname = StyleNames::TYPE_TREE_FILE;
	bind(this, &TreeFile::on_tree_expansion);
	bind(this, &TreeFile::on_tree_activation);
}

// Destroy the filesystem tree.
TreeFile::~TreeFile()
{
}

// Configure the root directory and listing options, then rebuild the tree.
bool TreeFile::configure(const String& directory_path, bool show_files, bool show_hidden_files,
	const String& file_filter)
{
	bool result = false;
	if (directory_path.size() == 0)
	{
		m_directory.clear();
		m_show_files = show_files;
		m_show_hidden_files = show_hidden_files;
		m_file_filter = file_filter;
		result = refresh();
	}
	else
	{
		String normalized = FileTools::normalize_path(directory_path, m_directory);
		if (normalized.size() > 0 && LocalDirectory::exists(normalized.c_str()))
		{
			m_directory = normalized;
			m_show_files = show_files;
			m_show_hidden_files = show_hidden_files;
			m_file_filter = file_filter;
			result = refresh();
		}
		else
		{
			bd_printf_release("TreeFile: directory does not exist: '%s'\n", directory_path.c_str());
		}
	}
	return result;
}

// Set the root directory and rebuild the tree.
bool TreeFile::directory(const String& path)
{
	return configure(path, m_show_files, m_show_hidden_files, m_file_filter);
}

// Show or hide files and refresh the current listing.
void TreeFile::show_files(bool show)
{
	if (m_show_files != show)
	{
		m_show_files = show;
		if (m_directory.size() > 0)
		{
			refresh();
		}
	}
}

// Show or hide hidden filesystem entries and refresh the current listing.
void TreeFile::show_hidden_files(bool show)
{
	if (m_show_hidden_files != show)
	{
		m_show_hidden_files = show;
		if (m_directory.size() > 0)
		{
			refresh();
		}
	}
}

// Set the file filter and refresh the current listing.
void TreeFile::file_filter(const String& patterns)
{
	if (!(m_file_filter == patterns))
	{
		m_file_filter = patterns;
		if (m_directory.size() > 0)
		{
			refresh();
		}
	}
}

// Re-read the current directory and reset its loaded descendants.
bool TreeFile::refresh()
{
	bool result = true;
	TreeGrid::clear();
	m_entries.clear();
	if (m_directory.size() > 0)
	{
		if (hierarchy_column() == 0)
		{
			bd_printf_release("TreeFile: a hierarchy column must be configured before loading entries\n");
			result = false;
		}
		else
		{
			String parent = FileTools::parent_path(m_directory);
			if (parent != m_directory)
			{
				TreeItem* parent_item = append("..");
				if (parent_item)
				{
					set_cell(parent_item, 2, "");
					set_cell(parent_item, 3, "-");
					set_cell(parent_item, 4, "-");
					TreeItem* marker = parent_item->append_child("");
					if (marker)
					{
						marker->hidden(true);
						parent_item->expanded(false);
						Entry entry;
						entry.node_id = parent_item->node_id();
						entry.path = parent;
						entry.is_directory = true;
						entry.children_loaded = false;
						m_entries.push_back(entry);
					}
					else
					{
						bd_printf_release("TreeFile: unable to create the parent-directory expander\n");
						result = false;
					}
				}
				else
				{
					bd_printf_release("TreeFile: unable to create the parent-directory row\n");
					result = false;
				}
			}
			if (result)
			{
				result = append_directory_entries(nullptr, m_directory);
				if (result)
				{
					auto_size_columns();
				}
			}
		}
	}
	return result;
}

// Clear tree rows and their filesystem index while keeping configuration.
void TreeFile::clear()
{
	TreeGrid::clear();
	m_entries.clear();
}

// Serialize TreeGrid state and filesystem configuration.
void TreeFile::serialize(JsonIterator& it)
{
	TreeGrid::serialize(it);
	it[StyleNames::TREEFILE_DIRECTORY] = m_directory;
	it[StyleNames::TREEFILE_SHOW_FILES] = m_show_files;
	it[StyleNames::TREEFILE_SHOW_HIDDEN_FILES] = m_show_hidden_files;
	it[StyleNames::TREEFILE_FILTER] = m_file_filter;
}

// Restore TreeGrid style and rebuild the filesystem tree from its root path.
void TreeFile::unserialize(JsonIterator& it)
{
	String directory_path = it[StyleNames::TREEFILE_DIRECTORY] | "";
	bool show_files = it[StyleNames::TREEFILE_SHOW_FILES] | m_show_files;
	bool show_hidden_files = it[StyleNames::TREEFILE_SHOW_HIDDEN_FILES] | m_show_hidden_files;
	String file_filter = it[StyleNames::TREEFILE_FILTER] | m_file_filter;

	TreeGrid::unserialize(it);
	TreeGrid::clear();
	m_entries.clear();
	m_directory.clear();
	configure(directory_path, show_files, show_hidden_files, file_filter);
}

// Append only the immediate entries under a tree item or at the root.
bool TreeFile::append_directory_entries(TreeItem* parent_item, const String& path)
{
	bool result = false;
	Directory directory;
	if (directory.open(path))
	{
		bool entries_created = true;
		String patterns = m_file_filter;
		bool more = directory.first();
		while (more)
		{
			String filename = directory.filename();
			if (filename != "." && filename != "..")
			{
				String full_path = directory.full_path();
				bool is_directory = bd_is_directory(full_path.c_str());
				bool visible_hidden = m_show_hidden_files || !bd_is_hidden(full_path.c_str());
				bool visible_file = is_directory || (m_show_files && matches_filter(directory, patterns));
				if (visible_hidden && visible_file)
				{
					TreeItem* item = parent_item ?
						parent_item->append_child(FileTools::normalize_display_text(filename)) :
						append(FileTools::normalize_display_text(filename));
					if (item)
					{
						String extension;
						int32_t dot = filename.rfind(".", (int32_t)filename.count());
						if (!is_directory && dot != INT32_MAX && dot > 0 &&
							(uint32_t)dot + 1 < filename.count())
						{
							filename.slice(dot + 1, (int32_t)filename.count(), extension);
						}

						set_cell(item, 2, is_directory ? String() : extension);
						set_cell(item, 3, is_directory ? String("-") : File::file_date(full_path));
						set_cell(item, 4, is_directory ? String("-") : File::file_size(full_path));

						Entry entry;
						entry.node_id = item->node_id();
						entry.path = full_path;
						entry.is_directory = is_directory;
						entry.children_loaded = !is_directory;
						if (is_directory)
						{
							TreeItem* marker = item->append_child("");
							if (marker)
							{
								marker->hidden(true);
								item->expanded(false);
							}
							else
							{
								bd_printf_release("TreeFile: unable to create an expander for '%s'\n",
									full_path.c_str());
								entries_created = false;
							}
						}
						m_entries.push_back(entry);
					}
					else
					{
						bd_printf_release("TreeFile: unable to create an entry for '%s'\n", full_path.c_str());
						entries_created = false;
					}
				}
			}
			more = directory.next();
		}
		result = entries_created;
	}
	else
	{
		bd_printf_release("TreeFile: unable to open directory '%s'\n", path.c_str());
	}
	return result;
}

// Match a filename against semicolon-separated wildcard patterns.
bool TreeFile::matches_filter(Directory& directory, const String& patterns) const
{
	bool result = false;
	uint32_t start = 0;
	uint32_t count = patterns.count();
	for (uint32_t index = 0; index <= count; index++)
	{
		if (index == count || patterns.get((int32_t)index) == L';')
		{
			String pattern;
			patterns.slice((int32_t)start, (int32_t)index, pattern);
			if (pattern.size() > 0 && directory.match(pattern.c_str(), true))
			{
				result = true;
			}
			start = index + 1;
		}
	}
	return result;
}

// Check whether the grid contains a column with the specified identifier.
bool TreeFile::has_column(uint64_t column_id) const
{
	bool result = false;
	for (size_t index = 0; index < column_count() && !result; index++)
	{
		result = this->column_id(index) == column_id;
	}
	return result;
}

// Set a cell only when its column exists in the configured TreeGrid.
void TreeFile::set_cell(TreeItem* item, uint64_t column_id, const String& value) const
{
	if (item && has_column(column_id))
	{
		item->cell(column_id, value);
	}
}

// Find a filesystem entry by its stable TreeGrid node identifier.
TreeFile::Entry* TreeFile::find_entry(uint64_t node_id)
{
	Entry* result = nullptr;
	for (uint32_t index = 0; index < m_entries.size() && result == nullptr; index++)
	{
		if (m_entries[(int32_t)index].node_id == node_id)
		{
			result = &m_entries[(int32_t)index];
		}
	}
	return result;
}

// Find a filesystem entry by its stable TreeGrid node identifier.
const TreeFile::Entry* TreeFile::find_entry(uint64_t node_id) const
{
	const Entry* result = nullptr;
	for (uint32_t index = 0; index < m_entries.size() && result == nullptr; index++)
	{
		if (m_entries[(int32_t)index].node_id == node_id)
		{
			result = &m_entries[(int32_t)index];
		}
	}
	return result;
}

// Find a visible tree item by its stable identifier.
TreeItem* TreeFile::find_item(uint64_t node_id) const
{
	TreeItem* result = nullptr;
	Vector<TreeItem*> items = visible_items();
	for (uint32_t index = 0; index < items.size() && result == nullptr; index++)
	{
		if (items[(int32_t)index]->node_id() == node_id)
		{
			result = items[(int32_t)index];
		}
	}
	return result;
}

// Load a directory node's immediate entries on first expansion.
void TreeFile::load_directory_children(uint64_t node_id)
{
	Entry* entry = find_entry(node_id);
	TreeItem* item = find_item(node_id);
	if (entry && item && entry->is_directory && !entry->children_loaded)
	{
		String path = entry->path;
		bool loaded = append_directory_entries(item, path);
		if (loaded)
		{
			Entry* updated_entry = find_entry(node_id);
			if (updated_entry)
			{
				updated_entry->children_loaded = true;
			}
			auto_size_columns();
		}
	}
}

// Populate a directory when its TreeGrid node is expanded.
void TreeFile::on_tree_expansion(Widget* widget, const TreeExpansionEvent& event)
{
	(void)widget;
	if (event.expanded())
	{
		load_directory_children(event.node_id());
	}
}

// Make a double-clicked directory the new tree root.
void TreeFile::on_tree_activation(Widget* widget, const TreeActivationEvent& event)
{
	(void)widget;
	const Entry* entry = find_entry(event.node_id());
	if (entry && entry->is_directory)
	{
		String path = entry->path;
		directory(path);
	}
}

// Resolve a node identifier to its filesystem path and entry kind.
bool TreeFile::entry(uint64_t node_id, String& path, bool& is_directory) const
{
	bool result = false;
	const Entry* found = find_entry(node_id);
	if (found)
	{
		path = found->path;
		is_directory = found->is_directory;
		result = true;
	}
	return result;
}
