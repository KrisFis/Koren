// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

// Accessors
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::IsValidIndex(SizeType idx) const noexcept
{
	return SMathOps::IsWithin(idx, 0, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::IsEmpty() const noexcept
{
	return _data.GetNum() <= 1;
}

template<typename CharT>
KOR_FORCEINLINE typename TStringView<CharT>::SizeType TStringView<CharT>::GetLength() const noexcept
{
	return _data.GetNum() - 1;
}

template<typename CharT>
KOR_FORCEINLINE const typename TStringView<CharT>::CharType* TStringView<CharT>::GetChars() const noexcept
{
	return _data;
}

// Construction
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE constexpr TStringView<CharT>::TStringView() noexcept
	: _data(&CharConstant::Null)
{}

template<typename CharT>
KOR_FORCEINLINE constexpr TStringView<CharT>::TStringView(Init::SNoInit) noexcept
	: _data(nullptr)
{}

template<typename CharT>
KOR_INLINE TStringView<CharT>::TStringView(const CharType* text) noexcept
{
	if (text)
	{
		_data = DataType(text, StringOps::Length(text) + 1);
	}
	else
	{
		_data = DataType(&CharConstant::Null, 1);
	}
}

template<typename CharT>
KOR_INLINE TStringView<CharT>::TStringView(const CharType* text, SizeType length) noexcept
{
	if (text && length > 0)
	{
		_data = DataType(text, length + 1);
	}
	else
	{
		_data = DataType(&CharConstant::Null, 1);
	}
}

template<typename CharT>
template<TSize N>
KOR_FORCEINLINE TStringView<CharT>::TStringView(const CharType(& text)[N]) noexcept
	: _data(text) // includes terminating character
{}

// Operators
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::operator==(const TStringView& other) const noexcept
{
	return Equals<ESearchCase::Sensitive>(other);
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::operator!=(const TStringView& other) const noexcept
{
	return !(*this == other);
}

template<typename CharT>
KOR_FORCEINLINE const CharT* TStringView<CharT>::operator*() const noexcept
{
	return _data;
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG CharT TStringView<CharT>::operator[](SizeType idx) const noexcept
{
	KOR_ASSERT(IsValidIndex(idx));
	return _data[idx];
}

// Queries
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::IsAscii() const noexcept
{
	return StringOps::IsAscii(_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::IsNumeric() const noexcept
{
	return StringOps::IsNumeric(_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::IsWhitespace() const noexcept
{
	return StringOps::IsWhitespace(_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::IsUpper() const noexcept
{
	return StringOps::IsUpper(_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::IsLower() const noexcept
{
	return StringOps::IsLower(_data, _data.GetNum() - 1);
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE int32 TStringView<CharT>::Compare(const TStringView& other) const noexcept
{
	return StringOps::template Compare<Case>(_data, other._data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE int32 TStringView<CharT>::Compare(const TStringView& other, ESearchCase searchCase) const noexcept
{
	return StringOps::Compare(_data, other._data, _data.GetNum() - 1, searchCase);
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TStringView<CharT>::Equals(const TStringView& other) const noexcept
{
	if (_data.GetNum() - 1 != other._data.GetNum() - 1) return false;
	return StringOps::template Compare<Case>(_data, other._data, _data.GetNum() - 1) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::Equals(const TStringView& other, ESearchCase searchCase) const noexcept
{
	if (_data.GetNum() - 1 != other._data.GetNum() - 1) return false;
	return StringOps::Compare(_data, other._data, _data.GetNum() - 1, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TStringView<CharT>::StartsWith(const TStringView& val) const noexcept
{
	if (val._data.GetNum() - 1 > _data.GetNum() - 1) return false;
	return StringOps::template Compare<Case>(_data, val._data, val._data.GetNum() - 1) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::StartsWith(const TStringView& val, ESearchCase searchCase) const noexcept
{
	if (val._data.GetNum() - 1 > _data.GetNum() - 1) return false;
	return StringOps::Compare(_data, val._data, val._data.GetNum() - 1, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TStringView<CharT>::EndsWith(const TStringView& val) const noexcept
{
	if (val._data.GetNum() - 1 > _data.GetNum() - 1) return false;
	return StringOps::template Compare<Case>(_data + (_data.GetNum() - 1 - val._data.GetNum() - 1), val._data, val._data.GetNum() - 1) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::EndsWith(const TStringView& val, ESearchCase searchCase) const noexcept
{
	if (val._data.GetNum() - 1 > _data.GetNum() - 1) return false;
	return StringOps::Compare(_data + (_data.GetNum() - 1 - val._data.GetNum() - 1), val._data, val._data.GetNum() - 1, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_FORCEINLINE bool TStringView<CharT>::Contains(const TStringView& val) const noexcept
{
	return StringOps::template Find<Case, Dir>(_data, val._data, _data.GetNum() - 1, val._data.GetNum() - 1) != KOR_INDEX_NONE;
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::Contains(const TStringView& val, ESearchCase searchCase, ESearchDir searchDir) const noexcept
{
	return StringOps::Find(_data, val._data, _data.GetNum() - 1, val._data.GetNum() - 1, searchCase, searchDir) != KOR_INDEX_NONE;
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TStringView<CharT>::ContainsAt(const TStringView& val, SizeType index) const noexcept
{
	if (index > _data.GetNum() - 1) return false;
	return StringOps::template Compare<Case>(_data + index, val._data, val._data.GetNum() - 1) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::ContainsAt(const TStringView& val, SizeType index, ESearchCase searchCase) const noexcept
{
	if (index > _data.GetNum() - 1) return false;
	return StringOps::Compare(_data + index, val._data, val._data.GetNum() - 1, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_FORCEINLINE typename TStringView<CharT>::SizeType TStringView<CharT>::Find(const TStringView& val) const noexcept
{
	return StringOps::template Find<Case, Dir>(_data, val._data, _data.GetNum() - 1, val._data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE typename TStringView<CharT>::SizeType TStringView<CharT>::Find(const TStringView& val, ESearchCase searchCase, ESearchDir searchDir) const noexcept
{
	return StringOps::Find(_data, val, _data.GetNum() - 1, val._data.GetNum() - 1, searchCase, searchDir);
}

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_FORCEINLINE typename TStringView<CharT>::SizeType TStringView<CharT>::Find(CharType c) const noexcept
{
	return StringOps::template Find<Case, Dir>(_data, c, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE typename TStringView<CharT>::SizeType TStringView<CharT>::Find(CharType c, ESearchCase searchCase, ESearchDir searchDir) const noexcept
{
	return StringOps::Find(_data, c, _data.GetNum() - 1, searchCase, searchDir);
}

// Substrings
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE_DEBUG TStringView<CharT> TStringView<CharT>::Sub(SizeType start, SizeType length) const noexcept
{
	const SizeType len = _data.GetNum() - 1;
	KOR_ASSERT(start + length <= len);
	return TStringView(_data + start, length);
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG TStringView<CharT> TStringView<CharT>::Left(SizeType count) const noexcept
{
	const SizeType len = _data.GetNum() - 1;
	KOR_ASSERT(count <= len);
	return TStringView(_data, count);
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG TStringView<CharT> TStringView<CharT>::Right(SizeType count) const noexcept
{
	const SizeType len = _data.GetNum() - 1;
	KOR_ASSERT(count <= len);
	return TStringView(_data + (len - count), count);
}

// Splitting
// -------------------------------------------------------------------------

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_INLINE bool TStringView<CharT>::Split(const TStringView& delim, TStringView* outLeft, TStringView* outRight) const noexcept
{
	const SizeType thisLen = _data.GetNum() - 1;
	const SizeType delimLen = delim._data.GetNum() - 1;

	const SizeType foundIdx = StringOps::template Find<Case, Dir>(_data, delim._data, thisLen, delimLen);

	if (foundIdx == KOR_INDEX_NONE)
	{
		if (outLeft) *outLeft = *this;
		if (outRight) *outRight = TStringView();
		return false;
	}

	if (outLeft) *outLeft = TStringView(_data, foundIdx);
	if (outRight) *outRight = TStringView(_data + foundIdx + delimLen, thisLen - foundIdx - delimLen);
	return true;
}

template<typename CharT>
KOR_FORCEINLINE bool TStringView<CharT>::Split(const TStringView& delim, TStringView* outLeft, TStringView* outRight, ESearchCase searchCase, ESearchDir searchDir) const noexcept
{
	if (searchCase == ESearchCase::Sensitive)
	{
		return searchDir == ESearchDir::Forward
			? Split<ESearchCase::Sensitive, ESearchDir::Forward>(delim, outLeft, outRight)
			: Split<ESearchCase::Sensitive, ESearchDir::Backward>(delim, outLeft, outRight);
	}
	else
	{
		return searchDir == ESearchDir::Forward
			? Split<ESearchCase::Insensitive, ESearchDir::Forward>(delim, outLeft, outRight)
			: Split<ESearchCase::Insensitive, ESearchDir::Backward>(delim, outLeft, outRight);
	}
}

template<typename CharT>
template<ESearchCase Case>
KOR_INLINE TArray<TStringView<CharT>> TStringView<CharT>::SplitToArray(const TStringView& delim, bool discardEmpty) const noexcept
{
	TArray<TStringView> result;

	const SizeType delimLen = delim._data.GetNum() - 1;
	const CharT* cursor = _data;
	SizeType remaining = _data.GetNum() - 1;

	while (remaining > 0)
	{
		const SizeType foundIdx = StringOps::template Find<Case, ESearchDir::Forward>(cursor, delim._data, remaining, delimLen);

		if (foundIdx == KOR_INDEX_NONE)
		{
			// Remainder is the last token
			if (!discardEmpty || remaining > 0)
			{
				result.Add(TStringView(cursor, remaining));
			}
			break;
		}

		if (!discardEmpty || foundIdx > 0)
		{
			result.Add(TStringView(cursor, foundIdx));
		}

		cursor += foundIdx + delimLen;
		remaining -= foundIdx + delimLen;
	}

	return result;
}

template<typename CharT>
KOR_FORCEINLINE TArray<TStringView<CharT>> TStringView<CharT>::SplitToArray(const TStringView& delim, bool discardEmpty, ESearchCase searchCase) const noexcept
{
	return searchCase == ESearchCase::Sensitive
		? SplitToArray<ESearchCase::Sensitive>(delim, discardEmpty)
		: SplitToArray<ESearchCase::Insensitive>(delim, discardEmpty);
}

// Conversions
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE int64 TStringView<CharT>::ToInt(int32 base) const noexcept
{
	return StringOps::ToInt(_data, base);
}

template<typename CharT>
KOR_FORCEINLINE uint64 TStringView<CharT>::ToUInt(int32 base) const noexcept
{
	return StringOps::ToUInt(_data, base);
}

template<typename CharT>
KOR_FORCEINLINE double TStringView<CharT>::ToFloat() const noexcept
{
	return StringOps::ToFloat(_data);
}

// Iteration
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE constexpr typename TStringView<CharT>::IteratorType TStringView<CharT>::begin() const noexcept
{
	return _data.begin();
}

template<typename CharT>
KOR_FORCEINLINE constexpr typename TStringView<CharT>::IteratorType TStringView<CharT>::end() const noexcept
{
	return *_data + (_data.GetNum() - 1);
}

// Container traits
// -------------------------------------------------------------------------

template<typename T>
struct TContainerTraits<TStringView<T>>
	: TContainerTraitsBase<TStringView<T>>
{
	using ElementType = T;
	using AllocatorType = void;
	using SizeType = int32;

	enum { InlineMemory = true };
};

// Archive operator<< && operator>>
// -------------------------------------------------------------------------

template<typename CharType>
KOR_FORCEINLINE_DEBUG static SArchive& operator<<(SArchive& ar, const TStringView<CharType>& str)
{
	ar.Write(str.GetChars(), str.GetLength());
	return ar;
}

template<typename CharType>
KOR_FORCEINLINE_DEBUG static SArchive& operator>>(SArchive& ar, TStringView<CharType>& str)
{
	typename TString<CharType>::DataType newData;
	ar >> newData;
	str = TString<CharType>(Move(newData));
	return ar;
}
