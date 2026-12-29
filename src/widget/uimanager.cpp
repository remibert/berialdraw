#include "berialdraw_imp.hpp"
#include <memory>
#include <utility>

using namespace berialdraw;

Device      * UIManager::m_device = 0;
std::unique_ptr<Renderer>    UIManager::m_renderer;
std::unique_ptr<Framebuf>    UIManager::m_framebuf;
Renderer*                    UIManager::m_context_renderer = nullptr;
Framebuf*                    UIManager::m_context_framebuf = nullptr;
Exporter    * UIManager::m_exporter = 0;
std::unique_ptr<Notifier>    UIManager::m_notifier;
std::unique_ptr<Invalidator> UIManager::m_invalidator;
std::unique_ptr<Styles>      UIManager::m_styles;
std::unique_ptr<Colors>      UIManager::m_colors;
std::unique_ptr<Fonts>       UIManager::m_fonts;
std::unique_ptr<Desktop>     UIManager::m_desktop;
std::unique_ptr<ScreenCrc>   UIManager::m_screen_crc;
std::unique_ptr<ArcCache>    UIManager::m_arc_cache;
std::unique_ptr<Settings>    UIManager::m_settings;
std::unique_ptr<Language>    UIManager::m_language;
std::unique_ptr<Clipboard>   UIManager::m_clipboard;
std::unique_ptr<ImageCache>  UIManager::m_image_cache;
std::unique_ptr<TimerManager> UIManager::m_timer_manager;
bool          UIManager::m_initialized= false;
bool          UIManager::m_is_shutting_down = false;

UIManager::RenderContextScope::RenderContextScope(Renderer& renderer, Framebuf& framebuf):
	m_previous_renderer(UIManager::m_context_renderer),
	m_previous_framebuf(UIManager::m_context_framebuf)
{
	UIManager::m_context_renderer = &renderer;
	UIManager::m_context_framebuf = &framebuf;
}

UIManager::RenderContextScope::~RenderContextScope()
{
	UIManager::m_context_renderer = m_previous_renderer;
	UIManager::m_context_framebuf = m_previous_framebuf;
}

inline Dim adapt_scale(uint32_t scale)
{
	if (scale == 0)
	{
		scale = 1<<6;
	}
	else if (scale <= 31)
	{
		scale = scale << 6;
	}
	return scale;
}

inline Dim adapt_size(Dim size, uint32_t scale)
{
	return ((size << 6) / scale);
}

void UIManager::init(Device * device, Dim width, Dim height, enum Framebuf::Type type, uint32_t scale, const berialdraw::String & root_dir, WindowMode window_mode, WindowState window_state, const berialdraw::String & typography_style)
{
	init_scaled(device, width, height, type, adapt_scale(scale), root_dir, window_mode, window_state, typography_style);
}

void UIManager::init_f(Device * device, Dim width, Dim height, enum Framebuf::Type type, float scale, const berialdraw::String & root_dir, WindowMode window_mode, WindowState window_state, const berialdraw::String & typography_style)
{
	Dim scale_q6 = 1 << 6;
	if (scale > 0.0f)
	{
		scale_q6 = float_to_q6<Dim>(scale);
		if (scale_q6 == 0)
		{
			scale_q6 = 1;
		}
	}
	init_scaled(device, width, height, type, scale_q6, root_dir, window_mode, window_state, typography_style);
}

void UIManager::init_scaled(Device * device, Dim width, Dim height, enum Framebuf::Type type, Dim scale, const berialdraw::String & root_dir, WindowMode window_mode, WindowState window_state, const berialdraw::String & typography_style)
{
	if(device && m_device == 0)
	{
		m_context_renderer = nullptr;
		m_context_framebuf = nullptr;
		m_settings     = std::make_unique<Settings>();
		String dir = File::resolve(root_dir);
		if (dir == "")
		{
			dir = ".";
		}
		(*m_settings)["ui"]["root-dir"]  = dir;
		(*m_settings)["ui"]["fonts"]     = "$(ui.root-dir)/fonts";
		(*m_settings)["ui"]["styles"]    = "$(ui.root-dir)/styles";
		(*m_settings)["ui"]["icons"]     = "$(ui.root-dir)/icons";
		(*m_settings)["ui"]["images"]    = "$(ui.root-dir)/images";
		(*m_settings)["ui"]["colors"]    = "$(ui.root-dir)/colors";
		(*m_settings)["ui"]["languages"] = "$(ui.root-dir)/languages";
		(*m_settings)["ui"]["tests"]     = "$(ui.root-dir)/../test/snapshot";
		(*m_settings)["ui"]["typography"] = "$(ui.fonts)/typography.json";
		m_language    = std::make_unique<Language>();
		m_notifier     = std::make_unique<Notifier>();
		m_invalidator  = std::make_unique<Invalidator>();
		m_styles       = std::make_unique<Styles>();
		m_colors       = std::make_unique<Colors>();
		m_fonts        = std::make_unique<Fonts>();
		m_fonts->load_typography("$(ui.typography)", typography_style);
		m_desktop      = std::make_unique<Desktop>();
		m_screen_crc   = std::make_unique<ScreenCrc>();
		m_device       = device;
		m_clipboard    = std::make_unique<Clipboard>();
		m_device->window_mode(window_mode);
		m_device->size(width, height);
		m_framebuf     = std::unique_ptr<Framebuf>(Framebuf::create(width, height, type));
		m_renderer     = std::make_unique<Renderer>(adapt_size(width,scale), adapt_size(height,scale), scale);
		m_arc_cache    = std::make_unique<ArcCache>();
		m_image_cache  = std::make_unique<ImageCache>();
		m_timer_manager.reset(TimerManager::create(device));
		m_initialized = true;
		m_device->window_state(window_state);
	}
	else
	{
		bd_printf_release("UIManager::init failed");
	}
}

void UIManager::resize(Dim width, Dim height)
{
	if (m_initialized && width > 0 && height > 0 && m_framebuf && m_renderer &&
		(m_framebuf->width() != width || m_framebuf->height() != height))
	{
		Dim scale = m_renderer->scale_q6();
		std::unique_ptr<Framebuf> framebuf(Framebuf::create(width, height, Framebuf::ARGB8888));
		std::unique_ptr<Renderer> renderer(new Renderer(adapt_size(width, scale), adapt_size(height, scale), scale));
		if (framebuf)
		{
			m_framebuf = std::move(framebuf);
			m_renderer = std::move(renderer);
			if (m_exporter)
			{
				m_exporter->size(m_renderer->size());
			}
			m_desktop->screen_size_changed();
		}
	}
}

void UIManager::deinit()
{
	m_is_shutting_down = true;
	m_context_renderer = nullptr;
	m_context_framebuf = nullptr;
	m_desktop.reset();
	delete m_device;
	m_renderer.reset();
	m_framebuf.reset();
	delete m_exporter;
	m_notifier.reset();
	m_invalidator.reset();
	m_styles.reset();
	m_colors.reset();
	m_fonts.reset();
	m_screen_crc.reset();
	m_arc_cache.reset();
	m_clipboard.reset();
	m_image_cache.reset();
	m_timer_manager.reset();
	m_language.reset();
	m_settings.reset();

	m_initialized = false;
	m_is_shutting_down = false;
	m_device      = 0;
	m_exporter    = 0;
}

/** Indicates if the uimanager is initialized or not */
bool UIManager::is_initialized()
{
	return m_initialized;
}

/** Return the svg content */
Exporter * UIManager::exporter()
{
	return m_exporter;
}

// Start the export to svg
void UIManager::exporter(Exporter * export_)
{
	if (m_exporter)
	{
		m_exporter->close(framebuf()->crc32());
		delete m_exporter;
	}

	m_exporter = export_;
	if(export_)
	{
		export_->size(UIManager::renderer()->size());
	}
}

/** Return the pointer on internal framebuf */
Framebuf * UIManager::framebuf()
{
	Framebuf* result = m_context_framebuf != nullptr ? m_context_framebuf : m_framebuf.get();
	if (result == nullptr) bd_printf_release("UIManager::framebuf no existing");
	return result;
}

/** Return the notifier */
Notifier * UIManager::notifier()
{
	if (m_notifier == 0) bd_printf_release("UIManager::notifier no existing");
	return m_notifier.get();
}

/** Return the renderer */
Renderer * UIManager::renderer()
{
	Renderer* result = m_context_renderer != nullptr ? m_context_renderer : m_renderer.get();
	if (result == nullptr) bd_printf_release("UIManager::renderer no existing");
	return result;
}

/** Return the screen device */
Device * UIManager::device()
{
	if (m_device == 0) bd_printf_release("UIManager::device no existing");
	return m_device;
}

/** Return the window title */
const String & UIManager::title()
{
	return m_device ? m_device->title() : String::empty;
}

/** Change the window title */
void UIManager::title(const String & t)
{
	if (m_device)
	{
		m_device->title(t);
	}
}

/** Return the fonts manager */
Fonts * UIManager::fonts()
{
	if (m_fonts == 0) bd_printf_release("UIManager::fonts no existing");
	return m_fonts.get();
}

/** Return the dirty manager */
Invalidator * UIManager::invalidator()
{
	if (m_invalidator == 0) bd_printf_release("UIManager::invalidator no existing");
	return m_invalidator.get();
}

/** Return the styles manager */
Styles * UIManager::styles()
{
	if (m_styles == 0) bd_printf_release("UIManager::styles no existing");
	return m_styles.get();
}

/** Return the colors manager */
Colors * UIManager::colors()
{
	if (m_colors == 0) bd_printf_release("UIManager::colors no existing");
	return m_colors.get();
}

/** Return the desktop */
Desktop * UIManager::desktop()
{
	if (m_desktop == 0) bd_printf_release("UIManager::desktop no existing");
	return m_desktop.get();
}

/** Return the screen crc */
ScreenCrc * UIManager::screen_crc()
{
	if (m_screen_crc == 0) bd_printf_release("UIManager::screen_crc no existing");
	return m_screen_crc.get();
}

/** Return the arc cache handle */
ArcCache * UIManager::arc_cache()
{
	if (m_arc_cache == 0) bd_printf_release("UIManager::arc_cache no existing");
	return m_arc_cache.get();
}

/** Return the image cache */
ImageCache * UIManager::image_cache()
{
	if (m_image_cache == 0) bd_printf_release("UIManager::image_cache no existing");
	return m_image_cache.get();
}

/** Return the settings manager */
Settings * UIManager::settings()
{
	if (m_settings == 0) bd_printf_release("UIManager::settings no existing");
	return m_settings.get();
}

/** Return the language manager */
Language * UIManager::language()
{
	if (m_language == 0) bd_printf_release("UIManager::language no existing");
	return m_language.get();
}

/** Return the clipboard manager */
Clipboard * UIManager::clipboard()
{
	if (m_clipboard == 0) bd_printf_release("UIManager::clipboard no existing");
	return m_clipboard.get();
}

/** Return the timer manager */
TimerManager * UIManager::timer_manager()
{
	if (m_timer_manager == 0) bd_printf_release("UIManager::timer_manager no existing");
	return m_timer_manager.get();
}

/** Indicates if the uimanager is shutting down or not */
bool UIManager::is_shutting_down()
{
	return m_is_shutting_down;
}
