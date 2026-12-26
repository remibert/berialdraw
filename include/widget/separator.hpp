#pragma once
namespace berialdraw
{
	/** Orientation of a layout separator. */
	enum class SeparatorDirection : uint8_t
	{
		HORIZONTAL,
		VERTICAL
	};

	/** A colored line widget that separates neighboring layout children. */
	class Separator : public Widget, public BorderStyle
	{
	public:
		/** Create a separator; horizontal separators are intended for Columns. */
		explicit Separator(Widget * parent, SeparatorDirection direction = SeparatorDirection::HORIZONTAL);

		/** Return or set the separator orientation. */
		SeparatorDirection direction() const { return m_direction; }
		void direction(SeparatorDirection value);

		/** Serialize the separator and its shared styles. */
		void serialize(JsonIterator & it) override;

		/** Restore the separator and its shared styles. */
		void unserialize(JsonIterator & it) override;

		/** Separators do not cascade styles to children. */
		StyleCascadeMode style_cascade_mode() const override;

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
#endif

	protected:
		/** Return the intrinsic size from line direction and thickness. */
		Size content_size() override;

		/** Place the separator in its layout cell. */
		void place(const Area & area, bool in_layout) override;

		/** Paint the separator as a clipped filled rectangle. */
		void paint(const Region & parent_region) override;

	private:
		void apply_direction();

		SeparatorDirection m_direction = SeparatorDirection::HORIZONTAL;
	/// @endcond
	};
}
