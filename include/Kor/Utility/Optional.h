// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Utility/Minimal.h"

#include "Kor/Archive/Archive.h"
#include "Kor/Memory/Bytes.h"
#include "Kor/Utility/Forward.h"

KOR_NAMESPACE_BEGIN

// [ TOptional ]
// Stores zero or one value inline. An empty optional has no live element.
// * ElementType must be a complete object type. It need not be default-constructible.
// * Reset, replacement, moving the value to another optional, and destruction
//   end the element's lifetime. Reacquire pointers and references after these operations.
//
// Example:
//   TOptional<int32> count;
//   int32 initial = count.Get(0); // Returns 0 and leaves count empty.
//   count.Set(3);
//   if (count.IsSet()) ++count.GetRef();
//
template<typename ElementT>
class TOptional
{
public:
	using ElementType = ElementT;

	// Asserts
	// -------------------------------------------------------------------------

	static_assert(!IsSame_V<ElementType, void> && !IsReference_V<ElementType>, "Element type is not valid");

	// Constructors
	// -------------------------------------------------------------------------

	// Creates an empty optional without constructing an element.
	TOptional() noexcept = default;

	// Copies the value if set, otherwise creates an empty optional.
	TOptional(const TOptional& other) noexcept;

	// Moves the value if set and leaves `other` empty.
	TOptional(TOptional&& other) noexcept;

	// Constructs the stored element by copying or moving `value`.
	TOptional(const ElementType& value) noexcept;
	TOptional(ElementType&& value) noexcept;

	// Destructor
	// -------------------------------------------------------------------------

	// Destroys the stored element if set.
	~TOptional() noexcept;

	// Comparison operators
	// -------------------------------------------------------------------------

	// Two optionals are equal if both are empty or both hold equal values.
	bool operator==(const TOptional& other) const noexcept;
	bool operator!=(const TOptional& other) const noexcept;

	// Assign operators
	// -------------------------------------------------------------------------

	// Copies or moves the value from `other`. An empty source clears this optional.
	// * Moving leaves `other` empty. Copy and move self-assignment have no effect.
	TOptional& operator=(const TOptional& other) noexcept;
	TOptional& operator=(TOptional&& other) noexcept;

	// Equivalent to Set() with the same argument.
	TOptional& operator=(const ElementType& value) noexcept;
	TOptional& operator=(ElementType&& value) noexcept;

	// Dereference operators
	// -------------------------------------------------------------------------

	// Returns a pointer to the stored element or nullptr if empty.
	const ElementType* operator->() const noexcept;
	ElementType* operator->() noexcept;

	// Checks
	// -------------------------------------------------------------------------

	// Both return true exactly when this optional holds a value.
	bool IsValid() const noexcept;
	bool IsSet() const noexcept;

	// Getters
	// -------------------------------------------------------------------------

	// Returns a copy of the stored value or of `defaultValue` if empty.
	// Neither Get() overload changes the optional.
	ElementType Get(const ElementType& defaultValue) const KOR_NOEXCEPT_EXPR(ElementType(defaultValue));

	// Returns a copy of the stored value or ElementType() if empty.
	// * Requires a default-constructible ElementType even when a value is set.
	ElementType Get() const KOR_NOEXCEPT_EXPR(IsSet() ? *_data : ElementType());

	// Returns a reference to the stored element without checking IsSet().
	// * Calling GetRef() on an empty optional is undefined behavior.
	const ElementType& GetRef() const noexcept;
	ElementType& GetRef() noexcept;

	// Manipulation
	// -------------------------------------------------------------------------

	// Destroys any existing element, then copy- or move-constructs its replacement.
	// * Passing the stored element itself has no effect.
	void Set(const ElementType& value) noexcept;
	void Set(ElementType&& value) noexcept;

	// Destroys the stored element and leaves this optional empty. Safe to call when empty.
	void Reset() noexcept;

private:
	TTypedBytes<ElementType> _data;
	bool _isSet = false;
};

#include "Kor/Utility/Detail/Optional.inl"

// [ Is TOptional ]
// Checks if type is TOptional type

template<typename T> inline constexpr bool IsTOptional_V = false;
template<typename ElementT> inline constexpr bool IsTOptional_V<TOptional<ElementT>> = true;
template<typename T> struct TIsTOptional : TBoolValue<IsTOptional_V<T>> {};

KOR_NAMESPACE_END
