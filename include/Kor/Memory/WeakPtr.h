// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Memory/SharedPtr.h"

KOR_NAMESPACE_BEGIN

// Non-owning observer. The control block survives until the last observer is reset.
// Pin before use when the last owner might be released during a call.
// Reference counts are not synchronized.
template<typename T>
class TWeakPtr
{
	template<typename OtherT> friend class TWeakPtr;

public:
	using ObjectType = T;

	TWeakPtr(Detail::SNullType* = nullptr) noexcept;
	TWeakPtr(Detail::CReferencerBase& ref) noexcept;
	TWeakPtr(const TWeakPtr& other) noexcept;
	TWeakPtr(TWeakPtr&& other) noexcept;

	// Moving an owner here releases its shared reference and can expire the observer immediately.
	explicit TWeakPtr(const TSharedPtr<T>& other) noexcept;
	explicit TWeakPtr(TSharedPtr<T>&& other) noexcept;
	~TWeakPtr() noexcept;

	operator bool() const noexcept;

	// A downcast requires the caller to know the actual object type.
	template<typename OtherT, typename TEnableIf<IsDerivedFrom_V<OtherT, T>>::Type* = nullptr>
	operator TWeakPtr<OtherT>() const noexcept;
	template<typename OtherT, typename TEnableIf<IsBaseOf_V<OtherT, T>>::Type* = nullptr>
	explicit operator TWeakPtr<OtherT>() const noexcept;

	// Equality compares control blocks, including after expiration.
	bool operator==(const TWeakPtr& other) const noexcept;
	bool operator!=(const TWeakPtr& other) const noexcept;
	bool operator==(const TSharedPtr<T>& other) const noexcept;
	bool operator!=(const TSharedPtr<T>& other) const noexcept;

	TWeakPtr& operator=(const Detail::SNullType*) noexcept;
	TWeakPtr& operator=(const TWeakPtr& other) noexcept;
	TWeakPtr& operator=(TWeakPtr&& other) noexcept;
	TWeakPtr& operator=(const TSharedPtr<T>& other) noexcept;
	TWeakPtr& operator=(TSharedPtr<T>&& other) noexcept;

	// Dereferencing requires a live object.
	ObjectType* operator->() const noexcept;
	ObjectType& operator*() const noexcept;
	ObjectType& GetRef() const noexcept;

	// Get returns nullptr for an empty or expired pointer.
	ObjectType* Get() const noexcept;
	bool IsValid() const noexcept;

	// Acquire a shared owner or return an empty pointer if the object has expired.
	TSharedPtr<T> Pin() const noexcept;

	// Release this observer and leave the pointer empty.
	void Reset() noexcept;

private:
	mutable Detail::CReferencerProxy _referencerProxy = nullptr;
};

#include "Kor/Memory/Detail/WeakPtr.inl"

KOR_NAMESPACE_END
