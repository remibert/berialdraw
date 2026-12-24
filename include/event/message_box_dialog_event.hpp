#pragma once
namespace berialdraw
{
	enum class MessageBoxResult : uint8_t
	{
		ACCEPTED,
		CANCELLED,
		RETRY,
		OTHER
	};

	/** Result emitted by a MessageBoxDialog action. */
	class MessageBoxDialogEvent : public Event
	{
	public:
		/** Create a message-box result event routed to the requesting window. */
		MessageBoxDialogEvent(MessageBoxResult result, Widget* source);

		/** Return the selected response. */
		MessageBoxResult result() const { return m_result; }

		/** Return the owner window that requested the dialog. */
		Widget* widget() const override;

		/** Return the event type identifier. */
		static uint32_t type_id();

		/** Append a concise event representation. */
		void to_string(String& str) const override;

	/// @cond DOXYGEN_IGNORE
	private:
		Widget* m_source = nullptr;
		MessageBoxResult m_result = MessageBoxResult::CANCELLED;
	/// @endcond
	};
}