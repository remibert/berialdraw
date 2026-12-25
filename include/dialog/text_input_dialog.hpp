#pragma once
#include "dialog/dialog_base.hpp"
namespace berialdraw
{
	class Edit;
	class Label;

	/** A reusable text-entry dialog with shared OK and Cancel actions. */
	class TextInputDialog : public DialogBase
	{
	public:
		/** Create a text-input dialog owned by a window. The owner receives the result event. */
		TextInputDialog(Window* owner);

		/** Open the dialog and focus its input field. */
		bool show() override;

		/** Set or return the prompt shown above the input field. */
		void prompt(const String& text);
		const String& prompt() const;

		/** Set or return the input text. */
		void text(const String& text);
		const String& text() const;

		/** Set the maximum number of accepted characters. */
		void max_length(uint32_t length);

		/** Accept the entered text and publish it to the owner. */
		void accept() override;

		/** Cancel the input and publish an empty result. */
		void cancel() override;

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		/** Run TextInputDialog unit tests. */
		static void test();
		static void test1();
		static void test2();
		static void test3();
#endif

	private:
		Label* m_prompt = nullptr;
		Edit* m_edit = nullptr;

		void publish_result(bool accepted);
		void on_input_key(Widget* widget, const KeyEvent& event);

		static constexpr Dim PROMPT_ID = 7110;
		static constexpr Dim INPUT_ID = 7111;
	/// @endcond
	};
}