// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Memory/AllocatorOps.h"
#include "Kor/Memory/AllocatorTraits.h"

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
		using USizeType = typename TMakeUnsigned<SizeType>::Type;

		// Constants
		// -------------------------------------------------------------------------

		static constexpr USizeType BitsPerWord = sizeof(WordType) * SMemoryConstant::b_PER_BYTE;
		static_assert((BitsPerWord & (BitsPerWord - 1)) == 0, "BitsPerWord must be a power of two");

		// Constructors
		// -------------------------------------------------------------------------

		// Creates an empty storage object with a default-constructed allocator.
		KOR_FORCEINLINE constexpr TBitArrayStorage(
			WordType* data = nullptr,
			SizeType num = 0,
			SizeType reservedNum = 0) noexcept
			: Allocator()
			, Data(data)
			, Num(num)
			, ReservedNum(reservedNum)
		{}

		// Creates an empty storage object with a supplied allocator.
		KOR_FORCEINLINE constexpr TBitArrayStorage(
			AllocatorType&& allocator,
			WordType* data = nullptr,
			SizeType num = 0,
			SizeType reservedNum = 0) noexcept
			: Allocator(Move(allocator))
			, Data(data)
			, Num(num)
			, ReservedNum(reservedNum)
		{}

		// Const-eval construction hook used by the library initialization tags.
		KOR_FORCEINLINE consteval TBitArrayStorage(Init::SConstEval) noexcept {}

		// Properties
		// -------------------------------------------------------------------------

		// Allocator used for allocating, reallocating, and freeing Data.
		AllocatorT Allocator;

		// Pointer to the first word in the allocated storage.
		WordT* Data;

		// Number of used bits
		SizeType Num;

		// Number of reserved bits
		SizeType ReservedNum;

		// Ops
		// * Accept only the unsigned size type; callers cast after validating the index.
		// * Unsigned division/modulo by a power-of-two constant compiles to a pure shift/mask.
		// -------------------------------------------------------------------------

		// Number of words needed to hold 'num' bits (rounds up)
		KOR_FORCEINLINE static constexpr USizeType ToWordNum(USizeType num) noexcept
		{
			return num > 0
				? ((num - 1) / BitsPerWord + 1)
				: USizeType(0);
		}

		// Number of bits in 'num' words
		KOR_FORCEINLINE static constexpr USizeType ToBitNum(USizeType num) noexcept
		{
			return num * BitsPerWord;
		}

		// Returns the word that contains bit 'idx'.
		// e.g. with 8-bit words, laid out word 0 first, each word written MSB-left:
		//   0000 0000 | 00'1'0 0000  -> the '1' is bit idx 13 -> word idx 1, bit 5 within the word (LSB = bit 0)
		KOR_FORCEINLINE static constexpr USizeType ToWordIndex(USizeType idx) noexcept
		{
			return idx / BitsPerWord;
		}

		// Returns the position of bit 'idx' within its word (0 = LSB)
		// e.g. with 8-bit words, idx 13 -> 5 (see ToWordIndex)
		KOR_FORCEINLINE static constexpr USizeType ToWordBitIndex(USizeType idx) noexcept
		{
			return idx % BitsPerWord;
		}

		// Memory
		// -------------------------------------------------------------------------

		template<bool HasItems = true>
		void Reallocate(SizeType num) noexcept
		{
			TODO_IMPLEMENT();
		}

		void Deallocate() noexcept
		{
			TODO_IMPLEMENT();
		}

		void Grow(SizeType num) noexcept
		{
			TODO_IMPLEMENT();
		}

		void Shrink(SizeType num) noexcept
		{
			TODO_IMPLEMENT();
		}

		template<bool HasItems = true>
		void CopyFromOther(const TBitArrayStorage& other) noexcept
		{
			TODO_IMPLEMENT();
		}

		template<bool HasItems = true>
		void CopyFromOther(TBitArrayStorage&& other) noexcept
		{
			TODO_IMPLEMENT();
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