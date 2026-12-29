#include "berialdraw_imp.hpp"

using namespace berialdraw;

namespace berialdraw
{
	class VectorGlyphDefinition
	{
	public:
		VectorGlyphDefinition(wchar_t character, const VectorImage & image) :
			m_character(character),
			m_image(new VectorImage(image, 0))
		{
			if (m_image && m_image->path_count() == 0)
			{
				m_image->load();
			}
			m_valid = m_image && m_image->path_count() > 0;
		}

		~VectorGlyphDefinition()
		{
			delete m_image;
		}

		VectorImage* copy_image() const
		{
			return m_valid ? new VectorImage(*m_image, 0) : 0;
		}

		wchar_t m_character;
		VectorImage * m_image;
		bool m_valid = false;
	};
}

/** Create fonts */
Fonts::Fonts()
{
	m_fonts = new Vector<FontPtr>;
	m_fonts_faces = new Vector<FontFacePtr>;
	m_familly = "Cerial";
}

/** Destroy fonts */
Fonts::~Fonts()
{
	delete m_fonts;
	m_fonts = 0;
	delete m_fonts_faces;
	m_fonts_faces = 0;
	for (uint32_t i = 0; i < m_vector_glyphs.size(); i++)
	{
		delete m_vector_glyphs[i];
	}
	m_vector_glyphs.clear();
	_Font::unload_ft_lib();
}

/** Open font and add into the list */
bool Fonts::load(const String & filename)
{
	bool result = false;
	bool found = false;

	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	if (m_fonts_faces)
	{
		for (uint32_t i = 0; i < m_fonts_faces->size(); i++)
		{	
			if((*m_fonts_faces)[i]->filename() == filename)
			{
				found = true;
				break;
			}
		}

		if(found == false)
		{
			if (File::exists(filename.c_str()))
			{
				result = true;
				m_fonts_faces->push_back(SharedPtr<FontFace>(new FontFace(filename)));
			}
		}
	}
	return result;
}

/** Close font and remove from the list */
void Fonts::unload(const String & filename)
{
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	if (m_fonts)
	{
		// Clean up font
		for(uint32_t i = 0; i < m_fonts->size(); )
		{
			if((*m_fonts)[i]->filename() == filename)
			{
				m_fonts->remove(i);
			}
			else
			{
				i++;
			}
		}
	}
}

/** Find best font face by family name (or any family if nullptr) and style priority */
FontFacePtr Fonts::find_best_font_face(const String * family_name, enum Font::Style style)
{
	FontFacePtr result;
	FontFacePtr normal_face;
	FontFacePtr bold_face;
	FontFacePtr italic_face;
	FontFacePtr first_face;

	// Search font faces with optional family filter, ordered by style priority
	for (uint32_t i = 0; i < m_fonts_faces->size(); i++)
	{
		// Skip if family filter is set and doesn't match
		if (family_name != NULL && (*m_fonts_faces)[i]->familly() != *family_name)
		{
			continue;
		}

		// Store first face as ultimate fallback
		if (first_face.get() == NULL)
		{
			first_face = (*m_fonts_faces)[i];
		}

		// Priority hierarchy:
		// 1. Exact style match (if requested)
		if ((*m_fonts_faces)[i]->style() == style && style != Font::UNDEFINED)
		{
			result = (*m_fonts_faces)[i];
			break;
		}
		// 2. NORMAL style
		else if ((*m_fonts_faces)[i]->style() == Font::NORMAL && normal_face.get() == NULL)
		{
			normal_face = (*m_fonts_faces)[i];
		}
		// 3. BOLD style
		else if ((*m_fonts_faces)[i]->style() == Font::BOLD && bold_face.get() == NULL)
		{
			bold_face = (*m_fonts_faces)[i];
		}
		// 4. ITALIC style
		else if ((*m_fonts_faces)[i]->style() == Font::ITALIC && italic_face.get() == NULL)
		{
			italic_face = (*m_fonts_faces)[i];
		}
	}

	// Select best face according to hierarchy if exact match not found
	if (result.get() == NULL)
	{
		if (normal_face.get() != NULL)
		{
			result = normal_face;
		}
		else if (bold_face.get() != NULL)
		{
			result = bold_face;
		}
		else if (italic_face.get() != NULL)
		{
			result = italic_face;
		}
		else if (first_face.get() != NULL)
		{
			result = first_face;
		}
	}

	return result;
}

/** Select the instance of font, if the font familly not found return the first font, increase reference counter */
FontPtr Fonts::select(const String & familly, const Size & size, enum Font::Style style)
{
	FontPtr result;

	if (m_loaded == false)
	{
		m_loaded = true;
		load_directory("$(ui.fonts)");
	}

	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	if (m_fonts && m_fonts_faces)
	{
		FontPtr selected;
		const String * searched_familly = &familly;

		if (familly == "")
		{
			searched_familly = &m_familly;
		}
		
		// Find the font that matches exactly (same family, style and size)
		for (uint32_t i = 0; i < m_fonts->size(); i++)
		{
			if (((*m_fonts)[i]->familly()    == *searched_familly || *searched_familly == "") && 
				((*m_fonts)[i]->style()      == style   || style   == Font::UNDEFINED) && 
				((*m_fonts)[i]->pixel_size() == size))
			{
				selected = (*m_fonts)[i];
				break;
			}
		}

		// If exact font not found, search for a font face and create one
		if (selected.get() == NULL)
		{
			// First pass: Search font faces with requested family
			FontFacePtr best_face = find_best_font_face(searched_familly, style);

			// Second pass: If no font found with requested family, search any available font
			if (best_face.get() == NULL)
			{
				best_face = find_best_font_face(NULL, style);
			}

			// Create font from best face found
			if (best_face.get() != NULL)
			{
				result = SharedPtr<Font>(new Font(best_face, size));
				m_fonts->push_back(result);
			}

			// Clean up unused fonts (those with reference count == 1, meaning only held by m_fonts)
			for (uint32_t i = 0; i < m_fonts->size(); )
			{
				if ((*m_fonts)[i].count() == 1)
				{
					m_fonts->remove(i);
				}
				else
				{
					i++;
				}
			}
		}
		else
		{
			result = selected;
		}
	}
	return result;
}

/** Clear glyphs cach */
void Fonts::clear_cach()
{
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	for(uint32_t i = 0; i < m_fonts->size(); i++)
	{
		(*m_fonts)[i]->clear();
	}
	m_loaded = false;
}

// Find the first vector glyph not lower than the character
uint32_t Fonts::lower_bound_vector_glyph(wchar_t character)
{
	uint32_t low = 0;
	uint32_t high = m_vector_glyphs.size();
	while (low < high)
	{
		uint32_t mid = (low + high) / 2;
		if (m_vector_glyphs[mid]->m_character < character)
		{
			low = mid + 1;
		}
		else
		{
			high = mid;
		}
	}
	return low;
}

// Invalidate cached glyphs for all managed font instances
void Fonts::clear_font_glyph_caches()
{
	if (m_fonts)
	{
		for (uint32_t i = 0; i < m_fonts->size(); i++)
		{
			(*m_fonts)[i]->clear();
		}
	}
}

// Define or replace a vector glyph available to every font
bool Fonts::define_vector_glyph(wchar_t character, const VectorImage & image)
{
	bool result = false;
	if (character != 0)
	{
		if (character < 0x20)
		{
			character = 0x20;
		}
		VectorGlyphDefinition * definition = new VectorGlyphDefinition(character, image);
		if (definition && definition->m_valid)
		{
			std::lock_guard<std::recursive_mutex> lock(m_mutex);
			uint32_t index = lower_bound_vector_glyph(character);
			if (index < m_vector_glyphs.size() && m_vector_glyphs[index]->m_character == character)
			{
				delete m_vector_glyphs[index];
				m_vector_glyphs[index] = definition;
			}
			else
			{
				m_vector_glyphs.insert(index, definition);
			}
			clear_font_glyph_caches();
			result = true;
		}
		else
		{
			delete definition;
		}
	}
	return result;
}

// Define or replace a vector glyph by loading its image from a file
bool Fonts::define_vector_glyph(wchar_t character, const String & filename)
{
	bool result = false;
	VectorImage image(0);
	image.filename(filename);
	if (image.load())
	{
		result = define_vector_glyph(character, image);
	}
	return result;
}

// Remove a vector glyph definition available to every font
bool Fonts::remove_vector_glyph(wchar_t character)
{
	bool result = false;
	if (character < 0x20)
	{
		character = 0x20;
	}
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	uint32_t index = lower_bound_vector_glyph(character);
	if (index < m_vector_glyphs.size() && m_vector_glyphs[index]->m_character == character)
	{
		delete m_vector_glyphs[index];
		m_vector_glyphs.remove(index);
		clear_font_glyph_caches();
		result = true;
	}
	return result;
}

// Remove all vector glyph definitions
void Fonts::clear_vector_glyphs()
{
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	for (uint32_t i = 0; i < m_vector_glyphs.size(); i++)
	{
		delete m_vector_glyphs[i];
	}
	m_vector_glyphs.clear();
	clear_font_glyph_caches();
}

// Copy a registered vector glyph image for a per-font cache
VectorImage* Fonts::copy_vector_glyph(wchar_t character)
{
	VectorImage * result = 0;
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	uint32_t index = lower_bound_vector_glyph(character);
	if (index < m_vector_glyphs.size() && m_vector_glyphs[index]->m_character == character)
	{
		result = m_vector_glyphs[index]->copy_image();
	}
	return result;
}

/** Get default familly font name */
const String & Fonts::familly()
{
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	return m_familly;
}

/** Set default familly for font */
void Fonts::familly(const String & name)
{
	bool changed = false;
	{
		std::lock_guard<std::recursive_mutex> lock(m_mutex);
		if (m_familly != name)
		{
			m_familly = name;
			changed = true;
		}
	}
	if (changed)
	{
		typography_changed();
	}
}

/** Get the default named font size */
const String & Fonts::default_size()
{
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	return m_default_size;
}

/** Set the default named font size */
void Fonts::default_size(const String & name)
{
	Size ignored;
	bool changed = false;
	if (font_size(name, ignored))
	{
		{
			std::lock_guard<std::recursive_mutex> lock(m_mutex);
			if (m_default_size != name)
			{
				m_default_size = name;
				changed = true;
			}
		}
		if (changed)
		{
			typography_changed();
		}
	}
}

/** Get a named font size */
bool Fonts::font_size(const String & name, Size & value)
{
	bool result = false;
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	if (name == "very-small")
	{
		value = m_font_size_very_small;
		result = true;
	}
	else if (name == "small")
	{
		value = m_font_size_small;
		result = true;
	}
	else if (name == "medium")
	{
		value = m_font_size_medium;
		result = true;
	}
	else if (name == "large")
	{
		value = m_font_size_large;
		result = true;
	}
	else if (name == "extra-large")
	{
		value = m_font_size_extra_large;
		result = true;
	}
	return result;
}

/** Set a named font size */
void Fonts::font_size(const String & name, const Size & value)
{
	Size * target = 0;
	bool changed = false;
	{
		std::lock_guard<std::recursive_mutex> lock(m_mutex);
		if (name == "very-small")
		{
			target = &m_font_size_very_small;
		}
		else if (name == "small")
		{
			target = &m_font_size_small;
		}
		else if (name == "medium")
		{
			target = &m_font_size_medium;
		}
		else if (name == "large")
		{
			target = &m_font_size_large;
		}
		else if (name == "extra-large")
		{
			target = &m_font_size_extra_large;
		}
		if (target && *target != value)
		{
			*target = value;
			changed = true;
		}
	}
	if (changed)
	{
		typography_changed();
	}
}

/** Load global font family and size settings from a JSON file */
bool Fonts::load_typography(const String & filename, const String & requested_profile)
{
	bool result = false;
	String family;
	String default_size;
	String profile_name = requested_profile;
	if (profile_name != "defaut" && profile_name != "application")
	{
		profile_name = "defaut";
	}
	Size very_small;
	Size small;
	Size medium;
	Size large;
	Size extra_large;
	{
		std::lock_guard<std::recursive_mutex> lock(m_mutex);
		family = m_familly;
		default_size = m_default_size;
		very_small = m_font_size_very_small;
		small = m_font_size_small;
		medium = m_font_size_medium;
		large = m_font_size_large;
		extra_large = m_font_size_extra_large;
	}

	File file;
	if (file.open(filename.c_str(), "rb") != -1)
	{
		Json json;
		try
		{
			json.unserialize(file);
			JsonIterator root(json);
			JsonIterator sizes = root["sizes"];
			if (root.type("profiles") == JsonType::OBJECT)
			{
				JsonIterator profiles = root["profiles"];
				JsonIterator profile = profiles[profile_name.c_str()];
				if (profile.type() != JsonType::OBJECT && profile_name != "defaut")
				{
					profile = profiles["defaut"];
				}
				if (profile.type("default_family") == JsonType::STRING)
				{
					String configured_family = profile["default_family"] | "";
					family = configured_family;
				}
				if (profile.type("default_size") == JsonType::STRING)
				{
					String configured_default_size = profile["default_size"] | "";
					default_size = configured_default_size;
				}
				sizes = profile["sizes"];
			}
			else
			{
				// Accept the original single-profile configuration format.
				if (root.type("default_family") == JsonType::STRING)
				{
					String configured_family = root["default_family"] | "";
					family = configured_family;
				}
				if (root.type("default_size") == JsonType::STRING)
				{
					String configured_default_size = root["default_size"] | "";
					default_size = configured_default_size;
				}
			}
			if (sizes.type() == JsonType::OBJECT)
			{
				very_small.unserialize("very-small", sizes);
				small.unserialize("small", sizes);
				medium.unserialize("medium", sizes);
				large.unserialize("large", sizes);
				extra_large.unserialize("extra-large", sizes);
			}

			if (default_size != "very-small" && default_size != "small" &&
				default_size != "medium" && default_size != "large" &&
				default_size != "extra-large")
			{
				default_size = "medium";
			}
			{
				std::lock_guard<std::recursive_mutex> lock(m_mutex);
				m_familly = family;
				m_default_size = default_size;
				m_font_size_very_small = very_small;
				m_font_size_small = small;
				m_font_size_medium = medium;
				m_font_size_large = large;
				m_font_size_extra_large = extra_large;
			}
			result = true;
		}
		catch (...)
		{
			bd_printf_release("Unable to decode the typography file '%s'\n", filename.c_str());
		}
	}
	if (result)
	{
		typography_changed();
	}
	return result;
}

/** Invalidate layout after global typography changes */
void Fonts::typography_changed()
{
	if (UIManager::is_initialized())
	{
		UIManager::invalidator()->dirty(UIManager::desktop(), Invalidator::GEOMETRY);
	}
}

/** Load all fonts from the selected directory  */
bool Fonts::load_directory(const String & dir)
{
	bool result = true;
	bool found = false;
	std::lock_guard<std::recursive_mutex> lock(m_mutex);
	Directory directory; 

	if (directory.open(dir))
	{
		if (directory.first())
		{
			do
			{
				String full_path = directory.full_path();
				if (File::match_pattern("*.ttf", full_path.c_str(), false) == true && 
					File::match_pattern("*/._*.ttf", full_path.c_str(), false) == false)
				{
					if (load(full_path) == false)
					{
						result = false;
					}
					else
					{
						found = true;
					}
				}
			}
			while(directory.next());
		}
	}
	if (found == false)
	{
		bd_printf_release("No font found, you need to provide an existing directory in UIManager::init\n");
		result = false;
	}
	return result;
}
