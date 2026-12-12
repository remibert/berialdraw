#pragma once
namespace berialdraw
{
	/** Base class for scrollable content (ScrollView and TableView).
	Provides common scrolling behavior and rendering for widgets that need to scroll their content. */
	class ScrollableContent : public Widget, public ScrollViewStyle, public ScrollbarStyle, public BorderStyle
	{
	public:
		/** Get scroll size */
		const Size & scroll_size() const;

		/** Set scroll size */
		void scroll_size(const Size & size);

		/** Set the scroll size with width and height in pixels */
		void scroll_size(Dim w, Dim h);

		/** Get scroll position */
		const Point & scroll_position() const;

		/** Check whether a vertical wheel step can move the content in the specified direction */
		bool can_scroll_vertically(Coord direction) const;

		/** Set scroll position.
		@param position : A negative move on the X axis moves the content to the right.
			A positive move on the X axis moves the content to the left.
			A negative move on the Y axis moves the content down.
			A positive move on the Y axis moves the content up. */
		void scroll_position(const Point & position);

		/** Set the scroll position with x and y in pixels */
		void scroll_position(Coord x, Coord y);

		/** Return the size of content without marges */
		virtual Size content_size() override;

		/** Get the style cascade mode for this widget */
		virtual StyleCascadeMode style_cascade_mode() const override;

		/** Move the scroll view to see the widget with the focus */
		void scroll_focus(Widget * widget);

		/** Compute the scroll area */
		void scroll_area(Area & area);

		/** Copy all styles of the scrollable content */
		void copy(const ScrollableContent& scroll_content);

		/** Copy all styles of the scrollable content */
		void copy(const ScrollableContent* scroll_content);

		/** Serialize the content of widget into json */
		void serialize(JsonIterator& it) override;

		/** Unserialize the content of widget from json */
		void unserialize(JsonIterator& it) override;

/// @cond DOXYGEN_IGNORE
	protected:
		/** Constructor for subclasses */
		ScrollableContent(const char * classname, Widget * parent, size_t size_of_widget);

		/** Destructor */
		virtual ~ScrollableContent();

		/** Remove operator = */
		ScrollableContent& operator=(const ScrollableContent& other) = delete;
		
		/** Call back on scroll */
		void on_scroll(Widget * widget, const ScrollEvent & evt);

		/** Place all widget in area */
		virtual void place(const Area& area, bool in_layout) override;

		/** Place children in the scrollable content area. */
		virtual void place_scroll_children(const Area& area);

		/** Paint children in the scrollable content area. */
		virtual void paint_scroll_children(const Region& region);

		/** Return a fixed top inset that is excluded from the scrolling viewport. */
		virtual Dim scroll_viewport_inset_top_q6() const { return 0; }

		/** Compute the scroll area */
		virtual void space_occupied(Point & min_position, Point & max_position) override;

		/** Paint on screen memory the content of this widget */
		virtual void paint(const Region & parent_region) override;

		/** Paint optional subclass content backgrounds before child widgets. */
		virtual void paint_content_overlay(const Region& region) { (void)region; }
		/** Paint the scrollbar indicator */
		void paint_scrollbar();

		// Paint scrollbar thumb with given orientation and layout
		void paint_scrollbar_thumb_internal(bool is_vertical, const Size& content_size, const Area& viewport_area);

		/** Helper methods for scroll computation */
		Point compute_scroll_view(const Area & area, Point & scroll_position, Size & scroll_size);
		void compute_content_dimensions(const Area & viewport, Size & scroll_size, Area & fixed_area);
		Coord compute_scroll(Coord & scroll_position, Coord & m_scroll_position, Dim scroll_size, Dim area, Align align);
		Coord calc_shift_focus(Coord widget_position, Dim widget_size, Coord viewport_position, Dim viewport_size);

		/** Content of scroll area */
		Size m_content_size;
/// @endcond
	};
}
