#pragma once
namespace berialdraw
{
	/** Cross-platform file management */
	class File : public Stream, public TextStream
	{
	public:
		File();
		virtual ~File();

		enum class LocationType
		{
			FILE_PATH,
			URL
		};

		struct QueryParameter
		{
			String name;
			String value;
		};

		struct Location
		{
			LocationType type = LocationType::FILE_PATH;
			String protocol;       // URL protocol; empty for filesystem paths
			String authority;      // URL authority; empty when absent
			String path;           // Directory component, including its trailing separator
			String filename;       // Final path component; empty when absent
			String full_path;      // Resolved URL/path, excluding query parameters and fragment
			String fragment;       // URL fragment, without '#'
			Vector<QueryParameter> query_parameters;
		};

		/** Parse a URL or filesystem path and resolve Settings variables
		@param input URL or filesystem path to parse
		@param result Parsed location components
		@return True if parsing succeeded, false for null or empty input
		Repeated query parameters are preserved; percent-encoded query text is not decoded. */
		static bool parse_location(const char* input, Location& result);

		/** Open file with mode
		@param pathname path and filename
		@param mode "r" to read "w" to write 
		@return 0 success, -1 failed */
		virtual int open(const char *pathname, const char *mode);

		/** Close file
		@return 0 success, -1 failed */
		virtual int close();

		/** Read data from the stream.
		@param ptr pointer on data
		@param size size in bytes of data
		@return the number of bytes read, or -1 if an error occurred */
		virtual int read(void *ptr, uint32_t size);

		/** Writes data into the stream.
		@param data pointer on data
		@param size size in bytes of data
		@return the number of bytes read, or -1 if an error occurred */
		virtual int write(const void *data, uint32_t size);

		/** Give the position into stream.
		@return a file offset in a stream */
		virtual long tell();

		/** Repositions the offset in the stream.
		@param offset Offset in stream according to the whence definition
		@param whence SEEK_SET= The file offset is set to offset bytes,
			 SEEK_CUR=The file offset is set to its current location plus offset bytes,
			 SEEK_END=The file offset is set to the size of the file plus offset bytes
		@return the offset location, or -1 if an error occurred */
		virtual int seek(long offset, int whence);

		/** Return the total size of the stream.
		@return size of data in bytes in stream */
		virtual uint32_t size();

		/** Write a string buffer to the end of the current text stream
		@param buffer text to append
		@return the number of bytes written, or 0 if an error occurred */
		virtual uint32_t write_string(const char * buffer);

		/** Write a wide character to the end of the current text stream
		@param character wide character 
		@return the number of bytes written, or 0 if an error occurred */
		virtual uint32_t write_char(wchar_t character);

		/** Clear the content of stream */
		virtual void clear();

		/** Get the current offset in buffer */
		virtual uint32_t offset();

		/** Set the offset in buffer */
		virtual void offset(uint32_t val);

		/** Read the wide character next
		@return the wide character read or null if it ends */
		virtual wchar_t read_char();

		/** Indicates if the files exists
		@param file_name Name of the file.
		@return True if file existing. */
		static bool exists(const char* file_name);

		/** Select the directory existing in the list and return it
		@param dir directory 
		@return the directory existing */
		static String resolve(const String & dir);

		/** Match a filename pattern
		@param pattern Pattern with * (match any) and ? (match single char)
		@param string String to match against
		@param ignore_case Ignore case when comparing
		@return True if pattern matches string */
		static bool match_pattern(const char *pattern, const char *string, bool ignore_case = false);

		/** Return the local modification date of a file in day/month/year format.
		@param path File path.
		@return Formatted date, or an em dash when unavailable. */
		static String file_date(const String& path);

		/** Return the localized, human-readable size of a file.
		@param path File path.
		@return Formatted size. */
		static String file_size(const String& path);

		/** Resolve all variables in the paths
		@param path with variables
		@return path resolved */
		static String resolve_path(const char* path);

	protected:
/// @cond DOXYGEN_IGNORE
		/** Allocate temporary string
		@param length string length to allocate
		@return allocated temporary pointer */
		virtual char * tmp_alloc(uint32_t length);

		/** Deallocate temporary string
		@param tmp allocated temporary pointer 
		@param length string length to allocate */
		virtual void tmp_dealloc(char * tmp, uint32_t length);

		std::unique_ptr<FileInterface> m_file;
/// @endcond

#ifdef _DEBUG
	public:
		/** Unit tests for File class - only available in Debug mode */
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
		static void test5();
		static void test6();
		static void test7();
		static void test8();
		static void test9();
#endif
	};
}
