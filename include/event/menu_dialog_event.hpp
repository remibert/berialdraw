#pragma once
namespace berialdraw
{
	enum class MenuDialogResult : uint8_t
	{
		SELECTED,
		CANCELLED
	};

	/** Result emitted when a menu choice is selected or the menu is cancelled. */
	class MenuDialogEvent : public Event
	{
	public:
		/** Create a menu result event routed to the requesting window. */
		MenuDialogEvent(MenuDialogResult result, uint32_t choice_id, const Point& position, Widget* owner);

		/** Return whether a choice was selected or the menu was cancelled. */
		MenuDialogResult result() const { return m_result; }

		/** Return the stable application-defined choice ID. Only valid for SELECTED. */
		uint32_t choice_id() const { return m_choice_id; }
		const Point& position() const { return m_position; }

		/** Return the window that requested the menu. */
		Widget* widget() const override;

		/** Return the event type identifier. */
		static uint32_t type_id();

		/** Append a concise event representation. */
		void to_string(String& str) const override;

	/// @cond DOXYGEN_IGNORE
	private:
		Widget* m_owner = nullptr;
		MenuDialogResult m_result = MenuDialogResult::CANCELLED;
		uint32_t m_choice_id = 0;
		Point m_position;
	/// @endcond
	};
}