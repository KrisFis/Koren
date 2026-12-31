// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename T>
KOR_FORCEINLINE T* SAllocator::Typed<T>::Allocate(SizeType num, uint32 alignment) noexcept
{
	static constexpr usize elementSize = SizeOf<T, 1>();
	return (T*)SMemoryOps::Malloc(num * elementSize, alignment);
}

template<typename T>
KOR_FORCEINLINE T* SAllocator::Typed<T>::Reallocate(T* ptr, SizeType newNum, uint32 alignment) noexcept
{
	static constexpr usize elementSize = SizeOf<T, 1>();
	return (T*)SMemoryOps::Realloc((void*)ptr, newNum * elementSize, alignment);
}

template<typename T>
KOR_FORCEINLINE void SAllocator::Typed<T>::Deallocate(T* ptr, uint32 alignment) noexcept
{
	SMemoryOps::Free((void*)ptr, alignment);
}

template<typename SizeType>
inline SizeType SDefaultAllocationPolicy::CalculateGrow(SizeType newNum, SizeType oldNum, uint32 bytesPerElement, uint32 alignment) noexcept
{
	static constexpr SizeType INIT = 4;
	static constexpr SizeType PADDING = KOR_DEFAULT_HEAP_ALIGNMENT; // in elements
	static constexpr SizeType FACTOR_NUM = 3;
	static constexpr SizeType FACTOR_DEN = 8;

	KOR_ASSERT(bytesPerElement > 0);
	const uint64 limit = SMathOps::Min<uint64>(TLimits<SizeType>::Max, TLimits<usize>::Max / bytesPerElement);
	const uint64 n = (uint64)newNum;
	KOR_ASSERT(n <= limit);
	if (oldNum == 0 && newNum <= INIT) return (SizeType)SMathOps::Min<uint64>(INIT, limit);

	// Split the quotient and remainder so the factor also fits for 64-bit counts.
	const uint64 extra = (n / FACTOR_DEN) * FACTOR_NUM + (n % FACTOR_DEN) * FACTOR_NUM / FACTOR_DEN + PADDING;
	if (n >= limit || extra >= limit - n) return (SizeType)limit;
	return (SizeType)(n + extra);
}

template<typename SizeType>
inline SizeType SDefaultAllocationPolicy::CalculateShrink(SizeType newNum, SizeType oldNum, uint32 bytesPerElement, uint32 alignment) noexcept
{
	// num <= oldNum, so slack is oldNum - num
	const uint64 slack = (uint64)oldNum - (uint64)newNum;
	const uint64 slackBytes = slack * bytesPerElement;

	// Keep the block unless enough memory would be reclaimed
	return (slackBytes >= KOR_BUFFER_SIZE_LARGE) ? newNum : oldNum;
}
