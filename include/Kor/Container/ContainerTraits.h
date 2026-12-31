// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Container/Detail/ContainerTraitsDetail.h"
#include "Kor/Memory/IteratorTraits.h"
#include "Kor/TypeTrait/Qualifier.h"

KOR_NAMESPACE_BEGIN

// [ Is Container ]
// Checks for a non-void logical element type, an integral size type, and matching begin and end
// iterator types on both mutable and const instances after removing references and top-level cv-qualifiers.
// Unqualified `NumOf(const T&)` must return the logical element count as exactly `SizeType`.
// An opt-in `IsContiguous` container must dereference both iterator types to lvalues of the logical
// element type, with optional cv-qualification. Unqualified `DataOf` on mutable and const instances must
// return the corresponding raw pointers, preserving the qualifiers of each iterator's referent.

template<typename T>
concept IsContainer_C = Detail::Container::IsContainer_C<typename TClean<T>::Type>;

template<typename T>
inline constexpr bool IsContainer_V = IsContainer_C<T>;

template<typename T>
struct TIsContainer : TBoolValue<IsContainer_V<T>> {};

// [ TContainerTraits ]
// Exposes the types and capabilities of a type satisfying `IsContainer_C`.

template<IsContainer_C T>
struct TContainerTraits
{
	// Types
	// -------------------------------------------------------------------------

	using ContainerType = typename TClean<T>::Type;

	// Logical element exposed by iteration, such as bool for a packed bit array.
	using ElementType = typename ContainerType::ElementType;

	// Type used for logical element counts and indices.
	using SizeType = typename ContainerType::SizeType;

	// Iterator types
	// -------------------------------------------------------------------------

	using IteratorType = Detail::Container::TIterator<ContainerType>;
	using ConstIteratorType = Detail::Container::TIterator<const ContainerType>;

	// Dereference results may be references or proxy values.
	using ReferenceType = typename TIteratorTraits<IteratorType>::ReferenceType;
	using ConstReferenceType = typename TIteratorTraits<ConstIteratorType>::ReferenceType;

	// Allocator types
	// -------------------------------------------------------------------------

	// Each alias uses the container's declaration when present and defaults to void.
	using AllocatorFamilyType = typename Detail::Container::TAllocatorFamily<ContainerType>::Type;
	using AllocatorType = typename Detail::Container::TAllocator<ContainerType>::Type;

	// Capability flags
	// -------------------------------------------------------------------------

	enum
	{
		// Opt-in guarantee that DataOf points to the adjacent logical elements visited by iteration.
		IsContiguous = Detail::Container::IsContiguous_V<ContainerType>,
	};
};

KOR_NAMESPACE_END
