#include "berialdraw_imp.hpp"

#ifdef _WIN32

using namespace berialdraw;

struct bd_DIR
{
	HANDLE handle;
	WIN32_FIND_DATAW find_file_data;
	char name[MAX_PATH * 4];
};

// UTF-16 copy of a UTF-8 path, usable as a temporary in a call expression
struct bd_wide
{
	wchar_t buffer[1024];
	bd_wide(const char* utf8)
	{
		buffer[0] = L'\0';
		if (utf8)
		{
			if (MultiByteToWideChar(CP_UTF8, 0, utf8, -1, buffer, 1024) == 0)
			{
				buffer[0] = L'\0';
			}
		}
	}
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

// Resolve a standard user directory using Windows profile conventions.
bool bd_get_user_directory(bd_user_directory directory, char* path, size_t path_size)
{
	bool result = false;
	if (path && path_size > 0)
	{
		path[0] = '\0';
		const char* home = getenv("USERPROFILE");
		if (home == nullptr || home[0] == '\0')
		{
			home = getenv("HOME");
		}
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
			// Only available when iCloud for Windows is installed
			fallback = "iCloudDrive";
			break;
		case BD_USER_DIRECTORY_ONEDRIVE:
			{
				const char* onedrive = getenv("OneDrive");
				if (onedrive != nullptr && onedrive[0] != '\0')
				{
					result = bd_copy_path(path, path_size, onedrive);
				}
			}
			break;
		default:
			break;
		}
		if (fallback)
		{
			int written = snprintf(path, path_size, "%s\\%s", home, fallback);
			result = written >= 0 && (size_t)written < path_size;
		}
	}
	return result;
}

// Enumerate available local Windows drive roots.
size_t bd_get_logical_drives(char* paths, size_t paths_size)
{
	size_t result = 0;
	if (paths && paths_size > 0)
	{
		paths[0] = '\0';
		if (paths_size > 1)
		{
			paths[1] = '\0';
		}
		size_t offset = 0;
		DWORD drives = GetLogicalDrives();
		if (drives == 0)
		{
			bd_printf_release("Unable to enumerate Windows logical drives: %lu\n", GetLastError());
		}
		else
		{
			for (uint32_t index = 0; index < 26; index++)
			{
				if ((drives & (1UL << index)) != 0)
				{
					char drive_path[4] = { (char)('A' + index), ':', '\\', '\0' };
					UINT drive_type = GetDriveTypeA(drive_path);
					if (drive_type != DRIVE_UNKNOWN && drive_type != DRIVE_NO_ROOT_DIR &&
						drive_type != DRIVE_REMOTE)
					{
						if (offset + sizeof(drive_path) + 1 <= paths_size)
						{
							memcpy(paths + offset, drive_path, sizeof(drive_path));
							offset += sizeof(drive_path);
							result++;
						}
						else
						{
							break;
						}
					}
				}
			}
			paths[offset] = '\0';
		}
	}
	return result;
}

// Check the Windows hidden attribute.
bool bd_is_hidden(const char* path)
{
	bool result = false;
	if (path && path[0] != '\0')
	{
		DWORD attributes = GetFileAttributesW(bd_wide(path).buffer);
		result = attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_HIDDEN) != 0;
	}
	return result;
}

// Keep UTF-8 display text unchanged on Windows.
bool bd_normalize_utf8_nfc(const char* value, char* output, size_t output_size)
{
	if (output && output_size > 0)
	{
		output[0] = '\0';
	}
	return bd_copy_path(output, output_size, value);
}

// Convert the current UTF-16 entry name to UTF-8
static const char* bd_dir_current_name(bd_DIR* dir)
{
	const char* result = NULL;
	if (WideCharToMultiByte(CP_UTF8, 0, dir->find_file_data.cFileName, -1, dir->name, sizeof(dir->name), NULL, NULL) > 0)
	{
		result = dir->name;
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
		char search_path[MAX_PATH * 4];
		snprintf(search_path, sizeof(search_path), "%s\\*", path);
		dir->name[0] = '\0';
		dir->handle = FindFirstFileW(bd_wide(search_path).buffer, &dir->find_file_data);
		if (dir->handle != INVALID_HANDLE_VALUE)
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
	if (dir)
	{
		if (dir->handle != INVALID_HANDLE_VALUE)
		{
			FindClose(dir->handle);
		}
		bd_free(dir);
	}
}

/** Gets the first file in the directory.
@param dir The context of the directory.
@return The name of the first file, or NULL if none found. */
const char* bd_dir_first(bd_DIR* dir)
{
	const char* result = NULL;
	if (dir && (dir->handle != INVALID_HANDLE_VALUE))
	{
		result = bd_dir_current_name(dir);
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
		if (FindNextFileW(dir->handle, &dir->find_file_data))
		{
			result = bd_dir_current_name(dir);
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
	WIN32_FILE_ATTRIBUTE_DATA file_info;

	if (GetFileAttributesExW(bd_wide(file_name).buffer, GetFileExInfoStandard, &file_info))
	{
		ULONGLONG size = ((ULONGLONG)file_info.nFileSizeHigh << 32) | file_info.nFileSizeLow;
		result = (size_t)size;
	}

	return result;
}

// Convert the Windows FILETIME value to seconds since the Unix epoch.
int64_t bd_file_modified_time(const char* file_name)
{
	int64_t result = -1;
	WIN32_FILE_ATTRIBUTE_DATA file_info;
	if (file_name && GetFileAttributesExW(bd_wide(file_name).buffer, GetFileExInfoStandard, &file_info))
	{
		ULARGE_INTEGER file_time;
		file_time.LowPart = file_info.ftLastWriteTime.dwLowDateTime;
		file_time.HighPart = file_info.ftLastWriteTime.dwHighDateTime;
		result = (int64_t)(file_time.QuadPart / 10000000ULL) - 11644473600LL;
	}
	return result;
}

/** Indicates if the files exists
@param file_name Name of the file.
@return True if file existing. */
bool bd_file_exists(const char* file_name)
{
	DWORD attrib = GetFileAttributesW(bd_wide(file_name).buffer);
	return (attrib != INVALID_FILE_ATTRIBUTES && !(attrib & FILE_ATTRIBUTE_DIRECTORY));
}

/** Checks if a given file is a directory.
@param file_name Name of the file.
@return True if the file is a directory, false otherwise. */
bool bd_is_directory(const char* file_name)
{
	DWORD attributes = GetFileAttributesW(bd_wide(file_name).buffer);
	return (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY));
}

// Create one Windows directory using the active process security policy.
bool bd_create_directory(const char* path)
{
	return path && path[0] != '\0' && CreateDirectoryW(bd_wide(path).buffer, nullptr) != 0;
}

// Remove an empty Windows directory.
bool bd_remove_directory(const char* path)
{
	return path && path[0] != '\0' && RemoveDirectoryW(bd_wide(path).buffer) != 0;
}

int bd_is_symlink(const char* path)
{
	int result = 1; // Non-zero means "not a symlink"

	if (path == NULL)
	{
		result = -1; // Error: null path
	}

	return result;
}

int bd_read_symlink(const char* path, char* target_path, int max_target_path)
{
	int result = -1; // Default: error

	if (path == NULL || target_path == NULL || max_target_path <= 0)
	{
		result = -1; // Error: invalid parameters
	}
	else
	{
		result = -2; // Error: not supported on Windows
	}

	return result;
}

// Get the local civil date from the operating system.
bool bd_get_local_date(int * year, int * month, int * day)
{
	bool result = false;
	if (year != nullptr && month != nullptr && day != nullptr)
	{
		SYSTEMTIME local_time;
		GetLocalTime(&local_time);
		*year = local_time.wYear;
		*month = local_time.wMonth;
		*day = local_time.wDay;
		result = true;
	}
	return result;
}

// Convert a Unix timestamp to a local civil date using the Windows CRT.
bool bd_get_local_date_from_timestamp(int64_t timestamp, int * year, int * month, int * day)
{
	bool result = false;
	if (year != nullptr && month != nullptr && day != nullptr)
	{
		time_t value = (time_t)timestamp;
		struct tm local_time;
		if (localtime_s(&local_time, &value) == 0)
		{
			*year = local_time.tm_year + 1900;
			*month = local_time.tm_mon + 1;
			*day = local_time.tm_mday;
			result = true;
		}
	}
	return result;
}

#endif
