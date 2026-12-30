#pragma once
#include "dialog/overlay_base.hpp"
#include "event/touch_event.hpp"
namespace berialdraw
{
	class Button;
	class ClickEvent;
	class Column;
	class KeyEvent;
	class Label;
	class Pane;
	class Picture;
	class Row;

	/** Shared title, content and footer shell for top-level dialogs. */
	class DialogBase : public OverlayBase
	{
	public:
		/** Destroy the dialog. */
		virtual ~DialogBase();

		/** Open the dialog.
		@return True when the dialog has an owner and its shared style is available. */
		bool show() override;

		/** Hide the dialog without publishing an application-specific result. */
		void close() override;

		/** Accept and close the dialog. Derived dialogs may publish their own result first. */
		virtual void accept();

		/** Cancel and close the dialog. Derived dialogs may publish their own result first. */
		virtual void cancel();

		/** Handle a retry action without closing the dialog. */
		virtual void retry();

		/** Handle the optional secondary action. */
		virtual void other();

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
		static void test3();
#endif

		/** Return whether the most recent terminal action accepted the dialog. */
		bool accepted() const { return m_accepted; }

		/** Set or return the dialog title. */
		void title(const String& text);
		const String& title() const;

		/** Show or hide the shared title bar. */
		void title_visible(bool visible);
		bool title_visible() const;

		/** Enable or disable modal input blocking outside the dialog panel. */
		void modal(bool enabled) override;
		bool modal() const { return OverlayBase::modal(); }

		/** Use the full screen for the dialog panel instead of centering its styled size. */
		void full_screen(bool enabled) override;
		bool full_screen() const { return OverlayBase::full_screen(); }

		/** Enable or disable the window shadow. */
		void shadow(bool enabled);
		bool shadow() const { return m_shadow_enabled; }

		/** Explicitly set or return a panel size override. By default, the panel fits its content. */
		void panel_size(const Size& size);
		const Size& panel_size() const { return m_panel_size; }

		/** Set or return the maximum resizable panel size before screen constraints. */
		void panel_max_size(const Size& size);
		const Size& panel_max_size() const { return m_panel_max_size; }

		/** Enable or disable dragging the dialog by its title bar. */
		void movable(bool enabled);
		bool movable() const { return m_movable; }

		/** Enable or disable resizing the dialog from its lower-right corner. */
		void resizable(bool enabled);
		bool resizable() const { return m_resizable; }

		/** Set the labels on the shared footer actions. */
		void cancel_text(const String& text);
		void accept_text(const String& text);
		void retry_text(const String& text);
		void other_text(const String& text);

		/** Show or hide the optional Retry footer action. */
		void retry_visible(bool visible);
		bool retry_visible() const;
		void other_visible(bool visible);
		bool other_visible() const;

		/** Serialize the transient-window representation. */
		void serialize(JsonIterator& it) override;
		void unserialize(JsonIterator& it) override;

	/// @cond DOXYGEN_IGNORE
	protected:
		/** Load the common shell and the concrete dialog's dialog_content layout. */
		DialogBase(Window* owner, const char* style_name, const char* title_id);

		/** Place the dialog panel and its resize handle. */
		void place() override;
		/** React to a changed panel size after the layout has been updated. */
		virtual void on_panel_size_changed();
		/** Prioritize the resize handle over the full-panel content hit area. */
		Widget* hovered(const Region& parent_region, const Point& position) override;
		/** Return whether all shared shell controls were created. */
		bool common_shell_ready() const;

		/** Translate a message using the active UI language. */
		String translate(const char* message_id) const;

		Pane* m_panel = nullptr;
		Pane* m_title_bar = nullptr;
		Label* m_title = nullptr;
		Column* m_content = nullptr;
		Row* m_footer = nullptr;
		Button* m_cancel_button = nullptr;
		Button* m_accept_button = nullptr;
		Button* m_retry_button = nullptr;
		Button* m_other_button = nullptr;
		Picture* m_resize_handle = nullptr;
		String m_retry_label;
		String m_other_label;
		static constexpr Dim PANEL_ID = 7001;
		static constexpr Dim TITLE_BAR_ID = 7003;
		static constexpr Dim TITLE_ID = 7004;
		static constexpr Dim CONTENT_ID = 7006;
		static constexpr Dim FOOTER_ID = 7019;
		static constexpr Dim CANCEL_BUTTON_ID = 7020;
		static constexpr Dim ACCEPT_BUTTON_ID = 7021;
		static constexpr Dim RETRY_BUTTON_ID = 7026;
		static constexpr Dim OTHER_BUTTON_ID = 7027;
		static constexpr Dim RESIZE_HANDLE_ID = 7028;
		Size m_panel_size;
		Size m_panel_max_size = Size(720, 600);
		Size m_last_placed_panel_size;
		Point m_panel_position;
		Point m_interaction_start;
		Point m_interaction_start_position;
		Size m_interaction_start_size;
		Widget* m_interaction_widget = nullptr;
		enum class Interaction : uint8_t { NONE, MOVE, RESIZE };
		Interaction m_interaction = Interaction::NONE;
		bool m_panel_size_explicit = false;
		bool m_panel_position_user_set = false;
		bool m_movable = true;
		bool m_resizable = true;
		uint32_t m_enabled_shadow_color = 0;
		uint32_t m_enabled_shadow_thickness = 0;
		bool m_shadow_enabled = true;
		bool m_accepted = false;

		void on_key(Widget* widget, const KeyEvent& event);
		void on_cancel_click(Widget* widget, const ClickEvent& event);
		void on_accept_click(Widget* widget, const ClickEvent& event);
		void on_retry_click(Widget* widget, const ClickEvent& event);
		void on_other_click(Widget* widget, const ClickEvent& event);
		void on_dialog_touch(Widget* widget, const TouchEvent& event);
	/// @endcond
	};
}