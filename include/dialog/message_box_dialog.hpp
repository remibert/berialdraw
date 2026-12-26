#pragma once
#include "dialog/dialog_base.hpp"
namespace berialdraw
{
	class Label;
	class Font;

	/** A message dialog with configurable text and standard response actions. */
	class MessageBoxDialog : public DialogBase
	{
	public:
		/** Create a message box owned by a window. The owner receives the response event. */
		MessageBoxDialog(Window* owner);

		/** Set or return the main message. */
		void message(const String& text);
		const String& message() const;

		/** Set or return the optional secondary explanation. */
		void details(const String& text);
		const String& details() const;

		/** Open the message box and wrap its text to the available display width. */
		bool show() override;

		/** Accept the message box and publish an accepted response. */
		void accept() override;

		/** Cancel the message box and publish a cancelled response. */
		void cancel() override;

		/** Publish a retry response and keep the message box open. */
		void retry() override;

		/** Publish an optional secondary response and close the message box. */
		void other() override;

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		/** Run MessageBoxDialog unit tests. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
#endif

	private:
		Label* m_message = nullptr;
		Label* m_details = nullptr;
		String m_message_text;
		String m_details_text;

		void publish_result(MessageBoxResult result);
		void update_wrapped_text();
		static void set_wrapped_text(Label* label, const String& text, Dim width, Font* font);

		static constexpr Dim MESSAGE_ID = 7101;
		static constexpr Dim DETAILS_ID = 7102;
	/// @endcond
	};
}