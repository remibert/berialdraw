#pragma once

namespace berialdraw
{
	/** Shared, data-model-independent column geometry helpers used by TableView and TreeGrid. */
	class TableLayout
	{
	public:
		template<class COLUMNS>
		static uint64_t total_width(const COLUMNS& columns)
		{
			uint64_t result = 0;
			for (uint32_t index = 0; index < columns.size(); index++)
			{
				result += columns.data()[index].width;
			}
			return result;
		}

		template<class COLUMNS>
		static Coord column_start(const COLUMNS& columns, size_t index, Coord origin, Coord scroll)
		{
			int64_t result = (int64_t)origin - scroll;
			for (size_t column = 0; column < index && column < columns.size(); column++)
			{
				result += columns.data()[column].width;
			}
			return (Coord)result;
		}

		template<class COLUMNS>
		static int32_t hit_column(const COLUMNS& columns, Coord x, Coord origin, Coord scroll)
		{
			int32_t result = -1;
			for (uint32_t index = 0; index < columns.size(); index++)
			{
				Coord start = column_start(columns, index, origin, scroll);
				Coord end = start + (Coord)columns.data()[index].width;
				if (x >= start && x < end)
				{
					result = (int32_t)index;
					break;
				}
			}
			return result;
		}

		static Dim clamp_width(Dim requested, Dim minimum, Dim maximum)
		{
			if (maximum < minimum) { maximum = minimum; }
		if (requested < minimum) { requested = minimum; }
		if (requested > maximum) { requested = maximum; }
		return requested;
		}
	};
}
