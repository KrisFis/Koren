// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

namespace Detail
{
	template<typename T>
	KOR_FORCEINLINE T* MakeOptionalValue(const T& value) noexcept
	{
		T* data = SMemoryOps::Malloc<T>();
		SMemoryOps::CopyConstruct(data, &value);
		return data;
	}

	template<typename T>
	KOR_FORCEINLINE T* MakeOptionalValue(T&& value) noexcept
	{
		T* data = SMemoryOps::Malloc<T>();
		SMemoryOps::MoveConstruct(data, &value);
		return data;
	}
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(const TOptional& other) noexcept
	: _data(other._data ? Detail::MakeOptionalValue<ElementType>(*other._data) : nullptr)
{}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(TOptional&& other) noexcept
	: _data(other._data)
{
	other._data = nullptr;
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(const ElementType& value) noexcept
	: _data(Detail::MakeOptionalValue<ElementType>(value))
{}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(ElementType&& value) noexcept
	: _data(Detail::MakeOptionalValue<ElementType>(Move(value)))
{}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::~TOptional() noexcept
{
	Reset();
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::operator==(const TOptional& other) const noexcept
{
	if (!_data || !other._data) return _data == other._data;
	return *_data == *other._data;
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::operator!=(const TOptional& other) const noexcept
{
	return !operator==(other);
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>& TOptional<ElementT>::operator=(const TOptional& other) noexcept
{
	if (this != &other) *this = TOptional(other);
	return *this;
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>& TOptional<ElementT>::operator=(TOptional&& other) noexcept
{
	if (this == &other) return *this;

	Reset();
	_data = other._data;
	other._data = nullptr;
	return *this;
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>& TOptional<ElementT>::operator=(const ElementType& value) noexcept
{
	Set(value);
	return *this;
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>& TOptional<ElementT>::operator=(ElementType&& value) noexcept
{
	Set(Move(value));
	return *this;
}

template<typename ElementT>
KOR_FORCEINLINE const ElementT* TOptional<ElementT>::operator->() const noexcept
{
	return _data;
}

template<typename ElementT>
KOR_FORCEINLINE ElementT* TOptional<ElementT>::operator->() noexcept
{
	return _data;
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::IsValid() const noexcept
{
	return _data != nullptr;
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::IsSet() const noexcept
{
	return IsValid();
}

template<typename ElementT>
KOR_FORCEINLINE ElementT TOptional<ElementT>::Get(const ElementType& defaultValue) const KOR_NOEXCEPT_EXPR(ElementType(defaultValue))
{
	return IsSet() ? *_data : defaultValue;
}

template<typename ElementT>
KOR_FORCEINLINE ElementT TOptional<ElementT>::Get() const KOR_NOEXCEPT_EXPR(IsSet() ? *_data : ElementType())
{
	return IsSet() ? *_data : ElementType();
}

template<typename ElementT>
KOR_FORCEINLINE const ElementT& TOptional<ElementT>::GetRef() const noexcept
{
	return *_data;
}

template<typename ElementT>
KOR_FORCEINLINE ElementT& TOptional<ElementT>::GetRef() noexcept
{
	return *_data;
}

template<typename ElementT>
KOR_FORCEINLINE void TOptional<ElementT>::Set(const ElementType& value) noexcept
{
	// Construct first because value may refer to the current element.
	*this = TOptional(value);
}

template<typename ElementT>
KOR_FORCEINLINE void TOptional<ElementT>::Set(ElementType&& value) noexcept
{
	*this = TOptional(Move(value));
}

template<typename ElementT>
KOR_FORCEINLINE void TOptional<ElementT>::Reset() noexcept
{
	if (_data)
	{
		SMemoryOps::Destruct(_data);
		SMemoryOps::Free(_data, alignof(ElementType));
		_data = nullptr;
	}
}

// Archive operator<< && operator>>
// -------------------------------------------------------------------------

template<typename T>
KOR_FORCEINLINE_DEBUG static SArchive& operator<<(SArchive& ar, const TOptional<T>& optional)
{
	if (optional.IsSet())
	{
		ar << optional.GetRef();
	}

	return ar;
}

template<typename T>
KOR_FORCEINLINE_DEBUG static SArchive& operator>>(SArchive& ar, TOptional<T>& optional)
{
	if (optional.IsSet())
	{
		ar >> optional.GetRef();
	}

	return ar;
}
