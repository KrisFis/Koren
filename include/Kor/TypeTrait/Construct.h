// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/TypeTrait/Qualifier.h"

KOR_NAMESPACE_BEGIN

// Constructible
// -------------------------------------------------------------------------

// [Is constructible]
// * Checks whether specific type is constructible from specific types

template<typename T, typename... ArgTypes>
inline constexpr bool IsConstructible_V = __is_constructible(T, ArgTypes...);

template<typename T, typename... ArgTypes>
struct TIsConstructible : TBoolValue<IsConstructible_V<T, ArgTypes...>> {};

// [Is trivially constructible]
// * Checks whether specific type has trivial constructor from specific types

template<typename T, typename... ArgTypes>
inline constexpr bool IsTriviallyConstructible_V = __is_trivially_constructible(T, ArgTypes...);

template<typename T, typename... ArgTypes>
struct TIsTriviallyConstructible : TBoolValue<IsTriviallyConstructible_V<T, ArgTypes...>> {};

// [Is default constructible]
// * Checks whether specific type is default constructible

template<typename T>
inline constexpr bool IsDefaultConstructible_V = __is_constructible(T);

template<typename T>
struct TIsDefaultConstructible : TBoolValue<IsDefaultConstructible_V<T>> {};

// [Is trivially default constructible]
// * Checks whether specific type has trivial default constructor

template<typename T>
inline constexpr bool IsTriviallyDefaultConstructible_V = __is_trivially_constructible(T);

template<typename T>
struct TIsTriviallyDefaultConstructible : TBoolValue<IsTriviallyDefaultConstructible_V<T>> {};

// [Is copy constructible]
// * Checks whether specific type is copy constructible

template<typename T>
inline constexpr bool IsCopyConstructible_V = IsConstructible_V<T, const typename TClean<T>::Type&>;

template<typename T>
struct TIsCopyConstructible : TBoolValue<IsCopyConstructible_V<T>> {};

// [Is trivially copy constructible]
// * Checks whether specific type has trivial copy constructor

template<typename T>
inline constexpr bool IsTriviallyCopyConstructible_V = IsTriviallyConstructible_V<T, const typename TClean<T>::Type&>;

template<typename T>
struct TIsTriviallyCopyConstructible : TBoolValue<IsTriviallyCopyConstructible_V<T>> {};

// [Is move constructible]
// * Checks whether specific type is move constructible

template<typename T>
inline constexpr bool IsMoveConstructible_V = IsConstructible_V<T, typename TClean<T>::Type&&>;

template<typename T>
struct TIsMoveConstructible : TBoolValue<IsMoveConstructible_V<T>> {};

// [Is trivially move constructible]
// * Checks whether specific type has trivial move constructor

template<typename T>
inline constexpr bool IsTriviallyMoveConstructible_V = IsTriviallyConstructible_V<T, typename TClean<T>::Type&&>;

template<typename T>
struct TIsTriviallyMoveConstructible : TBoolValue<IsTriviallyMoveConstructible_V<T>> {};

// Assignable
// -------------------------------------------------------------------------

// [Is assignable]
// * Checks whether specific type is assignable from R

template<typename T, typename R>
inline constexpr bool IsAssignable_V = __is_assignable(T, R);

template<typename T, typename R>
struct TIsAssignable : TBoolValue<IsAssignable_V<T, R>> {};

// [Is trivially assignable]
// * Checks whether specific type is trivially assignable from R

template<typename T, typename R>
inline constexpr bool IsTriviallyAssignable_V = __is_trivially_assignable(T, R);

template<typename T, typename R>
struct TIsTriviallyAssignable : TBoolValue<IsTriviallyAssignable_V<T, R>> {};

// [Is copy assignable]
// * Checks whether specific is copy assignable

template<typename T>
inline constexpr bool IsCopyAssignable_V = IsAssignable_V<T, const typename TClean<T>::Type&>;

template<typename T>
struct TIsCopyAssignable : TBoolValue<IsCopyAssignable_V<T>> {};

// [Is trivially copy assignable]
// * Checks whether specific type is trivially copy assignable

template<typename T>
inline constexpr bool IsTriviallyCopyAssignable_V = IsTriviallyAssignable_V<T, const typename TClean<T>::Type&>;

template<typename T>
struct TIsTriviallyCopyAssignable : TBoolValue<IsTriviallyCopyAssignable_V<T>> {};

// [Is move assignable]
// * Checks whether specific type is move assignable

template<typename T>
inline constexpr bool IsMoveAssignable_V = IsAssignable_V<T, typename TClean<T>::Type&&>;

template<typename T>
struct TIsMoveAssignable : TBoolValue<IsMoveAssignable_V<T>> {};

// [Is trivially move assignable]
// * Checks whether specific type is trivially move assignable

template<typename T>
inline constexpr bool IsTriviallyMoveAssignable_V = IsTriviallyAssignable_V<T, typename TClean<T>::Type&&>;

template<typename T>
struct TIsTriviallyMoveAssignable : TBoolValue<IsTriviallyMoveAssignable_V<T>> {};

// Destructible
// -------------------------------------------------------------------------

// [Is trivially destructible]
// * Checks whether specific type has trivial destructor

#if KOR_COMPILER_GCC && !KOR_HAS_BUILTIN(__is_trivially_destructible)
template<typename T>
inline constexpr bool IsTriviallyDestructible_V = __has_trivial_destructor(T);
#else
template<typename T>
inline constexpr bool IsTriviallyDestructible_V = __is_trivially_destructible(T);
#endif

template<typename T>
struct TIsTriviallyDestructible : TBoolValue<IsTriviallyDestructible_V<T>> {};

// Copyable / Movable
// -------------------------------------------------------------------------

// [Is trivially copyable]
// * Checks whether specific type can be trivially copied

template<typename T>
inline constexpr bool IsTriviallyCopyable_V = __is_trivially_copyable(T);

template<typename T>
struct TIsTriviallyCopyable : TBoolValue<IsTriviallyCopyable_V<T>> {};

// [Is trivially movable]
// * Checks whether specific type can be trivially moved/relocated

#if KOR_HAS_BUILTIN(__builtin_is_cpp_trivially_relocatable)
template<typename T>
inline constexpr bool IsTriviallyMovable_V = __builtin_is_cpp_trivially_relocatable(T);
#else
template<typename T>
inline constexpr bool IsTriviallyMovable_V =
	IsTriviallyDestructible_V<T> &&
	IsTriviallyMoveConstructible_V<T> &&
	IsTriviallyMoveAssignable_V<T>;
#endif

template<typename T>
struct TIsTriviallyMovable : TBoolValue<IsTriviallyMovable_V<T>> {};

// [Is trivially relocatable]
// * Checks whether specific type can be trivially moved/relocated

template<typename T>
inline constexpr bool IsTriviallyRelocatable_V = IsTriviallyMovable_V<T>;

template<typename T>
struct TIsTriviallyRelocatable : TBoolValue<IsTriviallyRelocatable_V<T>> {};

KOR_NAMESPACE_END
