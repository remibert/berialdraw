#pragma once
/// @cond DOXYGEN_IGNORE
#ifdef __APPLE__
#include <uuid/uuid.h>
#include <mach/mach_time.h>
#include <unistd.h>
#include <execinfo.h>
#include <dlfcn.h>
#endif

#include <assert.h>

#include <stddef.h>
#include <wchar.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <cctype>
#include <cwctype>
#include <typeinfo>
#include <new>
#include <map>
#include <memory>
#include <cstdint>
#include <cstring>
#include <algorithm>

#ifdef LINUX
	#include <time.h>
	#include <unistd.h>
	#include <execinfo.h>
	#include <dlfcn.h>
#endif

#ifdef _DEBUG
	#include <math.h>
#endif

#include "zlib.h"
#include "zconf.h"
#include "unzip.h"

#if defined(WIN32)
	#define Strnicmp _strnicmp
#else
	#define Strnicmp strncasecmp
	#include <dirent.h>
	#include <sys/stat.h>
#endif

// Freetype includes - MUST include ft2build.h FIRST
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_GLYPH_H
#include FT_BITMAP_H
#include FT_CACHE_H
#include FT_SIZES_H
#include FT_OUTLINE_H
#include FT_TRIGONOMETRY_H
#include FT_INTERNAL_CALC_H

#include "berialdraw.hpp"

#include "widget/table_layout.hpp"

#include "font/glyph.hpp"
#include "font/glyphs.hpp"
#include "font/_font.hpp"
#include "font/font.hpp"

#include "font/font_face.hpp"

#include "shape/renderer.hpp"
#include "shape/outline.hpp"
#include "shape/grid_painter.hpp"

#include "vector/region.hpp"
#include "vector/clip_mask.hpp"

#include "styles/style_names.hpp"
#include "styles/style_item.hpp"

#include "tool/tools.hpp"
#include "tool/chronometer.hpp"
#include "device/system_time.hpp"
#include "tool/timer_manager.hpp"
#include "tool/item.hpp"
#include "tool/item_collection.hpp"
#include "tool/item_variant.hpp"
#include "tool/item_string.hpp"
#include "tool/item_int.hpp"
#include "tool/item_bool.hpp"
#include "tool/item_null.hpp"
#include "tool/item_array.hpp"
#include "tool/item_object.hpp"
#include "tool/settings.hpp"
#include "tool/buffer.hpp"
#include "tool/file_tools.hpp"
#include "tool/zip_archive.hpp"
#include "tool/zip_file.hpp"
#include "tool/zip_directory.hpp"
#include "tool/bd_system.h"

#if defined(__APPLE__)
static inline void bd_assert_failed(const char * expression, const char * file, int line, const char * function)
{
	bd_printf("Assertion failed: %s (%s:%d, %s)\n", expression, file, line, function);
	fflush(stdout);
}

#undef assert
#ifdef NDEBUG
	#define assert(expression) ((void)0)
#else
	#define assert(expression) ((expression) ? (void)0 : bd_assert_failed(#expression, __FILE__, __LINE__, __func__))
#endif
#endif


namespace berialdraw
{
	inline int32_t min(int32_t X,int32_t Y)
	{
		return  ((X) < (Y) ? (X) : (Y));
	}
	inline int32_t max(int32_t X, int32_t Y) 
	{
		return ((X) > (Y) ? (X) : (Y));
	}
}

#ifdef WIN32
	#include <windows.h>
#endif
#undef SIZE_MAX
/// @endcond
