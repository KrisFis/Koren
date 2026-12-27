// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename WordT>
KOR_FORCEINLINE constexpr TBitReference<WordT>::TBitReference(WordType& data, WordType mask) noexcept
	: _data(data)
	, _mask(mask)
{}

template<typename WordT>
KOR_NODISCARD KOR_FORCEINLINE constexpr TBitReference<WordT>::operator bool() const noexcept
{
	return Get();
}

template<typename WordT>
KOR_FORCEINLINE constexpr TBitReference<WordT>& TBitReference<WordT>::operator=(const TBitReference& other) noexcept
{
	Set(other.Get());
	return *this;
}

template<typename WordT>
KOR_FORCEINLINE constexpr TBitReference<WordT>& TBitReference<WordT>::operator=(bool value) noexcept
{
	Set(value);
	return *this;
}

template<typename WordT>
KOR_FORCEINLINE constexpr TBitReference<WordT>& TBitReference<WordT>::operator|=(bool value) noexcept
{
	const WordType pattern = (WordType)(WordType(0) - WordType(value)); // all ones or all zeros
	_data = (WordType)(_data | (_mask & pattern));
	return *this;
}

template<typename WordT>
KOR_FORCEINLINE constexpr TBitReference<WordT>& TBitReference<WordT>::operator&=(bool value) noexcept
{
	const WordType pattern = (WordType)(WordType(0) - WordType(value)); // all ones or all zeros
	_data = (WordType)(_data & (~_mask | pattern));
	return *this;
}

template<typename WordT>
KOR_FORCEINLINE constexpr bool TBitReference<WordT>::Get() const noexcept
{
	return (_data & _mask) != 0;
}

template<typename WordT>
KOR_FORCEINLINE constexpr void TBitReference<WordT>::Set(bool value) noexcept
{
	const WordType pattern = (WordType)(WordType(0) - WordType(value)); // all ones or all zeros
	_data = (WordType)((_data & ~_mask) | (_mask & pattern));
}

template<typename WordT>
KOR_FORCEINLINE constexpr TConstBitReference<WordT>::TConstBitReference(const WordType& data, WordType mask) noexcept
	: _data(data)
	, _mask(mask)
{}

template<typename WordT>
KOR_NODISCARD KOR_FORCEINLINE constexpr TConstBitReference<WordT>::operator bool() const noexcept
{
	return Get();
}

template<typename WordT>
KOR_FORCEINLINE constexpr bool TConstBitReference<WordT>::Get() const noexcept
{
	return (_data & _mask) != 0;
}