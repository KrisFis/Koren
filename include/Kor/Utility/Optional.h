// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/KorMinimal.h"

#include "Kor/Memory/MemoryOps.h"

KOR_NAMESPACE_BEGIN

template<typename ElementT>
class TOptional
{
public:

	// Typedefs
	// -------------------------------------------------------------------------

	typedef ElementT ElementType;

	// Asserts
	// -------------------------------------------------------------------------

	static_assert(!IsSame_V<ElementType, void> && !IsReference_V<ElementType>, "Element type is not valid");

	// Constructors
	// -------------------------------------------------------------------------

	TOptional() noexcept = default;
	TOptional(const TOptional& other) noexcept;
	TOptional(TOptional&& other) noexcept;
	TOptional(const ElementType& value) noexcept;
	TOptional(ElementType&& value) noexcept;

	// Destructor
	// -------------------------------------------------------------------------

	~TOptional() noexcept;

	// Comparison operators
	// -------------------------------------------------------------------------

	bool operator==(const TOptional& other) const noexcept;
	bool operator!=(const TOptional& other) const noexcept;

	// Assign operators
	// -------------------------------------------------------------------------

	TOptional& operator=(const TOptional& other) noexcept;
	TOptional& operator=(TOptional&& other) noexcept;

	TOptional& operator=(const ElementType& value) noexcept;
	TOptional& operator=(ElementType&& value) noexcept;

	// Dereference operators
	// -------------------------------------------------------------------------

	const ElementType* operator->() const noexcept;
	ElementType* operator->() noexcept;

	// Checks
	// -------------------------------------------------------------------------

	bool IsValid() const noexcept;
	bool IsSet() const noexcept;

	// Getters
	// -------------------------------------------------------------------------

	// Gets copy
	ElementType Get(const ElementType& defaultValue) const KOR_NOEXCEPT_EXPR(ElementType(defaultValue));
	ElementType Get() const KOR_NOEXCEPT_EXPR(IsSet() ? *_data : ElementType());

	// Gets reference, but can crash
	const ElementType& GetRef() const noexcept;
	ElementType& GetRef() noexcept;

	// Manipulation
	// -------------------------------------------------------------------------

	void Set(const ElementType& value) noexcept;
	void Set(ElementType&& value) noexcept;

	void Reset() noexcept;

private:
	ElementType* _data = nullptr;
};

#include "Kor/Utility/Detail/Optional.inl"

KOR_NAMESPACE_END
