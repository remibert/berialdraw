#pragma once
namespace berialdraw
{
	/** Axes in which a Spacer absorbs available layout space. */
	enum class SpacerDirection : uint8_t
	{
		HORIZONTAL,
		VERTICAL,
		BOTH
	};

	/** Invisible flexible space used to separate widgets in a layout. */
	class Spacer : public Widget
	{
	public:
		/** Create an invisible spacer. By default it expands horizontally. */
		explicit Spacer(Widget * parent, SpacerDirection direction = SpacerDirection::HORIZONTAL);

		/** Return or set the axes in which this spacer absorbs free space. */
		SpacerDirection direction() const
		{
			return m_direction;
		}
		void direction(SpacerDirection value);

		/** Serialize the spacer type, direction, and common widget properties. */
		void serialize(JsonIterator & it) override;

		/** Restore the spacer direction and common widget properties. */
		void unserialize(JsonIterator & it) override;

		/** Spacers do not cascade styles to children. */
		StyleCascadeMode style_cascade_mode() const override;

	/// @cond DOXYGEN_IGNORE
#ifdef _DEBUG
		static void test();
		static void test1();
#endif

	protected:
		/** Spacers have no intrinsic content size. */
		Size content_size() override;

		/** A spacer never paints. */
		void paint(const Region & parent_region) override;

		/** Fill its allocated cell only on the configured expansion axes. */
		void place(const Area & area, bool in_layout) override;

	private:
		void apply_direction();

		SpacerDirection m_direction = SpacerDirection::HORIZONTAL;
	/// @endcond
	};
}
