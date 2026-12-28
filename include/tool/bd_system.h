#pragma once
#if defined(__cplusplus)
/** This file provides a redefined system interface for file operations, 
adaptable to the hardware platform it is used on.*/

extern "C"
{
#endif
	/** Standard user directories resolved by the active platform backend. */
	typedef enum bd_user_directory
	{
		BD_USER_DIRECTORY_HOME,
		BD_USER_DIRECTORY_DESKTOP,
		BD_USER_DIRECTORY_DOCUMENTS,
		BD_USER_DIRECTORY_DOWNLOADS,
		BD_USER_DIRECTORY_PICTURES,
		BD_USER_DIRECTORY_ICLOUD,
		BD_USER_DIRECTORY_ONEDRIVE
	} bd_user_directory;

	/** Resolve a standard user directory using platform-specific conventions.
	@param directory The user directory to resolve.
	@param path Buffer receiving the path.
	@param path_size Capacity of the path buffer in bytes.
	@return True when a path was written successfully. */
	bool bd_get_user_directory(bd_user_directory directory, char* path, size_t path_size);

	/** Enumerate available local Windows drive roots as a double-NUL-terminated list.
	@param paths Buffer receiving the drive paths.
	@param paths_size Capacity of the paths buffer in bytes.
	@return Number of drive paths copied, or zero when unsupported or unavailable. */
	size_t bd_get_logical_drives(char* paths, size_t paths_size);

	/** Allocates memory of the specified size.
	@param size The size in bytes to allocate.
	@return A pointer to the allocated memory block, or NULL if the allocation fails. */
	void * bd_malloc(std::size_t size);

	/** Allocates memory for an array of elements, initializing all bytes to zero.
	@param count The number of elements to allocate.
	@param size The size in bytes of each element.
	@return A pointer to the allocated memory block, or NULL if the allocation fails. */
	void * bd_calloc(std::size_t count, std::size_t size);

	/** Reallocates a memory block to a new size.
	@param block A pointer to the currently allocated memory block.
	@param size The new size in bytes for the memory block.
	@return A pointer to the reallocated memory block, or NULL if the reallocation fails. */
	void * bd_realloc(void * block, std::size_t size);

	/** Frees the allocated memory block.
	@param ptr A pointer to the memory block to free. If NULL, no action is performed. */
	void bd_free(void* ptr);

	/** Get the local civil date from the operating system.
	@param year Receives the full year
	@param month Receives the month in the range 1 through 12
	@param day Receives the day in the range 1 through 31
	@return True when the local date was read successfully */
	bool bd_get_local_date(int * year, int * month, int * day);

	/** Convert a Unix timestamp to a local civil date.
	@param timestamp Seconds since the Unix epoch.
	@param year Receives the full year.
	@param month Receives the month in the range 1 through 12.
	@param day Receives the day in the range 1 through 31.
	@return True when the local date was converted successfully. */
	bool bd_get_local_date_from_timestamp(int64_t timestamp, int * year, int * month, int * day);

	#if defined(__cplusplus)
		/** @typedef bd_FILE
		Defines bd_FILE as an alias for berialdraw::File in C++. */
		typedef berialdraw::File bd_FILE;
	#else
		/** @typedef bd_FILE
		Defines bd_FILE as a struct in C. */
		typedef struct bd_FILE bd_FILE;
	#endif

	/** Opens a file with the specified path and mode.
	@param pathname Path to the file.
	@param mode Mode in which to open the file.
	@return A pointer to bd_FILE representing the opened file, or NULL if the file couldn't be opened. */
	bd_FILE * bd_fopen(const char * pathname, const char * mode);

	/** Closes the given file.
	@param stream Pointer to the bd_FILE structure representing the file to close.
	@return Zero on success, or EOF on error.*/
	int bd_fclose(bd_FILE * stream);

	/** Reads data from a file into a buffer.
	@param ptr Pointer to the buffer where the read data will be stored.
	@param size Size of each element to be read.
	@param nmemb Number of elements to be read.
	@param stream Pointer to the bd_FILE structure representing the file.
	@return The total number of elements successfully read. */
	size_t bd_fread(void * ptr, size_t size, size_t nmemb, bd_FILE * stream);

	/** Writes data from a buffer to a file.
	@param ptr Pointer to the buffer containing the data to be written.
	@param size Size of each element to be written.
	@param nmemb Number of elements to be written.
	@param stream Pointer to the bd_FILE structure representing the file.
	@return The total number of elements successfully written. */
	size_t bd_fwrite(const void * ptr, size_t size, size_t nmemb, bd_FILE * stream);

	/** Returns the current file position of the given file stream.
	@param stream Pointer to the bd_FILE structure representing the file.
	@return The current file position, or -1L on error. */
	long bd_ftell(bd_FILE * stream);

	/** Sets the file position for the given file stream.
	@param stream Pointer to the bd_FILE structure representing the file.
	@param offset The offset to move the file pointer.
	@param whence The reference point for the offset (SEEK_SET, SEEK_CUR, or SEEK_END).
	@return Zero on success, or non-zero on error. */
	int bd_fseek(bd_FILE * stream, long offset, int whence);


	/** @typedef bd_DIR
	Defines bd_DIR as an alias for berialdraw::Dir in C++. */
	typedef struct bd_DIR bd_DIR;

	/** Opens a directory.
	@param path Path to the directory.
	@return A pointer to the context or NULL if the directory could not be opened. */
	bd_DIR* bd_dir_open(const char* path);

	/** Closes the currently opened directory. */
	void bd_dir_close(bd_DIR* dir);

	/** Gets the first file in the directory.
	@param dir The context of the directory.
	@return The name of the first file, or NULL if none found. */
	const char* bd_dir_first(bd_DIR* dir);

	/** Gets the next file in the directory.
	@param dir The context of the directory.
	@return The name of the next file, or NULL if none found. */
	const char* bd_dir_next(bd_DIR* dir);

	/** Gets the size of a file.
	@param dir The context of the directory.
	@param file_name Name of the file.
	@return The size of the file in bytes. */
	size_t bd_file_size(const char* file_name);

	/** Gets the file modification timestamp in seconds since the Unix epoch.
	@return The timestamp, or -1 if it cannot be read. */
	int64_t bd_file_modified_time(const char* file_name);

	/** Indicates if the files exists
	@param file_name Name of the file.
	@return True if file existing. */
	bool bd_file_exists(const char* file_name);

	/** Checks if a given file is a directory.
	@param dir The context of the directory.
	@param file_name Name of the file.
	@return True if the file is a directory, false otherwise. */
	bool bd_is_directory(const char* file_name);

	/** Create one directory without creating missing parent directories.
	@param path Filesystem path of the new directory.
	@return True when the directory was created successfully. */
	bool bd_create_directory(const char* path);

	/** Remove an empty directory.
	@param path Filesystem path of the directory.
	@return True when the directory was removed successfully. */
	bool bd_remove_directory(const char* path);

	/** Checks if a given path is a symbolic link.
	@param path Path to check.
	@return 0 if the path is a symbolic link, non-zero otherwise. */
	int bd_is_symlink(const char* path);

	/** Checks whether a filesystem path is hidden according to its platform.
	@param path Path to check.
	@return True if the path is hidden. */
	bool bd_is_hidden(const char* path);

	/** Normalize a UTF-8 string to Unicode NFC for display without changing stored paths.
	@param value UTF-8 text to normalize.
	@param output Buffer receiving normalized UTF-8 text.
	@param output_size Capacity of the output buffer in bytes.
	@return True when normalization or a safe copy succeeded. */
	bool bd_normalize_utf8_nfc(const char* value, char* output, size_t output_size);

	/** Reads the target of a symbolic link.
	@param path Path to the symbolic link.
	@param target_path Buffer to store the target path.
	@param max_target_path Maximum size of the target_path buffer.
	@return 0 on success, non-zero on error. */
	int bd_read_symlink(const char* path, char* target_path, int max_target_path);

	/** Prints a formatted string to the standard output.
	@param format The format string (as in printf).
	@param ... Additional arguments based on the format string. */
	void bd_printf(const char * format, ...);

	/** Prints a formatted string to the standard output.
	@param format The format string (as in printf).
	@param ... Additional arguments based on the format string. */
	void bd_printf_debug(const char * format, ...);

	/** Prints a formatted string to the standard output.
	@param format The format string (as in printf).
	@param ... Additional arguments based on the format string. */
	void bd_printf_release(const char * format, ...);

#if defined(__cplusplus)
}
#endif
