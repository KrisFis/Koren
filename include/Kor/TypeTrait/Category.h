// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/TypeTrait/Qualifier.h"

KOR_NAMESPACE_BEGIN
// [Is Array]
// * Checks whether specific type is array

#if KOR_HAS_BUILTIN(__is_array)
template<typename T>
inline constexpr bool IsArray_V = __is_array(T);
#else
template<typename T> inline constexpr bool IsArray_V = false;
template<typename T> inline constexpr bool IsArray_V<T[]> = true;
template<typename T, usize N> inline constexpr bool IsArray_V<T[N]> = true;
#endif

template<typename T>
struct TIsArray : TBoolValue<IsArray_V<T>> {};

// [Is Function]
// * Checks whether specific type is a function type (any cv/ref/noexcept/varargs form)
// * Only function and reference types ignore const qualification, so excluding references leaves functions

#if KOR_HAS_BUILTIN(__is_function)
template<typename T>
inline constexpr bool IsFunction_V = __is_function(T);
#else
template<typename T>
inline constexpr bool IsFunction_V = !IsConst_V<const T> && !IsReference_V<T>;
#endif

template<typename T>
struct TIsFunction : TBoolValue<IsFunction_V<T>> {};

// [Is Nullptr]
// * Checks whether specific type is nullptr

template<typename T>
inline constexpr bool IsNullptr_V = IsSame_V<T, nulltype>;

template<typename T>
struct TIsNullptr : TBoolValue<IsNullptr_V<T>> {};

// [Is Void]
// * Checks whether specific type is void

template<typename T>
inline constexpr bool IsVoid_V = IsSame_V<T, void>;

template<typename T>
struct TIsVoid : TBoolValue<IsVoid_V<T>> {};

// [Is Bool]
// * Checks whether specific type is boolean type

template<typename T>
inline constexpr bool IsBool_V = IsSame_V<T, bool>;

template<typename T>
struct TIsBool : TBoolValue<IsBool_V<T>> {};

// [Is Floating]
// * Checks whether specific type is floating type
// * Floating types include float, double and long double

template<typename T> inline constexpr bool IsFloating_V = false;
template<> inline constexpr bool IsFloating_V<float> = true;
template<> inline constexpr bool IsFloating_V<double> = true;
template<> inline constexpr bool IsFloating_V<long double> = true;

template<typename T>
struct TIsFloating : TBoolValue<IsFloating_V<T>> {};

// [Is Character]
// * Checks whether specific type is character type
// * Includes native character types and the supported Unicode character types

template<typename T> inline constexpr bool IsCharacter_V = false;
template<> inline constexpr bool IsCharacter_V<achar> = true;
#if KOR_CHAR8_NATIVE
template<> inline constexpr bool IsCharacter_V<char8> = true;
#endif
template<> inline constexpr bool IsCharacter_V<wchar> = true;
template<> inline constexpr bool IsCharacter_V<char16> = true;
template<> inline constexpr bool IsCharacter_V<char32> = true;

template<typename T>
struct TIsCharacter : TBoolValue<IsCharacter_V<T>> {};

// [Is Integer]
// * Checks whether specific type is integer type
// * Integer types are: int8, int16, int32, int64, uint8, uint16, uint32, uint64

template<typename T> inline constexpr bool IsInteger_V = false;
template<> inline constexpr bool IsInteger_V<int8> = true;
template<> inline constexpr bool IsInteger_V<int16> = true;
template<> inline constexpr bool IsInteger_V<int32> = true;
template<> inline constexpr bool IsInteger_V<int64> = true;
template<> inline constexpr bool IsInteger_V<uint8> = true;
template<> inline constexpr bool IsInteger_V<uint16> = true;
template<> inline constexpr bool IsInteger_V<uint32> = true;
template<> inline constexpr bool IsInteger_V<uint64> = true;

template<typename T>
struct TIsInteger : TBoolValue<IsInteger_V<T>> {};

// [Is class type]
// * Checks whether specific type is class

template<typename T>
inline constexpr bool IsClass_V = __is_class(T);

template<typename T>
struct TIsClass : TBoolValue<IsClass_V<T>> {};

// [Is enum type]
// * Checks whether specific type is enum

template<typename T>
inline constexpr bool IsEnum_V = __is_enum(T);

template<typename T>
struct TIsEnum : TBoolValue<IsEnum_V<T>> {};

// [Is union type]
// * Checks whether specific type is union

template<typename T>
inline constexpr bool IsUnion_V = __is_union(T);

template<typename T>
struct TIsUnion : TBoolValue<IsUnion_V<T>> {};

// [Is Pointer]
// * Checks whether provided type is pointer
// * NOTE: does not match member pointers ('T C::*') - see MemberPointer.h for TIsMemberPointer

#if KOR_HAS_BUILTIN(__is_pointer)
template<typename T>
inline constexpr bool IsPointer_V = __is_pointer(T) && !IsConst_V<T>;
#else
template<typename T> inline constexpr bool IsPointer_V = false;
template<typename T> inline constexpr bool IsPointer_V<T*> = true;
#endif

template<typename T>
struct TIsPointer : TBoolValue<IsPointer_V<T>> {};

KOR_NAMESPACE_END
