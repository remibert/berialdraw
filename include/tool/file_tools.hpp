#pragma once

namespace berialdraw
{
	/** Utilities for file operations */
	class FileTools
	{
	public:
		/** Return the current user's home directory. */
		static String home_directory();

		/** Normalize a path, expanding home and resolving relative paths against a base directory.
		@param path Path to normalize.
		@param base_directory Base used for relative paths; the home directory is used when empty.
		@return Normalized path. */
		static String normalize_path(const String& path, const String& base_directory = String());

		/** Normalize decomposed filesystem text for display without changing stored paths.
		@param text Filesystem text to normalize.
		@return Display-safe text. */
		static String normalize_display_text(const String& text);

		/** Return the parent directory while preserving filesystem roots.
		@param path Path whose parent is requested.
		@return Parent path, or the original path when it has no parent. */
		static String parent_path(const String& path);

		/** Join a directory and child path using a platform-compatible separator.
		@param directory Parent directory.
		@param name Child path component.
		@return Joined path. */
		static String join_path(const String& directory, const String& name);

		/** Split a path in the format "zip://archive.zip/path/to/file" or other protocols
		@param full_path The full path to split
		@param archive_path Output: path to the archive
		@param file_path Output: path within the archive
		@return True if split successfully, false otherwise */
		static bool split_path(const char* full_path, String& archive_path, String& file_path);

		/** Match a filename pattern with wildcards
		@param pattern Pattern with * (match any) and ? (match single char)
		@param string String to match against
		@param ignore_case Ignore case when comparing
		@return True if pattern matches string */
		static bool match_pattern(const char *pattern, const char *string, bool ignore_case = false);

	private:
		/** Private constructor to prevent instantiation */
		FileTools();
	};
}

