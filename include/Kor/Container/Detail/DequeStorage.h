// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"
#include "Kor/Memory/AllocatorOps.h"
#include "Kor/Memory/MemoryOps.h"
#include "Kor/TypeTrait/Integer.h"
#include "Kor/Utility/Assert.h"
#include "Kor/Utility/Forward.h"
#include "Kor/Utility/Functional.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	// Owns the allocator and element buffer for a ring.
	template<typename ElementT, typename AllocatorT>
	class TDequeStorage
	{
		KOR_DISABLE_COPY_AND_MOVE(TDequeStorage)

	public:
		using ElementType = ElementT;
		using AllocatorType = AllocatorT;
		using AllocatorTraits = TAllocatorTraits<AllocatorType>;
		using AllocatorOps = TAllocatorOps<AllocatorType>;
		using SizeType = typename AllocatorTraits::SizeType;

		// Constructors
		// -------------------------------------------------------------------------

		// Creates an empty storage object with a default-constructed allocator.
		constexpr TDequeStorage() noexcept = default;

		// Creates an empty storage object with a supplied allocator.
		explicit KOR_FORCEINLINE constexpr TDequeStorage(AllocatorType&& allocator) noexcept
			: Allocator(Move(allocator))
		{}

		// Properties
		// -------------------------------------------------------------------------

		// Allocator used for allocating and freeing Data.
		AllocatorType Allocator = {};

		// Pointer to the first allocated slot. Null exactly when ReservedNum is zero.
		ElementType* Data = nullptr;

		// Number of initialized elements starting at HeadIdx and wrapping to slot zero as needed.
		// All other slots are uninitialized.
		SizeType Num = 0;

		// Number of slots in the allocated buffer, including occupied slots.
		SizeType ReservedNum = 0;

		// Physical index of the first logical element. Zero when the deque is empty.
		SizeType HeadIdx = 0;

		// Indices and Counts
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE static SizeType CheckedSize(usize num) noexcept
		{
			KOR_ASSERT(num <= static_cast<usize>(TLimits<SizeType>::Max));
			return static_cast<SizeType>(num);
		}

		KOR_FORCEINLINE SizeType PhysicalIndex(SizeType idx) const noexcept
		{
			return OffsetIndex(HeadIdx, idx);
		}

		// Memory
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE void Reserve(SizeType num) noexcept
		{
			if (num > ReservedNum)
			{
				Reallocate(AllocatorOps::CalculateGrow(Allocator, num, ReservedNum));
			}
		}

		void Reallocate(SizeType capacity) noexcept
		{
			KOR_ASSERT(capacity >= Num);
			if (capacity == ReservedNum) return;
			if (capacity == 0)
			{
				Empty();
				return;
			}

			ElementType* data = AllocatorOps::Allocate(Allocator, capacity);
			KOR_ASSERT(data);

			if (data == Data)
			{
				ResizeInPlace(capacity);
			}
			else
			{
				// Move the live elements into one contiguous span in logical order.
				if (Num > 0)
				{
					const SizeType firstNum = FirstSpanNum();
					SMemoryOps::MoveConstruct(data, Data + HeadIdx, firstNum);
					SMemoryOps::Destruct(Data + HeadIdx, firstNum);
					if (firstNum < Num)
					{
						SMemoryOps::MoveConstruct(data + firstNum, Data, Num - firstNum);
						SMemoryOps::Destruct(Data, Num - firstNum);
					}
				}
				if (Data) AllocatorOps::Deallocate(Allocator, Data);
				Data = data;
				HeadIdx = 0;
			}
			ReservedNum = capacity;
		}

		// Lifetime
		// -------------------------------------------------------------------------

		void Reset() noexcept
		{
			if (Num > 0)
			{
				const SizeType firstNum = FirstSpanNum();
				SMemoryOps::Destruct(Data + HeadIdx, firstNum);
				if (firstNum < Num) SMemoryOps::Destruct(Data, Num - firstNum);
			}
			Num = 0;
			HeadIdx = 0;
		}

		void Empty() noexcept
		{
			Reset();
			if (Data) AllocatorOps::Deallocate(Allocator, Data);
			Data = nullptr;
			ReservedNum = 0;
		}

		void TakeAllocation(TDequeStorage& other) noexcept
		{
			static_assert(IsEmpty_V<AllocatorType>);
			Empty();
			Data = Exchange(other.Data, nullptr);
			Num = Exchange(other.Num, 0);
			ReservedNum = Exchange(other.ReservedNum, 0);
			HeadIdx = Exchange(other.HeadIdx, 0);
		}

		// Mutations
		// -------------------------------------------------------------------------

		template<bool AtFront, typename... ArgTypes>
		ElementType& Emplace(ArgTypes&&... args) noexcept
		{
			if (Num == ReservedNum && Num > 0)
			{
				// Read constructor arguments before growth can invalidate references into the deque.
				ElementType value(Forward<ArgTypes>(args)...);
				Reserve(ExpandedNum(1));
				return Emplace<AtFront>(Move(value));
			}
			const SizeType start = Insert<AtFront>(1, [&](ElementType* dest, SizeType)
			{
				SMemoryOps::Construct(dest, Forward<ArgTypes>(args)...);
			});
			return Data[PhysicalIndex(start)];
		}

		template<bool AtFront, typename ConstructT>
		SizeType Insert(SizeType num, ConstructT&& construct) noexcept
		{
			if (num == 0) return KOR_INDEX_NONE;
			const SizeType expandedNum = ExpandedNum(num);
			Reserve(expandedNum);
			const SizeType start = AtFront ? RetreatHead(num) : PhysicalIndex(Num);
			// Keep the old logical indices until construction finishes so self-insertion can read them.
			for (SizeType idx = 0; idx < num; ++idx)
			{
				construct(Data + OffsetIndex(start, idx), idx);
			}
			if constexpr (AtFront) HeadIdx = start;
			const SizeType result = AtFront ? 0 : Num;
			Num = expandedNum;
			return result;
		}

		template<bool AtFront>
		SizeType InsertCopy(const ElementType* data, SizeType num) noexcept
		{
			if (num == 0) return KOR_INDEX_NONE;
			KOR_ASSERT(data);

			// Unsigned byte offsets also exclude addresses below Data without comparing unrelated pointers.
			const uintptr offset = KOR_PTR_DIFF(uintptr, data, Data);
			if (num > ReservedNum - Num && TLess<uintptr>{}(offset, ReservedNum * sizeof(ElementType)))
			{
				const SizeType physical = static_cast<SizeType>(offset / sizeof(ElementType));
				const SizeType logical = physical >= HeadIdx ? physical - HeadIdx : ReservedNum - HeadIdx + physical;
				KOR_ASSERT(logical < Num && num <= Num - logical && num <= ReservedNum - physical);
				return Insert<AtFront>(num, [&](ElementType* dest, SizeType idx)
				{
					SMemoryOps::CopyConstruct(dest, Data + PhysicalIndex(logical + idx));
				});
			}
			return Insert<AtFront>(num, [&](ElementType* dest, SizeType idx)
			{
				SMemoryOps::CopyConstruct(dest, data + idx);
			});
		}

		template<bool AtFront>
		KOR_FORCEINLINE void Remove() noexcept
		{
			KOR_ASSERT(Num > 0);
			const SizeType idx = AtFront ? HeadIdx : PhysicalIndex(Num - 1);
			SMemoryOps::Destruct(Data + idx);
			--Num;
			if (Num == 0) HeadIdx = 0;
			else if constexpr (AtFront) HeadIdx = OffsetIndex(HeadIdx, 1);
		}

		template<bool AtFront>
		bool TryRemove(ElementType* out) noexcept
		{
			if (Num == 0) return false;
			if (out)
			{
				if constexpr (IsMoveAssignable_V<ElementType>)
				{
					ElementType* source = Data + (AtFront ? HeadIdx : PhysicalIndex(Num - 1));
					KOR_ASSERT(out != source);
					*out = Move(*source);
				}
				else
				{
					KOR_ASSERT(!out);
					return false;
				}
			}
			Remove<AtFront>();
			return true;
		}

	private:
		KOR_FORCEINLINE SizeType OffsetIndex(SizeType start, SizeType offset) const noexcept
		{
			const SizeType untilEnd = ReservedNum - start;
			return offset < untilEnd ? start + offset : offset - untilEnd;
		}

		KOR_FORCEINLINE SizeType RetreatHead(SizeType num) const noexcept
		{
			return num <= HeadIdx ? HeadIdx - num : ReservedNum - (num - HeadIdx);
		}

		KOR_FORCEINLINE SizeType FirstSpanNum() const noexcept
		{
			const SizeType untilEnd = ReservedNum - HeadIdx;
			return SMathOps::Min(Num, untilEnd);
		}

		KOR_FORCEINLINE SizeType ExpandedNum(SizeType num) const noexcept
		{
			KOR_ASSERT(num >= 0 && num <= TLimits<SizeType>::Max - Num);
			return Num + num;
		}

		void ResizeInPlace(SizeType capacity) noexcept
		{
			const SizeType firstNum = FirstSpanNum();
			const SizeType oldHead = HeadIdx;
			const SizeType lastHead = capacity - Num;
			// The high span of a wrapped ring follows the new boundary. The low span stays put.
			// Move left from the front or right from the back so every destination slot is uninitialized.
			const SizeType newHead = firstNum < Num ? capacity - firstNum : SMathOps::Min(oldHead, lastHead);
			if (newHead < oldHead)
			{
				for (SizeType idx = 0; idx < firstNum; ++idx)
				{
					MoveSlot(newHead + idx, oldHead + idx);
				}
			}
			else if (newHead > oldHead)
			{
				for (SizeType idx = firstNum; idx > 0; --idx)
				{
					MoveSlot(newHead + (idx - 1), oldHead + (idx - 1));
				}
			}
			HeadIdx = newHead;
		}

		KOR_FORCEINLINE void MoveSlot(SizeType dest, SizeType source) noexcept
		{
			SMemoryOps::MoveConstruct(Data + dest, Data + source);
			SMemoryOps::Destruct(Data + source);
		}
	};

	// A logical index into the deque, resolved to a physical slot on dereference.
	template<typename DequeT, typename AccessT>
	class TDequeIterator
	{
		friend DequeT;

	public:
		using SizeType = typename DequeT::SizeType;

		TDequeIterator() noexcept = default;

		KOR_FORCEINLINE AccessT& operator*() const noexcept { return (*_deque)[_idx]; }
		KOR_FORCEINLINE AccessT* operator->() const noexcept { return KOR_NAMESPACE::AddressOf(operator*()); }

		KOR_FORCEINLINE TDequeIterator& operator++() noexcept
		{
			++_idx;
			return *this;
		}

		KOR_FORCEINLINE TDequeIterator operator++(int) noexcept
		{
			TDequeIterator previous = *this;
			++*this;
			return previous;
		}

		bool operator==(const TDequeIterator& other) const noexcept = default;

	private:
		KOR_FORCEINLINE TDequeIterator(DequeT& deque, SizeType idx) noexcept
			: _deque(&deque), _idx(idx)
		{}

		DequeT* _deque = nullptr;
		SizeType _idx = 0;
	};
}

KOR_NAMESPACE_END
