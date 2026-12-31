#pragma once
#include "widget/edit.hpp"
#include "styles/color.hpp"
namespace berialdraw
{
	class Button;
	class ColorSelector;
	class Pane;
	class Popup;
	class ColorEvent;
	class ClickEvent;
	class KeyEvent;

	/** Editable hex color field with a separate button that opens ColorSelector. */
	class ColorPicker : public Edit
	{
	public:
		explicit ColorPicker(Widget* parent);
		~ColorPicker() override;
		/** Return the selected 0xAARRGGBB color. */
		uint32_t color() const;
		/** Set a selected 0xAARRGGBB color. */
		void color(uint32_t value);
		bool open();
		void close();
		bool is_open() const;
		void serialize(JsonIterator& it) override;
		void unserialize(JsonIterator& it) override;

#ifdef _DEBUG
		static void test();
		static void test1();
#endif

	private:
		bool ensure_popup();
		void update_display();
		void on_button_click(Widget* widget, const ClickEvent& event);
		void on_key(Widget* widget, const KeyEvent& event);
		void on_selector_changed(Widget* widget, const ColorEvent& event);
		void on_text_changed(const String& previous_text) override;
		Size content_size() override;
		void place(const Area& area, bool in_layout) override;
		Widget* hovered(const Region& parent_region, const Point& position) override;

		uint32_t m_color = Color::WHITE;
		Pane* m_preview = nullptr;
		Button* m_button = nullptr;
		Popup* m_popup = nullptr;
		ColorSelector* m_selector = nullptr;

		static constexpr Dim BUTTON_ID = 1;
		static constexpr Dim PREVIEW_ID = 2;
		static constexpr Dim SELECTOR_ID = 2;
		static constexpr Dim BUTTON_WIDTH = 28;
		static constexpr Dim PREVIEW_SIZE = 16;
		static constexpr Dim PREVIEW_GAP = 4;
	};
}