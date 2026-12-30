// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/String/Minimal.h"

#include "Kor/TypeTrait/Minimal.h"

#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

KOR_NAMESPACE_BEGIN

template<typename CharType>
struct TWin32StringOps
{
	static_assert(IsSame_V<CharType, achar> || IsSame_V<CharType, wchar>,
		"Win32 string operations only work on ANSI and WCHAR types.");

	template<typename... ArgT>
	KOR_FORCEINLINE int32 static Snprintf(CharType* str, const CharType* fmt, usize len, const ArgT&... args) noexcept
	{
		if constexpr (IsSame_V<CharType, achar>)
		{
			return _snprintf(str, len, fmt, args...);
		}
		else
		{
			return _snwprintf(str, len, fmt, args...);
		}
	}

	KOR_FORCEINLINE static double Strtod(const CharType* str, const CharType** end) noexcept
	{
		if constexpr (IsSame_V<CharType, achar>)
		{
			return strtod(str, const_cast<CharType**>(end)); // Weird quirk of C++
		}
		else
		{
			return wcstod(str, const_cast<CharType**>(end)); // Weird quirk of C++
		}
	}
};

KOR_NAMESPACE_END