// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	template<typename WordT, typename AllocatorT>
	class TBitArrayStorage
	{
	public:
		using WordType = WordT;
		using AllocatorType = AllocatorT;
		using AllocatorTraits = TAllocatorTraits<AllocatorT>;
		using AllocatorOps = TAllocatorOps<AllocatorT>;
		using SizeType = typename AllocatorTraits::SizeType;

		// Constants
		// -------------------------------------------------------------------------

		static constexpr SizeType BitsPerWord = sizeof(WordType) * SMemoryConstant::b_PER_BYTE;

		// Constructors
		// -------------------------------------------------------------------------

		// Creates an empty storage object with a default-constructed allocator.
		KOR_FORCEINLINE constexpr TBitArrayStorage(
			WordType* data = nullptr,
			SizeType num = 0) noexcept
			: Allocator()
			, Data(nullptr)
			, Num()
		{}

		// Creates an empty storage object with a supplied allocator.
		KOR_FORCEINLINE constexpr TBitArrayStorage(
			AllocatorType&& allocator,
			WordType* data = nullptr,
			SizeType num = 0) noexcept
			: Allocator(Move(allocator))
			, Data(nullptr)
			, Num()
		{}

		// Const-eval construction hook used by the library initialization tags.
		KOR_FORCEINLINE consteval TBitArrayStorage(Init::SConstEval) noexcept {}

		// Properties
		// -------------------------------------------------------------------------

		// Allocator used for allocating, reallocating, and freeing Data.
		AllocatorT Allocator;

		// Pointer to the first word in the allocated storage.
		WordT* Data;

		// Number of words in Data.
		SizeType Num;

		// Ops
		// -------------------------------------------------------------------------

		static constexpr SizeType ToWordNum(SizeType bitNum) noexcept
		{
			return bitNum > 0
				? ((bitNum + BitsPerWord - 1) / BitsPerWord)
				: 0;
		}

		static constexpr SizeType ToBitNum(SizeType num) noexcept
		{
			return num > 0
				? num * BitsPerWord
				: 0;
		}

		static constexpr SizeType ToWordIndex(SizeType idx) noexcept
		{
			return idx / BitsPerWord;
		}

		static constexpr SizeType ToBitIndex(SizeType idx) noexcept
		{
			return idx % BitsPerWord;
		}

		// Mutation
		// -------------------------------------------------------------------------

		void MaskUnusedBits() noexcept
		{
			KOR_ASSERT(Num > 0);

			const SizeType usedBitsInLastWord = Num % BitsPerWord;
			if (usedBitsInLastWord == 0) return;

			const SizeType lastWordIdx = ToWordNum(Num) - 1;
			const WordType mask = (WordType(1) << usedBitsInLastWord) - 1;
			Data[lastWordIdx] &= mask;
		}
	};
}

KOR_NAMESPACE_END