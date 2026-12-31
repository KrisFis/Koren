// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Math/MathOps.h"
#include "Kor/Memory/BitReference.h"

KOR_NAMESPACE_BEGIN

namespace Algo
{
	// Packed bit ranges use unsigned integer words, starting at the least significant bit of each word.
	// Offsets and counts must be nonnegative, and their sum must fit in SizeT.
	// The caller supplies enough words to cover each nonempty range.

	// Returns the bits at `offset` in the low bits of the result, with the rest zero.
	// * Requires `1 <= num <= TLimits<WordT>::Bits`. The range can cross a word boundary.
	template<typename WordT, typename SizeT>
	KOR_FORCEINLINE constexpr WordT ReadBits(const WordT* data, SizeT offset, SizeT num) noexcept
	{
		static_assert(TIsBitSafeWord<WordT>::Value, "WordT must be an unsigned integer type");
		constexpr SizeT width = TLimits<WordT>::Bits;
		const SizeT wordIdx = offset / width;
		const SizeT bitIdx = offset % width;
		WordT value = (WordT)(data[wordIdx] >> bitIdx);
		if (num > width - bitIdx)
			value |= (WordT)(data[wordIdx + 1] << (width - bitIdx));
		return (WordT)(value & (TLimits<WordT>::Max >> (width - num)));
	}

	// True if the two ranges of `num` bits have identical contents.
	// * Each offset is relative to its own buffer. Empty ranges compare equal.
	template<typename WordT, typename SizeT>
	inline constexpr bool EqualBits(const WordT* first, SizeT firstOffset,
		const WordT* second, SizeT secondOffset, SizeT num) noexcept
	{
		constexpr SizeT width = TLimits<WordT>::Bits;
		for (SizeT idx = 0; idx < num;)
		{
			const SizeT remaining = num - idx;
			const SizeT chunk = remaining < width ? remaining : width;
			if (ReadBits(first, (SizeT)(firstOffset + idx), chunk) !=
				ReadBits(second, (SizeT)(secondOffset + idx), chunk))
				return false;
			idx += chunk;
		}
		return true;
	}

	// Returns the index of the first bit equal to `val`, relative to `offset`.
	// * Returns `KOR_INDEX_NONE` if the range is empty or contains no match.
	template<typename WordT, typename SizeT>
	inline constexpr SizeT FindBitIndex(const WordT* data, SizeT offset, SizeT num, bool val) noexcept
	{
		static_assert(TIsBitSafeWord<WordT>::Value, "WordT must be an unsigned integer type");
		static_assert(IsInteger_V<SizeT> && IsSigned_V<SizeT>, "SizeT must be a signed integer type");
		if (num == 0) return KOR_INDEX_NONE;

		constexpr SizeT width = TLimits<WordT>::Bits;
		constexpr WordT allBits = TLimits<WordT>::Max;
		const WordT invertMask = val ? WordT(0) : allBits;
		const SizeT lastBit = offset + num - 1;
		SizeT wordIdx = offset / width;
		const SizeT lastWord = lastBit / width;
		const auto firstMask = (WordT)(allBits << (offset % width));

		WordT matches = (WordT)((data[wordIdx] ^ invertMask) & firstMask);
		while (matches == 0)
		{
			if (wordIdx == lastWord) return KOR_INDEX_NONE;
			matches = (WordT)(data[++wordIdx] ^ invertMask);
		}

		// The first candidate in the last word can be past the end of the range.
		const SizeT bitIdx = wordIdx * width + (SizeT)SMathOps::CountTrailingZeros(matches);
		return bitIdx <= lastBit ? bitIdx - offset : KOR_INDEX_NONE;
	}
}

KOR_NAMESPACE_END
