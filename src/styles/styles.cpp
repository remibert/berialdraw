#include "berialdraw_imp.hpp"

using namespace berialdraw;

// ============================================================================
// JsonFileCache Implementation
// ============================================================================

/** Create JsonFileCache */
JsonFileCache::JsonFileCache()
	: m_json(0)
{
}

/** Destroy JsonFileCache */
JsonFileCache::~JsonFileCache()
{
	clear();
}

/** Load JSON from file if not already loaded, or return existing cache if same filename */
std::unique_ptr<JsonIterator> JsonFileCache::get_iterator(const String & filename)
{
	File file;

	// If different file, clear previous cache
	if (m_filename != filename)
	{
		clear();
		m_filename = filename;

		// Try to open and load the new file
		if (file.open(filename.c_str(), "rb") != -1)
		{
			m_json = new Json;
			try
			{
				m_json->unserialize(file);
			}
			catch (...)
			{
				delete m_json;
				bd_printf_release("Unable to decode the style file '%s'\n", filename.c_str());
				m_json = 0;
				m_filename = "";
			}
		}
	}

	// Return iterator if JSON is loaded
	if (m_json)
	{
		return std::make_unique<JsonIterator>(*m_json);
	}

	return nullptr;
}

/** Clear the cache and free resources */
void JsonFileCache::clear()
{
	if (m_json)
	{
		delete m_json;
		m_json = 0;
	}
	m_filename = "";
}

// ============================================================================
// Styles Implementation
// ============================================================================

/** Create widget */
Styles::Styles()
{
	m_style = "pearl";
	add_style("undefined","{}");
}

/** Destroy widget */
Styles::~Styles()
{
	clear();
}

/** Get style name */
const String & Styles::style()
{
	return m_style;
}

/** Set style name */
void Styles::style(const String & name)
{
	if (m_style != name)
	{
		clear();
	}

	m_style = name;
}

/** Clear styles */
void Styles::clear()
{
	clear_properties_cache();
	for (int i = 0; i < (int)m_items.size(); i++)
	{
		StyleItem* item = m_items[i];
		delete item;
	}
	m_items.clear();
	m_json_cache.clear();
}

/** Clear the properties cache */
void Styles::clear_properties_cache()
{
	for (uint32_t i = 0; i < STYLE_PROPERTIES_CACHE_SIZE; i++)
	{
		if (m_properties_cache[i].json)
		{
			delete m_properties_cache[i].json;
			m_properties_cache[i].json = nullptr;
		}
		m_properties_cache[i].name = "";
		m_properties_cache[i].age = 0;
	}
	m_properties_cache_age = 0;
}

/** Get cached parsed style properties by name */
Json* Styles::get_style_properties(const char* name)
{
	Json* result = nullptr;

	// Search in cache
	for (uint32_t i = 0; i < STYLE_PROPERTIES_CACHE_SIZE; i++)
	{
		if (m_properties_cache[i].json && m_properties_cache[i].name == name)
		{
			m_properties_cache[i].age = ++m_properties_cache_age;
			result = m_properties_cache[i].json;
			break;
		}
	}

	// Not in cache, parse and add
	if (result == nullptr)
	{
		StyleItem* style_item = get_style(name);
		if (style_item)
		{
			// Find slot: first empty or oldest
			uint32_t slot = 0;
			uint32_t oldest_age = UINT32_MAX;

			for (uint32_t i = 0; i < STYLE_PROPERTIES_CACHE_SIZE; i++)
			{
				if (m_properties_cache[i].json == nullptr)
				{
					slot = i;
					break;
				}
				if (m_properties_cache[i].age < oldest_age)
				{
					oldest_age = m_properties_cache[i].age;
					slot = i;
				}
			}

			// Evict if needed
			if (m_properties_cache[slot].json)
			{
				delete m_properties_cache[slot].json;
			}

			// Parse and cache
			m_properties_cache[slot].json = new Json(style_item->properties());
			m_properties_cache[slot].name = name;
			m_properties_cache[slot].age = ++m_properties_cache_age;
			result = m_properties_cache[slot].json;
		}
	}

	return result;
}

/** Find style item index by name */
uint32_t Styles::find_index(const String& name) const
{
	for (uint32_t i = 0; i < m_items.size(); i++)
	{
		if (m_items[i] && m_items[i]->name() == name)
		{
			return i;
		}
	}
	return ~0;
}

/** Add a style with a name and properties (creates new StyleItem) */
void Styles::add_style(const String& name, const String& properties)
{
	// Check if already exists and remove it
	remove_style(name);
	
	// Create and add new StyleItem
	StyleItem* item = new StyleItem(name, properties);
	m_items.push_back(item);
	clear_properties_cache();
}


/** Add a style with a name and properties (creates new StyleItem)
@param iter json iterator */
void Styles::add_style(JsonIterator & iter)
{
	// If generic styles is defined in the widget
	if (iter.exists(StyleNames::STYLE_STYLES))
	{
		if (iter[StyleNames::STYLE_STYLES].type() == JsonType::ARRAY)
		{
			JsonIterator array_json = iter[StyleNames::STYLE_STYLES];
			for(array_json.first(); array_json.exist(); array_json.next())
			{
				StyleItem * item = new StyleItem;
				JsonIterator js_item(array_json.child());
				item->unserialize(js_item);
				remove_style(js_item[StyleNames::STYLE_NAME]);
				m_items.push_back(item);
			}
		}
		else if (iter[StyleNames::STYLE_STYLES].type() == JsonType::OBJECT)
		{
			StyleItem * item = new StyleItem;
			JsonIterator js_item = iter[StyleNames::STYLE_STYLES];
			item->unserialize(js_item);
			remove_style(js_item[StyleNames::STYLE_NAME]);
			m_items.push_back(item);
		}
	}
}



/** Remove a style by name */
bool Styles::remove_style(const String& name)
{
	uint32_t index = find_index(name);
	if (index != ~0)
	{
		m_items.remove(index);
		clear_properties_cache();
		return true;
	}
	return false;
}

/** Get a registered style by name */
StyleItem* Styles::get_style(const String& name) const
{
	uint32_t index = find_index(name);
	if (index == ~0)
	{
		index = 0;
	}
	return m_items[index];
}

/** Check if a style exists */
bool Styles::has_style(const String& name) const
{
	return find_index(name) != ~0;
}

/** Get mappings properties */
const Mappings * Styles::mappings(const char * classname)
{
	const Mappings *result = dynamic_cast<Mappings*>(select(classname, "mappings", Mappings::create));
	return result;
}

/** Get keys properties */
const Keys * Styles::keys(const char * classname)
{
	const Keys *result = dynamic_cast<Keys*>(select(classname, "keys", Keys::create));
	return result;
}

/** Select the style according to the name specified, load it if not yet existing */
Style * Styles::select(const char * classname, const char * property_name, StyleCreator_t creator)
{
	Style * result = nullptr;
	String style_name;
	style_name.print("widget.%s.%s", classname, property_name);
	for (int index = 0; index < (int)m_items.size(); index++)
	{
		if (m_items[index]->name() == style_name)
		{
			result = m_items[index]->style();
			break;
		}
	}
	if (result == nullptr)
	{
		result = load(classname, property_name, creator);
	}
	return result;
}

/** Load the style according to the name specified */
Style * Styles::load(const char * classname, const char * property_name, StyleCreator_t creator)
{
	Style * result = nullptr;
	String filename_;
	filename_.print("$(ui.styles)/%s/%s.sty", m_style.c_str(), classname);

	// Get iterator from cache (handles lazy loading and smart reuse)
	auto it = m_json_cache.get_iterator(filename_);

	if (it)
	{
		result = creator();
		if (result)
		{
			result->unserialize(*it);
			String style_name;
			style_name.print("widget.%s.%s", classname, property_name);
			m_items.push_back(new StyleItem(style_name, result));
		}
	}
	return result;
}

// Create the internal widget tree declared in a widget's style file.
bool Styles::apply_widget_layout(Widget * widget)
{
	return load_widget_layout(widget, widget, StyleNames::WIDGET_LAYOUT, false);
}

// Apply a named style layout to a target widget.
bool Styles::apply_widget_layout(Widget * style_owner, Widget * layout_root, const char * layout_name)
{
	return load_widget_layout(style_owner, layout_root, layout_name, true);
}

// Load a layout from its owner's style and create it on the target widget.
bool Styles::load_widget_layout(Widget * style_owner, Widget * layout_root, const char * layout_name, bool apply_root_properties)
{
	bool result = false;
	if (style_owner && layout_root && layout_name)
	{
		String filename;
		filename.print("$(ui.styles)/%s/%s.sty", m_style.c_str(), style_owner->classname());
		auto it = m_json_cache.get_iterator(filename);
		if (it)
		{
			if (it->exists(layout_name))
			{
				JsonIterator layout = (*it)[layout_name];
				if (layout.type() == JsonType::OBJECT)
				{
					if (apply_root_properties)
					{
						layout_root->unserialize(layout);
					}
					result = layout_root->unserialize_children(layout);
				}
				else
				{
					bd_printf_release("Widget: layout '%s' in '%s' must be an object\n", layout_name, filename.c_str());
				}
			}
			else
			{
				result = true;
			}
		}
		else
		{
			bd_printf_release("Widget: unable to load style file '%s'\n", filename.c_str());
		}
	}
	return result;
}

// ============================================================================
// Template Implementations
// ============================================================================

template<typename T>
bool Styles::apply(Widget* widget, T* properties)
{
	if (!widget || !properties) return false;
	return apply(widget->classname(), properties);
}

// Explicit template instantiations for all Style types
template bool Styles::apply<CommonStyle>(Widget* widget, CommonStyle* properties);
template bool Styles::apply<WidgetStyle>(Widget* widget, WidgetStyle* properties);
template bool Styles::apply<BorderStyle>(Widget* widget, BorderStyle* properties);
template bool Styles::apply<TextStyle>(Widget* widget, TextStyle* properties);
template bool Styles::apply<EditStyle>(Widget* widget, EditStyle* properties);
template bool Styles::apply<SwitchStyle>(Widget* widget, SwitchStyle* properties);
template bool Styles::apply<CheckboxStyle>(Widget* widget, CheckboxStyle* properties);
template bool Styles::apply<RadioStyle>(Widget* widget, RadioStyle* properties);
template bool Styles::apply<SliderStyle>(Widget* widget, SliderStyle* properties);
template bool Styles::apply<ProgressBarStyle>(Widget* widget, ProgressBarStyle* properties);
template bool Styles::apply<IconStyle>(Widget* widget, IconStyle* properties);
template bool Styles::apply<ScrollViewStyle>(Widget* widget, ScrollViewStyle* properties);
template bool Styles::apply<ScrollbarStyle>(Widget* widget, ScrollbarStyle* properties);
template bool Styles::apply<GridStyle>(Widget* widget, GridStyle* properties);
template bool Styles::apply<TableViewStyle>(Widget* widget, TableViewStyle* properties);
template bool Styles::apply<TreeGridStyle>(Widget* widget, TreeGridStyle* properties);
template bool Styles::apply<TreeItemStyle>(Widget* widget, TreeItemStyle* properties);
template bool Styles::apply<TabViewStyle>(Widget* widget, TabViewStyle* properties);
template bool Styles::apply<Mappings>(Widget* widget, Mappings* properties);
template bool Styles::apply<Keys>(Widget* widget, Keys* properties);
template bool Styles::apply<PieStyle>(Widget* widget, PieStyle* properties);
template bool Styles::apply<LineStyle>(Widget* widget, LineStyle* properties);
template bool Styles::apply<RoundStyle>(Widget* widget, RoundStyle* properties);
template bool Styles::apply<PictureStyle>(Widget* widget, PictureStyle* properties);
template bool Styles::apply<ListItemStyle>(Widget* widget, ListItemStyle* properties);
template bool Styles::apply<ListStyle>(Widget* widget, ListStyle* properties);
template bool Styles::apply<ComboStyle>(Widget* widget, ComboStyle* properties);
template bool Styles::apply<RollerStyle>(Widget* widget, RollerStyle* properties);
template bool Styles::apply<PaddingStyle>(Widget* widget, PaddingStyle* properties);
template bool Styles::apply<CalendarStyle>(Widget* widget, CalendarStyle* properties);

/** Specialization for Key to resolve ambiguous 'create()' from multiple inheritance */
template<>
bool Styles::apply<Key>(Widget* widget, Key* properties)
{
	if (!widget || !properties) return false;
	return apply(widget->classname(), properties);
}


