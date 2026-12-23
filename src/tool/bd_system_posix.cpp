#include "berialdraw_imp.hpp"

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#endif

#ifndef _WIN32

using namespace berialdraw;

struct bd_DIR
{
	DIR* dir;
	struct dirent* entry;
};

// Copy a null-terminated path into a caller-provided buffer.
static bool bd_copy_path(char* target, size_t target_size, const char* source)
{
	bool result = false;
	if (target && target_size > 0 && source)
	{
		size_t length = strlen(source);
		if (length < target_size)
		{
			memcpy(target, source, length + 1);
			result = true;
		}
	}
	return result;
}

// Join a directory and child name using the POSIX path separator.
static bool bd_join_user_path(char* target, size_t target_size, const char* directory, const char* name)
{
	bool result = false;
	if (target && target_size > 0 && directory && name)
	{
		size_t directory_length = strlen(directory);
		const char* separator = directory_length > 0 && directory[directory_length - 1] == '/' ? "" : "/";
		int written = snprintf(target, target_size, "%s%s%s", directory, separator, name);
		result = written >= 0 && (size_t)written < target_size;
	}
	return result;
}

// Resolve a configured XDG user directory from user-dirs.dirs on Linux.
static bool bd_read_xdg_user_directory(bd_user_directory directory, const char* home, char* target, size_t target_size)
{
	bool result = false;
#ifdef LINUX
	const char* variable = nullptr;
	switch (directory)
	{
	case BD_USER_DIRECTORY_DESKTOP:
		variable = "XDG_DESKTOP_DIR";
		break;
	case BD_USER_DIRECTORY_DOCUMENTS:
		variable = "XDG_DOCUMENTS_DIR";
		break;
	case BD_USER_DIRECTORY_DOWNLOADS:
		variable = "XDG_DOWNLOAD_DIR";
		break;
	case BD_USER_DIRECTORY_PICTURES:
		variable = "XDG_PICTURES_DIR";
		break;
	default:
		break;
	}
	if (variable)
	{
		char config_directory[4096] = { 0 };
		const char* configured_root = getenv("XDG_CONFIG_HOME");
		bool config_directory_ready = false;
		if (configured_root && configured_root[0])
		{
			config_directory_ready = bd_copy_path(config_directory, sizeof(config_directory), configured_root);
		}
		else
		{
			config_directory_ready = bd_join_user_path(config_directory, sizeof(config_directory), home, ".config");
		}
		char config_path[4096] = { 0 };
		bool config_path_ready = config_directory_ready &&
			bd_join_user_path(config_path, sizeof(config_path), config_directory, "user-dirs.dirs");
		FILE* config_file = config_path_ready ? fopen(config_path, "r") : nullptr;
		if (config_file)
		{
			char line[4096] = { 0 };
			size_t variable_length = strlen(variable);
			bool finished = false;
			while (!finished && fgets(line, sizeof(line), config_file))
			{
				if (strncmp(line, variable, variable_length) == 0 && line[variable_length] == '=')
				{
					char* value = line + variable_length + 1;
					while (*value == ' ' || *value == '\t')
					{
						value++;
					}
					if (*value == '"')
					{
						value++;
						char* end = strchr(value, '"');
						if (end)
						{
							*end = '\0';
							char expanded[4096] = { 0 };
							size_t used = 0;
							bool expanded_ok = true;
							for (size_t index = 0; value[index] && expanded_ok;)
							{
								if (strncmp(value + index, "$HOME", 5) == 0)
								{
									size_t home_length = strlen(home);
									if (used + home_length >= sizeof(expanded))
									{
										expanded_ok = false;
									}
									else
									{
										memcpy(expanded + used, home, home_length);
										used += home_length;
										index += 5;
									}
								}
								else if (used + 1 < sizeof(expanded))
								{
									expanded[used++] = value[index++];
								}
								else
								{
									expanded_ok = false;
								}
							}
							expanded[used] = '\0';
							if (expanded_ok && bd_is_directory(expanded))
							{
								result = bd_copy_path(target, target_size, expanded);
							}
						}
					}
					finished = true;
				}
			}
			fclose(config_file);
		}
	}
#else
	(void)directory;
	(void)home;
	(void)target;
	(void)target_size;
#endif
	return result;
}

// Resolve a standard user directory using POSIX and, on Linux, XDG conventions.
bool bd_get_user_directory(bd_user_directory directory, char* path, size_t path_size)
{
	bool result = false;
	if (path && path_size > 0)
	{
		path[0] = '\0';
		const char* home = getenv("HOME");
		if (home == nullptr || home[0] == '\0')
		{
			home = ".";
		}
		const char* fallback = nullptr;
		switch (directory)
		{
		case BD_USER_DIRECTORY_HOME:
			result = bd_copy_path(path, path_size, home);
			break;
		case BD_USER_DIRECTORY_DESKTOP:
			fallback = "Desktop";
			break;
		case BD_USER_DIRECTORY_DOCUMENTS:
			fallback = "Documents";
			break;
		case BD_USER_DIRECTORY_DOWNLOADS:
			fallback = "Downloads";
			break;
		case BD_USER_DIRECTORY_PICTURES:
			fallback = "Pictures";
			break;
		case BD_USER_DIRECTORY_ICLOUD:
#ifdef __APPLE__
			result = bd_join_user_path(path, path_size, home, "Library/Mobile Documents/com~apple~CloudDocs");
#endif
			break;
		default:
			break;
		}
		if (fallback)
		{
			result = bd_join_user_path(path, path_size, home, fallback);
#ifdef LINUX
			if (result)
			{
				char configured_path[4096] = { 0 };
				if (bd_read_xdg_user_directory(directory, home, configured_path, sizeof(configured_path)))
				{
					result = bd_copy_path(path, path_size, configured_path);
				}
			}
#endif
		}
	}
	return result;
}

// POSIX systems do not expose Windows logical drive roots.
size_t bd_get_logical_drives(char* paths, size_t paths_size)
{
	if (paths && paths_size > 0)
	{
		paths[0] = '\0';
		if (paths_size > 1)
		{
			paths[1] = '\0';
		}
	}
	return 0;
}

// Check POSIX dotfile conventions and the macOS hidden-file flag.
bool bd_is_hidden(const char* path)
{
	bool result = false;
	if (path && path[0] != '\0')
	{
		const char* filename = strrchr(path, '/');
		filename = filename ? filename + 1 : path;
		result = filename[0] == '.' && filename[1] != '\0';
#ifdef __APPLE__
#ifdef UF_HIDDEN
		if (!result)
		{
			struct stat status;
			if (lstat(path, &status) == 0)
			{
				result = (status.st_flags & UF_HIDDEN) != 0;
			}
		}
#endif
#endif
	}
	return result;
}

// Normalize display text to NFC on macOS, where filenames can be returned decomposed.
bool bd_normalize_utf8_nfc(const char* value, char* output, size_t output_size)
{
	bool result = false;
	if (value && output && output_size > 0)
	{
		output[0] = '\0';
#ifdef __APPLE__
		if (output_size <= (size_t)LONG_MAX)
		{
			CFStringRef source = CFStringCreateWithCString(kCFAllocatorDefault, value, kCFStringEncodingUTF8);
			if (source)
			{
				CFMutableStringRef normalized = CFStringCreateMutableCopy(kCFAllocatorDefault, 0, source);
				if (normalized)
				{
					CFStringNormalize(normalized, kCFStringNormalizationFormC);
					result = CFStringGetCString(normalized, output, (CFIndex)output_size, kCFStringEncodingUTF8);
					CFRelease(normalized);
				}
				CFRelease(source);
			}
		}
#else
		result = bd_copy_path(output, output_size, value);
#endif
	}
	return result;
}

/** Opens a directory.
@param path Path to the directory.
@return A pointer to the context or NULL if the directory could not be opened. */
bd_DIR* bd_dir_open(const char* path)
{
	bd_DIR* result = NULL;
	struct bd_DIR* dir = (struct bd_DIR*)bd_malloc(sizeof(struct bd_DIR));

	if (dir != NULL)
	{
		dir->dir = opendir(path);
		if (dir->dir != NULL)
		{
			result = dir;
		}
		else
		{
			bd_free(dir);
		}
	}

	return result;
}

/** Closes the currently opened directory. */
void bd_dir_close(bd_DIR* dir)
{
	if (dir && dir->dir)
	{
		closedir(dir->dir);
	}
	bd_free(dir);
}

/** Gets the first file in the directory.
@param dir The context of the directory. 
@return The name of the first file, or NULL if none found. */
const char* bd_dir_first(bd_DIR* dir)
{
	const char* result = NULL;

	if (dir != NULL)
	{
		dir->entry = readdir(dir->dir);
		if (dir->entry != NULL)
		{
			result = dir->entry->d_name;
		}
	}

	return result;
}

/** Gets the next file in the directory.
@param dir The context of the directory.
@return The name of the next file, or NULL if none found. */
const char* bd_dir_next(bd_DIR* dir)
{
	const char* result = NULL;

	if (dir != NULL)
	{
		dir->entry = readdir(dir->dir);
		if (dir->entry != NULL)
		{
			result = dir->entry->d_name;
		}
	}

	return result;
}

/** Gets the size of a file.
@param file_name Name of the file.
@return The size of the file in bytes. */
size_t bd_file_size(const char* file_name)
{
	size_t result = 0;
	struct stat st;

	if (stat(file_name, &st) == 0)
	{
		result = st.st_size;
	}

	return result;
}

// Return the POSIX modification time in seconds since the Unix epoch.
int64_t bd_file_modified_time(const char* file_name)
{
	int64_t result = -1;
	struct stat st;
	if (file_name && stat(file_name, &st) == 0)
	{
		result = (int64_t)st.st_mtime;
	}
	return result;
}

/** Indicates if the files exists
@param file_name Name of the file.
@return True if file existing. */
bool bd_file_exists(const char* file_name)
{
	struct stat buffer;
	return (stat(file_name, &buffer) == 0 && S_ISREG(buffer.st_mode));
}

/** Checks if a given file is a directory.
@param file_name Name of the file.
@return True if the file is a directory, false otherwise. */
bool bd_is_directory(const char* file_name)
{
	bool result = false;
	struct stat st;

	if (stat(file_name, &st) == 0)
	{
		result = S_ISDIR(st.st_mode);
	}

	return result;
}

// Create one POSIX directory and leave permission filtering to the process umask.
bool bd_create_directory(const char* path)
{
	return path && path[0] != '\0' && mkdir(path, 0777) == 0;
}

// Remove an empty POSIX directory.
bool bd_remove_directory(const char* path)
{
	return path && path[0] != '\0' && rmdir(path) == 0;
}

int bd_is_symlink(const char* path)
{
	int result = 1; // Non-zero means "not a symlink"
	struct stat path_stat;

	if (path != NULL)
	{
		memset(&path_stat, 0, sizeof(path_stat));
		if (lstat(path, &path_stat) != -1)
		{
			if (S_ISLNK(path_stat.st_mode))
				result = 0; // Success: is a symlink
		}
	}
	else
	{
		result = -1; // Error: null path
	}

	return result;
}

int bd_read_symlink(const char* path, char* target_path, int max_target_path)
{
	int result = -1; // Default: error
	ssize_t length = 0;

	if (path != NULL && target_path != NULL && max_target_path > 0)
	{
		length = readlink(path, target_path, max_target_path - 1);
		if (length == -1)
		{
			result = -2; // Error reading symlink
		}
		else if (length >= max_target_path - 1)
		{
			result = -3; // Buffer too small
		}
		else
		{
			target_path[length] = 0;
			result = 0; // Success
		}
	}

	return result;
}

// Get the local civil date from the operating system.
bool bd_get_local_date(int * year, int * month, int * day)
{
	bool result = false;
	if (year != nullptr && month != nullptr && day != nullptr)
	{
		time_t current_time = time(nullptr);
		if (current_time != (time_t)-1)
		{
			result = bd_get_local_date_from_timestamp((int64_t)current_time, year, month, day);
		}
	}
	return result;
}

// Convert a Unix timestamp to a local civil date using the POSIX time APIs.
bool bd_get_local_date_from_timestamp(int64_t timestamp, int * year, int * month, int * day)
{
	bool result = false;
	if (year != nullptr && month != nullptr && day != nullptr)
	{
		time_t value = (time_t)timestamp;
		struct tm local_time;
		if (localtime_r(&value, &local_time) != nullptr)
		{
			*year = local_time.tm_year + 1900;
			*month = local_time.tm_mon + 1;
			*day = local_time.tm_mday;
			result = true;
		}
	}
	return result;
}

#endif // !_WIN32
