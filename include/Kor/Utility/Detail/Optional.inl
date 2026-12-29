// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(const TOptional& other) noexcept
{
	if (other.IsSet()) Set(other.GetRef());
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(TOptional&& other) noexcept
{
	*this = Move(other);
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(const ElementType& value) noexcept
{
	Set(value);
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::TOptional(ElementType&& value) noexcept
{
	Set(Move(value));
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>::~TOptional() noexcept
{
	Reset();
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::operator==(const TOptional& other) const noexcept
{
	if (_isSet != other._isSet) return false;
	return !_isSet || *_data == *other._data;
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::operator!=(const TOptional& other) const noexcept
{
	return !operator==(other);
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>& TOptional<ElementT>::operator=(const TOptional& other) noexcept
{
	if (this == &other) return *this;

	if (other.IsSet()) Set(other.GetRef());
	else Reset();
	return *this;
}

template<typename ElementT>
KOR_FORCEINLINE TOptional<ElementT>& TOptional<ElementT>::operator=(TOptional&& other) noexcept
{
	if (this == &other) return *this;

	if (other.IsSet())
	{
		Set(Move(other.GetRef()));
		other.Reset();
	}
	else
	{
		Reset();
	}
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
	return _isSet ? _data.Get() : nullptr;
}

template<typename ElementT>
KOR_FORCEINLINE ElementT* TOptional<ElementT>::operator->() noexcept
{
	return _isSet ? _data.Get() : nullptr;
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::IsValid() const noexcept
{
	return _isSet;
}

template<typename ElementT>
KOR_FORCEINLINE bool TOptional<ElementT>::IsSet() const noexcept
{
	return _isSet;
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
	if (_isSet && _data.Get() == &value) return;

	Reset();
	_data.Construct(value);
	_isSet = true;
}

template<typename ElementT>
KOR_FORCEINLINE void TOptional<ElementT>::Set(ElementType&& value) noexcept
{
	if (_isSet && _data.Get() == &value) return;

	Reset();
	_data.Construct(Move(value));
	_isSet = true;
}

template<typename ElementT>
KOR_FORCEINLINE void TOptional<ElementT>::Reset() noexcept
{
	if (_isSet)
	{
		_data.Destruct();
		_isSet = false;
	}
}

// Archive operator<< && operator>>
// -------------------------------------------------------------------------

template<typename T>
KOR_FORCEINLINE_DEBUG static CArchive& operator<<(CArchive& ar, const TOptional<T>& optional)
{
	if (optional.IsSet())
	{
		ar << optional.GetRef();
	}

	return ar;
}

template<typename T>
KOR_FORCEINLINE_DEBUG static CArchive& operator>>(CArchive& ar, TOptional<T>& optional)
{
	if (optional.IsSet())
	{
		ar >> optional.GetRef();
	}

	return ar;
}
