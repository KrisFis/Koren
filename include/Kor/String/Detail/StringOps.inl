// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

namespace Detail
{
	template<ESearchCase Case, typename CharT>
	KOR_FORCEINLINE static CharT CharMayLower(CharT c)
	{
		if constexpr (Case == ESearchCase::Insensitive) return TCharOps<CharT>::ToLower(c);
		else return c;
	}

	// TODO: Replace with smarter buffer
	template<typename CharType>
	KOR_FORCEINLINE static CharType* GetScratchBuffer() noexcept
	{
		thread_local CharType buffer[KOR_BUFFER_SIZE_LARGE];
		return buffer;
	}
}

// Queries
// -------------------------------------------------------------------------

template<typename CharType>
KOR_INLINE int32 TStringOps<CharType>::Length(const CharType* str) noexcept
{
	int32 len = 0; while (*str++) ++len; return len;
}

template<typename CharType>
template<int32 N>
KOR_FORCEINLINE int32 TStringOps<CharType>::Length(const CharType(&)[N]) noexcept
{
	return N;
}

template<typename CharType>
template<ESearchDir Dir>
KOR_INLINE int32 TStringOps<CharType>::CountWhitespaces(const CharType* str) noexcept
{
	int32 result = 0;

	if constexpr (Dir == ESearchDir::Forward)
	{
		while (*str)
		{
			if (!TCharOps<CharType>::IsWhitespace(*str++)) break;
			++result;
		}
	}
	else
	{
		while (*str)
		{
			if (TCharOps<CharType>::IsWhitespace(*str++))
			{
				++result;
			}
			else
			{
				result = 0;
			}
		}
	}

	return result;
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::CountWhitespaces(const CharType* str, ESearchDir searchDir) noexcept
{
	return searchDir == ESearchDir::Forward
		? CountWhitespaces<ESearchDir::Forward>(str)
		: CountWhitespaces<ESearchDir::Backward>(str);
}

template<typename CharType>
template<ESearchDir Dir>
KOR_INLINE int32 TStringOps<CharType>::CountWhitespaces(const CharType* str, int32 strLen) noexcept
{
	int32 result = 0;

	if constexpr (Dir == ESearchDir::Forward)
	{
		while (strLen-- > 0)
		{
			if (!TCharOps<CharType>::IsWhitespace(*str++)) break;
			++result;
		}
	}
	else
	{
		str += strLen - 1;
		while(strLen-- > 0)
		{
			if (!TCharOps<CharType>::IsWhitespace(*str--)) break;
			++result;
		}
	}

	return result;
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::CountWhitespaces(const CharType* str, int32 strLen, ESearchDir searchDir) noexcept
{
	return searchDir == ESearchDir::Forward
		? CountWhitespaces<ESearchDir::Forward>(str, strLen)
		: CountWhitespaces<ESearchDir::Backward>(str, strLen);
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsAscii(const CharType* str) noexcept
{
	if constexpr (!TIsSame<CharType, achar>::Value)
	{
		while(*str)
		{
			if (!TCharOps<CharType>::IsAscii(*str++)) return false;
		}
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsAscii(const CharType* str, int32 strLen) noexcept
{
	if constexpr (!TIsSame<CharType, achar>::Value)
	{
		while(strLen-- > 0)
		{
			if (!TCharOps<CharType>::IsAscii(*str++)) return false;
		}
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsNumeric(const CharType* str) noexcept
{
	while(*str)
	{
		if (!TCharOps<CharType>::IsDigit(*str++)) return false;
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsNumeric(const CharType* str, int32 strLen) noexcept
{
	while(strLen-- > 0)
	{
		if (!TCharOps<CharType>::IsDigit(*str++)) return false;
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsWhitespace(const CharType* str) noexcept
{
	while(*str)
	{
		if (!TCharOps<CharType>::IsWhitespace(*str++)) return false;
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsWhitespace(const CharType* str, int32 strLen) noexcept
{
	while(strLen-- > 0)
	{
		if (!TCharOps<CharType>::IsWhitespace(*str++)) return false;
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsUpper(const CharType* str) noexcept
{
	while(*str)
	{
		if (!TCharOps<CharType>::IsUpper(*str++)) return false;
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsUpper(const CharType* str, int32 strLen) noexcept
{
	while(strLen-- > 0)
	{
		if (!TCharOps<CharType>::IsUpper(*str++)) return false;
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsLower(const CharType* str) noexcept
{
	while(*str)
	{
		if (!TCharOps<CharType>::IsLower(*str++)) return false;
	}

	return true;
}

template<typename CharType>
KOR_INLINE bool TStringOps<CharType>::IsLower(const CharType* str, int32 strLen) noexcept
{
	while(strLen-- > 0)
	{
		if (!TCharOps<CharType>::IsLower(*str++)) return false;
	}

	return true;
}

// Comparison
// -------------------------------------------------------------------------

template<typename CharType>
template<ESearchCase Case>
KOR_INLINE int32 TStringOps<CharType>::Compare(const CharType* lhs, const CharType* rhs) noexcept
{
	using namespace Detail;

	while (*lhs && CharMayLower<Case>(*lhs) == CharMayLower<Case>(*rhs)) ++lhs, ++rhs;
	return (UCharType)CharMayLower<Case>(*lhs) - (UCharType)CharMayLower<Case>(*rhs);
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Compare(const CharType* lhs, const CharType* rhs, ESearchCase searchCase) noexcept
{
	return searchCase == ESearchCase::Sensitive
		? Compare<ESearchCase::Sensitive>(lhs, rhs)
		: Compare<ESearchCase::Insensitive>(lhs, rhs);
}

template<typename CharType>
template<ESearchCase Case>
KOR_INLINE int32 TStringOps<CharType>::Compare(const CharType* lhs, const CharType* rhs, int32 len) noexcept
{
	using namespace Detail;

	while (len-- > 0 && CharMayLower<Case>(*lhs) == CharMayLower<Case>(*rhs)) ++lhs, ++rhs;
	return len < 0 ? 0 : (UCharType)CharMayLower<Case>(*lhs) - (UCharType)CharMayLower<Case>(*rhs);
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Compare(const CharType* lhs, const CharType* rhs, int32 len, ESearchCase searchCase) noexcept
{
	return searchCase == ESearchCase::Sensitive
		? Compare<ESearchCase::Sensitive>(lhs, rhs, len)
		: Compare<ESearchCase::Insensitive>(lhs, rhs, len);
}

// Search
// -------------------------------------------------------------------------

template<typename CharType>
template<ESearchCase Case, ESearchDir Dir>
KOR_INLINE int32 TStringOps<CharType>::Find(const CharType* str, const CharType* substr) noexcept
{
	using namespace Detail;

	if constexpr (Dir == ESearchDir::Forward)
	{
		for (int32 i = 0; str[i]; ++i)
		{
			if (CharMayLower<Case>(str[i]) == CharMayLower<Case>(*substr))
			{
				int32 s = i, sub = 0;
				while (str[s] && substr[sub] && CharMayLower<Case>(str[s]) == CharMayLower<Case>(substr[sub]))
				{
					++s, ++sub;
				}
				if (!substr[sub]) return i;
			}
		}
		return KOR_INDEX_NONE;
	}
	else
	{
		int32 last = KOR_INDEX_NONE;
		for (int32 i = 0; str[i]; ++i)
		{
			if (CharMayLower<Case>(str[i]) == CharMayLower<Case>(*substr))
			{
				int32 s = i, sub = 0;
				while (str[s] && substr[sub] && CharMayLower<Case>(str[s]) == CharMayLower<Case>(substr[sub]))
				{
					++s, ++sub;
				}
				if (!substr[sub]) last = i;
			}
		}
		return last;
	}
}

template<typename CharType>
KOR_INLINE int32 TStringOps<CharType>::Find(const CharType* str, const CharType* substr, ESearchCase searchCase, ESearchDir searchDir) noexcept
{
	if (searchCase == ESearchCase::Sensitive)
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Sensitive, ESearchDir::Forward>(str, substr)
			: Find<ESearchCase::Sensitive, ESearchDir::Backward>(str, substr);
	}
	else
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Insensitive, ESearchDir::Forward>(str, substr)
			: Find<ESearchCase::Insensitive, ESearchDir::Backward>(str, substr);
	}
}

template<typename CharType>
template<ESearchCase Case, ESearchDir Dir>
KOR_INLINE int32 TStringOps<CharType>::Find(const CharType* str, const CharType* substr, int32 strLen, int32 subLen) noexcept
{
	using namespace Detail;

	if (subLen > strLen) return KOR_INDEX_NONE;

	if constexpr (Dir == ESearchDir::Forward)
	{
		const int32 limit = strLen - subLen;
		for (int32 i = 0; i <= limit; ++i)
		{
			int32 sub = 0;
			while (sub < subLen && CharMayLower<Case>(str[i + sub]) == CharMayLower<Case>(substr[sub]))
			{
				++sub;
			}
			if (sub == subLen) return i;
		}
		return KOR_INDEX_NONE;
	}
	else
	{
		const int32 limit = strLen - subLen;
		for (int32 i = limit; i >= 0; --i)
		{
			int32 sub = 0;
			while (sub < subLen && CharMayLower<Case>(str[i + sub]) == CharMayLower<Case>(substr[sub]))
			{
				++sub;
			}
			if (sub == subLen) return i;
		}
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
KOR_INLINE int32 TStringOps<CharType>::Find(const CharType* str, const CharType* substr, int32 strLen, int32 subLen, ESearchCase searchCase, ESearchDir searchDir) noexcept
{
	if (searchCase == ESearchCase::Sensitive)
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Sensitive, ESearchDir::Forward>(str, substr, strLen, subLen)
			: Find<ESearchCase::Sensitive, ESearchDir::Backward>(str, substr, strLen, subLen);
	}
	else
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Insensitive, ESearchDir::Forward>(str, substr, strLen, subLen)
			: Find<ESearchCase::Insensitive, ESearchDir::Backward>(str, substr, strLen, subLen);
	}
}

template<typename CharType>
template<ESearchCase Case, ESearchDir Dir>
KOR_INLINE int32 TStringOps<CharType>::Find(const CharType* str, CharType c) noexcept
{
	using namespace Detail;

	const CharType lc = CharMayLower<Case>(c);

	if constexpr (Dir == ESearchDir::Forward)
	{
		for (int32 i = 0; str[i]; ++i)
		{
			if (CharMayLower<Case>(str[i]) == lc) return i;
		}
		return KOR_INDEX_NONE;
	}
	else
	{
		int32 last = -1;
		for (int32 i = 0; str[i]; ++i)
		{
			if (CharMayLower<Case>(str[i]) == lc) last = i;
		}
		return last;
	}
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Find(const CharType* str, CharType c, ESearchCase searchCase, ESearchDir searchDir) noexcept
{
	if (searchCase == ESearchCase::Sensitive)
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Sensitive, ESearchDir::Forward>(str, c)
			: Find<ESearchCase::Sensitive, ESearchDir::Backward>(str, c);
	}
	else
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Insensitive, ESearchDir::Forward>(str, c)
			: Find<ESearchCase::Insensitive, ESearchDir::Backward>(str, c);
	}
}

template<typename CharType>
template<ESearchCase Case, ESearchDir Dir>
KOR_INLINE int32 TStringOps<CharType>::Find(const CharType* str, CharType c, int32 strLen) noexcept
{
	using namespace Detail;

	const CharType lc = CharMayLower<Case>(c);

	if constexpr (Dir == ESearchDir::Forward)
	{
		for (int32 i = 0; i < strLen; ++i)
		{
			if (CharMayLower<Case>(str[i]) == lc) return i;
		}
		return KOR_INDEX_NONE;
	}
	else
	{
		for (int32 i = strLen - 1; i >= 0; --i)
		{
			if (CharMayLower<Case>(str[i]) == lc) return i;
		}
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Find(const CharType* str, CharType c, int32 strLen, ESearchCase searchCase, ESearchDir searchDir) noexcept
{
	if (searchCase == ESearchCase::Sensitive)
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Sensitive, ESearchDir::Forward>(str, c, strLen)
			: Find<ESearchCase::Sensitive, ESearchDir::Backward>(str, c, strLen);
	}
	else
	{
		return searchDir == ESearchDir::Forward
			? Find<ESearchCase::Insensitive, ESearchDir::Forward>(str, c, strLen)
			: Find<ESearchCase::Insensitive, ESearchDir::Backward>(str, c, strLen);
	}
}

// Transformation
// -------------------------------------------------------------------------

template<typename CharType>
void TStringOps<CharType>::ToUpper(CharType* str) noexcept
{
	while(*str)
	{
		*str = TCharOps<CharType>::ToUpper(*str);

		// This: *(str++) = TCharOps<CharType>::ToUpper(*str);
		// Would be compiler dependent order of read

		++str;
	}
}

template<typename CharType>
void TStringOps<CharType>::ToUpper(CharType* str, int32 strLen) noexcept
{
	while(strLen-- > 0)
	{
		*str = TCharOps<CharType>::ToUpper(*str);

		// This: *(str++) = TCharOps<CharType>::ToUpper(*str);
		// Would be compiler dependent order of read

		++str;
	}
}

template<typename CharType>
void TStringOps<CharType>::ToLower(CharType* str) noexcept
{
	while(*str)
	{
		*str = TCharOps<CharType>::ToLower(*str);
		++str;
	}
}

template<typename CharType>
void TStringOps<CharType>::ToLower(CharType* str, int32 strLen) noexcept
{
	while(strLen-- > 0)
	{
		*str = TCharOps<CharType>::ToLower(*str);
		++str;
	}
}

template<typename CharType>
void TStringOps<CharType>::Fill(CharType* str, CharType c, int32 strLen) noexcept
{
	while(strLen-- > 0) *str = c;
}

template<typename CharType>
void TStringOps<CharType>::Copy(CharType* dest, const CharType* src) noexcept
{
	while((*(dest++) = *(src++)));
}

template<typename CharType>
void TStringOps<CharType>::Copy(CharType* dest, const CharType* src, int32 srcLen) noexcept
{
	if (srcLen <= 0) return;
	while (srcLen-- > 0) { *(dest++) = *(src++); }
	*dest = TCharConstant<CharType>::Null;
}

template<typename CharType>
void TStringOps<CharType>::Concatenate(CharType* dest, const CharType* src) noexcept
{
	dest += Length(dest); // moves at '\0' character
	while(*src) { *(dest++) = *(src++); }
	*dest = TCharConstant<CharType>::Null; // ensure '\0' to the end
}

template<typename CharType>
void TStringOps<CharType>::Concatenate(CharType* dest, const CharType* src, int32 srcLen) noexcept
{
	dest += Length(dest); // moves at '\0' character
	while(srcLen-- > 0) { *(dest++) = *(src++); }
	*dest = TCharConstant<CharType>::Null; // ensure '\0' to the end
}

// Replacement
// -------------------------------------------------------------------------

template<typename CharType>
template<ESearchCase Case>
KOR_INLINE int32 TStringOps<CharType>::Replace(CharType* str, const CharType* from, const CharType* to) noexcept
{
	CharType* buffer = Detail::GetScratchBuffer<CharType>();

	const int32 fromLen = Length(from);
	const int32 toLen = Length(to);

	int32 count = 0;

	CharType* dst = buffer;
	const CharType* src = str;

	while (*src)
	{
		const int32 idx = Find<Case, ESearchDir::Forward>(src, from);
		if (idx < 0)
		{
			while (*src) *dst++ = *src++;
			break;
		}

		for (int32 i = 0; i < idx; ++i) *dst++ = *src++;
		for (int32 i = 0; i < toLen; ++i) *dst++ = to[i];
		src += fromLen;
		++count;
	}

	*dst = TCharConstant<CharType>::Null;
	Copy(str, buffer);
	return count;
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Replace(CharType* str, const CharType* from, const CharType* to, ESearchCase searchCase) noexcept
{
	return searchCase == ESearchCase::Sensitive
		? Replace<ESearchCase::Sensitive>(str, from, to)
		: Replace<ESearchCase::Insensitive>(str, from, to);
}

template<typename CharType>
template<ESearchCase Case>
KOR_INLINE int32 TStringOps<CharType>::Replace(CharType* str, const CharType* from, const CharType* to, int32 maxLen) noexcept
{
	CharType* buffer = Detail::GetScratchBuffer<CharType>();

	const int32 fromLen = Length(from);
	const int32 toLen = Length(to);

	int32 count = 0;
	CharType* dst = buffer;
	const CharType* src = str;
	int32 remaining = maxLen;

	while (remaining > 0)
	{
		int32 idx = Find<Case, ESearchDir::Forward>(src, from, remaining, fromLen);
		if (idx < 0)
		{
			for (int32 i = 0; i < remaining; ++i) *dst++ = *src++;
			break;
		}

		for (int32 i = 0; i < idx; ++i) *dst++ = *src++;
		for (int32 i = 0; i < toLen; ++i) *dst++ = to[i];
		src += fromLen;
		remaining -= idx + fromLen;
		++count;
	}

	*dst = TCharConstant<CharType>::Null;
	Copy(str, buffer, maxLen);
	return count;
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Replace(CharType* str, const CharType* from, const CharType* to, int32 maxLen, ESearchCase searchCase) noexcept
{
	return searchCase == ESearchCase::Sensitive
		? Replace<ESearchCase::Sensitive>(str, from, to, maxLen)
		: Replace<ESearchCase::Insensitive>(str, from, to, maxLen);
}

template<typename CharType>
template<ESearchCase Case>
KOR_INLINE int32 TStringOps<CharType>::Replace(CharType* str, CharType from, CharType to) noexcept
{
	int32 result = 0;

	const CharType lf = CharMayLower<Case>(from);
	while (*str)
	{
		if (CharMayLower<Case>(*str) == lf)
		{
			++result;
			*str = to;
		}

		++str;
	}

	return result;
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Replace(CharType* str, CharType from, CharType to, ESearchCase searchCase) noexcept
{
	return searchCase == ESearchCase::Sensitive
		? Replace<ESearchCase::Sensitive>(str, from, to)
		: Replace<ESearchCase::Insensitive>(str, from, to);
}

template<typename CharType>
template<ESearchCase Case>
KOR_INLINE int32 TStringOps<CharType>::Replace(CharType* str, CharType from, CharType to, int32 maxLen) noexcept
{
	int32 result = 0;

	const CharType lf = CharMayLower<Case>(from);
	while (maxLen-- > 0)
	{
		if (CharMayLower<Case>(*str) == lf)
		{
			++result;
			*str = to;
		}

		++str;
	}

	return result;
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::Replace(CharType* str, CharType from, CharType to, int32 maxLen, ESearchCase searchCase) noexcept
{
	return searchCase == ESearchCase::Sensitive
		? Replace<ESearchCase::Sensitive>(str, from, to, maxLen)
		: Replace<ESearchCase::Insensitive>(str, from, to, maxLen);
}

// Formatting
// -------------------------------------------------------------------------

template<typename CharType>
template<typename... ArgT>
KOR_FORCEINLINE int32 TStringOps<CharType>::Format(CharType* str, const CharType* fmt, int32 maxLen, const ArgT&... args) noexcept
{
	if constexpr (TIsSame<CharType, achar>::Value || TIsSame<CharType, char8>::Value)
	{
		return SPlatformAnsiStringOps::Snprintf(reinterpret_cast<achar*>(str), reinterpret_cast<const achar*>(fmt), maxLen, args...);
	}
	else if constexpr (TIsSame<CharType, wchar>::Value)
	{
		return SPlatformWideStringOps::Snprintf(str, fmt, maxLen, args...);
	}
	else
	{
		static_assert(sizeof(CharType) == 0, "Format not supported for this character type");
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
template<int32 N, typename ... ArgT>
KOR_FORCEINLINE int32 TStringOps<CharType>::Format(CharType(&str)[N], const CharType* fmt, const ArgT&... args) noexcept
{
	return Format(static_cast<CharType*>(str), fmt, N, args... );
}

// Conversions
// -------------------------------------------------------------------------

namespace Detail
{
	template<typename IntT, typename CharT>
	static IntT Atoi(const CharT* str, const CharT** outEnd, int32 base) noexcept
	{
		// TODO: Overflow handling

		// CRT version removes leading whitespaces
		// while (TCharOps<CharType>::IsWhitespace(*str)) ++str;

		IntT result = 0;
		bool negative = false;

		if (*str == TCharConstant<CharT>::Plus) { ++str; }
		else if constexpr (TIsSigned<IntT>::Value)
		{
			if (*str == TCharConstant<CharT>::Minus) { negative = true; ++str; }
		}

		while (*str)
		{
			const int32 digit = TCharOps<CharT>::ToInt(*str);
			if (digit < 0 || digit >= base) break;

			result = result * base + digit;
			++str;
		}

		if (outEnd) *outEnd = str;

		if constexpr (TIsSigned<IntT>::Value) return negative ? -result : result;
		else return result;
	}

	template<typename IntT, typename CharT>
	static int32 Itoa(CharT* str, IntT value, int32 maxLen, int32 base) noexcept
	{
		// TODO: Overflow handling

		if (maxLen <= 0) return KOR_INDEX_NONE;

		if (value == 0)
		{
			if (maxLen < 2) return KOR_INDEX_NONE;
			str[0] = TCharConstant<CharT>::Zero;
			str[1] = TCharConstant<CharT>::Null;
			return 1;
		}

		bool negative = false;
		if constexpr (TIsSigned<IntT>::Value)
		{
			if (value < 0) { negative = true; value = -value; }
		}

		CharT* end = str + maxLen - 1;
		*end = TCharConstant<CharT>::Null;

		CharT* cur = end;
		while (value > 0)
		{
			if (cur <= str) return KOR_INDEX_NONE;
			*--cur = TCharOps<CharT>::FromInt(value % base);
			value /= base;
		}

		if (negative)
		{
			if (cur <= str) return KOR_INDEX_NONE;
			*--cur = TCharConstant<CharT>::Minus;
		}

		const int32 result = KOR_PTR_TYPED_DIFF(int32, end, cur);
		if (cur != str)
		{
			SMemoryOps::CopyAssign(str, cur, result);
		}

		str[result] = TCharConstant<CharT>::Null;
		return result;
	}
}

template<typename CharType>
template<typename ToCharType>
KOR_INLINE int32 TStringOps<CharType>::ConvertedLength(const CharType* str, int32 strLen) noexcept
{
	static_assert(TIsCharacter<ToCharType>::Value, "Destination Character Type is not a character type");

	if (strLen <= 0) [[ unlikely ]] return KOR_INDEX_NONE;

	// 1) Compatible
	// 2) Fixed -> Fixed - always 1:1
	// -------------------------------------------------------------------------
	if constexpr (TIsCharacterCompatible<CharType, ToCharType>::Value
		|| (TIsCharacterFixedWidth<CharType>::Value && TIsCharacterFixedWidth<ToCharType>::Value))
	{
		return strLen;
	}
	// 3) Fixed -> UTF8 (encode) - variable expansion
	// -------------------------------------------------------------------------
	else if constexpr (TIsCharacterFixedWidth<CharType>::Value
		&& TIsCharacterVariableWidth<ToCharType>::Value)
	{
		int32 count = 0;
		for (int32 i = 0; i < strLen; ++i)
		{
			const uint32 cp = (uint32)(UCharType)str[i];
			if (cp <= 0x7F) count += 1;
			else if (cp <= 0x7FF) count += 2;
			else if (cp <= 0xFFFF) count += 3;
			else if (cp <= 0x10FFFF)count += 4;
			else count += 3; // U+FFFD fallback
		}
		return count;
	}
	// 4) UTF8 -> Fixed (decode) - one codepoint per output unit
	// -------------------------------------------------------------------------
	else if constexpr (TIsCharacterVariableWidth<CharType>::Value
		&& TIsCharacterFixedWidth<ToCharType>::Value)
	{
		int32 count = 0;
		int32 i = 0;
		while (i < strLen)
		{
			const uint8 byte = (uint8)str[i];
			if (byte == 0) break;
			else if (byte <= 0x7F) { i += 1; }
			else if ((byte & 0xE0) == 0xC0) { i += 2; }
			else if ((byte & 0xF0) == 0xE0) { i += 3; }
			else if ((byte & 0xF8) == 0xF0) { i += 4; }
			else { i += 1; } // invalid byte, still 1 output
			count++;
		}
		return count;
	}
	// 5) UTF8 -> UTF8 - same count
	// -------------------------------------------------------------------------
	else if constexpr (TIsCharacterVariableWidth<CharType>::Value
		&& TIsCharacterVariableWidth<ToCharType>::Value)
	{
		return strLen;
	}
	else
	{
		static_assert(sizeof(ToCharType) == 0, "Unsupported ConvertedLength combination");
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
template<typename ToCharType>
KOR_INLINE int32 TStringOps<CharType>::Convert(ToCharType* dest, const CharType* src, int32 srcLen) noexcept
{
	static_assert(TIsCharacter<ToCharType>::Value, "Destination Character Type is not a character type");

	using ToCharConstant = TCharConstant<ToCharType>;
	using ToCharOps = TCharOps<ToCharType>;

	if (srcLen <= 0) [[ unlikely ]] return KOR_INDEX_NONE;

	// 1) Compatible types - memcopy
	// * ANSI->UTF8, WCHAR->CHAR16/CHAR32 (platform-dependent)
	// -------------------------------------------------------------------------
	if constexpr (TIsCharacterCompatible<CharType, ToCharType>::Value)
	{
		SMemoryOps::CopyAssign(dest, src, srcLen + 1);
		return srcLen;
	}
	// 2) Fixed -> Fixed (upcast, no data loss possible)
	// * ANSI->CHAR16, ANSI->CHAR32, CHAR16->CHAR32
	// -------------------------------------------------------------------------
	else if constexpr (TIsCharacterFixedWidth<CharType>::Value
		&& TIsCharacterFixedWidth<ToCharType>::Value
		&& sizeof(ToCharType) >= sizeof(CharType))
	{
		for (int32 i = 0; i < srcLen + 1; ++i)
		{
			dest[i] = (ToCharType)(UCharType)src[i];
		}
		return srcLen;
	}
	// 3) Fixed -> Fixed (downcast, data loss possible)
	// * CHAR32->CHAR16, CHAR32->ANSI, CHAR16->ANSI
	// -------------------------------------------------------------------------
	else if constexpr (TIsCharacterFixedWidth<CharType>::Value
		&& TIsCharacterFixedWidth<ToCharType>::Value
		&& sizeof(ToCharType) < sizeof(CharType))
	{
		for (int32 i = 0; i < srcLen + 1; ++i)
		{
			dest[i] = src[i] > (UCharType)ToCharOps::MaxCodePoint()
				? ToCharConstant::Bogus
				: (ToCharType)(UCharType)src[i];
		}
		return srcLen;
	}
	// 4) Fixed -> UTF8 (encode)
	// * ANSI->UTF8, CHAR16->UTF8, CHAR32->UTF8
	// -------------------------------------------------------------------------
	else if constexpr (TIsCharacterFixedWidth<CharType>::Value
		&& TIsCharacterVariableWidth<ToCharType>::Value)
	{
		int32 written = 0;
		for (int32 i = 0; i < srcLen + 1; ++i)
		{
			const uint32 cp = (uint32)(UCharType)src[i];

			if (cp == 0) // null terminator
			{
				dest[written++] = (ToCharType)0;
				break;
			}
			else if (cp <= 0x7F)
			{
				dest[written++] = (ToCharType)cp;
			}
			else if (cp <= 0x7FF)
			{
				dest[written++] = (ToCharType)(0xC0 | (cp >> 6));
				dest[written++] = (ToCharType)(0x80 | (cp & 0x3F));
			}
			else if (cp <= 0xFFFF)
			{
				dest[written++] = (ToCharType)(0xE0 | (cp >> 12));
				dest[written++] = (ToCharType)(0x80 | ((cp >> 6) & 0x3F));
				dest[written++] = (ToCharType)(0x80 | (cp & 0x3F));
			}
			else if (cp <= 0x10FFFF)
			{
				dest[written++] = (ToCharType)(0xF0 | (cp >> 18));
				dest[written++] = (ToCharType)(0x80 | ((cp >> 12) & 0x3F));
				dest[written++] = (ToCharType)(0x80 | ((cp >> 6) & 0x3F));
				dest[written++] = (ToCharType)(0x80 | (cp & 0x3F));
			}
			else // bogus codepoint
			{
				// U+FFFD encoded as UTF8: 0xEF 0xBF 0xBD
				dest[written++] = (ToCharType)0xEF;
				dest[written++] = (ToCharType)0xBF;
				dest[written++] = (ToCharType)0xBD;
			}
		}
		return written - 1; // exclude null terminator
	}
	// 5) UTF8 -> Fixed (decode)
	// * UTF8->ANSI, UTF8->CHAR16, UTF8->CHAR32
	// -------------------------------------------------------------------------
	else if constexpr (TIsCharacterVariableWidth<CharType>::Value
		&& TIsCharacterFixedWidth<ToCharType>::Value)
	{
		int32 written = 0;
		int32 i = 0;
		while (i < srcLen)
		{
			const uint8 byte = (uint8)src[i];
			uint32 cp = 0;

			if (byte == 0) // null terminator
			{
				dest[written++] = (ToCharType)0;
				break;
			}
			else if (byte <= 0x7F) // 1 byte
			{
				cp = byte;
				i += 1;
			}
			else if ((byte & 0xE0) == 0xC0) // 2 bytes
			{
				if (i + 1 >= srcLen) { dest[written++] = ToCharConstant::Bogus; i++; continue; }
				cp = ((byte & 0x1F) << 6) | ((uint8)src[i+1] & 0x3F);
				i += 2;
			}
			else if ((byte & 0xF0) == 0xE0) // 3 bytes
			{
				if (i + 2 >= srcLen) { dest[written++] = ToCharConstant::Bogus; i++; continue; }
				cp = ((byte & 0x0F) << 12)
					| (((uint8)src[i+1] & 0x3F) << 6)
					| ((uint8)src[i+2] & 0x3F);
				i += 3;
			}
			else if ((byte & 0xF8) == 0xF0) // 4 bytes
			{
				if (i + 3 >= srcLen) { dest[written++] = ToCharConstant::Bogus; i++; continue; }
				cp = ((byte & 0x07) << 18)
					| (((uint8)src[i+1] & 0x3F) << 12)
					| (((uint8)src[i+2] & 0x3F) << 6)
					| ((uint8)src[i+3] & 0x3F);
				i += 4;
			}
			else // invalid byte
			{
				dest[written++] = ToCharConstant::Bogus;
				i++;
				continue;
			}

			// Now emit codepoint into ToCharType
			if (cp > (uint32)ToCharOps::MaxCodePoint())
			{
				dest[written++] = ToCharConstant::Bogus;
			}
			else
			{
				dest[written++] = (ToCharType)cp;
			}
		}

		if (written == 0 || dest[written - 1] != (ToCharType)0)
		{
			dest[written++] = ToCharConstant::Null;
		}

		return written - 1; // exclude null terminator
	}
	else
	{
		static_assert(sizeof(ToCharType) == 0, "Unsupported StringConvert combination");
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
KOR_FORCEINLINE int64 TStringOps<CharType>::ToInt(const CharType* str, int32 base) noexcept
{
	const CharType* end = nullptr;
	return Detail::Atoi<int64>(str, &end, base);
}

template<typename CharType>
KOR_FORCEINLINE int64 TStringOps<CharType>::ToInt(const CharType* str, int32& outLen, int32 base) noexcept
{
	const CharType* end = nullptr;
	const int64 result = Atoi<int64>(str, &end, base);
	outLen = KOR_PTR_TYPED_DIFF(int32, end, str);
	return result;
}

template<typename CharType>
KOR_FORCEINLINE uint64 TStringOps<CharType>::ToUInt(const CharType* str, int32 base) noexcept
{
	const CharType* end = nullptr;
	return Detail::Atoi<uint64>(str, &end, base);
}

template<typename CharType>
KOR_FORCEINLINE uint64 TStringOps<CharType>::ToUInt(const CharType* str, int32& outLen, int32 base) noexcept
{
	const CharType* end = nullptr;
	const int64 result = Atoi<int64>(str, &end, base);
	outLen = KOR_PTR_TYPED_DIFF(int32, end, str);
	return result;
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::FromInt(CharType* str, int64 value, int32 maxLen, int32 base) noexcept
{
	return Detail::Itoa(str, value, maxLen, base);
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::FromUInt(CharType* str, uint64 value, int32 maxLen, int32 base) noexcept
{
	return Detail::Itoa(str, value, maxLen, base);
}

template<typename CharType>
KOR_FORCEINLINE double TStringOps<CharType>::ToFloat(const CharType* str) noexcept
{
	if constexpr (TIsSame<CharType, achar>::Value || TIsSame<CharType, char8>::Value)
	{
		const achar* end = nullptr;
		return SPlatformAnsiStringOps::Strtod(reinterpret_cast<const achar*>(str), &end);
	}
	else if constexpr (TIsSame<CharType, wchar>::Value)
	{
		const wchar* end = nullptr;
		return SPlatformWideStringOps::Strtod(str, &end);
	}
	else
	{
		static_assert(sizeof(CharType) == 0, "FromFloat not supported for this character type");
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
KOR_FORCEINLINE double TStringOps<CharType>::ToFloat(const CharType* str, int32& outLen) noexcept
{
	// IMPLEMENT PlatformStringOps

	if constexpr (TIsSame<CharType, achar>::Value || TIsSame<CharType, char8>::Value)
	{
		achar* end = nullptr;
		const double result = SPlatformAnsiStringOps::Strtod(str, &end);
		outLen = KOR_PTR_TYPED_DIFF(int32, end, str);
		return result;
	}
	else if constexpr (TIsSame<CharType, wchar>::Value)
	{
		wchar* end = nullptr;
		const double result = SPlatformWideStringOps::Strtod(str, &end);
		outLen = KOR_PTR_TYPED_DIFF(int32, end, str);
		return result;
	}
	else
	{
		static_assert(sizeof(CharType) == 0, "FromFloat not supported for this character type");
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
template<EFloatFormat Format>
KOR_FORCEINLINE int32 TStringOps<CharType>::FromFloat(CharType* str, double value, int32 maxLen, int32 precision) noexcept
{
	if constexpr (TIsSame<CharType, achar>::Value || TIsSame<CharType, char8>::Value)
	{
		const achar* fmtStr =
			Format == EFloatFormat::Fixed		? KOR_TEXT_ANSI("%.*f") :
			Format == EFloatFormat::Scientific	? KOR_TEXT_ANSI("%.*e") : KOR_TEXT_ANSI("%.*g");
		return SPlatformAnsiStringOps::Snprintf(reinterpret_cast<achar*>(str), fmtStr, maxLen, precision, value);
	}
	else if constexpr (TIsSame<CharType, wchar>::Value)
	{
		const wchar* fmtStr =
			Format == EFloatFormat::Fixed		? KOR_TEXT_WIDE("%.*f") :
			Format == EFloatFormat::Scientific	? KOR_TEXT_WIDE("%.*e") : KOR_TEXT_WIDE("%.*g");
		return SPlatformWideStringOps::Snprintf(str, fmtStr, maxLen, precision, value);
	}
	else
	{
		static_assert(sizeof(CharType) == 0, "FromFloat not supported for this character type");
		return KOR_INDEX_NONE;
	}
}

template<typename CharType>
KOR_FORCEINLINE int32 TStringOps<CharType>::FromFloat(CharType* str, double value, int32 maxLen, int32 precision, EFloatFormat format) noexcept
{
	switch (format)
	{
		case EFloatFormat::Fixed:
			return FromFloat<EFloatFormat::Fixed>(str, value, maxLen, precision);
		case EFloatFormat::Scientific:
			return FromFloat<EFloatFormat::Scientific>(str, value, maxLen, precision);
		default:
			return FromFloat<EFloatFormat::Compact>(str, value, maxLen, precision);
	}
}
