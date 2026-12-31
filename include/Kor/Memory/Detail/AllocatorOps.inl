// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename AllocatorT>
KOR_FORCEINLINE typename TAllocatorOps<AllocatorT>::PointerType TAllocatorOps<AllocatorT>::Allocate(
	AllocatorType& allocator,
	SizeType capacity,
	uint32 alignment) noexcept
{
	KOR_ASSERT(capacity >= 0 && (uint64)capacity <= TLimits<usize>::Max / ElementSize);
	if constexpr (Traits::NeedsAlignment) { return allocator.Allocate(capacity, alignment); }
	else { return allocator.Allocate(capacity); }
}

template<typename AllocatorT>
KOR_FORCEINLINE typename TAllocatorOps<AllocatorT>::PointerType TAllocatorOps<AllocatorT>::Reallocate(
	AllocatorType& allocator,
	PointerType ptr,
	SizeType newCapacity,
	uint32 alignment) noexcept
{
	KOR_ASSERT(newCapacity >= 0 && (uint64)newCapacity <= TLimits<usize>::Max / ElementSize);
	static_assert(Traits::SupportsReallocate,
	              "Allocator does not support Reallocate. "
	              "Prefer `ReallocateWithFallback(allocator, ptr, newCapacity, numToPreserve, alignment)`");

	if constexpr (Traits::NeedsAlignment) { return allocator.Reallocate(ptr, newCapacity, alignment); }
	else { return allocator.Reallocate(ptr, newCapacity); }
}

template<typename AllocatorT>
typename TAllocatorOps<AllocatorT>::PointerType TAllocatorOps<AllocatorT>::ReallocateWithFallback(
	AllocatorType& allocator,
	PointerType ptr,
	SizeType newCapacity,
	SizeType numToPreserve,
	uint32 alignment) noexcept
{
	KOR_ASSERT(numToPreserve >= 0);
	if constexpr (Traits::SupportsReallocate)
	{
		return Reallocate(allocator, ptr, newCapacity, alignment);
	}
	else if (numToPreserve > 0)
	{
		PointerType newData = Allocate(allocator, newCapacity, alignment);
		KOR_ASSERT(newData);

		if (newData == ptr) return newData;
		const usize count = (usize)SMathOps::Min(numToPreserve, newCapacity);
		SPlatformMemoryOps::Move(newData, ptr, count * ElementSize);
		Deallocate(allocator, ptr, alignment);

		return newData;
	}
	else
	{
		if (ptr) Deallocate(allocator, ptr, alignment);
		return Allocate(allocator, newCapacity, alignment);
	}
}

template<typename AllocatorT>
typename TAllocatorOps<AllocatorT>::PointerType TAllocatorOps<AllocatorT>::ReallocateConstructed(
	AllocatorType& allocator,
	PointerType ptr,
	SizeType newCapacity,
	SizeType oldCapacity,
	SizeType oldConstructed,
	uint32 alignment) noexcept
{
	KOR_ASSERT(oldConstructed >= 0 && oldConstructed <= oldCapacity);
	if constexpr (!Traits::IsTyped)
	{
		return ReallocateWithFallback(allocator, ptr, newCapacity, oldConstructed, alignment);
	}
	else // Traits::IsTyped
	{
		if constexpr (IsTriviallyRelocatable_V<ElementType>)
		{
			if (newCapacity < oldConstructed)
			{
				SMemoryOps::Destruct(ptr + newCapacity, oldConstructed - newCapacity);
				oldConstructed = newCapacity;
			}

			return ReallocateWithFallback(allocator, ptr, newCapacity, oldConstructed, alignment);
		}
		else if (oldConstructed > 0)
		{
			PointerType newData = Allocate(allocator, newCapacity, alignment);
			KOR_ASSERT(newData);

			if (newData == ptr)
			{
				if (newCapacity < oldConstructed)
				{
					SMemoryOps::Destruct(ptr + newCapacity, oldConstructed - newCapacity);
				}
				return newData;
			}

			SMemoryOps::MoveConstruct(newData, ptr, SMathOps::Min(oldConstructed, newCapacity));
			DeallocateConstructed(allocator, ptr, oldConstructed, alignment);

			return newData;
		}
		else
		{
			if (oldCapacity > 0) Deallocate(allocator, ptr, alignment);
			return Allocate(allocator, newCapacity, alignment);
		}
	}
}

template<typename AllocatorT>
KOR_FORCEINLINE void TAllocatorOps<AllocatorT>::Deallocate(
	AllocatorType& allocator,
	PointerType ptr,
	uint32 alignment) noexcept
{
	if constexpr (Traits::NeedsAlignment) allocator.Deallocate(ptr, alignment);
	else allocator.Deallocate(ptr);
}

template<typename AllocatorT>
void TAllocatorOps<AllocatorT>::DeallocateConstructed(
	AllocatorType& allocator,
	PointerType ptr,
	SizeType numConstructed,
	uint32 alignment) noexcept
{
	if (numConstructed > 0)
	{
		SMemoryOps::Destruct(ptr, numConstructed);
	}

	Deallocate(allocator, ptr, alignment);
}

template<typename AllocatorT>
typename TAllocatorOps<AllocatorT>::SizeType TAllocatorOps<AllocatorT>::CalculateGrow(
	AllocatorType& allocator,
	SizeType newCapacity,
	SizeType oldCapacity,
	uint32 alignment) noexcept
{
	KOR_ASSERT(newCapacity >= oldCapacity);

	if (newCapacity == oldCapacity)
	{
		return oldCapacity;
	}

	SizeType result;
	if constexpr (Traits::SupportsGrowPolicy)
	{
		if constexpr (Traits::NeedsAlignment) result = allocator.CalculateGrow(newCapacity, oldCapacity, alignment);
		else result = allocator.CalculateGrow(newCapacity, oldCapacity);
	}
	else
	{
		result = SDefaultAllocationPolicy::CalculateGrow(newCapacity, oldCapacity, ElementSize, ElementAlignment);
	}

	// never less than requested
	return SMathOps::Max(result, newCapacity);
}

template<typename AllocatorT>
typename TAllocatorOps<AllocatorT>::SizeType TAllocatorOps<AllocatorT>::CalculateShrink(
	AllocatorType& allocator,
	SizeType newCapacity,
	SizeType oldCapacity,
	uint32 alignment) noexcept
{
	KOR_ASSERT(newCapacity <= oldCapacity);

	if (newCapacity == oldCapacity)
	{
		return oldCapacity;
	}

	SizeType result;
	if constexpr (Traits::SupportsShrinkPolicy)
	{
		if constexpr (Traits::NeedsAlignment) result = allocator.CalculateShrink(newCapacity, oldCapacity, alignment);
		else result = allocator.CalculateShrink(newCapacity, oldCapacity);
	}
	else
	{
		result = SDefaultAllocationPolicy::CalculateShrink(newCapacity, oldCapacity, ElementSize, ElementAlignment);
	}

	// never below requested, never above current
	return SMathOps::Clamp(result, newCapacity, oldCapacity);
}
