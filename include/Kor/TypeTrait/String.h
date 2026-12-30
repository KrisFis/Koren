// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/TypeTrait/Category.h"

KOR_NAMESPACE_BEGIN

// [Is Character Unicode]
// * Character test whether type is unicode character type
// * Unicode types are: char8, char16, char32 and wchar

template<typename T>
struct TIsCharacterUnicode : SFalseValue {};
#if KOR_CHAR8_NATIVE
template<> struct TIsCharacterUnicode<char8> : STrueValue {};
#endif
template<> struct TIsCharacterUnicode<char16> : STrueValue {};
template<> struct TIsCharacterUnicode<char32> : STrueValue {};
template<> struct TIsCharacterUnicode<wchar> : STrueValue {};

// [Is Character Fixed Width]
// * Character test whether type is fixed-width type
// * Fixed-Width types enforce characters to always within width

template<typename T> struct TIsCharacterFixedWidth : SFalseValue {};
template<> struct TIsCharacterFixedWidth<achar> : STrueValue {};
template<> struct TIsCharacterFixedWidth<wchar> : STrueValue {};
template<> struct TIsCharacterFixedWidth<char16> : STrueValue {};
template<> struct TIsCharacterFixedWidth<char32> : STrueValue {};

// [Is Character Variable Width]
// * Character tests whether type is variable-width type
// * Variable-Width types allow characters to go beyond width (normally UTF8 can go up to 4 bytes)

template<typename T>
struct TIsCharacterVariableWidth
{
	static constexpr bool Value = IsCharacter_V<T> && !TIsCharacterFixedWidth<T>::Value;
};

// [Is Character Compatible]
// * Character test whether source type is binary compatible with destination type
// * Non-commutative

template<typename SrcT, typename DestT> struct TIsCharacterCompatible : SFalseValue { };
template<typename T> struct TIsCharacterCompatible<T, T> : STrueValue {};

#if KOR_CHAR8_NATIVE
template<> struct TIsCharacterCompatible<achar, char8> : STrueValue {};
#endif

#if KOR_WCHAR_BYTES == 4
template<> struct TIsCharacterCompatible<wchar, char32> : STrueValue {};
template<> struct TIsCharacterCompatible<char32, wchar> : STrueValue {};
#elif KOR_WCHAR_BYTES == 2
template<> struct TIsCharacterCompatible<wchar, char16> : STrueValue {};
template<> struct TIsCharacterCompatible<char16, wchar> : STrueValue {};
#endif

KOR_NAMESPACE_END
