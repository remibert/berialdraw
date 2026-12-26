#pragma once
#include "dialog/menu_dialog_base.hpp"
namespace berialdraw
{
	class ClickEvent;
	class Icon;
	class List;
	class ListItem;
	class Row;
	class ScrollView;

	/** Available visual presentations for a MenuDialog. */
	enum class MenuPresentation : uint8_t
	{
		LIST,
		ICON_GRID
	};

	/** Full-screen menu with stable choice IDs and list or icon-grid presentation. */
	class MenuDialog : public MenuDialogBase
	{
	public:
		using Widget::bind;

		/** Create a menu owned by a window. The owner receives MenuDialogEvent results. */
		explicit MenuDialog(Window* owner, MenuPresentation presentation = MenuPresentation::LIST);

		/** Destroy the menu and its choices. */
		virtual ~MenuDialog();

		/** Open the menu and focus its first choice. */
		bool show() override;

		/** Add a choice with a stable application-defined ID.
		@param background_color ARGB background for the icon tile, or transparent to use the theme default.
		@return The choice widget, or nullptr if the ID is already in use. */
		Widget* add_choice(uint32_t id, const String& text, const String& icon_filename = String(),
			uint32_t background_color = Color::TRANSPARENT);

		/** Add a choice and bind its click callback before publishing the result event. */
		template<class CLASS> Widget* bind(uint32_t id, const String& text, const String& icon_filename,
			uint32_t background_color, CLASS* object, void (CLASS::*method)(Widget*, const ClickEvent&))
		{
			Widget* result = nullptr;
			if (object && method)
			{
				result = create_choice(id, text, icon_filename, background_color, false);
				if (result)
				{
					result->bind(object, method);
					result->bind(this, &MenuDialog::on_choice_click);
				}
			}
			return result;
		}

		template<class CLASS> Widget* bind(uint32_t id, const String& text, const String& icon_filename,
			CLASS* object, void (CLASS::*method)(Widget*, const ClickEvent&))
		{
			return bind(id, text, icon_filename, Color::TRANSPARENT, object, method);
		}

		template<class CLASS> Widget* bind(uint32_t id, const String& text, CLASS* object,
			void (CLASS::*method)(Widget*, const ClickEvent&))
		{
			return bind(id, text, String(), Color::TRANSPARENT, object, method);
		}

		/** Add a choice and bind its click callback before publishing the result event. */
		Widget* bind(uint32_t id, const String& text, const String& icon_filename,
			uint32_t background_color, void (*function)(Widget*, const ClickEvent&))
		{
			Widget* result = nullptr;
			if (function)
			{
				result = create_choice(id, text, icon_filename, background_color, false);
				if (result)
				{
					result->bind(function);
					result->bind(this, &MenuDialog::on_choice_click);
				}
			}
			return result;
		}

		Widget* bind(uint32_t id, const String& text, const String& icon_filename,
			void (*function)(Widget*, const ClickEvent&))
		{
			return bind(id, text, icon_filename, Color::TRANSPARENT, function);
		}

		Widget* bind(uint32_t id, const String& text, void (*function)(Widget*, const ClickEvent&))
		{
			return bind(id, text, String(), Color::TRANSPARENT, function);
		}

		/** Remove all choices while retaining the menu shell. */
		void clear_choices();

		/** Return the number of choices in the menu. */
		uint32_t choice_count() const { return m_choices.size(); }

		/** Return the widget associated with a stable choice ID, or nullptr. */
		Widget* choice_widget(uint32_t id) const;
		MenuPresentation presentation() const { return m_presentation; }

		/** Return to the previous menu page, or publish cancellation at the root. */
		void navigate_back() override;

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
#endif

	private:
		struct Choice
		{
			uint32_t id = 0;
			Widget* widget = nullptr;
		};

		Widget* create_choice(uint32_t id, const String& text, const String& icon_filename,
			uint32_t background_color, bool bind_selection);
		void on_choice_click(Widget* widget, const ClickEvent& event);
		void publish_result(MenuDialogResult result, uint32_t choice_id, const Point& position = Point());

		MenuPresentation m_presentation = MenuPresentation::LIST;
		List* m_list = nullptr;
		ScrollView* m_grid_scroll = nullptr;
		Row* m_grid = nullptr;
		Vector<Choice> m_choices;
		static constexpr uint32_t NO_CHOICE_ID = 0xFFFFFFFFu;
	/// @endcond
	};
}