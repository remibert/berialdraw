#pragma once
namespace berialdraw
{
	/** The Button class represents a UI element that users can click to trigger actions. 
	Buttons can display text, and support customizable styles and event callbacks. */
	class Button: public Widget, public TextStyle, public BorderStyle
	{
	/** @image html sample_buton_1.svg "example" width=200px height=200px
	@example sample_button.cpp
	@verbinclude resources/styles/pearl/button.json */
	public:
		/** Create widget */
		Button(Widget * parent);

		/** Create a button using a dedicated style class name. */
		Button(const char * classname, Widget * parent);

		/** Destroy widget */
		virtual ~Button(); 

		/** Serialize the content of widget into json */
		virtual void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		virtual void unserialize(JsonIterator & it) override;

		/** Get the style cascade mode for this widget */
		virtual StyleCascadeMode style_cascade_mode() const override;

		/** Copy all styles of the button */
		void copy(const Button & button);

		/** Copy all styles of the button */
		void copy(const Button * button);

/// @cond DOXYGEN_IGNORE
#if defined(_DEBUG) 
	public:

		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
		static void test5();
		static void test6();
		static void test7();
		static void test8();
		static void test9();
		static void test10();
		static void test11();
		static void test12();
		static void test13();
		static void test14();
		static void test15();
		static void test16();
		static void test17();
		static void test18();
		static void test19();
		static void test20();
		static void test21();
		static void test22();
#endif
	protected:
		/** Create a button-derived widget and register its full object size. */
		Button(const char * classname, Widget * parent, size_t object_size);

		/** Remove operator = */
		Button& operator=(const Button& other) = delete;

		/** Paint on screen memory the content of this widget */
		virtual void paint(const Region & parent_region) override;

		/** Place all widget in area */
		virtual void place(const Area & area, bool in_layout) override;

		/** Return the size of content without marges */
		virtual Size content_size() override;

		/** Get the widget hovered */
		virtual Widget * hovered(const Region & parent_region, const Point & position) override;

		/** Call back on key */
		void on_key(Widget * widget, const KeyEvent & evt);

		Area m_text_foreclip;
		TextBox m_text_box;
/// @endcond 
	};
}
