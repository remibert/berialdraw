#pragma once
#include "widget/window.hpp"
namespace berialdraw
{
	/** Shared ownership, visibility and modality for top-level overlays. */
	class OverlayBase : public Window
	{
	public:
		/** Destroy the overlay. */
		virtual ~OverlayBase();

		/** Show the overlay above its owner.
		@return True when the overlay has an owner. */
		virtual bool show();

		/** Hide the overlay and restore its owner to the front. */
		virtual void close();

		/** Enable or disable modal input blocking outside the overlay. */
		virtual void modal(bool enabled);
		bool modal() const { return m_modal; }

		/** Request full-screen placement from the concrete overlay. */
		virtual void full_screen(bool enabled);
		bool full_screen() const { return m_full_screen; }

		/** Exclude transient overlays from persistent UI serialization. */
		bool is_transient() const override { return true; }

	/// @cond DOXYGEN_IGNORE
	protected:
		/** Create an overlay owned by a window. */
		explicit OverlayBase(Window* owner);

		/** Capture pointer input outside a visible modal overlay. */
		Widget* hovered(const Region& parent_region, const Point& position) override;

		Window* m_owner = nullptr;
		bool m_modal = true;
		bool m_full_screen = false;
		bool m_visible = false;
	/// @endcond
	};
}