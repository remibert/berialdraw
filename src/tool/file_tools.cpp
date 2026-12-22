#include "berialdraw_imp.hpp"

using namespace berialdraw;

// Return the current user's home directory through the platform system layer.
String FileTools::home_directory()
{
	char path[4096] = { 0 };
	String result = ".";
	if (bd_get_user_directory(BD_USER_DIRECTORY_HOME, path, sizeof(path)))
	{
		result = path;
	}
	return result;
}

// Normalize a path, expanding home and resolving relative paths against a base directory.
String FileTools::normalize_path(const String& path, const String& base_directory)
{
	String result = path;
	if (result.size() > 0 && result.get(0) == L'~')
	{
		String expanded = home_directory();
		if (result.count() > 1)
		{
			String suffix;
			result.slice(1, (int32_t)result.count(), suffix);
			expanded += suffix;
		}
		result = expanded;
	}
	bool absolute = result.size() > 0 && (result.get(0) == L'/' || result.get(0) == L'\\');
	if (!absolute && result.size() > 1 && result.get(1) == L':')
	{
		absolute = true;
	}
	if (!absolute)
	{
		String base = base_directory;
		if (base.size() == 0)
		{
			base = home_directory();
		}
		result = join_path(base, result);
	}
	bool drive_root = result.count() == 3 && result.get(1) == L':' &&
		(result.get(2) == L'/' || result.get(2) == L'\\');
	while (result.count() > 1 && !drive_root &&
		(result.get((int32_t)result.count() - 1) == L'/' || result.get((int32_t)result.count() - 1) == L'\\'))
	{
		String shortened;
		result.slice(0, (int32_t)result.count() - 1, shortened);
		result = shortened;
	}
	return result;
}

// Normalize decomposed filesystem text for display while preserving the original path.
String FileTools::normalize_display_text(const String& text)
{
	char normalized[4096] = { 0 };
	String result = text;
	if (bd_normalize_utf8_nfc(text.c_str(), normalized, sizeof(normalized)))
	{
		result = normalized;
	}
	return result;
}

// Return the parent directory while preserving filesystem roots.
String FileTools::parent_path(const String& path)
{
	String result = path;
	int32_t slash = path.rfind("/");
	int32_t backslash = path.rfind("\\");
	int32_t separator = slash;
	if (backslash != INT32_MAX && (separator == INT32_MAX || backslash > separator))
	{
		separator = backslash;
	}
	if (separator != INT32_MAX)
	{
		if (separator == 0)
		{
			result = path.get(0);
		}
		else if (separator == 2 && path.get(1) == L':')
		{
			path.slice(0, 3, result);
		}
		else
		{
			path.slice(0, separator, result);
		}
	}
	return result;
}

// Join a directory and child path using a platform-compatible separator.
String FileTools::join_path(const String& directory, const String& name)
{
	String result = directory;
	if (result.size() > 0 && result.get((int32_t)result.count() - 1) != L'/' &&
		result.get((int32_t)result.count() - 1) != L'\\')
	{
		result += "/";
	}
	result += name;
	return result;
}

bool FileTools::split_path(const char* full_path, String& archive_path, String& file_path)
{
	bool result = false;
	
	if (full_path)
	{
		// Create String from input
		String path(full_path);
		
		// Remove "zip://" prefix if present
		const char* prefix = "zip://";
		if (strncmp(path.c_str(), prefix, 6) == 0)
		{
			path = String(path.c_str() + 6);
		}
		
		// Find ".zip" in the path to split archive path from file path
		int32_t zip_pos = path.find(".zip");
		if (zip_pos != INT32_MAX)
		{
			// archive_path includes everything up to and including ".zip"
			archive_path = String(path.c_str(), zip_pos + 4);
			
			// Check if there's a file path after ".zip/"
			// For "arch.zip/file.txt", extract "file.txt"
			// For "arch.zip", file_path is empty
			const char* remaining = path.c_str() + zip_pos + 4;
			if (remaining[0] == '/' && remaining[1] != '\0')
			{
				// File path exists, skip the leading '/'
				file_path = String(remaining + 1);
			}
			else
			{
				// Directory path or no file, empty file_path
				file_path = String("");
			}
			
			result = true;
		}
	}
	
	return result;
}

bool FileTools::match_pattern(const char *pattern, const char *string, bool ignore_case)
{
	bool result = false;
	
	if (pattern && string)
	{
		bool continue_match = true;
		
		while (*pattern && *string && continue_match)
		{
			if (*pattern == '*')
			{
				// Handle wildcard
				if (*(pattern + 1) == '\0')
				{
					// * at end matches everything
					result = true;
					continue_match = false;
				}
				else
				{
					// Try to match the rest of the pattern
					const char* s = string;
					bool found = false;
					while (*s && !found)
					{
						if (FileTools::match_pattern(pattern + 1, s, ignore_case))
						{
							found = true;
						}
						s++;
					}
					result = found;
					continue_match = false;
				}
			}
			else if (*pattern == '?')
			{
				// ? matches any single character
				pattern++;
				string++;
			}
			else
			{
				char p = *pattern;
				char c = *string;
				
				if (ignore_case)
				{
					p = tolower(p);
					c = tolower(c);
				}
				
				if (p != c)
				{
					continue_match = false;
				}
				else
				{
					pattern++;
					string++;
				}
			}
		}
		
		// Check if we consumed both strings or pattern ends with *
		if (continue_match)
		{
			result = (*pattern == '\0' || (*pattern == '*' && *(pattern + 1) == '\0')) && *string == '\0';
		}
	}
	
	return result;
}

