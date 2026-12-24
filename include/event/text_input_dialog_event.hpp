#pragma once
namespace berialdraw
{
	/** Result emitted when a TextInputDialog is accepted or cancelled. */
	class TextInputDialogEvent : public Event
	{
	public:
		/** Create a text-input result event routed to the requesting window. */
		TextInputDialogEvent(bool accepted, const String& text, Widget* source);

		/** Return whether the input was accepted. */
		bool accepted() const { return m_accepted; }

		/** Return the entered text. */
		const String& text() const { return m_text; }

		/** Return the owner window that requested the dialog. */
		Widget* widget() const override;

		/** Return the event type identifier. */
		static uint32_t type_id();

		/** Append a concise event representation. */
		void to_string(String& str) const override;

	/// @cond DOXYGEN_IGNORE
	private:
		Widget* m_source = nullptr;
		String m_text;
		bool m_accepted = false;
	/// @endcond
	};
}