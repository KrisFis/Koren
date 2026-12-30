// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Memory/Detail/IteratorTraitsDetail.h"
#include "Kor/TypeTrait/Qualifier.h"

KOR_NAMESPACE_BEGIN

// [ Is Iterator ]
// Checks the operations used by a range-for with a same-type end after stripping references and top-level cv-qualifiers.
// * `*it` must produce a non-void result, `++it` must be valid, and `it != end` must be usable as a condition.
//
template<typename T>
concept IsIterator_C = Detail::Memory::IsIterator_C<typename TClean<T>::Type>;

template<typename T>
inline constexpr bool IsIterator_V = IsIterator_C<T>;

template<typename T>
struct TIsIterator : TBoolValue<IsIterator_V<T>> {};

// [ TIteratorTraits ]
// Exposes the dereference result, element and size types, and capabilities of a type satisfying `IsIterator_C`.
//
template<IsIterator_C T>
struct TIteratorTraits
{
	// Types
	// -------------------------------------------------------------------------

	// `T` with references and top-level cv-qualifiers removed.
	using IteratorType = typename TClean<T>::Type;

	// Exact result type of dereferencing an `IteratorType` lvalue, which may be a reference or a proxy value.
	using ReferenceType = Detail::Memory::TIteratorReference<IteratorType>;

	// `IteratorType::SizeType` if available, otherwise the cleaned result type of subtracting two iterator lvalues.
	// * The subtraction fallback strips references and cv-qualifiers. If subtraction is unavailable, it yields `void`.
	using SizeType = typename Detail::Memory::TIteratorSize<IteratorType>::Type;

	// Capability flags
	// -------------------------------------------------------------------------

	enum
	{
		// True if `static_cast<bool>(it)` is valid for a non-pointer iterator lvalue, for use as a loop condition.
		CanSelfStop = Detail::Memory::CanSelfStop_V<IteratorType>,

		// True for contiguous iterators or when `IteratorType::IsRandomAccess` casts to `true` at compile time.
		// * Advertises constant-time offset arithmetic, signed distance, and subscripting.
		IsRandomAccess = Detail::Memory::IsRandomAccessIterator_V<IteratorType>,

		// True for raw pointers or when `IteratorType::IsContiguous` casts to `true` at compile time.
		// * Advertises random access to adjacent element objects by lvalue reference.
		IsContiguous = Detail::Memory::IsContiguousIterator_V<IteratorType>,
	};
};

KOR_NAMESPACE_END
