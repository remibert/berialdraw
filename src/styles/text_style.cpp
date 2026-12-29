#include "berialdraw_imp.hpp"

using namespace berialdraw;

/** Constructor */
TextStyle::TextStyle()
{
	m_text_align    = Align::ALIGN_DEFAULT;
	m_text_modified = 1;
	m_font_modified = 1;
	m_font_size_resolved = 0;
	m_font_size_default = 1;
}

/** Serialize the content of widget into json */
void TextStyle::serialize(JsonIterator & it)
{
	it[StyleNames::TEXT_CONTENT] = m_text;
	it[StyleNames::TEXT_FONT_FAMILY] = m_font_familly;
	if (m_font_size_default && UIManager::is_initialized())
	{
		it[StyleNames::TEXT_FONT_SIZE] = UIManager::fonts()->default_size();
	}
	else if (m_font_size_role != "")
	{
		it[StyleNames::TEXT_FONT_SIZE] = m_font_size_role;
	}
	else
	{
		font_size().serialize(StyleNames::TEXT_FONT_SIZE,it);
	}
	m_padding.serialize (StyleNames::TEXT_PADDING,it);
	berialdraw::serialize(StyleNames::TEXT_ALIGN,it, m_text_align);
	it[StyleNames::TEXT_COLOR  ] = (int)m_text_color;
}

/** Unserialize the content of widget from json */
void TextStyle::unserialize(JsonIterator & it)
{
	String previous_text = m_text;
	Size previous_font_size = font_size();
	Align align = m_text_align;
	berialdraw::unserialize(StyleNames::TEXT_ALIGN,it, align);
	m_text_align   = align;
	m_text_color   = it[StyleNames::TEXT_COLOR]   | m_text_color;
	m_font_familly = it[StyleNames::TEXT_FONT_FAMILY] | m_font_familly;
	m_text        = it[StyleNames::TEXT_CONTENT]        | m_text;
	if (it.exists(StyleNames::TEXT_FONT_SIZE))
	{
		JsonIterator font_size = it[StyleNames::TEXT_FONT_SIZE];
		if (font_size.type() == JsonType::STRING)
		{
			String role = font_size;
			Size resolved_size;
			if (UIManager::is_initialized() && UIManager::fonts()->font_size(role, resolved_size))
			{
				m_font_size_role = role;
				m_font_size_default = 0;
				m_font_size = resolved_size;
				m_font_size_resolved = 1;
			}
			else if (UIManager::is_initialized())
			{
				m_font_size_role = "";
				m_font_size_default = 1;
			}
			else
			{
				m_font_size_role = role;
				m_font_size_default = 0;
			}
		}
		else
		{
			m_font_size_role = "";
			m_font_size_default = 0;
			m_font_size.unserialize(StyleNames::TEXT_FONT_SIZE,it);
			m_font_size_resolved = 1;
		}
	}
	m_padding.unserialize (StyleNames::TEXT_PADDING,it);
	m_text_modified = 1;
	m_font_modified = 1;
	if (m_font_size != previous_font_size)
	{
		on_text_metrics_changed();
	}
	if (m_text != previous_text)
	{
		on_text_changed(previous_text);
	}
}

/** Copy operator */
TextStyle& TextStyle::operator=(const TextStyle& other)
{
	set(other);
	return *this;
}

/** Set properties with another */
void TextStyle::set(const TextStyle & other)
{
	if (this != &other)
	{
		String previous_text = m_text;
		m_padding     = other.m_padding;
		m_text_align   = other.m_text_align;
		m_text_color   = other.m_text_color;
		m_font_familly = other.m_font_familly;
		m_font_size_role = other.m_font_size_role;
		m_font_size    = other.m_font_size;
		m_font_size_default = other.m_font_size_default;
		m_font_size_resolved = 1;
		m_text        = other.m_text;
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		m_text_modified = 1;
		m_font_modified = 1;
		if (m_text != previous_text)
		{
			on_text_changed(previous_text);
		}
		on_text_metrics_changed();
	}
}

// Notify derived text widgets when their content changes.
void TextStyle::on_text_changed(const String & previous_text)
{
	(void)previous_text;
}

// Notify derived widgets when font metrics change
void TextStyle::on_text_metrics_changed()
{
}

Style * TextStyle::create()
{
	return new TextStyle;
}

/** Set the text color */
void TextStyle::text_color(uint32_t col)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_text_color = col;
}

/** Set the text color with alpha */
void TextStyle::text_color(uint32_t col, uint8_t alpha)
{
	UIManager::invalidator()->dirty(this, Invalidator::REDRAW);
	m_text_color = (col & 0xFFFFFF) | (((uint32_t)(alpha)) << 24);
}

/** Get the font familly selected */
const String & TextStyle::font_familly()
{
	return m_font_familly;
}

// Get the resolved font size
const Size & TextStyle::font_size() const
{
	update_font_size();
	return m_font_size;
}

/** Set the font familly */
void TextStyle::font_familly(const char * font_familly_)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_font_modified = 1;
	m_font_familly = font_familly_;
	on_text_metrics_changed();
}

/** Set the font size */
void TextStyle::font_size(const Size & font_size_)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_font_modified = 1;
	m_font_size_role = "";
	m_font_size_default = 0;
	m_font_size = font_size_;
	m_font_size_resolved = 1;
	on_text_metrics_changed();
}

// Set the font size using a named size
void TextStyle::font_size(const String & role)
{
	Fonts * fonts = UIManager::is_initialized() ? UIManager::fonts() : 0;
	Size resolved_size;
	if (fonts && fonts->font_size(role, resolved_size))
	{
		UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
		m_font_size_role = role;
		m_font_size_default = 0;
		m_font_size = resolved_size;
		m_font_size_resolved = 1;
		m_font_modified = 1;
		on_text_metrics_changed();
	}
}

/** Set the font size with width and height */
void TextStyle::font_size(Dim w, Dim h)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_font_modified = 1;
	m_font_size_role = "";
	m_font_size_default = 0;
	m_font_size_resolved = 1;
	if(h == 0)
	{
		m_font_size.set(w,w);
	}
	else
	{
		m_font_size.set(w,h);
	}
	on_text_metrics_changed();
}

/** Set the font size with a precision of 64th of a pixel */
void TextStyle::font_size_q6(Dim w, Dim h)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_font_modified = 1;
	m_font_size_role = "";
	m_font_size_default = 0;
	m_font_size.set_q6(w,h);
	m_font_size_resolved = 1;
	on_text_metrics_changed();
}

// Resolve the inherited or named font size from the global typography settings.
void TextStyle::update_font_size() const
{
	if (UIManager::is_initialized() && (m_font_size_default || m_font_size_role != ""))
	{
		Fonts * fonts = UIManager::fonts();
		String role = m_font_size_default ? fonts->default_size() : m_font_size_role;
		Size resolved_size;
		if (fonts->font_size(role, resolved_size))
		{
			bool changed = resolved_size != m_font_size;
			bool notify = changed && m_font_size_resolved;
			if (changed)
			{
				m_font_size = resolved_size;
				m_font_modified = 1;
			}
			m_font_size_resolved = 1;
			if (notify)
			{
				const_cast<TextStyle*>(this)->on_text_metrics_changed();
			}
		}
	}
}

/** Select font */
void TextStyle::select_font() const
{
	Fonts * fonts = UIManager::fonts();
	update_font_size();
	String selected_family = m_font_familly;
	if (selected_family == "")
	{
		selected_family = fonts->familly();
		if (m_default_family_used != selected_family)
		{
			m_default_family_used = selected_family;
			m_font_modified = 1;
		}
	}
	if(m_font.get())
	{
		if(m_font->pixel_size() != m_font_size)
		{
			m_font_modified = 1;
		}
	}
	else
	{
		m_font_modified = 1;
	}
	if(m_font_modified)
	{
		m_font = fonts->select(m_font_familly,m_font_size);
		m_font_modified = 0;
	}
}

/** Get the text value */
const String & TextStyle::text()
{
	return m_text;
}

/** Set text value with printf format */
void TextStyle::text(const char * text_, ...)
{
	String previous_text = m_text;
	va_list args;
	va_start(args, text_);
	m_text_modified = 1;
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_text.vprint(text_, args);
	va_end(args);
	if (m_text != previous_text)
	{
		on_text_changed(previous_text);
	}
}

/** Set text value with string */
void TextStyle::text(const String & str)
{
	String previous_text = m_text;
	m_text_modified = 1;
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_text = str;
	if (m_text != previous_text)
	{
		on_text_changed(previous_text);
	}
}

/** Set text value with unicode value */
void TextStyle::text(wchar_t value)
{
	String previous_text = m_text;
	m_text_modified = 1;
	m_text = value;
	if (m_text != previous_text)
	{
		on_text_changed(previous_text);
	}
}

/** Set the text align */
void TextStyle::text_align(Align v)
{
	UIManager::invalidator()->dirty(this, Invalidator::GEOMETRY);
	m_text_align = v;
}

