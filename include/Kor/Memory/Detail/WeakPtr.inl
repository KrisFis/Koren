// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::TWeakPtr(Detail::SNullType*) noexcept
{}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::TWeakPtr(Detail::CReferencerBase& ref) noexcept
	: _referencerProxy(&ref)
{
	_referencerProxy.AddWeak();
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::TWeakPtr(const TWeakPtr& other) noexcept
	: _referencerProxy(other._referencerProxy)
{
	_referencerProxy.AddWeak();
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::TWeakPtr(TWeakPtr&& other) noexcept
	: _referencerProxy(other._referencerProxy)
{
	other._referencerProxy.Set(nullptr);
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::TWeakPtr(const TSharedPtr<T>& other) noexcept
	: _referencerProxy(other._referencerProxy)
{
	_referencerProxy.AddWeak();
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::TWeakPtr(TSharedPtr<T>&& other) noexcept
	: TWeakPtr(other)
{
	other.Reset();
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::~TWeakPtr() noexcept
{
	Reset();
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>::operator bool() const noexcept
{
	return IsValid();
}

template<typename T>
template<typename OtherT, typename TEnableIf<IsDerivedFrom_V<OtherT, T>>::Type*>
KOR_FORCEINLINE TWeakPtr<T>::operator TWeakPtr<OtherT>() const noexcept
{
	return _referencerProxy.IsValid() ? TWeakPtr<OtherT>(*_referencerProxy) : nullptr;
}

template<typename T>
template<typename OtherT, typename TEnableIf<IsBaseOf_V<OtherT, T>>::Type*>
KOR_FORCEINLINE TWeakPtr<T>::operator TWeakPtr<OtherT>() const noexcept
{
	return _referencerProxy.IsValid() ? TWeakPtr<OtherT>(*_referencerProxy) : nullptr;
}

template<typename T>
KOR_FORCEINLINE bool TWeakPtr<T>::operator==(const TWeakPtr& other) const noexcept
{
	return _referencerProxy == other._referencerProxy;
}

template<typename T>
KOR_FORCEINLINE bool TWeakPtr<T>::operator!=(const TWeakPtr& other) const noexcept
{
	return !operator==(other);
}

template<typename T>
KOR_FORCEINLINE bool TWeakPtr<T>::operator==(const TSharedPtr<T>& other) const noexcept
{
	return _referencerProxy == other._referencerProxy;
}

template<typename T>
KOR_FORCEINLINE bool TWeakPtr<T>::operator!=(const TSharedPtr<T>& other) const noexcept
{
	return !operator==(other);
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>& TWeakPtr<T>::operator=(const Detail::SNullType*) noexcept
{
	Reset();
	return *this;
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>& TWeakPtr<T>::operator=(const TWeakPtr& other) noexcept
{
	if (this != &other)
	{
		*this = TWeakPtr(other);
	}
	return *this;
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>& TWeakPtr<T>::operator=(TWeakPtr&& other) noexcept
{
	if (this != &other)
	{
		auto previous = _referencerProxy;
		_referencerProxy = other._referencerProxy;
		other._referencerProxy.Set(nullptr);
		previous.RemoveWeak();
	}
	return *this;
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>& TWeakPtr<T>::operator=(const TSharedPtr<T>& other) noexcept
{
	return *this = TWeakPtr(other);
}

template<typename T>
KOR_FORCEINLINE TWeakPtr<T>& TWeakPtr<T>::operator=(TSharedPtr<T>&& other) noexcept
{
	return *this = TWeakPtr(Move(other));
}

template<typename T>
KOR_FORCEINLINE T* TWeakPtr<T>::operator->() const noexcept
{
	return Get();
}

template<typename T>
KOR_FORCEINLINE T& TWeakPtr<T>::operator*() const noexcept
{
	return *Get();
}

template<typename T>
KOR_FORCEINLINE T& TWeakPtr<T>::GetRef() const noexcept
{
	return *Get();
}

template<typename T>
KOR_FORCEINLINE T* TWeakPtr<T>::Get() const noexcept
{
	return IsValid() ? _referencerProxy->GetObject<ObjectType>() : nullptr;
}

template<typename T>
KOR_FORCEINLINE bool TWeakPtr<T>::IsValid() const noexcept
{
	return _referencerProxy.IsSafeToDereference();
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T> TWeakPtr<T>::Pin() const noexcept
{
	return IsValid() ? TSharedPtr<T>(*_referencerProxy) : TSharedPtr<T>();
}

template<typename T>
KOR_FORCEINLINE void TWeakPtr<T>::Reset() noexcept
{
	auto previous = _referencerProxy;
	_referencerProxy.Set(nullptr);
	previous.RemoveWeak();
}

// Write the existing object. Empty or expired pointers leave the archive unchanged.
template<typename T>
KOR_FORCEINLINE_DEBUG static CArchive& operator<<(CArchive& ar, const TWeakPtr<T>& weakPtr)
{
	if (auto owner = weakPtr.Pin())
	{
		ar << owner.GetRef();
	}

	return ar;
}

// Read into the existing object. Empty or expired pointers leave the archive unchanged.
template<typename T>
KOR_FORCEINLINE_DEBUG static CArchive& operator>>(CArchive& ar, TWeakPtr<T>& weakPtr)
{
	if (auto owner = weakPtr.Pin())
	{
		ar >> owner.GetRef();
	}

	return ar;
}
