// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Memory/Detail/AllocatorTraitsDetail.h"
#include "Kor/TypeTrait/Decay.h"
#include "Kor/Utility/SizeAlignOf.h"

KOR_NAMESPACE_BEGIN

// [ Is Allocator Family ]
// Checks for a non-void `SizeType` and at least one non-void allocator type, `Untyped` or `Typed<uint8>`.
// * `TAllocatorFamilyTraits` validates each allocator type when its `Type` is resolved.

template<typename FamilyT>
concept IsAllocatorFamily_C = Detail::Allocator::IsAllocatorFamily_C<FamilyT>;

template<typename FamilyT>
inline constexpr bool IsAllocatorFamily_V = IsAllocatorFamily_C<FamilyT>;

template<typename FamilyT>
struct TIsAllocatorFamily : TBoolValue<IsAllocatorFamily_V<FamilyT>> {};

// [ Is Allocator ]
// Checks for `Allocate` with one or two parameters, an integral first parameter, and a pointer return type.
// * Checks calls to `Allocate(count)` and `Deallocate(ptr)`, adding a `uint32` alignment argument to both
//   calls when `Allocate` takes two parameters.
// * For the full allocator contract, see `Allocator.h`.

template<typename AllocatorT>
concept IsAllocator_C = Detail::Allocator::IsAllocator_C<AllocatorT>;

template<typename AllocatorT>
inline constexpr bool IsAllocator_V = IsAllocator_C<AllocatorT>;

template<typename AllocatorT>
struct TIsAllocator : TBoolValue<IsAllocator_V<AllocatorT>> {};

// [ TAllocatorFamilyTraits ]
// Exposes the shared size type and resolves allocator types for a family satisfying `IsAllocatorFamily_C`.

template<IsAllocatorFamily_C FamilyT>
struct TAllocatorFamilyTraits
{
	// Types
	// -------------------------------------------------------------------------

	// Type the family declares for sizes and counts.
	using SizeType = typename FamilyT::SizeType;

	// Allocator types
	// -------------------------------------------------------------------------

	// `UntypedAllocator::Type` resolves to the family's raw byte allocator.
	// * Triggers a static assertion on resolution if the allocator is missing, `void`, or fails `IsAllocator_C`.
	struct UntypedAllocator : TType<typename Detail::Allocator::TUntypedOfValidated<FamilyT>::Type> {};

	// `TypedAllocator<ElementT>::Type` resolves to the family's allocator for `ElementT` objects.
	// * Triggers a static assertion on resolution if the allocator is missing, `void`, or fails `IsAllocator_C`.
	template<typename ElementT>
	using TypedAllocator = typename Detail::Allocator::TTypedOfValidated<FamilyT, ElementT>;
};

// [ TAllocatorTraits ]
// Exposes the types, element layout, and capabilities of a type satisfying `IsAllocator_C`.

template<IsAllocator_C T>
struct TAllocatorTraits
{
	// Types
	// -------------------------------------------------------------------------

	// First parameter type of `Allocate`, used for element counts or byte counts for untyped allocators.
	using SizeType = Detail::Allocator::TAllocateSizeType<T>;

	// Pointer type returned by `Allocate`.
	using PointerType = Detail::Allocator::TAllocatePointerType<T>;

	// Concrete allocator type supplied as `T`.
	using AllocatorType = T;

	// Type pointed to by `PointerType`. Untyped allocators use `void`.
	using ElementType = TRemovePointer<PointerType>::Type;

	// Element layout
	// -------------------------------------------------------------------------

	// Default alignment in bytes, `alignof(ElementType)` for typed allocators or `KOR_DEFAULT_HEAP_ALIGNMENT` otherwise.
	static constexpr uint32 ElementAlignment = AlignOf<ElementType, KOR_DEFAULT_HEAP_ALIGNMENT>();

	// Bytes per element, `sizeof(ElementType)` for typed allocators or `1` for untyped allocators.
	static constexpr uint32 ElementSize = SizeOf<ElementType, 1>();

	// Capability flags
	// * Optional operations are checked with the same alignment argument convention as `Allocate`.
	// -------------------------------------------------------------------------

	enum
	{
		// True if `Allocate` takes a second parameter and allocator operations pass alignment explicitly.
		NeedsAlignment = Detail::Allocator::NeedsAlignment_V<T>,

		// True if `Reallocate` is callable and its result converts to `PointerType`.
		SupportsReallocate = Detail::Allocator::SupportsReallocate_V<T>,

		// True if `CalculateGrow` is callable and its result converts to `SizeType`.
		SupportsGrowPolicy = Detail::Allocator::SupportsGrowPolicy_V<T>,

		// True if `CalculateShrink` is callable and its result converts to `SizeType`.
		SupportsShrinkPolicy = Detail::Allocator::SupportsShrinkPolicy_V<T>,

		// True if allocator is stateful or when `IteratorType::IsStateful` casts to `true` at compile time.
		IsStateful = IsEmpty_V<AllocatorType>,

		// True if `ElementType` differs from `void`, indicating object storage.
		IsTyped = !IsVoid_V<ElementType>,

		// True if `IsTyped` is false, indicating raw byte storage.
		IsUntyped = !IsTyped,
	};
};

KOR_NAMESPACE_END
