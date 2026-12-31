// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Container/ContainerTraits.h"
#include "Kor/Memory/MemoryOps.h"
#include "Kor/TypeTrait/Category.h"
#include "Kor/Utility/Invoke.h"
#include "Kor/Utility/Swap.h"

KOR_NAMESPACE_BEGIN

// Forward declare for private array view friend
namespace Detail::ArrayView { template<typename T> struct TFriend; }

// [ TArrayView ]
// A non-owning view over a contiguous sequence of elements.
// * ElementT must be non-void and non-reference (cv-qualification is allowed, e.g. const T)
// * SizeT must be a signed integer type
// * The view never allocates, copies, or frees elements; the viewed memory must outlive the view
// * Copying a view copies only the pointer and size (shallow); both views alias the same data
// * Use TConstArrayView<T> for a read-only view (alias for TArrayView<const T>)
// * Only const element views can borrow initializer list lvalues. The backing array must outlive the view.
//
// Example:
//   TArray<int32> values = { 1, 2, 3 };
//   TArrayView<int32, int32> view(values.GetData(), values.GetNum());
//   for (int32 v : view) { ... }
//
// TODO: Support generic containers via constructor/comparison operators
//
template<typename ElementT, typename SizeT>
class TArrayView
{
public:
	static_assert(!IsVoid_V<ElementT>, "ElementType must be non-void type");
	static_assert(!IsReference_V<ElementT>, "ElementType must not be a reference type");

	using ElementType = ElementT;
	using SizeType = SizeT;

	using ILType = TInitializerList<typename TRemoveConst<ElementType>::Type>;

	using IteratorType = ElementType*;

	enum { IsContiguous = true };

	// Constructors
	// -------------------------------------------------------------------------

	// Empty array, no view.
	constexpr TArrayView() noexcept = default;

	// Default construction from nullptr
	constexpr TArrayView(nulltype) noexcept;

	template<typename T = ElementType, typename = typename TEnableIf<IsSame_V<T, const T>>::Type>
	constexpr TArrayView(const ILType& list) noexcept;
	TArrayView(const ILType&&) = delete;

	// Makes view to array `data` of specific size
	explicit constexpr TArrayView(ElementType* data, SizeType num) noexcept;

	template<usize N> explicit TArrayView(ElementType (&data)[N]) noexcept;

	// Assignment Operators
	// -------------------------------------------------------------------------

	// Reject temporary lists directly during assignment overload resolution.
	TArrayView& operator=(const ILType&&) = delete;

	// Comparison Operators
	// Element-wise equality; both size and content must match.
	// * Two empty arrays are equal.
	// -------------------------------------------------------------------------

	bool operator==(const TArrayView& other) const noexcept;
	bool operator!=(const TArrayView& other) const noexcept;

	// Dereference & Index Operators
	// -------------------------------------------------------------------------

	// Raw pointer to the data buffer. Null if empty
	// * Safe to call on an empty array; it's a query, not a read.
	constexpr ElementType* operator*() const noexcept;

	// Unsafe access; requires 0 <= idx < GetNum().
	// * Asserts on a bad index or an empty array when KOR_USE_ASSERT is enabled.
	constexpr ElementType& operator[](SizeType idx) const noexcept;

	// Property Getters
	// -------------------------------------------------------------------------

	// Pointer to the data buffer. Null if empty and never allocated.
	constexpr ElementType* GetData() const noexcept;

	// Number of elements currently stored.
	constexpr SizeType GetNum() const noexcept;

	// Validation
	// -------------------------------------------------------------------------

	// True if the array has no elements.
	constexpr bool IsEmpty() const noexcept;

	// True if idx is in [0, GetNum()).
	// * Never asserts; the standard guard to use before operator[]
	constexpr bool IsValidIndex(SizeType idx) const noexcept;

	// Get
	// Safe, non-crashing access; unlike operator[] these never read out of bounds.
	// -------------------------------------------------------------------------

	// Pointer to the element at idx. An invalid index triggers a Debug assertion
	// when KOR_USE_ASSERT is enabled and returns nullptr when that assertion is disabled.
	constexpr ElementType* GetAt(SizeType idx) const noexcept;

	// Pointer to the first element, or null if empty. Never asserts.
	constexpr ElementType* GetFirst() const noexcept;

	// Pointer to the last element, or null if empty. Never asserts.
	constexpr ElementType* GetLast() const noexcept;

	// Find Index
	// Returns the index of the first match, or KOR_INDEX_NONE.
	// * Never asserts, even on an empty array.
	// -------------------------------------------------------------------------

	// Matches via memcmp if simple type otherwise operator==
	template<typename KeyType>
	constexpr SizeType FindIndex(const KeyType& key) const noexcept;

	// Matches by predicate; not noexcept, since pred may throw.
	template<typename PredT>
	constexpr SizeType FindIndexBy(PredT&& pred) const;

	// Find Element
	// Returns a pointer to the first match, or nullptr. Never asserts.
	// -------------------------------------------------------------------------

	// Matches via memcmp if simple type otherwise operator==
	template<typename KeyType>
	constexpr ElementType* Find(const KeyType& key) const noexcept;

	// Matches by predicate; not noexcept, since pred may throw.
	template<typename PredT>
	constexpr ElementType* FindBy(PredT&& pred) const;

	// Contains
	// True if any element matches. Never asserts; false on an empty array.
	// -------------------------------------------------------------------------

	// Matches via memcmp if simple type otherwise operator==
	template<typename KeyType>
	constexpr bool Contains(const KeyType& key) const noexcept;

	// Matches by predicate; not noexcept, since pred may throw.
	template<typename PredT>
	constexpr bool ContainsBy(PredT&& pred) const;

	// Iterators
	// -------------------------------------------------------------------------

	constexpr IteratorType begin() const noexcept;
	constexpr IteratorType end() const noexcept;

private:
	// Non-owned view data
	ElementType* _data = nullptr;

	// Number of viewed elements
	SizeType _num = 0;

	// Friend
	// -------------------------------------------------------------------------

	using SFriend = Detail::ArrayView::TFriend<TArrayView>;
	friend SFriend;
};

#include "Kor/Container/Detail/ArrayView.inl"

template<typename ElementT, typename SizeT = int32>
using TConstArrayView = TArrayView<const ElementT, SizeT>;

template<typename T>
TArrayView(TInitializerList<T>) -> TArrayView<const T, int32>;

// [ Is TArrayView ]
// Checks if type is TArrayView type

template<typename T> inline constexpr bool IsTArrayView_V = false;
template<typename ElementT, typename SizeT> inline constexpr bool IsTArrayView_V<TArrayView<ElementT, SizeT>> = true;
template<typename T> struct TIsTArrayView : TBoolValue<IsTArrayView_V<T>> {};

KOR_NAMESPACE_END
