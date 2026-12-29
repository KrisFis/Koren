// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

// Accessors
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::IsValidIndex(SizeType idx) const noexcept
{
	return SMathOps::IsWithin(idx, 0, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::IsEmpty() const noexcept
{
	return _data.GetNum() <= 1;
}

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::SizeType TString<CharT>::GetLength() const noexcept
{
	return _data.GetNum() - 1;
}

template<typename CharT>
KOR_FORCEINLINE const typename TString<CharT>::CharType* TString<CharT>::GetChars() const noexcept
{
	return *_data;
}

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::CharType* TString<CharT>::GetChars() noexcept
{
	return _data;
}

template<typename CharT>
KOR_FORCEINLINE const typename TString<CharT>::DataType& TString<CharT>::GetData() const noexcept
{
	return *_data;
}

// Construction
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE constexpr TString<CharT>::TString() noexcept
	: _data(&CharConstant::Null, 1)
{}

template<typename CharT>
KOR_FORCEINLINE constexpr TString<CharT>::TString(Init::SNoInit) noexcept
	: _data(Init::NoInit)
{}

template<typename CharT>
KOR_FORCEINLINE TString<CharT>::TString(SizeType length, Init::SNoInit) noexcept
	: _data(SMathOps::Max(length, 1), Init::NoInit)
{}

template<typename CharT>
KOR_FORCEINLINE TString<CharT>::TString(SizeType length, Init::SZero) noexcept
	: _data(SMathOps::Max(length, 1), Init::Zero)
{}

template<typename CharT>
KOR_INLINE TString<CharT>::TString(const CharType* text) noexcept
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
KOR_INLINE TString<CharT>::TString(const CharType* text, SizeType length) noexcept
{
	if (text && length > 0)
	{
		_data = DataType(text, length + 1);
		_data[length] = CharConstant::Null;
	}
	else
	{
		_data = DataType(&CharConstant::Null, 1);
	}
}

template<typename CharT>
template<TSize N>
KOR_FORCEINLINE TString<CharT>::TString(const CharType(& text)[N]) noexcept
	: _data(static_cast<const CharType*>(text), N)
{}

template<typename CharT>
KOR_INLINE TString<CharT>::TString(SizeType length, CharType val) noexcept
{
	if (length > 0)
	{
		_data = DataType(length + 1);
		StringOps::Fill(_data.GetData(), val, length);
		_data[length] = CharConstant::Null;
	}
	else
	{
		_data = DataType(&CharConstant::Null, 1);
	}
}

template<typename CharT>
KOR_FORCEINLINE const TString<CharT>& TString<CharT>::GetEmpty() noexcept
{
	static TString instance = {};
	return instance;
}

// Memory
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE TString<CharT> TString<CharT>::Copy() const noexcept
{
	return TString(*this);
}

template<typename CharT>
KOR_INLINE void TString<CharT>::Fill(SizeType length, CharType val) noexcept
{
	_data.SetNumUninitialized(length + 1);
	SMemoryOps::FillConstruct(*_data, val, length);
	_data[length] = CharConstant::Null;
}

template<typename CharT>
KOR_INLINE void TString<CharT>::Reset() noexcept
{
	_data.Reset();
	_data.Add(CharConstant::Null);
}

template<typename CharT>
KOR_INLINE void TString<CharT>::Empty() noexcept
{
	_data.Empty();
	_data.Add(CharConstant::Null);
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::Reserve(SizeType num) noexcept
{
	_data.Reserve(num + 1); // +1 for null terminator
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::ShrinkToFit() noexcept
{
	_data.ShrinkToFit();
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::Swap(TString& other) noexcept
{
	KOR_NAMESPACE::Swap(_data, other._data);
}

// Operators
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::operator==(const TString& other) const noexcept
{
	return Equals<ESearchCase::Sensitive>(other);
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::operator!=(const TString& other) const noexcept
{
	return !(*this == other);
}

template<typename CharT>
KOR_FORCEINLINE const CharT* TString<CharT>::operator*() const noexcept
{
	return *_data;
}

template<typename CharT>
KOR_FORCEINLINE CharT* TString<CharT>::operator*() noexcept
{
	return *_data;
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG CharT TString<CharT>::operator[](SizeType idx) const noexcept
{
	KOR_ASSERT(IsValidIndex(idx));
	return _data[idx];
}

template<typename CharT>
KOR_FORCEINLINE TString<CharT>& TString<CharT>::operator=(const TString& other) noexcept
{
	if (this != &other) [[ likely ]]
	{
		_data = other._data;
	}
	return *this;
}

template<typename CharT>
KOR_FORCEINLINE TString<CharT>& TString<CharT>::operator=(TString&& other) noexcept
{
	if (this != &other) [[ likely ]]
	{
		_data = Move(other._data);
	}
	return *this;
}

template<typename CharT>
KOR_INLINE TString<CharT> TString<CharT>::operator+(const TString& other) const noexcept
{
	const int32 thisLen = _data.GetNum() - 1;
	const int32 otherLen = other._data.GetNum() - 1;

	TString result(thisLen + otherLen + 1, Init::NoInit);

	StringOps::Copy(*result._data, *_data, thisLen);
	StringOps::Copy(*result._data + thisLen, *other._data, otherLen);
	result._data[thisLen + otherLen] = CharConstant::Null;

	return result;
}

template<typename CharT>
KOR_FORCEINLINE TString<CharT> TString<CharT>::operator+(TString&& other) const noexcept
{
	return operator+(other);
}

template<typename CharT>
KOR_INLINE TString<CharT>& TString<CharT>::operator+=(const TString& other) noexcept
{
	const int32 thisLen = _data.GetNum() - 1;
	const int32 otherLen = other._data.GetNum() - 1;

	_data.SetNumUninitialized(thisLen + otherLen + 1);
	StringOps::Copy(*_data + thisLen, *other._data, otherLen);
	_data[thisLen + otherLen] = CharConstant::Null;

	return *this;
}

template<typename CharT>
KOR_FORCEINLINE TString<CharT>& TString<CharT>::operator+=(TString&& other) noexcept
{
	return operator+=(other);
}

template<typename CharT>
KOR_INLINE TString<CharT> TString<CharT>::operator/(const TString& other) const noexcept
{
	const int32 thisLen = _data.GetNum() - 1;
	const int32 otherLen = other._data.GetNum() - 1;

	TString result(thisLen + 1 + otherLen + 1, Init::NoInit);

	StringOps::Copy(*result._data, *_data, thisLen);
	result._data[thisLen] = CharConstant::Slash;

	StringOps::Copy(* result._data + thisLen + 1, *other._data, otherLen);
	result._data[thisLen + 1 + otherLen] = CharConstant::Null;

	return result;
}

template<typename CharT>
KOR_INLINE TString<CharT>& TString<CharT>::operator/=(const TString& other) noexcept
{
	const int32 thisLen = _data.GetNum() - 1;
	const int32 otherLen = other._data.GetNum() - 1;

	_data.SetNum(thisLen + 1 + otherLen + 1);

	_data[thisLen] = CharConstant::Slash;
	StringOps::Copy(*_data + thisLen + 1, *other._data, otherLen);
	_data[thisLen + 1 + otherLen] = CharConstant::Null;

	return *this;
}

// Mutation
// -------------------------------------------------------------------------

template<typename CharT>
KOR_INLINE void TString<CharT>::Add(CharType other) noexcept
{
	_data.Pop(); // remove null terminator
	_data.Append({other, CharConstant::Null});
}

template<typename CharT>
KOR_INLINE void TString<CharT>::Append(const TString& other) noexcept
{
	_data.Pop(); // remove null terminator
	_data.Append(other._data); // includes other's null terminator
}

template<typename CharT>
KOR_INLINE void TString<CharT>::Append(TString&& other) noexcept
{
	_data.Pop(); // remove null terminator
	_data.Append(Move(other._data)); // includes other's null terminator
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::Append(const CharType* text) noexcept
{
	Append(text, StringOps::Length(text));
}

template<typename CharT>
KOR_INLINE void TString<CharT>::Append(const CharType* text, SizeType len) noexcept
{
	_data.Pop(); // remove null terminator
	_data.Append(text, len);
	_data.Add(CharConstant::Null);
}

template<typename CharT>
template<TSize N>
KOR_FORCEINLINE void TString<CharT>::Append(const CharType (&text)[N]) noexcept
{
	Append(text, N - 1);
}

template<typename CharT>
KOR_INLINE void TString<CharT>::RemoveAt(SizeType idx, SizeType count) noexcept
{
	KOR_ASSERT(idx >= 0 && idx + count <= _data.GetNum() - 1);
	_data.RemoveAt(idx, count);
	_data[_data.GetNum() - 1] = CharConstant::Null;
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::ToUpper() noexcept
{
	return StringOps::ToUpper(*_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::ToLower() noexcept
{
	return StringOps::ToLower(*_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::TrimStart() noexcept
{
	const int32 count = StringOps::template CountWhitespaces<ESearchDir::Forward>(*_data, _data.GetNum() - 1);
	return ChopLeft(count);
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::TrimEnd() noexcept
{
	const int32 count = StringOps::template CountWhitespaces<ESearchDir::Backward>(*_data, _data.GetNum() - 1);
	return ChopRight(count);
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::Trim() noexcept
{
	TrimStart();
	TrimEnd();
}

template<typename CharT>
KOR_INLINE void TString<CharT>::ChopRight(SizeType idx) noexcept
{
	// Remove everything from idx to end (excluding null terminator)
	KOR_ASSERT(idx >= 0 && idx < _data.GetNum() - 1);
	const SizeType count = _data.GetNum() - 1 - idx;
	_data.RemoveAt(idx, count);
	_data[_data.GetNum() - 1] = CharConstant::Null;
}

template<typename CharT>
KOR_INLINE void TString<CharT>::ChopLeft(SizeType idx) noexcept
{
	// Remove everything before idx
	KOR_ASSERT(idx >= 0 && idx < _data.GetNum() - 1);
	_data.RemoveAt(0, idx);
	// null terminator survives since we removed from the front
}

template<typename CharT>
KOR_INLINE void TString<CharT>::ChopRange(SizeType firstIdx, SizeType secondIdx) noexcept
{
	KOR_ASSERT(firstIdx >= 0 && secondIdx >= firstIdx && secondIdx < _data.GetNum() - 1);
	_data.RemoveAt(firstIdx, secondIdx - firstIdx + 1);
	_data[_data.GetNum() - 1] = CharConstant::Null;
}

template<typename CharT>
KOR_INLINE void TString<CharT>::Insert(SizeType idx, const TString& other) noexcept
{
	KOR_ASSERT(idx >= 0 && idx < _data.GetNum() - 1);
	// Insert without the other's null terminator
	_data.Insert(idx, *other._data, other._data.GetNum() - 1);
	_data[_data.GetNum() - 1] = CharConstant::Null;
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE void TString<CharT>::Replace(const TString& from, const TString& to) noexcept
{
	StringOps::template Replace<Case>(*_data, *from._data, *to._data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::Replace(const TString& from, const TString& to, ESearchCase searchCase) noexcept
{
	if (searchCase == ESearchCase::Sensitive) Replace<ESearchCase::Sensitive>(from, to);
	else Replace<ESearchCase::Insensitive>(from, to);
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE void TString<CharT>::Replace(CharType from, CharType to) noexcept
{
	StringOps::template Replace<Case>(*_data, from, to, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE void TString<CharT>::Replace(CharType from, CharType to, ESearchCase searchCase) noexcept
{
	if (searchCase == ESearchCase::Sensitive) Replace<ESearchCase::Sensitive>(from, to);
	else return Replace<ESearchCase::Insensitive>(from, to);
}

// Queries
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::IsAscii() const noexcept
{
	return StringOps::IsAscii(*_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::IsNumeric() const noexcept
{
	return StringOps::IsNumeric(*_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::IsWhitespace() const noexcept
{
	return StringOps::IsWhitespace(*_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::IsUpper() const noexcept
{
	return StringOps::IsUpper(*_data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::IsLower() const noexcept
{
	return StringOps::IsLower(*_data, _data.GetNum() - 1);
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE int32 TString<CharT>::Compare(const TString& other) const noexcept
{
	return StringOps::template Compare<Case>(*_data, *other._data, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE int32 TString<CharT>::Compare(const TString& other, ESearchCase searchCase) const noexcept
{
	return StringOps::Compare(*_data, *other._data, _data.GetNum() - 1, searchCase);
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TString<CharT>::Equals(const TString& other) const noexcept
{
	if (_data.GetNum() != other._data.GetNum()) return false;
	return StringOps::template Compare<Case>(*_data, *other._data, _data.GetNum() - 1) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::Equals(const TString& other, ESearchCase searchCase) const noexcept
{
	if (_data.GetNum() != other._data.GetNum()) return false;
	return StringOps::Compare(*_data, *other._data, _data.GetNum() - 1, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TString<CharT>::StartsWith(const TString& val) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	if (valLen > len) return false;
	return StringOps::template Compare<Case>(*_data, *val._data, valLen) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::StartsWith(const TString& val, ESearchCase searchCase) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	if (valLen > len) return false;
	return StringOps::Compare(*_data, *val._data, valLen, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TString<CharT>::EndsWith(const TString& val) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	if (valLen > len) return false;
	return StringOps::template Compare<Case>(*_data + (len - valLen), *val._data, valLen) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::EndsWith(const TString& val, ESearchCase searchCase) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	if (valLen > len) return false;
	return StringOps::Compare(*_data + (len - valLen), *val._data, valLen, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_FORCEINLINE bool TString<CharT>::Contains(const TString& val) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	return StringOps::template Find<Case, Dir>(*_data, *val._data, len, valLen) != KOR_INDEX_NONE;
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::Contains(const TString& val, ESearchCase searchCase, ESearchDir searchDir) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	return StringOps::Find(*_data, *val._data, len, valLen, searchCase, searchDir) != KOR_INDEX_NONE;
}

template<typename CharT>
template<ESearchCase Case>
KOR_FORCEINLINE bool TString<CharT>::ContainsAt(const TString& val, SizeType index) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	if (index > len) return false;
	return StringOps::template Compare<Case>(*_data + index, *val._data, valLen) == 0;
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::ContainsAt(const TString& val, SizeType index, ESearchCase searchCase) const noexcept
{
	const int32 len = _data.GetNum() - 1;
	const int32 valLen = val._data.GetNum() - 1;

	if (index > len) return false;
	return StringOps::Compare(*_data + index, *val._data, valLen, searchCase) == 0;
}

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_FORCEINLINE typename TString<CharT>::SizeType TString<CharT>::Find(const TString& val) const noexcept
{
	return StringOps::template Find<Case, Dir>(*_data, *val._data, _data.GetNum() - 1, val._data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::SizeType TString<CharT>::Find(const TString& val, ESearchCase searchCase, ESearchDir searchDir) const noexcept
{
	return StringOps::Find(*_data, *val._data, _data.GetNum() - 1, val._data.GetNum() - 1, searchCase, searchDir);
}

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_FORCEINLINE typename TString<CharT>::SizeType TString<CharT>::Find(CharType c) const noexcept
{
	return StringOps::template Find<Case, Dir>(*_data, c, _data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::SizeType TString<CharT>::Find(CharType c, ESearchCase searchCase, ESearchDir searchDir) const noexcept
{
	return StringOps::Find(*_data, c, _data.GetNum() - 1, searchCase, searchDir);
}

// Substrings
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE_DEBUG TString<CharT> TString<CharT>::Sub(SizeType start, SizeType length) const noexcept
{
	const SizeType len = _data.GetNum() - 1;
	KOR_ASSERT(start + length <= len);
	return TString(_data.GetData() + start, length);
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG TStringView<CharT> TString<CharT>::SubView(SizeType start, SizeType length) const noexcept
{
	const SizeType len = _data.GetNum() - 1;
	KOR_ASSERT(start + length <= len);
	return TStringView<CharT>(_data.GetData() + start, length);
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG TString<CharT> TString<CharT>::Left(SizeType count) const noexcept
{
	KOR_ASSERT(count <= _data.GetNum() - 1);
	return TString(_data.GetData(), count);
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG TStringView<CharT> TString<CharT>::LeftView(SizeType count) const noexcept
{
	KOR_ASSERT(count <= _data.GetNum() - 1);
	return TStringView<CharT>(_data.GetData(), count);
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG TString<CharT> TString<CharT>::Right(SizeType count) const noexcept
{
	const SizeType len = _data.GetNum() - 1;
	KOR_ASSERT(count <= len);
	return TString(_data.GetData() + (len - count), count);
}

template<typename CharT>
KOR_FORCEINLINE_DEBUG TStringView<CharT> TString<CharT>::RightView(SizeType count) const noexcept
{
	const SizeType len = _data.GetNum() - 1;
	KOR_ASSERT(count <= len);
	return TStringView<CharT>(_data.GetData() + (len - count), count);
}

template<typename CharT>
KOR_FORCEINLINE TStringView<CharT> TString<CharT>::View() const noexcept
{
	return TStringView<CharT>(_data.GetData(), _data.GetNum() - 1);
}

// Splitting
// -------------------------------------------------------------------------

template<typename CharT>
template<ESearchCase Case, ESearchDir Dir>
KOR_INLINE bool TString<CharT>::Split(const TString& delim, TString* outLeft, TString* outRight) const noexcept
{
	const SizeType thisLen = _data.GetNum() - 1;
	const SizeType delimLen = delim._data.GetNum() - 1;

	const SizeType foundIdx = StringOps::template Find<Case, Dir>(*_data, *delim._data, thisLen, delimLen);

	if (foundIdx == KOR_INDEX_NONE)
	{
		if (outLeft) *outLeft = *this;
		if (outRight) *outRight = TString();
		return false;
	}

	if (outLeft) *outLeft = TString(*_data, foundIdx);
	if (outRight) *outRight = TString(*_data + foundIdx + delimLen, thisLen - foundIdx - delimLen);
	return true;
}

template<typename CharT>
KOR_FORCEINLINE bool TString<CharT>::Split(const TString& delim, TString* outLeft, TString* outRight, ESearchCase searchCase, ESearchDir searchDir) const noexcept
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
KOR_INLINE TArray<TString<CharT>> TString<CharT>::SplitToArray(const TString& delim, bool discardEmpty) const noexcept
{
	TArray<TString> result;

	const SizeType delimLen = delim._data.GetNum() - 1;
	const CharT* cursor = *_data;
	SizeType remaining = _data.GetNum() - 1;

	while (remaining > 0)
	{
		const SizeType foundIdx = StringOps::template Find<Case, ESearchDir::Forward>(cursor, *delim._data, remaining, delimLen);

		if (foundIdx == KOR_INDEX_NONE)
		{
			if (!discardEmpty || remaining > 0)
			{
				result.Add(TString(cursor, remaining));
			}
			break;
		}

		if (!discardEmpty || foundIdx > 0)
		{
			result.Add(TString(cursor, foundIdx));
		}

		cursor += foundIdx + delimLen;
		remaining -= foundIdx + delimLen;
	}

	return result;
}

template<typename CharT>
KOR_FORCEINLINE TArray<TString<CharT>> TString<CharT>::SplitToArray(const TString& delim, bool discardEmpty, ESearchCase searchCase) const noexcept
{
	return searchCase == ESearchCase::Sensitive
		? SplitToArray<ESearchCase::Sensitive>(delim, discardEmpty)
		: SplitToArray<ESearchCase::Insensitive>(delim, discardEmpty);
}

// Formatting
// -------------------------------------------------------------------------

namespace Detail
{
	template<typename CharT, typename FmtT>
	struct TTStringFormatTraits
	{
		static_assert(TIsCharacter<CharT>::Value, "CharT must be character type");

	private:
		using RawFmtT = typename TClean<FmtT>::Type;
		using PureFmt = typename TClean<typename TRemovePointer<typename TRemoveExtent<RawFmtT>::Type>::Type>::Type;

	public:
		enum
		{
			IsCString = (TIsPointer<RawFmtT>::Value && TIsSame<PureFmt, CharT>::Value),
			IsCArray = (TIsArray<RawFmtT>::Value && TIsSame<PureFmt, CharT>::Value),

			IsTString = TIsSame<RawFmtT, TString<CharT>>::Value,

			IsValid = IsCArray || IsCString || IsTString
		};
	};
}

template<typename CharT>
template<typename FmtT, typename ... VarTypes>
KOR_INLINE TString<CharT> TString<CharT>::Format(const FmtT& fmt, const VarTypes&... args) noexcept
{
	using StringTraits = Detail::TTStringFormatTraits<CharT, FmtT>;
	static_assert(sizeof...(VarTypes) > 0, "No arguments provided. Use construction from fmt directly instead");
	static_assert(StringTraits::IsValid, "Format variable is not valid");

	const CharType* format = nullptr;
	if constexpr (StringTraits::IsTString) { format = fmt.GetChars(); }
	else if constexpr (StringTraits::IsCArray || StringTraits::IsCString) { format = fmt; }

	// Pre-allocate 512 chars — covers the majority of format strings without reallocation
	constexpr int32 InlineBufferSize = 512;

	// Upper bound for guessing the size, only used when the platform doesn't report it
	constexpr int32 MaxGuessedBufferSize = 1 << 20;

	TString result;
	int32 bufferSize = InlineBufferSize;
	int32 written = 0;
	while (true)
	{
		result._data.SetNumUninitialized(bufferSize);

		written = StringOps::Format(result._data.GetData(), format, bufferSize, args...);
		if ((uint32)written < (uint32)bufferSize) [[ likely ]] break; // negative wraps above

		if (written >= bufferSize)
		{
			// Buffer was too small, required size is known
			bufferSize = written + 1;
		}
		else if (bufferSize < MaxGuessedBufferSize)
		{
			// Either an error or truncation, wide variants (and MSVC) report both as negative
			bufferSize *= 4;
		}
		else
		{
			return TString::GetEmpty();
		}
	}

	// Shrink to actual size
	result._data.SetNumUninitialized(written + 1);

	// MSVC wide does not null terminate on truncation, ensure null terminator explicitly
	result._data[written] = CharConstant::Null;
	return result;
}

template<typename CharT>
template<typename StringT, typename ... ArgTypes>
KOR_FORCEINLINE void TString<CharT>::AppendFormat(const StringT& fmt, const ArgTypes&... args) noexcept
{
	Append(TString::Format(fmt, args...));
}

// Conversions
// -------------------------------------------------------------------------

template<typename CharT>
KOR_INLINE TString<CharT> TString<CharT>::FromInt(int64 value, int32 base) noexcept
{
	TString result(KOR_CHAR_BUFFER_SIZE_Int64, Init::NoInit);

	const int32 convLen = StringOps::FromInt(*result._data, value, KOR_CHAR_BUFFER_SIZE_Int64, base);
	KOR_ASSERT(convLen > 0);

	result._data.SetNum(convLen + 1);
	result._data[convLen] = CharConstant::Null;

	return result;
}

template<typename CharT>
KOR_INLINE TString<CharT> TString<CharT>::FromUInt(uint64 value, int32 base) noexcept
{
	TString result(KOR_CHAR_BUFFER_SIZE_UInt64, Init::NoInit);

	const int32 convLen = StringOps::FromUInt(*result._data, value, KOR_CHAR_BUFFER_SIZE_UInt64, base);
	KOR_ASSERT(convLen > 0);

	result._data.SetNum(convLen + 1);
	result._data[convLen] = CharConstant::Null;

	return result;
}

template<typename CharT>
KOR_FORCEINLINE int64 TString<CharT>::ToInt(int32 base) const noexcept
{
	return StringOps::ToInt(*_data, base);
}

template<typename CharT>
KOR_FORCEINLINE uint64 TString<CharT>::ToUInt(int32 base) const noexcept
{
	return StringOps::ToUInt(*_data, base);
}

template<typename CharT>
template<EFloatFormat Format>
KOR_INLINE TString<CharT> TString<CharT>::FromFloat(double value, uint8 precision) noexcept
{
	TString result(KOR_CHAR_BUFFER_SIZE_Double, Init::NoInit);

	const int32 convLen = StringOps::template FromFloat<Format>(*result._data, value, KOR_CHAR_BUFFER_SIZE_Double, precision);
	KOR_ASSERT(convLen > 0);

	result._data.SetNum(convLen + 1);
	result._data[convLen] = CharConstant::Null;

	return result;
}

template<typename CharT>
KOR_FORCEINLINE TString<CharT> TString<CharT>::FromFloat(double value, uint8 precision, EFloatFormat format) noexcept
{
	switch (format)
	{
		case EFloatFormat::Fixed:
			return FromFloat<EFloatFormat::Fixed>(value, precision);
		case EFloatFormat::Scientific:
			return FromFloat<EFloatFormat::Scientific>(value, precision);
		default:
			return FromFloat<EFloatFormat::Compact>(value, precision);
	}
}

template<typename CharT>
KOR_FORCEINLINE double TString<CharT>::ToFloat() const noexcept
{
	return StringOps::ToFloat(*_data);
}

template<typename CharT>
template<typename OtherCharType>
KOR_INLINE TString<CharT> TString<CharT>::ConvertFrom(const OtherCharType* str, SizeType length) noexcept
{
	const SizeType convLen = TStringOps<OtherCharType>::template ConvertedLength<CharT>(str, length);
	KOR_ASSERT(convLen > 0);

	TString result(convLen + 1, Init::NoInit);

	TStringOps<OtherCharType>::template Convert<CharT>(*result._data, str, length);
	result._data[convLen] = CharConstant::Null;

	return result;
}

template<typename CharT>
template<typename OtherCharType>
KOR_FORCEINLINE TString<CharT> TString<CharT>::ConvertFrom(const TString<OtherCharType>& str) noexcept
{
	return ConvertFrom(*str._data, str._data.GetNum() - 1);
}

template<typename CharT>
template<typename OtherCharType>
KOR_FORCEINLINE TString<OtherCharType> TString<CharT>::ConvertTo() const noexcept
{
	return TString<OtherCharType>::ConvertFrom(*_data, _data.GetNum() - 1);
}

// Iteration
// -------------------------------------------------------------------------

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::IteratorType TString<CharT>::begin() noexcept
{
	return _data.begin();
}

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::ConstIteratorType TString<CharT>::begin() const noexcept
{
	return _data.begin();
}

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::IteratorType TString<CharT>::end() noexcept
{
	return *_data + (_data.GetNum() - 1);
}

template<typename CharT>
KOR_FORCEINLINE typename TString<CharT>::ConstIteratorType TString<CharT>::end() const noexcept
{
	return *_data + (_data.GetNum() - 1);
}

// Container traits
// -------------------------------------------------------------------------

template<typename T>
struct TContainerTraits<TString<T>>
	: TContainerTraitsBase<TString<T>>
{
	using ElementType = T;
	using AllocatorType = typename TContainerTraits<typename TString<T>::DataType>::AllocatorFamilyType;
	using SizeType = typename TContainerTraits<typename TString<T>::DataType>::SizeType;

	enum { InlineMemory = true };
};

// Archive operator<< && operator>>
// -------------------------------------------------------------------------

template<typename CharType>
KOR_FORCEINLINE_DEBUG static SArchive& operator<<(SArchive& ar, const TString<CharType>& str)
{
	ar.Write(str.GetChars(), str.GetLength());
	return ar;
}

template<typename CharType>
KOR_FORCEINLINE_DEBUG static SArchive& operator>>(SArchive& ar, TString<CharType>& str)
{
	typename TString<CharType>::DataType newData;
	ar >> newData;
	str = TString<CharType>(Move(newData));
	return ar;
}
