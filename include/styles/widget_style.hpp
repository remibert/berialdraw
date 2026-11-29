#pragma once

namespace berialdraw
{
	/** The WidgetStyle class serves as a base for all widget-specific style definitions. */
	class WidgetStyle : public Style
	{
	public:
		/** Constructor */
		WidgetStyle();

		/** Serialize the content of widget into json */
		void serialize(JsonIterator & it) override;

		/** Unserialize the content of widget from json */
		void unserialize(JsonIterator & it) override;

		/** Copy operator */
		WidgetStyle& operator=(const WidgetStyle& other);

		/** Set properties with another */
		void set(const WidgetStyle & other);

		/** Create new widget style */
		static Style * create();

		/** Get the property name for this style */
		const char* property_name() const override { return "widget"; }


		/** Get the row in the grid */
		inline Dim row() const
		{
			return m_row;
		}

		/** Get the column in the grid */
		inline Dim column() const
		{
			return m_column;
		}

		/** Set the row in the grid */
		void row(Dim r);

		/** Set the column in the grid */
		void column(Dim c);

		/** Set the cell in the grid */
		void cell(Dim r, Dim c);


		/** Get the cell size policy */
		inline SizePolicy size_policy() const
		{
			return (SizePolicy)m_size_policy;
		}

		/** Set the cell size policy */
		void size_policy(SizePolicy v);


		/** Get the minsize */
		inline const Size & min_size() const
		{
			return m_min_size;
		}
		
		/** Set the minsize */
		void min_size(const Size & s);

		/** Set the minsize with width and height in pixels */
		void min_size(Dim w, Dim h=0);

		/** Set the minsize with a precision of 64th of a pixel */
		void min_size_q6(Dim w, Dim h=0);
		void min_size_f(float w, float h=0.0f)
		{
			min_size_q6(float_to_q6<Dim>(w), float_to_q6<Dim>(h));
		}


		/** Get the max size */
		inline const Size & max_size() const
		{
			return m_max_size;
		}
		
		/** Set the max size */
		void max_size(const Size & s);

		/** Set the max size with width and height in pixels */
		void max_size(Dim w, Dim h=0);

		/** Set the max size with a precision of 64th of a pixel */
		void max_size_q6(Dim w, Dim h=0);
		void max_size_f(float w, float h=0.0f)
		{
			max_size_q6(float_to_q6<Dim>(w), float_to_q6<Dim>(h));
		}


		/** Get the id */
		Dim id() const { return (Dim)m_id; }

		/** Set the id */
		void id(Dim v);


		/** Get the extend */
		Extend extend() const { return (Extend)m_extend; }

		/** Set the extend */
		void extend(Extend v);


		/** Get the pressed */
		bool pressed() const { return m_pressed; }

		/** Set the pressed */
		void pressed(bool v);


		/** Get the pressable */
		bool pressable() const { return m_pressable; }

		/** Set the pressable */
		void pressable(bool v);


		/** Get the checked */
		bool checked() const { return m_checked; }

		/** Set the checked */
		void checked(bool v);


		/** Get the focusable */
		bool focusable() const { return m_focusable; }

		/** Set the focusable */
		void focusable(bool v);


		/** Get the selectable (used for the SelectEvent) */
		bool selectable() const { return m_selectable; }

		/** Set the selectable (used for the SelectEvent) */
		void selectable(bool v);


		/** Get the focused */
		bool focused() const { return m_focused; }

		/** Set the focused */
		void focused(bool v);


		/** Get the selected */
		bool selected() const { return m_selected; }

		/** Set the selected */
		void selected(bool v);


		/** Get the enabled state */
		bool enabled() const { return m_enabled; }

		/** Set the enabled state (disabled widgets are grayed and not interactive) */
		void enabled(bool v);


		/** Get the style string (empty string if not set) */
		const String & style() const;

		/** Set the style string (creates String instance if needed) */
		void style(const String & s);


		/** Get the inherited focus color from focusable parent */
		bool inherited_focus_color() const { return m_inherited_focus_color; }

		/** Set the inherited focus color from focusable parent */
		void inherited_focus_color(bool v);



#ifdef _DEBUG
		static void test();
		static void test1();
		static void test2();
		static void test3();
		static void test4();
#endif


#define UNDEFINED_CELL  0x7FFFFFFF
#define EVEN_CELL       0x7FFFFFFE // Paire
#define ODD_CELL        0x7FFFFFFD // Impaire
#define UNDEFINED_ID    0xFFFFFFFF
#define UNDEFINED_INDEX 0x7FFFFFFF
	protected:
/// @cond DOXYGEN_IGNORE
		Size m_min_size = {0,0};
		Size m_max_size = {Size::MAX_SIZE,Size::MAX_SIZE};

		Dim m_row    = UNDEFINED_CELL;
		Dim m_column = UNDEFINED_CELL;
		Dim m_id     = UNDEFINED_ID;

		unsigned int m_pressable : 1;
		unsigned int m_pressed   :1;

		unsigned int m_checked   :1;

		unsigned int m_parent_focusable :1;
		unsigned int m_focusable : 1;
		unsigned int m_focused   :1;

		unsigned int m_selectable:1;
		unsigned int m_selected  :1;

		unsigned int m_enabled   :1;

		unsigned int m_edited    :1;
		unsigned int m_refocus   :1;

		unsigned int m_size_policy:3;
		unsigned int m_extend     :2;

		unsigned int m_flow_place :1;
		unsigned int m_flow_in_children:1;
		unsigned int m_flow       :1;

		unsigned int m_inherited_focus_color  :1;
		std::unique_ptr<String> m_style;
/// @endcond 
	};
}
