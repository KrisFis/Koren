// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

KOR_NAMESPACE_BEGIN

// [Is Reference]
// * Checks whether provided type is reference

#if KOR_HAS_BUILTIN(__is_reference)
template<typename T>
inline constexpr bool IsReference_V = __is_reference(T);
#else
template<typename T> inline constexpr bool IsReference_V = false;
template<typename T> inline constexpr bool IsReference_V<T&> = true;
template<typename T> inline constexpr bool IsReference_V<T&&> = true;
#endif

template<typename T>
struct TIsReference : TBoolValue<IsReference_V<T>> {};

// [Is LValue]
// * Checks whether provided type is lvalue reference

#if KOR_HAS_BUILTIN(__is_lvalue_reference)
template<typename T>
inline constexpr bool IsLValue_V = __is_lvalue_reference(T);
#else
template<typename T> inline constexpr bool IsLValue_V = false;
template<typename T> inline constexpr bool IsLValue_V<T&> = true;
#endif

template<typename T>
struct TIsLValue : TBoolValue<IsLValue_V<T>> {};

// [Is RValue]
// * Checks whether provided type is rvalue reference

#if KOR_HAS_BUILTIN(__is_rvalue_reference)
template<typename T>
inline constexpr bool IsRValue_V = __is_rvalue_reference(T);
#else
template<typename T> inline constexpr bool IsRValue_V = false;
template<typename T> inline constexpr bool IsRValue_V<T&&> = true;
#endif

template<typename T>
struct TIsRValue : TBoolValue<IsRValue_V<T>> {};

// [Remove reference]
// * Removes reference from type

template<typename T> struct TRemoveReference : TType<T> {};
template<typename T> struct TRemoveReference<T&> : TType<T> {};
template<typename T> struct TRemoveReference<T&&> : TType<T> {};

// [Is Const]
// * Checks whether provided type is const, volatile or both

#if KOR_HAS_BUILTIN(__is_const) && KOR_HAS_BUILTIN(__is_volatile)
template<typename T>
inline constexpr bool IsConst_V = __is_const(T) || __is_volatile(T);
#else
template<typename T> inline constexpr bool IsConst_V = false;
template<typename T> inline constexpr bool IsConst_V<const T> = true;
template<typename T> inline constexpr bool IsConst_V<volatile T> = true;
template<typename T> inline constexpr bool IsConst_V<const volatile T> = true;
#endif

template<typename T>
struct TIsConst : TBoolValue<IsConst_V<T>> {};

// [Remove Const]
// * Removes "const" and "volatile" from type

template<typename T> struct TRemoveConst : TType<T> {};
template<typename T> struct TRemoveConst<const T> : TType<T> {};
template<typename T> struct TRemoveConst<volatile T> : TType<T> {};
template<typename T> struct TRemoveConst<const volatile T> : TType<T> {};

// [Clean]
// * Removes const, volatile and reference from provided type
// * Essentially stripping all qualifiers related to template passing
// * NOTE: does not decay arrays or functions - see Decay.h for TDecay

template<typename T> struct TClean
	: TType<typename TRemoveConst<typename TRemoveReference<T>::Type>::Type>
{};

// [Is Clean]
// * Checks if type is clean type (no qualifiers)

template<typename T>
inline constexpr bool IsClean_V = !IsConst_V<T> && !IsReference_V<T>;

template<typename T>
struct TIsClean : TBoolValue<IsClean_V<T>> {};

KOR_NAMESPACE_END
