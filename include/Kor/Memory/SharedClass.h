// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Memory/WeakPtr.h"

KOR_NAMESPACE_BEGIN

// Derive T publicly from TSharedClass<T> to obtain owners of this object.
// MakeShared and MakeShareable bind the weak self-reference after construction.
// Copies start unbound and assignment preserves the destination's identity.
template<typename T>
class TSharedClass
{
	template<typename U, typename InstanceT> friend TSharedPtr<U> MakeShareable(InstanceT* instance);

public:
	using ClassType = T;

	TSharedClass() noexcept;
	TSharedClass(const TSharedClass&) noexcept;
	TSharedClass& operator=(const TSharedClass&) noexcept;

	bool IsSharedInitialized() const noexcept;

	// Requires a live owner. Do not call during construction or destruction.
	TSharedPtr<ClassType> AsShared() noexcept;

	// ChildType must be the actual derived type and share this object's address.
	template<typename ChildType>
	TSharedPtr<ChildType> AsShared() noexcept;

private:
	void Init_Private(const TSharedPtr<ClassType>& ptr) noexcept;

	TWeakPtr<ClassType> _weakThis;
	bool _isSharedInitialized;
};

#include "Kor/Memory/Detail/SharedClass.inl"

KOR_NAMESPACE_END
