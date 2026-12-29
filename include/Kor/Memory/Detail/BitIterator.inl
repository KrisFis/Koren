// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT>::TBitIterator(WordType* data, SizeType startIdx) noexcept
	: _data(data)
	, _idx(startIdx)
{}

template<typename WordT, typename SizeT>
template<typename OtherWordT, typename>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT>::TBitIterator(const TBitIterator<OtherWordT, SizeT>& other) noexcept
	: _data(other.GetData())
	, _idx(other.GetIndex())
{}

template<typename WordT, typename SizeT>
KOR_NODISCARD KOR_FORCEINLINE constexpr typename TBitIterator<WordT, SizeT>::ReferenceType TBitIterator<WordT, SizeT>::operator*() const noexcept
{
	return GetValue();
}

template<typename WordT, typename SizeT>
KOR_NODISCARD KOR_FORCEINLINE constexpr typename TBitIterator<WordT, SizeT>::ReferenceType TBitIterator<WordT, SizeT>::operator[](SizeType offset) const noexcept
{
	return (*this + offset).GetValue();
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT>& TBitIterator<WordT, SizeT>::operator++() noexcept
{
	++_idx;
	return *this;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT> TBitIterator<WordT, SizeT>::operator++(int) noexcept
{
	TBitIterator tmp(*this);
	++_idx;
	return tmp;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT>& TBitIterator<WordT, SizeT>::operator+=(SizeType offset) noexcept
{
	_idx += offset;
	return *this;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT>& TBitIterator<WordT, SizeT>::operator--() noexcept
{
	--_idx;
	return *this;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT> TBitIterator<WordT, SizeT>::operator--(int) noexcept
{
	TBitIterator tmp(*this);
	--_idx;
	return tmp;
}

template<typename WordT, typename SizeT>
KOR_FORCEINLINE constexpr TBitIterator<WordT, SizeT>& TBitIterator<WordT, SizeT>::operator-=(SizeType offset) noexcept
{
	_idx -= offset;
	return *this;
}

template<typename WordT, typename SizeT>
KOR_NODISCARD KOR_FORCEINLINE_DEBUG constexpr typename TBitIterator<WordT, SizeT>::ReferenceType TBitIterator<WordT, SizeT>::GetValue() const noexcept
{
	KOR_ASSERT_DEBUG(_data != nullptr && _idx >= 0);

	const USizeType idx = (USizeType)_idx;
	WordType& word = _data[idx / BitsPerWord];
	const CleanWordType mask = (CleanWordType)(CleanWordType(1) << (idx % BitsPerWord));

	return MakeBitReference(word, mask);
}

template<typename WordT, typename SizeT>
KOR_NODISCARD KOR_FORCEINLINE constexpr typename TBitIterator<WordT, SizeT>::WordType* TBitIterator<WordT, SizeT>::GetData() const noexcept
{
	return _data;
}

template<typename WordT, typename SizeT>
KOR_NODISCARD KOR_FORCEINLINE constexpr typename TBitIterator<WordT, SizeT>::SizeType TBitIterator<WordT, SizeT>::GetIndex() const noexcept
{
	return _idx;
}
