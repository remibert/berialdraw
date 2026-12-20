#pragma once
namespace berialdraw
{
	/** Result emitted when a FileDialog is accepted or cancelled. */
	class FileDialogEvent : public Event
	{
	public:
		/** Create a file dialog result event routed to the owner window.
		@param accepted True when the dialog accepted a selection.
		@param paths Selected file paths, or an empty list after cancellation.
		@param source Owner window that requested the dialog. */
		FileDialogEvent(bool accepted, const Vector<String>& paths, Widget* source);

		/** Return whether the dialog was accepted. */
		bool accepted() const { return m_accepted; }

		/** Return the selected file paths. */
		const Vector<String>& paths() const { return m_paths; }

		/** Return the owner window that requested this dialog. */
		Widget* widget() const override;

		/** Return the event type identifier. */
		static uint32_t type_id();

		/** Append a concise event representation. */
		void to_string(String& str) const override;

	/// @cond DOXYGEN_IGNORE
	private:
		Vector<String> m_paths;
		Widget* m_source = nullptr;
		bool m_accepted = false;
	/// @endcond
	};
}
