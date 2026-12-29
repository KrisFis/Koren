// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename T>
KOR_FORCEINLINE TSharedClass<T>::TSharedClass() noexcept
	: _isSharedInitialized(false)
{}

template<typename T>
KOR_FORCEINLINE TSharedClass<T>::TSharedClass(const TSharedClass&) noexcept
	: TSharedClass()
{}

template<typename T>
KOR_FORCEINLINE TSharedClass<T>& TSharedClass<T>::operator=(const TSharedClass&) noexcept
{
	return *this;
}

template<typename T>
KOR_FORCEINLINE bool TSharedClass<T>::IsSharedInitialized() const noexcept
{
	return _isSharedInitialized;
}

template<typename T>
KOR_FORCEINLINE TSharedPtr<T> TSharedClass<T>::AsShared() noexcept
{
	KOR_ASSERT(_weakThis.IsValid());
	return _weakThis.Pin();
}

template<typename T>
template<typename ChildType>
KOR_FORCEINLINE TSharedPtr<ChildType> TSharedClass<T>::AsShared() noexcept
{
	KOR_ASSERT(_weakThis.IsValid());
	TWeakPtr<ChildType> child = _weakThis;
	return child.Pin();
}

template<typename T>
KOR_FORCEINLINE void TSharedClass<T>::Init_Private(const TSharedPtr<ClassType>& ptr) noexcept
{
	KOR_ASSERT(!_isSharedInitialized);
	_weakThis = ptr;
	_isSharedInitialized = true;
}
