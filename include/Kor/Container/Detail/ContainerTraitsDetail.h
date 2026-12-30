// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Memory/IteratorTraits.h"
#include "Kor/TypeTrait/Composite.h"
#include "Kor/TypeTrait/Macros/HasFieldCheck.h"
#include "Kor/TypeTrait/Qualifier.h"
#include "Kor/TypeTrait/Relationship.h"
#include "Kor/Utility/Forward.h"

KOR_NAMESPACE_BEGIN

namespace Detail::Container
{
	template<typename T>
	using TIterator = typename TClean<decltype(DeclVal<T&>().begin())>::Type;

	template<typename T>
	using TEndIterator = typename TClean<decltype(DeclVal<T&>().end())>::Type;

	template<typename T>
	concept IsIterable_C = requires(T& container)
	{
		{ container.begin() } -> IsIterator_C;
		{ container.end() } -> IsIterator_C;
		requires IsSame_V<TIterator<T>, TEndIterator<T>>;
	};

	template<typename T>
	concept IsContainer_C = requires
	{
		typename T::ElementType;
		typename T::SizeType;
		requires !IsVoid_V<typename TClean<typename T::ElementType>::Type>;
		requires IsIntegral_V<typename T::SizeType>;
		requires IsIterable_C<T>;
		requires IsIterable_C<const T>;
	};

	KOR_DEFINE_GET_TYPE_TRAIT(TAllocatorFamily, AllocatorFamilyType, void)
	KOR_DEFINE_GET_TYPE_TRAIT(TAllocator, AllocatorType, void)

	template<typename T>
	inline constexpr bool IsContiguous_V = requires
	{
		requires TBoolValue<static_cast<bool>(T::IsContiguous)>::Value;
	};
}

KOR_NAMESPACE_END
