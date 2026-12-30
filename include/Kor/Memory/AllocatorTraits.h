// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Memory/Detail/AllocatorTraitsDetail.h"
#include "Kor/TypeTrait/Decay.h"
#include "Kor/Utility/SizeAlignOf.h"

KOR_NAMESPACE_BEGIN

// [Is Allocator Family]
// * Checks whether type follows AllocatorFamily concept

template<typename FamilyT>
concept IsAllocatorFamily_C = Detail::Allocator::IsAllocatorFamily_C<FamilyT>;

template<typename FamilyT>
inline constexpr bool IsAllocatorFamily_V = IsAllocatorFamily_C<FamilyT>;

template<typename FamilyT>
struct TIsAllocatorFamily : TBoolValue<IsAllocatorFamily_V<FamilyT>> {};

// [Is Allocator]
// * Checks whether type follows Allocator concept

template<typename AllocatorT>
concept IsAllocator_C = Detail::Allocator::IsAllocator_C<AllocatorT>;

template<typename AllocatorT>
inline constexpr bool IsAllocator_V = IsAllocator_C<AllocatorT>;

template<typename AllocatorT>
struct TIsAllocator : TBoolValue<IsAllocator_V<AllocatorT>> {};

// [Allocator Family Traits]
// * Traits for allocator family (not suitable for allocator)

template<IsAllocatorFamily_C FamilyT>
struct TAllocatorFamilyTraits
{
	// Size type used by the allocator family
	using SizeType = typename FamilyT::SizeType;

	// Get untyped allocator type lazily
	// * Asserts on resolve if allocator is not supported
	struct UntypedAllocator : TType<typename Detail::Allocator::TUntypedOfValidated<FamilyT>::Type> {};

	// Gets typed allocator type lazily
	// * Asserts on resolve if allocator is not supported
	template<typename ElementT>
	using TypedAllocator = typename Detail::Allocator::TTypedOfValidated<FamilyT, ElementT>;
};

// [Allocator Traits]
// * Traits for Allocator (not suitable for AllocatorFamily)

template<IsAllocator_C T>
struct TAllocatorTraits
{
	// Size type inferred from the first parameter of Allocate
	using SizeType = Detail::Allocator::TAllocateSizeType<T>;

	// Pointer type inferred from the return type of Allocate
	using PointerType = Detail::Allocator::TAllocatePointerType<T>;

	// Allocator type for ease of use
	using AllocatorType = T;

	// Allocator element type
	using ElementType = TRemovePointer<PointerType>::Type;

	// Default element alignment for allocator
	// * alignof(ElementType) for typed allocators, KOR_DEFAULT_HEAP_ALIGNMENT otherwise.
	static constexpr uint32 ElementAlignment = AlignOf<ElementType, KOR_DEFAULT_HEAP_ALIGNMENT>();

	// Default element size for allocator
	// * sizeof(ElementType) for typed allocators, 1 (bytes) otherwise
	static constexpr uint32 ElementSize = SizeOf<ElementType, 1>();

	enum
	{
		// Whether allocator allows "Alignment" parameter
		NeedsAlignment = Detail::Allocator::NeedsAlignment_V<T>,

		// Whether allocator exposes "Reallocate" method
		SupportsReallocate = Detail::Allocator::SupportsReallocate_V<T>,

		// Whether allocator exposed "CalculateGrow" method
		SupportsGrowPolicy = Detail::Allocator::SupportsGrowPolicy_V<T>,

		// Whether allocator exposed "CalculateShrink" method
		SupportsShrinkPolicy = Detail::Allocator::SupportsShrinkPolicy_V<T>,

		// Whether allocator is typed allocator
		IsTyped = !IsVoid_V<ElementType>,

		// Whether allocator is untyped/raw allocator
		IsUntyped = !IsTyped,
	};
};

KOR_NAMESPACE_END
