// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/TypeTrait/Category.h"
#include "Kor/TypeTrait/Macros/HasFieldCheck.h"
#include "Kor/TypeTrait/Qualifier.h"
#include "Kor/TypeTrait/Relationship.h"
#include "Kor/Utility/Forward.h"

KOR_NAMESPACE_BEGIN

namespace Detail::Memory
{
	template<typename T>
	using TIteratorReference = decltype(*DeclVal<T&>());

	template<typename T>
	using TIteratorDifference = decltype(DeclVal<T&>() - DeclVal<T&>());

	template<typename T, typename = void>
	struct TIteratorSizeFromDifference : TType<void> {};

	template<typename T>
	struct TIteratorSizeFromDifference<T, TVoid<TIteratorDifference<T>>> : TClean<TIteratorDifference<T>> {};

	KOR_DEFINE_GET_TYPE_TRAIT(TIteratorSize, SizeType, typename TIteratorSizeFromDifference<T>::Type)

	// The operations used by a range-for with matching iterator and end types.
	template<typename T>
	concept IsIterator_C = requires(T& it, T& end)
	{
		requires !IsVoid_V<TIteratorReference<T>>;
		++it;
		(it != end) ? 0 : 1;
	};

	template<typename T>
	inline constexpr bool CanSelfStop_V = !IsPointer_V<T> && IsCastable_V<T&, bool>;

	template<typename T>
	inline constexpr bool IsContiguousIterator_V = IsPointer_V<T> || requires
	{
		requires TBoolValue<static_cast<bool>(T::IsContiguous)>::Value;
	};

	template<typename T>
	inline constexpr bool IsRandomAccessIterator_V = IsContiguousIterator_V<T> || requires
	{
		requires TBoolValue<static_cast<bool>(T::IsRandomAccess)>::Value;
	};
}

KOR_NAMESPACE_END
