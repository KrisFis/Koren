// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/TypeTrait/Category.h"
#include "Kor/TypeTrait/Detail/RelationshipHelper.h"
#include "Kor/Utility/Forward.h"

KOR_NAMESPACE_BEGIN

// [Is Base Of \ Is Derived From]
// * Checks whether specific type is base of other type

template<typename BaseT, typename DerivedT>
inline constexpr bool IsBaseOf_V = __is_base_of(BaseT, DerivedT);

template<typename BaseT, typename DerivedT>
struct TIsBaseOf : TBoolValue<IsBaseOf_V<BaseT, DerivedT>> {};

template<typename DerivedT, typename BaseT>
inline constexpr bool IsDerivedFrom_V = IsBaseOf_V<BaseT, DerivedT>;

template<typename DerivedT, typename BaseT>
using TIsDerivedFrom = TIsBaseOf<BaseT, DerivedT>;

// [Is Castable]
// * Checks whether specific type `From` could be casted to type `To`
// * Cast means explicit AND implicit cast

template<typename From, typename To, typename = void> inline constexpr bool IsCastable_V = false;
template<typename From, typename To>
inline constexpr bool IsCastable_V<From, To, TVoid<decltype(static_cast<To>(DeclVal<From>()))>> = true;

template<typename From, typename To>
struct TIsCastable : TBoolValue<IsCastable_V<From, To>> {};

// [Is Convertible]
// * Checks whether From can be implicitly converted to To.

template<typename From, typename To>
inline constexpr bool IsConvertible_V = [] {
	// Only unqualified void converts to itself in Koren.
	if constexpr (IsSame_V<const volatile From, const volatile void> ||
	              IsSame_V<const volatile To, const volatile void>)
		return IsVoid_V<From> && IsVoid_V<To>;
	else if constexpr (IsArray_V<To> || IsFunction_V<To>)
		// Preserve parameter adjustment for array and function destinations.
		return Detail::CanPassArgument_V<From, To>;
	else
#if KOR_HAS_BUILTIN(__is_convertible)
		return __is_convertible(From, To);
#elif KOR_COMPILER_MSVC || KOR_HAS_BUILTIN(__is_convertible_to)
		return __is_convertible_to(From, To);
#else
		return Detail::CanPassArgument_V<From, To>;
#endif
}();

template<typename From, typename To>
struct TIsConvertible : TBoolValue<IsConvertible_V<From, To>> {};

KOR_NAMESPACE_END
