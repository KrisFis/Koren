// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>::TSharedPtr(Detail::SNullType*) noexcept
{}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>::TSharedPtr(Detail::CReferencerBase& ref) noexcept
	: _referencerProxy(&ref)
{
	_referencerProxy.AddShared();
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>::TSharedPtr(const TSharedPtr& other) noexcept
	: _referencerProxy(other._referencerProxy)
{
	_referencerProxy.AddShared();
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>::TSharedPtr(TSharedPtr&& other) noexcept
	: _referencerProxy(other._referencerProxy)
{
	other._referencerProxy.Set(nullptr);
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>::~TSharedPtr() noexcept
{
	Reset();
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>::operator bool() const noexcept
{
	return IsValid();
}

template<typename T>
template<typename OtherT, typename TEnableIf<IsBaseOf_V<OtherT, T>>::Type*>
KOR_FORCEINLINE TSharedPtr<T>::operator TSharedPtr<OtherT>() const noexcept
{
	return _referencerProxy.IsValid() ? TSharedPtr<OtherT>(*_referencerProxy) : nullptr;
}

template<typename T>
KOR_FORCEINLINE bool TSharedPtr<T>::operator==(const TSharedPtr& other) const noexcept
{
	return _referencerProxy == other._referencerProxy;
}

template<typename T>
KOR_FORCEINLINE bool TSharedPtr<T>::operator!=(const TSharedPtr& other) const noexcept
{
	return !operator==(other);
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>& TSharedPtr<T>::operator=(Detail::SNullType*) noexcept
{
	Reset();
	return *this;
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>& TSharedPtr<T>::operator=(const TSharedPtr& other) noexcept
{
	if (this != &other)
	{
		*this = TSharedPtr(other);
	}
	return *this;
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T>& TSharedPtr<T>::operator=(TSharedPtr&& other) noexcept
{
	if (this != &other)
	{
		auto previous = _referencerProxy;
		_referencerProxy = other._referencerProxy;
		other._referencerProxy.Set(nullptr);
		previous.RemoveShared();
	}
	return *this;
}

template<typename T>
KOR_FORCEINLINE T* TSharedPtr<T>::operator->() const noexcept
{
	return Get();
}

template<typename T>
KOR_FORCEINLINE T& TSharedPtr<T>::operator*() const noexcept
{
	return *Get();
}

template<typename T>
KOR_FORCEINLINE T& TSharedPtr<T>::GetRef() const noexcept
{
	return *Get();
}

template<typename T>
KOR_FORCEINLINE T* TSharedPtr<T>::Get() const noexcept
{
	return IsValid() ? _referencerProxy->GetObject<ObjectType>() : nullptr;
}

template<typename T>
KOR_FORCEINLINE bool TSharedPtr<T>::IsValid() const noexcept
{
	return _referencerProxy.IsSafeToDereference();
}

template<typename T>
KOR_FORCEINLINE bool TSharedPtr<T>::IsUnique() const noexcept
{
	return _referencerProxy.IsUnique();
}

template<typename T>
KOR_FORCEINLINE void TSharedPtr<T>::Reset() noexcept
{
	auto previous = _referencerProxy;
	_referencerProxy.Set(nullptr);
	previous.RemoveShared();
}

// Write the existing object. Empty pointers leave the archive unchanged.
template<typename T>
KOR_FORCEINLINE_DEBUG static CArchive& operator<<(CArchive& ar, const TSharedPtr<T>& sharedPtr)
{
	if (sharedPtr.IsValid())
	{
		ar << sharedPtr.GetRef();
	}

	return ar;
}

// Read into the existing object. Empty pointers leave the archive unchanged.
template<typename T>
KOR_FORCEINLINE_DEBUG static CArchive& operator>>(CArchive& ar, TSharedPtr<T>& sharedPtr)
{
	if (sharedPtr.IsValid())
	{
		ar >> sharedPtr.GetRef();
	}

	return ar;
}

template<typename T, typename InstanceT>
KOR_FORCEINLINE_DEBUG TSharedPtr<T> MakeShareable(InstanceT* instance)
{
	static_assert(IsSame_V<T, InstanceT> || IsDerivedFrom_V<InstanceT, T>, "Instance type must match or derive from T");
	if (!instance)
	{
		return nullptr;
	}

	auto& referencer = *Detail::NewCustomReferencer(instance);
	TSharedPtr<T> owner(referencer);
	if constexpr (Detail::TIsSharedClassType<InstanceT>::Value)
	{
		instance->Init_Private(TSharedPtr<typename InstanceT::ClassType>(referencer));
	}

	return owner;
}

template<typename T, typename... ArgTypes>
KOR_FORCEINLINE_DEBUG TSharedPtr<T> MakeShared(ArgTypes&&... args)
{
	return MakeShareable<T>(new T(Forward<ArgTypes>(args)...));
}
