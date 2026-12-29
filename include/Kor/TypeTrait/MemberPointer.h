// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/TypeTrait/Qualifier.h"

KOR_NAMESPACE_BEGIN

// [Member Pointer Outer]
// * Gets member pointer outer from provided member pointer

template<typename T> struct TMemberPointerOuter : TType<T> {};
template<typename T, typename C> struct TMemberPointerOuter<T C::*> : TType<T> {};

// [Member Pointer Base]
// * Gets member pointer base/outer from provided member pointer

template<typename T> struct TMemberPointerBase : TType<void> {};
template<typename T, typename C> struct TMemberPointerBase<T C::*> : TType<C> {};

// [Is Member Pointer]
// * Checks whether provided type is a member pointer
// * Member pointers are pointers to members in format 'member_type member_parent_class::*'

#if KOR_HAS_BUILTIN(__is_member_pointer)
template<typename T>
inline constexpr bool IsMemberPointer_V = __is_member_pointer(T) && !IsConst_V<T>;
#else
template<typename T> inline constexpr bool IsMemberPointer_V = false;
template<typename T, typename C> inline constexpr bool IsMemberPointer_V<T C::*> = true;
#endif

template<typename T>
struct TIsMemberPointer : TBoolValue<IsMemberPointer_V<T>> {};

KOR_NAMESPACE_END
