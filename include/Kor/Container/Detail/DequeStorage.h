// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"
#include "Kor/Memory/AllocatorTraits.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	// ASSUMES `idx` value is never going to exceed twice the `range` value
	template<typename SizeT>
	KOR_FORCEINLINE static SizeT WrapIndex(SizeT idx, SizeT range)
	{
		return (idx < range) ? idx : idx - range;
	}

	template<typename ElementT, typename AllocatorT>
	class TDequeStorage
	{
		KOR_DISABLE_COPY_AND_MOVE(TDequeStorage)

	public:
		using ElementType = ElementT;
		using AllocatorType = AllocatorT;

		using AllocatorTraits = TAllocatorTraits<AllocatorT>;
		using AllocatorOps = TAllocatorOps<AllocatorType>;
		using SizeType = typename AllocatorTraits::SizeType;

		// Properties
		// -------------------------------------------------------------------------

		AllocatorType Allocator;

		ElementType* Data;

		SizeType Num;

		SizeType ReservedNum;

		SizeType HeadIdx;
	};

	template<typename DequeT, typename AccessT>
	class TDequeIterator
	{
		friend class TDeque;

	public:
		using SizeType = typename DequeT::SizeType;

		TDequeIterator() noexcept;

		AccessT& operator*() const noexcept;
		AccessT* operator->() const noexcept;
		TDequeIterator& operator++() noexcept;
		TDequeIterator operator++(int) noexcept;
		bool operator==(const TDequeIterator& other) const noexcept;
		bool operator!=(const TDequeIterator& other) const noexcept;

	private:
		TDequeIterator(DequeT& deque, SizeType idx) noexcept;
	};
}

KOR_NAMESPACE_END