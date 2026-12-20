#pragma once
namespace berialdraw
{
	/** Result emitted when a DirectoryDialog is accepted or cancelled. */
	class DirectoryDialogEvent : public Event
	{
	public:
		/** Create a directory-dialog result event routed to the owner window.
		@param accepted True when the dialog accepted a directory.
		@param path Selected directory, or an empty string after cancellation.
		@param source Owner window that requested the dialog. */
		DirectoryDialogEvent(bool accepted, const String& path, Widget* source);

		/** Return whether the dialog was accepted. */
		bool accepted() const { return m_accepted; }

		/** Return the selected directory, or an empty string after cancellation. */
		const String& path() const { return m_path; }

		/** Return the owner window that requested this dialog. */
		Widget* widget() const override;

		/** Return the event type identifier. */
		static uint32_t type_id();

		/** Append a concise event representation. */
		void to_string(String& str) const override;

	/// @cond DOXYGEN_IGNORE
	private:
		String m_path;
		Widget* m_source = nullptr;
		bool m_accepted = false;
	/// @endcond
	};
}
