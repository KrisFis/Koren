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
		// * Accept only the unsigned size type; Callers must validate index beforehand (upper and lower bounds)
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

		template<typename WordType>
		KOR_INLINE static auto CreateReference(WordType* data, USizeType idx)
		{
			using ReferenceType = TChoose<
				TIsConst<WordType>::Value,
				TConstBitReference<WordType>,
				TBitReference<WordType>
			>::Type;

			const USizeType wordIdx = ToWordIndex(idx);
			const USizeType bitIdx = ToWordBitIndex(idx);
			KOR_ASSERT(bitIdx < TLimits<WordType>::Bits);

			return ReferenceType(data[wordIdx], WordType(1) << bitIdx);
		}

		// Lifetime
		// -------------------------------------------------------------------------

		void Swap(TBitArrayStorage& other)
		{
			TODO_IMPLEMENT();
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

		// Increases Num by `num`, growing capacity first if needed.
		//
		// Preconditions:
		// * num > 0
		//
		// Important:
		// * this only reserves logical slots;
		// * newly added bits are left uninitialized;
		// * caller must construct bits in the newly exposed range.
		void Add(SizeType num = 1) noexcept
		{
			TODO_IMPLEMENT();
		}

		// Opens an uninitialized gap of `num` bits at `idx`.
		//
		// Existing bits at and after `idx` are relocated past the gap.
		// The gap itself is left uninitialized for the caller to construct into.
		//
		// Preconditions:
		// * num > 0
		// * idx is in [0, Num]
		//
		// Postconditions:
		// * Num is increased by `num`
		// * [Data + idx, Data + idx + num) is uninitialized storage
		void Insert(SizeType idx, SizeType num = 1) noexcept
		{
			TODO_IMPLEMENT();
		}

		// Appends all initialized bits from another non-empty storage object.
		//
		// Preconditions:
		// * this != &other
		// * other.Num > 0
		//
		// The destination grows if needed. Appended bits are copy-constructed
		// into previously uninitialized storage.
		void AppendFromOther(const TBitArrayStorage& other) noexcept
		{
			TODO_IMPLEMENT();
		}

		// Appends all initialized bits from another storage object by moving them.
		//
		// Preconditions:
		// * this != &other
		// * other.Num > 0
		//
		// Postconditions:
		// * moved bits are appended to this storage;
		// * other is reset to an empty state.
		void AppendFromOther(TBitArrayStorage&& other) noexcept
		{
			TODO_IMPLEMENT();
		}

		// Removes `num` bits at `idx`, preserving bit order.
		//
		// Bits after the removed range are shifted left to close the gap.
		//
		// Preconditions:
		// * num > 0
		// * idx is a valid initialized bit index
		// * [idx, idx + num) is inside [0, Num)
		void RemoveAt(SizeType idx,	SizeType num = 1) noexcept
		{
			TODO_IMPLEMENT();
		}

		// Removes `num` bits at `idx` without preserving bit order.
		//
		// Bits from the tail are moved into the removed range.
		//
		// Preconditions:
		// * num > 0
		// * idx is a valid initialized bit index
		// * [idx, idx + num) is inside [0, Num)
		void RemoveAtSwap(SizeType idx, SizeType num = 1) noexcept
		{
			TODO_IMPLEMENT();
		}

		// Removes initialized bits from the end of the storage.
		//
		// Preconditions:
		// * Num > 0
		// * num <= Num
		//
		// Note:
		// * the current assertion only checks Num > 0; callers are still expected
		//   to satisfy num <= Num.
		void RemoveFromBack(SizeType num = 1) noexcept
		{
			TODO_IMPLEMENT();
		}
	};
}

KOR_NAMESPACE_END