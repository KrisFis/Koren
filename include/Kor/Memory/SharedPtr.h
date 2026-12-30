// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Archive/Archive.h"
#include "Kor/Memory/Detail/SharedReferencer.h"
#include "Kor/Memory/Detail/SharedTypeTraits.h"
#include "Kor/TypeTrait/Relationship.h"

KOR_NAMESPACE_BEGIN

// Shared ownership of a single object. Copying adds an owner, moving empties the source.
// The last owner destroys the object. Reference counts are not synchronized.
template<typename T>
class TSharedPtr
{
	template<typename OtherT> friend class TWeakPtr;

public:
	using ObjectType = T;

	TSharedPtr(Detail::SNullType* = nullptr) noexcept;
	TSharedPtr(Detail::CReferencerBase& ref) noexcept;
	TSharedPtr(const TSharedPtr& other) noexcept;
	TSharedPtr(TSharedPtr&& other) noexcept;
	~TSharedPtr() noexcept;

	operator bool() const noexcept;

	template<typename OtherT, typename TEnableIf<IsBaseOf_V<OtherT, T>>::Type* = nullptr>
	explicit operator TSharedPtr<OtherT>() const noexcept;

	// Equality compares control blocks.
	bool operator==(const TSharedPtr& other) const noexcept;
	bool operator!=(const TSharedPtr& other) const noexcept;

	TSharedPtr& operator=(Detail::SNullType*) noexcept;
	TSharedPtr& operator=(const TSharedPtr& other) noexcept;
	TSharedPtr& operator=(TSharedPtr&& other) noexcept;

	// Dereferencing requires a live object.
	ObjectType* operator->() const noexcept;
	ObjectType& operator*() const noexcept;
	ObjectType& GetRef() const noexcept;

	// Get returns nullptr for an empty pointer.
	ObjectType* Get() const noexcept;
	bool IsValid() const noexcept;

	// True when this is the only shared owner, regardless of weak observers.
	bool IsUnique() const noexcept;

	// Release this owner and leave the pointer empty.
	void Reset() noexcept;

private:
	mutable Detail::CReferencerProxy _referencerProxy = nullptr;
};

// As with pointer conversions, a base subobject must share the address of the complete object.
// Adopt a heap object allocated with new. The last owner deletes it as InstanceT.
// Pass an unowned pointer only. A null pointer produces an empty owner.
template<typename T, typename InstanceT = T>
TSharedPtr<T> MakeShareable(InstanceT* instance);

// Construct T with forwarded arguments and initialize its shared self-reference, if present.
template<typename T, typename... ArgTypes>
TSharedPtr<T> MakeShared(ArgTypes&&... args);

#include "Kor/Memory/Detail/SharedPtr.inl"

KOR_NAMESPACE_END
