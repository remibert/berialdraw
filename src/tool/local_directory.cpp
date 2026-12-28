#include "berialdraw_imp.hpp"

using namespace berialdraw;

LocalDirectory::LocalDirectory(const char * path)
{
	if (path)
	{
		if (open(path))
		{
			first();
		}
	}
}

LocalDirectory::~LocalDirectory()
{
	close();
}

bool LocalDirectory::open(const String& path)
{
	bool result = false;

	if (m_dir)
	{
		bd_dir_close(m_dir);
	}

	m_dir = bd_dir_open(path.c_str());
	if (m_dir == 0)
	{
		bd_printf_release("Cannot open directory '%s'\n",path.c_str());
	}
	else
	{
		result = true;
	}
	
	m_directory = path;
	return result;
}

void LocalDirectory::close()
{
	bd_dir_close(m_dir);
	m_dir = 0;
}

bool LocalDirectory::first()
{
	bool result = false;
	
	const char* first_file_name = bd_dir_first(m_dir);
	if (first_file_name)
	{
		m_filename = first_file_name;
		result = true;
	}
	
	return result;
}

bool LocalDirectory::next()
{
	bool result = false;
	
	const char* next_file_name = bd_dir_next(m_dir);
	if (next_file_name != nullptr)
	{
		m_filename = next_file_name;
		result = true;
	}
	else
	{
		m_filename = "";
	}
	
	return result;
}

bool LocalDirectory::exist() const
{
	bool result = (m_filename != "");
	return result;
}

// Return the size of the current entry using its full path.
size_t LocalDirectory::file_size() const
{
	String path = full_path();
	return bd_file_size(path.c_str());
}

// Check whether the current entry is a directory using its full path.
bool LocalDirectory::is_directory() const
{
	String path = full_path();
	return bd_is_directory(path.c_str());
}

// Check whether the current entry is a regular file using its full path.
bool LocalDirectory::is_file() const
{
	String path = full_path();
	return bd_file_exists(path.c_str());
}

String LocalDirectory::filename() const
{
	return m_filename;
}

String LocalDirectory::full_path() const
{
	String result = m_directory;
	if (result.size() > 0 && result.get((int32_t)result.count() - 1) != L'/' &&
		result.get((int32_t)result.count() - 1) != L'\\')
	{
		result += "/";
	}
	result += m_filename;
	return result;
}

/** Matches a string against a pattern containing wildcards */ 
bool LocalDirectory::match(const char *pattern, bool ignore_case)
{
	bool result = File::match_pattern(pattern, m_filename.c_str(), ignore_case);
	return result;
}


/** Check if a directory exists
@param path directory path to check
@return true if directory exists */
bool LocalDirectory::exists(const char* path)
{
	return bd_is_directory(path);
}
