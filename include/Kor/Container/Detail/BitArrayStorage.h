// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Math/MathOps.h"

#include "Kor/Memory/AllocatorOps.h"
#include "Kor/Memory/AllocatorTraits.h"
#include "Kor/Memory/BitReference.h"
#include "Kor/Memory/MemoryOps.h"

#include "Kor/TypeTrait/Integer.h"

#include "Kor/Utility/Swap.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	// Low-level owning storage for packed bit containers.
	//
	// Bit counterpart of TArrayStorage. Num/ReservedNum and all indices are in bits,
	// the allocator works in words. Same philosophy: narrow, precondition-checked primitives.
	//
	// Invariants:
	// * ReservedNum is always a multiple of BitsPerWord.
	// * Data is nullptr iff ReservedNum is 0.
	// * Unused bits of the last used word, [Num, ToBitNum(ToWordNum(Num))), are ZERO.
	//   This lets whole words be compared/scanned without masking.
	// * Words past the last used one are indeterminate, they are never read.
	//   Anything that lowers Num must call ClearUnusedBits, Add prepares newly exposed words.
	template<typename WordT, typename AllocatorT>
	class TBitArrayStorage
	{
		KOR_DISABLE_COPY_AND_MOVE(TBitArrayStorage)

	public:
		using WordType = WordT;
		using AllocatorType = AllocatorT;
		using AllocatorTraits = TAllocatorTraits<AllocatorT>;
		using AllocatorOps = TAllocatorOps<AllocatorT>;
		using SizeType = typename AllocatorTraits::SizeType;
		using USizeType = typename TMakeUnsigned<SizeType>::Type;

		// Constants
		// -------------------------------------------------------------------------

		static constexpr USizeType BitsPerWord = TLimits<WordType>::Bits;
		static_assert((BitsPerWord & (BitsPerWord - 1)) == 0, "BitsPerWord must be a power of two");

		// Highest number of bits addressable by SizeType, rounded down to whole words
		static constexpr SizeType MaxNum = (SizeType)(TLimits<SizeType>::Max - TLimits<SizeType>::Max % (SizeType)BitsPerWord);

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

		// Number of reserved bits (multiple of BitsPerWord)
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

		// Mask with the lowest 'num' bits set
		// * num must be in [1, BitsPerWord]
		KOR_FORCEINLINE static constexpr WordType ToLowMask(USizeType num) noexcept
		{
			return (WordType)(TLimits<WordType>::Max >> (BitsPerWord - num));
		}

		KOR_FORCEINLINE static TBitReference<WordType> CreateReference(WordType* data, USizeType idx) noexcept
		{
			return TBitReference<WordType>(data[ToWordIndex(idx)], (WordType)(WordType(1) << ToWordBitIndex(idx)));
		}

		KOR_FORCEINLINE static TConstBitReference<WordType> CreateReference(const WordType* data, USizeType idx) noexcept
		{
			return TConstBitReference<WordType>(data[ToWordIndex(idx)], (WordType)(WordType(1) << ToWordBitIndex(idx)));
		}

		KOR_FORCEINLINE static bool ReadBit(const WordType* data, USizeType idx) noexcept
		{
			return (bool)((data[ToWordIndex(idx)] >> ToWordBitIndex(idx)) & WordType(1));
		}

		// Branchless, the CPU often can't predict whether 'val' is true or false (mispredicted branch is expensive)
		KOR_FORCEINLINE static void WriteBit(WordType* data, USizeType idx, bool val) noexcept
		{
			const USizeType bitIdx = ToWordBitIndex(idx);

			WordType& word = data[ToWordIndex(idx)];
			word = (WordType)((word & ~(WordType(1) << bitIdx)) | (WordType(val) << bitIdx));
		}

		// Reads 'num' bits starting at 'idx' into the low bits of the result.
		// * num must be in [1, BitsPerWord]; range may straddle two words
		KOR_INLINE static WordType ReadBits(const WordType* data, USizeType idx, USizeType num) noexcept
		{
			const USizeType wordIdx = ToWordIndex(idx);
			const USizeType bitIdx = ToWordBitIndex(idx);

			WordType val = (WordType)(data[wordIdx] >> bitIdx);
			if (bitIdx + num > BitsPerWord)
			{
				val = (WordType)(val | (data[wordIdx + 1] << (BitsPerWord - bitIdx)));
			}
			return (WordType)(val & ToLowMask(num));
		}

		// Writes the low 'num' bits of 'val' at 'idx', preserving all other bits.
		// * num must be > 0 and the range must lie within a single word
		// * bits of 'val' above 'num' must be zero
		KOR_INLINE static void WriteBits(WordType* data, USizeType idx, USizeType num, WordType val) noexcept
		{
			const USizeType bitIdx = ToWordBitIndex(idx);
			const WordType mask = (WordType)(ToLowMask(num) << bitIdx);

			WordType& word = data[ToWordIndex(idx)];
			word = (WordType)((word & ~mask) | (val << bitIdx));
		}

		// Copies 'num' bits, a word at a time. Ranges may overlap (memmove semantics).
		static void MoveBits(WordType* dest, USizeType destIdx, const WordType* src, USizeType srcIdx, USizeType num) noexcept
		{
			if (num == 0) return;

			// Shifting right within the same buffer must go from the back,
			// so the source is read before it's overwritten
			if (dest == src && destIdx > srcIdx)
			{
				MoveBitsBackward(dest, destIdx, src, srcIdx, num);
			}
			else
			{
				MoveBitsForward(dest, destIdx, src, srcIdx, num);
			}
		}

		// Both directions align the destination first, so the word loop has no per-word branching.
		// * num must be > 0
		static void MoveBitsForward(WordType* dest, USizeType destIdx, const WordType* src, USizeType srcIdx, USizeType num) noexcept
		{
			// Leading partial word
			if (const USizeType destBitIdx = ToWordBitIndex(destIdx); destBitIdx > 0)
			{
				const USizeType step = SMathOps::Min(num, BitsPerWord - destBitIdx);
				WriteBits(dest, destIdx, step, ReadBits(src, srcIdx, step));

				destIdx += step;
				srcIdx += step;
				num -= step;
			}

			// Whole words
			const USizeType wordNum = num / BitsPerWord;
			WordType* const destWords = dest + ToWordIndex(destIdx);
			const WordType* const srcWords = src + ToWordIndex(srcIdx);

			if (const USizeType shift = ToWordBitIndex(srcIdx); shift > 0)
			{
				for (USizeType i = 0; i < wordNum; ++i)
				{
					destWords[i] = (WordType)((srcWords[i] >> shift) | (srcWords[i + 1] << (BitsPerWord - shift)));
				}
			}
			else
			{
				SMemoryOps::Move((void*)destWords, (const void*)srcWords, (uint64)wordNum * sizeof(WordType));
			}

			// Trailing partial word
			if (const USizeType bitNum = ToWordBitIndex(num); bitNum > 0)
			{
				const USizeType offset = ToBitNum(wordNum);
				WriteBits(dest, destIdx + offset, bitNum, ReadBits(src, srcIdx + offset, bitNum));
			}
		}

		static void MoveBitsBackward(WordType* dest, USizeType destIdx, const WordType* src, USizeType srcIdx, USizeType num) noexcept
		{
			// Trailing partial word
			if (const USizeType endBitIdx = ToWordBitIndex(destIdx + num); endBitIdx > 0)
			{
				const USizeType step = SMathOps::Min(num, endBitIdx);

				num -= step;
				WriteBits(dest, destIdx + num, step, ReadBits(src, srcIdx + num, step));
			}

			// Whole words
			const USizeType bitNum = ToWordBitIndex(num);
			const USizeType wordNum = num / BitsPerWord;
			WordType* const destWords = dest + ToWordIndex(destIdx + bitNum);
			const WordType* const srcWords = src + ToWordIndex(srcIdx + bitNum);

			if (const USizeType shift = ToWordBitIndex(srcIdx + bitNum); shift > 0)
			{
				for (USizeType i = wordNum; i-- > 0;)
				{
					destWords[i] = (WordType)((srcWords[i] >> shift) | (srcWords[i + 1] << (BitsPerWord - shift)));
				}
			}
			else
			{
				SMemoryOps::Move((void*)destWords, (const void*)srcWords, (uint64)wordNum * sizeof(WordType));
			}

			// Leading partial word
			if (bitNum > 0)
			{
				WriteBits(dest, destIdx, bitNum, ReadBits(src, srcIdx, bitNum));
			}
		}

		// Lifetime
		// -------------------------------------------------------------------------

		void Swap(TBitArrayStorage& other) noexcept
		{
			if constexpr (!TIsEmpty<AllocatorT>::Value)
			{
				KOR_NAMESPACE::Swap(Allocator, other.Allocator);
			}

			KOR_NAMESPACE::Swap(Data, other.Data);
			KOR_NAMESPACE::Swap(Num, other.Num);
			KOR_NAMESPACE::Swap(ReservedNum, other.ReservedNum);
		}

		// Memory
		// -------------------------------------------------------------------------

		// Reallocates the storage to hold `num` bits, rounded up to whole words.
		//
		// Preconditions:
		// * num > 0 and num >= Num (never truncates)
		// * ReservedNum == 0 when HasItems is false
		//
		// No-op if the word count doesn't change.
		template<bool HasItems = true>
		void Reallocate(SizeType num) noexcept
		{
			KOR_ASSERT(num > 0 && num <= MaxNum && num >= Num);

			const SizeType wordNum = (SizeType)ToWordNum((USizeType)num);
			const SizeType reservedWordNum = (SizeType)ToWordNum((USizeType)ReservedNum);

			if constexpr (HasItems)
			{
				if (wordNum == reservedWordNum) return;

				if (reservedWordNum > 0)
				{
					Data = AllocatorOps::ReallocateConstructed(
						Allocator,
						Data,
						wordNum,
						reservedWordNum,
						(SizeType)ToWordNum((USizeType)Num)
					);
				}
				else
				{
					Data = AllocatorOps::Allocate(Allocator, wordNum);
				}
			}
			else
			{
				KOR_ASSERT(ReservedNum == 0);
				Data = AllocatorOps::Allocate(Allocator, wordNum);
			}

			KOR_ASSERT(Data);
			ReservedNum = (SizeType)ToBitNum((USizeType)wordNum);
		}

		// Frees the allocated storage and resets to an empty state.
		//
		// Preconditions:
		// * ReservedNum > 0
		void Deallocate() noexcept
		{
			KOR_ASSERT(ReservedNum > 0);

			AllocatorOps::Deallocate(Allocator, Data);

			Num = 0;
			Data = nullptr;
			ReservedNum = 0;
		}

		// Grows capacity to fit at least `num` bits, using allocator growth policy (in words).
		//
		// Preconditions:
		// * num > ReservedNum
		void Grow(SizeType num) noexcept
		{
			KOR_ASSERT(num > ReservedNum && num <= MaxNum);

			const SizeType wordNum = AllocatorOps::CalculateGrow(
				Allocator,
				(SizeType)ToWordNum((USizeType)num),
				(SizeType)ToWordNum((USizeType)ReservedNum)
			);

			// Policy works in words and may exceed what SizeType can address in bits
			constexpr SizeType maxWordNum = MaxNum / (SizeType)BitsPerWord;
			Reallocate((SizeType)ToBitNum((USizeType)SMathOps::Min(wordNum, maxWordNum)));
		}

		// Shrinks capacity according to allocator shrink policy (in words).
		//
		// Preconditions:
		// * num >= Num
		// * num < ReservedNum
		void Shrink(SizeType num) noexcept
		{
			KOR_ASSERT(num >= Num && num < ReservedNum);

			const SizeType wordNum = AllocatorOps::CalculateShrink(
				Allocator,
				(SizeType)ToWordNum((USizeType)num),
				(SizeType)ToWordNum((USizeType)ReservedNum)
			);

			if (wordNum > 0)
			{
				Reallocate((SizeType)ToBitNum((USizeType)wordNum));
			}
			else
			{
				Deallocate();
			}
		}

		// Drops all bits and reallocates storage to hold `num` bits, rounded up to whole words.
		//
		// Preconditions:
		// * num > 0
		void ResetAndReallocate(SizeType num) noexcept
		{
			Num = 0;
			Reallocate(num);
		}

		// Copies allocator and bits from another non-empty storage object.
		//
		// Preconditions:
		// * this != &other
		// * other.Num > 0
		// * when HasItems is false, this storage must currently be empty
		template<bool HasItems = true>
		void CopyFromOther(const TBitArrayStorage& other) noexcept
		{
			KOR_ASSERT(this != &other && other.Num > 0);

			if constexpr (!TIsEmpty<AllocatorType>::Value) // EBO optimization
			{
				if constexpr (HasItems)
				{
					// Must be released by the allocator that owns it
					if (ReservedNum > 0) Deallocate();
				}

				Allocator = other.Allocator;
				Reallocate<false>(other.Num);
			}
			else if constexpr (HasItems)
			{
				ResetAndReallocate(other.Num);
			}
			else
			{
				Reallocate<false>(other.Num);
			}

			// Whole words, so zeroed unused bits are carried over
			SMemoryOps::CopyConstruct(Data, other.Data, ToWordNum((USizeType)other.Num));
			Num = other.Num;
		}

		// Moves allocator/storage from another storage object. `other` is reset to an empty state.
		//
		// Preconditions:
		// * this != &other
		// * when HasItems is false, this storage must currently be empty
		template<bool HasItems = true>
		void MoveFromOther(TBitArrayStorage&& other) noexcept
		{
			KOR_ASSERT(this != &other);

			if constexpr (HasItems)
			{
				if (ReservedNum > 0) Deallocate();
			}

			if constexpr (!TIsEmpty<AllocatorType>::Value) // EBO optimization
			{
				Allocator = Move(other.Allocator);
			}

			Data = other.Data;
			Num = other.Num;
			ReservedNum = other.ReservedNum;

			other.Data = nullptr;
			other.Num = 0;
			other.ReservedNum = 0;
		}

		// Bits
		// -------------------------------------------------------------------------

		// Restores the invariant by zeroing unused bits after Num was lowered.
		//
		// Preconditions:
		// * Num < ReservedNum, always true after removing at least one bit
		//
		// Note:
		// * when Num is word-aligned, this zeroes the first unused word. It's harmless and avoids a branch.
		KOR_FORCEINLINE void ClearUnusedBits() noexcept
		{
			KOR_ASSERT(Num < ReservedNum);

			WordType& word = Data[ToWordIndex((USizeType)Num)];
			word = (WordType)(word & ((WordType(1) << ToWordBitIndex((USizeType)Num)) - 1));
		}

		// Sets `num` bits starting at `idx` to `val`.
		//
		// Preconditions:
		// * [idx, idx + num) is inside [0, Num)
		void FillRange(SizeType idx, SizeType num, bool val) noexcept
		{
			KOR_ASSERT(idx >= 0 && num >= 0 && num <= Num - idx);

			USizeType currIdx = (USizeType)idx;
			USizeType numLeft = (USizeType)num;
			const WordType pattern = (WordType)(WordType(0) - WordType(val)); // all ones or all zeros

			// Leading partial word
			if (const USizeType bitIdx = ToWordBitIndex(currIdx); bitIdx > 0 && numLeft > 0)
			{
				const USizeType step = SMathOps::Min(numLeft, BitsPerWord - bitIdx);
				WriteBits(Data, currIdx, step, (WordType)(pattern & ToLowMask(step)));

				currIdx += step;
				numLeft -= step;
			}

			// Whole words
			if (const USizeType wordNum = numLeft / BitsPerWord; wordNum > 0)
			{
				SMemoryOps::Fill((void*)(Data + ToWordIndex(currIdx)), (uint8)pattern, (uint64)wordNum * sizeof(WordType));
				currIdx += ToBitNum(wordNum);
			}

			// Trailing partial word
			if (const USizeType bitNum = ToWordBitIndex(numLeft); bitNum > 0)
			{
				WriteBits(Data, currIdx, bitNum, (WordType)(pattern & ToLowMask(bitNum)));
			}
		}

		// Swaps `num` bits between two non-overlapping ranges inside [0, Num).
		void SwapRange(SizeType firstIdx, SizeType secondIdx, SizeType num) noexcept
		{
			USizeType first = (USizeType)firstIdx;
			USizeType second = (USizeType)secondIdx;
			USizeType numLeft = (USizeType)num;

			while (numLeft > 0)
			{
				// Largest step that stays within a single word on both sides
				const USizeType maxBitIdx = SMathOps::Max(ToWordBitIndex(first), ToWordBitIndex(second));
				const USizeType step = SMathOps::Min(numLeft, BitsPerWord - maxBitIdx);

				// Never straddles two words, so skip ReadBits
				const WordType mask = ToLowMask(step);
				const WordType firstBits = (WordType)((Data[ToWordIndex(first)] >> ToWordBitIndex(first)) & mask);
				const WordType secondBits = (WordType)((Data[ToWordIndex(second)] >> ToWordBitIndex(second)) & mask);
				WriteBits(Data, first, step, secondBits);
				WriteBits(Data, second, step, firstBits);

				first += step;
				second += step;
				numLeft -= step;
			}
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
		// * newly added bits have unspecified values, caller is expected to write them;
		// * unused bits of the new last word are zeroed, so the invariant holds.
		void Add(SizeType num = 1) noexcept
		{
			KOR_ASSERT(num > 0 && num <= MaxNum - Num);

			const SizeType newNum = Num + num;
			if (newNum > ReservedNum) [[ unlikely ]]
			{
				Grow(newNum);
			}

			const USizeType newWordNum = ToWordNum((USizeType)newNum);
			if (newWordNum > ToWordNum((USizeType)Num))
			{
				Data[newWordNum - 1] = WordType(0);
			}

			Num = newNum;
		}

		// Appends a single bit. Hot path, never branches on `val`.
		KOR_FORCEINLINE void AddBit(bool val) noexcept
		{
			const SizeType idx = Num; // local copy, writing the word may alias Num and force a reload
			if (idx == ReservedNum) [[ unlikely ]]
			{
				Grow(idx + 1);
			}

			// Bits above are zero by the invariant, except when a new word is exposed.
			// * The branch is intentional: it's taken once per word, so it predicts well, and masking
			//   instead was measured slower (every append then depends on the previous store)
			const USizeType bitIdx = ToWordBitIndex((USizeType)idx);
			WordType& word = Data[ToWordIndex((USizeType)idx)];
			Num = idx + 1;
			const WordType bit = (WordType)(WordType(val) << bitIdx);
			if (bitIdx == 0) word = bit;
			else word = (WordType)(word | bit);
		}

		// Opens a gap of `num` bits at `idx`.
		//
		// Existing bits at and after `idx` are relocated past the gap.
		// The gap itself has unspecified values, caller is expected to write them.
		//
		// Preconditions:
		// * num > 0
		// * idx is in [0, Num]
		//
		// Postconditions:
		// * Num is increased by `num`
		// * bits [idx, idx + num) are unspecified
		void Insert(SizeType idx, SizeType num = 1) noexcept
		{
			KOR_ASSERT(num > 0 && idx >= 0 && idx <= Num);

			const SizeType numToMove = Num - idx;
			Add(num);
			MoveBits(Data, (USizeType)(idx + num), Data, (USizeType)idx, (USizeType)numToMove);
		}

		// Appends all bits from another non-empty storage object.
		//
		// Preconditions:
		// * this != &other
		// * other.Num > 0
		//
		// The destination grows if needed.
		void AppendFromOther(const TBitArrayStorage& other) noexcept
		{
			KOR_ASSERT(this != &other);

			const SizeType idx = Num;
			Add(other.Num);
			MoveBits(Data, (USizeType)idx, other.Data, 0, (USizeType)other.Num);
		}

		// Same as above, but also releases the storage of `other`.
		//
		// Preconditions:
		// * this != &other
		// * other.Num > 0
		//
		// Postconditions:
		// * bits are appended to this storage;
		// * other is reset to an empty state.
		void AppendFromOther(TBitArrayStorage&& other) noexcept
		{
			AppendFromOther((const TBitArrayStorage&)other);
			other.Deallocate();
		}

		// Removes `num` bits at `idx`, preserving bit order.
		//
		// Bits after the removed range are shifted left to close the gap.
		//
		// Preconditions:
		// * num > 0
		// * idx is a valid bit index
		// * [idx, idx + num) is inside [0, Num)
		void RemoveAt(SizeType idx, SizeType num = 1) noexcept
		{
			KOR_ASSERT(num > 0 && idx >= 0 && idx < Num && num <= Num - idx);

			const SizeType numAfterHole = Num - (idx + num);
			MoveBits(Data, (USizeType)idx, Data, (USizeType)(idx + num), (USizeType)numAfterHole);

			Num -= num;
			ClearUnusedBits();
		}

		// Removes `num` bits at `idx` without preserving bit order.
		//
		// Bits from the tail are moved into the removed range.
		//
		// Preconditions:
		// * num > 0
		// * idx is a valid bit index
		// * [idx, idx + num) is inside [0, Num)
		void RemoveAtSwap(SizeType idx, SizeType num = 1) noexcept
		{
			KOR_ASSERT(num > 0 && idx >= 0 && idx < Num && num <= Num - idx);

			const SizeType numAfterHole = Num - (idx + num);
			const SizeType numToMove = SMathOps::Min(num, numAfterHole);
			MoveBits(Data, (USizeType)idx, Data, (USizeType)(Num - numToMove), (USizeType)numToMove);

			Num -= num;
			ClearUnusedBits();
		}

		// Same as above for a single bit, branchless.
		KOR_FORCEINLINE void RemoveAtSwapBit(SizeType idx) noexcept
		{
			KOR_ASSERT(idx >= 0 && idx < Num);

			--Num;
			WriteBit(Data, (USizeType)idx, ReadBit(Data, (USizeType)Num));
			ClearUnusedBits();
		}

		// Removes bits from the end of the storage.
		//
		// Preconditions:
		// * Num > 0
		// * num <= Num
		KOR_FORCEINLINE void RemoveFromBack(SizeType num = 1) noexcept
		{
			KOR_ASSERT(num > 0 && num <= Num);

			Num -= num;
			ClearUnusedBits();
		}
	};
}

KOR_NAMESPACE_END