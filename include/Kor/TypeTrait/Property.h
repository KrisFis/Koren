// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/TypeTrait/Composite.h"
#include "Kor/Utility/Forward.h"

KOR_NAMESPACE_BEGIN

// [Is empty type]
// * Checks whether specific type is empty
// ** has no non-static members/fields and if so, then each is bit-fields of zero length
// ** this check is applied to each base class, if everything passes with true, then result is true

template<typename T>
inline constexpr bool IsEmpty_V = __is_empty(T);

template<typename T>
struct TIsEmpty : TBoolValue<IsEmpty_V<T>> {};

// [Is abstract type]
// * Checks whether specific type is abstract

template<typename T>
inline constexpr bool IsAbstract_V = __is_abstract(T);

template<typename T>
struct TIsAbstract : TBoolValue<IsAbstract_V<T>> {};

// [Is POD type]
// * Checks whether specific type is POD (C-lang compatible type)

template<typename T>
inline constexpr bool IsPOD_V = __is_pod(T);

template<typename T>
struct TIsPOD : TBoolValue<IsPOD_V<T>> {};

// [Is signed type]
// * Checks whether specific type is signed type

template<typename T>
inline constexpr bool IsSigned_V = [] {
	static_assert(IsArithmetic_V<T>, "IsSigned_V is only valid for arithmetic types");
#if KOR_HAS_BUILTIN(__is_signed)
	return __is_signed(T);
#else
	return T(-1) < T(0);
#endif
}();

template<typename T>
struct TIsSigned : TBoolValue<IsSigned_V<T>> {};

// [Is unsigned type]
// * Checks whether specific type is unsigned type

template<typename T>
inline constexpr bool IsUnsigned_V = !IsSigned_V<T>;

template<typename T>
struct TIsUnsigned : TBoolValue<IsUnsigned_V<T>> {};

// [Has virtual destructor]
// * Checks whether specific type has virtual destructor

template<typename T>
inline constexpr bool HasVirtualDestructor_V = __has_virtual_destructor(T);

template<typename T>
struct THasVirtualDestructor : TBoolValue<HasVirtualDestructor_V<T>> {};

// [Is Complete]
// * Checks whether specific type is complete type

template<typename T, typename = void> inline constexpr bool IsComplete_V = false;
template<typename T> inline constexpr bool IsComplete_V<T, TVoid<decltype(sizeof(T))>> = true;

template<typename T, typename SFINAE = void>
struct TIsComplete : TBoolValue<IsComplete_V<T, SFINAE>> {};

// [Has equal operator]
// * Checks whether specific type has equal operator (operator==(T,T))
// * Does not check what operator returns

template<typename T, typename = void> inline constexpr bool HasEqualOperator_V = false;
template<typename T> inline constexpr bool HasEqualOperator_V<T, TVoid<decltype(DeclVal<T>() == DeclVal<T>())>> = true;

template<typename T, typename SFINAE = void>
struct THasEqualOperator : TBoolValue<HasEqualOperator_V<T, SFINAE>> {};

// [Has Dereference]
// * Checks whether specific type has dereference operator (operator*())
// * Does not check what operator returns

template<typename T, typename = void> inline constexpr bool HasDereferenceOperator_V = false;
template<typename T> inline constexpr bool HasDereferenceOperator_V<T, TVoid<decltype(*DeclVal<T>())>> = true;

template<typename T, typename SFINAE = void>
struct THasDereferenceOperator : TBoolValue<HasDereferenceOperator_V<T, SFINAE>> {};

KOR_NAMESPACE_END
