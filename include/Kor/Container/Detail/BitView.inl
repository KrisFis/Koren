// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitView<WordT, SizeT>::TBitView(nulltype) noexcept
{}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitView<WordT, SizeT>::TBitView(WordType* data, SizeType num) noexcept
	: TBitView(data, 0, num)
{}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE_DEBUG constexpr TBitView<WordT, SizeT>::TBitView(WordType* data, SizeType offset, SizeType num) noexcept
	: _data(data), _offset(offset), _num(num)
{
	KOR_ASSERT(data != nullptr || (offset == 0 && num == 0));
	KOR_ASSERT(offset >= 0 && num >= 0 && num <= TLimits<SizeType>::Max - offset);
}

template<typename WordT, typename SizeT>
template<usize N>
KOR_FORCEINLINE constexpr TBitView<WordT, SizeT>::TBitView(WordType (&data)[N]) noexcept
	: _data(data), _num((SizeType)(N * BitsPerWord))
{
	static_assert(N <= TLimits<SizeType>::Max / BitsPerWord, "Bit count exceeds SizeType");
}

template<typename WordT, typename SizeT>
template<typename OtherWordT>
requires (IsSame_V<OtherWordT, WordT> || IsSame_V<OtherWordT, typename TRemoveConst<WordT>::Type>)
KOR_FORCEINLINE_DEBUG constexpr TBitView<WordT, SizeT>::TBitView(TArrayView<OtherWordT, SizeType> words) noexcept
	: _data(words.GetData())
{
	KOR_ASSERT(words.GetNum() >= 0 && words.GetNum() <= TLimits<SizeType>::Max / BitsPerWord);
	_num = words.GetNum() * BitsPerWord;
}

template<typename WordT, typename SizeT>
template<typename OtherWordT>
requires (IsConst_V<WordT> && IsSame_V<OtherWordT, typename TRemoveConst<WordT>::Type>)
KOR_FORCEINLINE constexpr TBitView<WordT, SizeT>::TBitView(TBitView<OtherWordT, SizeType> other) noexcept
	: TBitView(other.GetData(), other.GetBitOffset(), other.GetNum())
{}

template<typename WordT, typename SizeT>
inline constexpr bool TBitView<WordT, SizeT>::operator==(const TBitView& other) const noexcept
{
	return _num == other._num && Algo::EqualBits(_data, _offset, other._data, other._offset, _num);
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE_DEBUG constexpr typename TBitView<WordT, SizeT>::ReferenceType TBitView<WordT, SizeT>::operator[](SizeType idx) const noexcept
{
	KOR_ASSERT(IsValidIndex(idx));
	return begin()[idx];
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr WordT* TBitView<WordT, SizeT>::GetData() const noexcept
{
	return _data;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr SizeT TBitView<WordT, SizeT>::GetBitOffset() const noexcept
{
	return _offset;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr SizeT TBitView<WordT, SizeT>::GetNum() const noexcept
{
	return _num;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr bool TBitView<WordT, SizeT>::IsEmpty() const noexcept
{
	return _num == 0;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr bool TBitView<WordT, SizeT>::IsValidIndex(SizeType idx) const noexcept
{
	return idx >= 0 && idx < _num;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE_DEBUG constexpr bool TBitView<WordT, SizeT>::GetAt(SizeType idx, bool fallback) const noexcept
{
	return IsValidIndex(idx) ? begin()[idx].Get() : fallback;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE_DEBUG constexpr bool TBitView<WordT, SizeT>::SetAt(SizeType idx, bool val) const noexcept requires (!IsConst_V<WordType>)
{
	if (!IsValidIndex(idx)) return false;
	begin()[idx] = val;
	return true;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE_DEBUG constexpr bool TBitView<WordT, SizeT>::FlipAt(SizeType idx) const noexcept requires (!IsConst_V<WordType>)
{
	if (!IsValidIndex(idx)) return false;
	auto bit = begin()[idx];
	bit = !bit;
	return true;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE_DEBUG constexpr TBitView<WordT, SizeT> TBitView<WordT, SizeT>::SubView(SizeType idx, SizeType num) const noexcept
{
	KOR_ASSERT(idx >= 0 && idx <= _num && num >= 0 && num <= _num - idx);
	return TBitView(_data, _offset + idx, num);
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitView<WordT, SizeT> TBitView<WordT, SizeT>::LeftView(SizeType num) const noexcept
{
	return SubView(0, num);
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE_DEBUG constexpr TBitView<WordT, SizeT> TBitView<WordT, SizeT>::RightView(SizeType num) const noexcept
{
	KOR_ASSERT(num >= 0 && num <= _num);
	return SubView(_num - num, num);
}

template<typename WordT, typename SizeT>
inline constexpr SizeT TBitView<WordT, SizeT>::FindIndex(bool val) const noexcept
{
	return Algo::FindBitIndex(_data, _offset, _num, val);
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr typename TBitView<WordT, SizeT>::IteratorType TBitView<WordT, SizeT>::begin() const noexcept
{
	return IteratorType(_data, _offset);
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr typename TBitView<WordT, SizeT>::IteratorType TBitView<WordT, SizeT>::end() const noexcept
{
	return IteratorType(_data, _offset + _num);
}
