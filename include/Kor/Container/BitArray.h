// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Container/BitView.h"
#include "Kor/Container/ContainerTraits.h"
#include "Kor/Container/Detail/BitArrayStorage.h"
#include "Kor/Memory/Algo.h"
#include "Kor/Memory/Allocator.h"
#include "Kor/Memory/AllocatorOps.h"
#include "Kor/Memory/AllocatorTraits.h"
#include "Kor/Memory/BitIterator.h"
#include "Kor/Memory/BitReference.h"
#include "Kor/Memory/MemoryOps.h"
#include "Kor/TypeTrait/Integer.h"
#include "Kor/Utility/Swap.h"

KOR_NAMESPACE_BEGIN

// [ TBitArray ]
// A dynamically-sized, heap-allocated packed bit container.
// * Stores boolean values as bits packed into WordType blocks
// * WordType must be an unsigned integer type
// * Unused bits of the last used word are always zero (rest might be garbage)
//
// Example:
//   CBitArray flags;
//   flags.Add(true);
//   flags.Add(false);
//
template<typename WordT, typename AllocatorFamilyT>
class TBitArray
{
	using AllocatorFamilyTraits = TAllocatorFamilyTraits<AllocatorFamilyT>;

	static_assert(TIsBitSafeWord<WordT>::Value, "WordT must be an unsigned integer type");
	static_assert(IsSigned_V<typename AllocatorFamilyTraits::SizeType>, "Allocator SizeType must be signed");

public:
	using ElementType = bool;
	using WordType = WordT;
	using AllocatorFamilyType = AllocatorFamilyT;

	using SizeType = typename AllocatorFamilyTraits::SizeType;
	using USizeType = typename TMakeUnsigned<SizeType>::Type;
	using AllocatorType = AllocatorFamilyTraits::template TypedAllocator<WordType>::Type;

	using ReferenceType = TBitReference<WordType>;
	using ConstReferenceType = TConstBitReference<WordType>;

	using IteratorType = TBitIterator<WordType, SizeType>;
	using ConstIteratorType = TConstBitIterator<WordType, SizeType>;

	// Constructors
	// -------------------------------------------------------------------------

	// Empty bit array, no allocation.
	constexpr TBitArray() noexcept;
	explicit constexpr TBitArray(AllocatorType&& allocator) noexcept;

	// Leaves Detail state uninitialized.
	// * Caller must bring it to a valid state before any other use.
	explicit consteval TBitArray(Init::SConstEval) noexcept;

	// Deep copy.
	// * Capacity becomes Num of `other` rounded up to whole words; slack is not preserved.
	TBitArray(const TBitArray& other) noexcept;

	// Steals buffer/Num/capacity from `other`.
	// * `other` is left empty.
	TBitArray(TBitArray&& other) noexcept;

	// Reserves `num` bits and initializes them to `val`. Num becomes `num`.
	explicit TBitArray(bool val, SizeType num) noexcept;
	explicit TBitArray(AllocatorType&& allocator, bool val, SizeType num) noexcept;

	// Destructor
	// -------------------------------------------------------------------------

	~TBitArray() noexcept;

	// Assignment Operators
	// -------------------------------------------------------------------------

	TBitArray& operator=(const TBitArray& other) noexcept;
	TBitArray& operator=(TBitArray&& other) noexcept;

	// Comparison Operators
	// -------------------------------------------------------------------------

	bool operator==(const TBitArray& other) const noexcept;
	bool operator!=(const TBitArray& other) const noexcept;

	// Dereference Operators
	// Raw pointer to the data buffer. Null if empty and never allocated.
	// * Safe to call on an empty array; it's a query, not a read.
	// -------------------------------------------------------------------------

	WordType* operator*() noexcept;
	const WordType* operator*() const noexcept;

	// Index Operators
	// -------------------------------------------------------------------------

	ReferenceType operator[](SizeType idx) noexcept;
	ConstReferenceType operator[](SizeType idx) const noexcept;

	// Property Getters
	// -------------------------------------------------------------------------

	AllocatorType& GetAllocator() noexcept;
	const AllocatorType& GetAllocator() const noexcept;

	// Raw packed word buffer. Null if empty and never allocated.
	WordType* GetData() noexcept;
	const WordType* GetData() const noexcept;

	// Number of stored bits.
	SizeType GetNum() const noexcept;

	// Number of bits storable before the next reallocation.
	SizeType GetReservedNum() const noexcept;

	// Validation
	// -------------------------------------------------------------------------

	// True if the array has no elements.
	bool IsEmpty() const noexcept;

	// True if idx is in [0, GetNum()).
	bool IsValidIndex(SizeType idx) const noexcept;

	// Views borrow the current logical bits. Reallocation invalidates all views.
	// -------------------------------------------------------------------------

	TBitView<WordType, SizeType> View() noexcept;
	TConstBitView<WordType, SizeType> View() const noexcept;

	TBitView<WordType, SizeType> SubView(SizeType idx, SizeType num) noexcept;
	TConstBitView<WordType, SizeType> SubView(SizeType idx, SizeType num) const noexcept;

	TBitView<WordType, SizeType> LeftView(SizeType num) noexcept;
	TConstBitView<WordType, SizeType> LeftView(SizeType num) const noexcept;

	TBitView<WordType, SizeType> RightView(SizeType num) noexcept;
	TConstBitView<WordType, SizeType> RightView(SizeType num) const noexcept;

	// GetAt / SetAt / FlipAt
	// Safe, non-crashing access; never touches memory out of bounds.
	// -------------------------------------------------------------------------

	// Returns the bit at `idx`, or `fallback` if idx is invalid.
	bool GetAt(SizeType idx, bool fallback = false) const noexcept;

	// Sets the bit if idx is valid. Returns false (no-op) otherwise.
	bool SetAt(SizeType idx, bool val) noexcept;

	// Flips the bit if idx is valid. Returns false (no-op) otherwise.
	bool FlipAt(SizeType idx) noexcept;

	// Reserve / SetNum / Reset
	// -------------------------------------------------------------------------

	// Ensures capacity for at least `num` elements; Num is unchanged.
	// * No-op if capacity already satisfies the request.
	void Reserve(SizeType num) noexcept;

	// Ensures capacity for `num` elements rounded up to whole words; Num is unchanged.
	// * No-op if capacity already satisfies the request.
	void ReserveExact(SizeType num) noexcept;

	// Sets Num to `num`, never releasing memory.
	// * Grown elements are set to `val`.
	void SetNum(SizeType num, bool val = false) noexcept;

	// Frees excess capacity so GetReservedNum() is GetNum() rounded up to whole words.
	// * No-op if already tight or empty.
	void ShrinkToFit() noexcept;

	// Destroys all elements. Num becomes 0, capacity is unchanged.
	void Reset() noexcept;

	// Destroys all elements, then reserves `num` slots.
	void Empty(SizeType num = 0) noexcept;

	// Add
	// -------------------------------------------------------------------------

	// Appends `val` `num` times. Returns the index of the first one added.
	SizeType Add(bool val, SizeType num = 1) noexcept;

	// Appends `val` times. Returns the reference.
	ReferenceType Add_GetRef(bool val, SizeType num = 1) noexcept;

	// Appends `num` uninitialized elements. Returns the index of the first one added.
	// * Caller should initialize each added element before reading it.
	SizeType AddUninitialized(SizeType num = 1) noexcept;
	ReferenceType AddUninitialized_GetRef(SizeType num = 1) noexcept;

	// Push alias for stack-style usage
	void Push(bool val) noexcept;

	// Insert / Append
	// -------------------------------------------------------------------------

	// Inserts a copy of `val` at `idx`.
	// * Shifts elements at/after `idx` right to make room.
	// * Requires 0 <= idx <= GetNum(); idx == GetNum() behaves like Add
	void Insert(SizeType idx, bool val) noexcept;

	// Appends all elements from `other`. Returns the index of the first one added.
	SizeType Append(const TBitArray& other) noexcept;
	SizeType Append(TBitArray&& other) noexcept;

	// Remove
	// -------------------------------------------------------------------------

	void RemoveAt(SizeType idx, SizeType num = 1) noexcept;
	void RemoveAtSwap(SizeType idx, SizeType num = 1) noexcept;

	// Removes and returns the last element.
	// * Requires GetNum() > 0; asserts on an empty array, unlike GetLast().
	bool Pop() noexcept;

	// Swap
	// Index ranges must lie within [0, GetNum()).
	// -------------------------------------------------------------------------

	// Swaps the elements between array instances
	void Swap(TBitArray& other) noexcept;

	// Swaps `num` contiguous elements starting at `firstIdx` with `num` starting at `secondIdx`.
	// * Ranges must not overlap.
	void SwapRange(SizeType firstIdx, SizeType secondIdx, SizeType num = 1) noexcept;

	// Fill / Assign
	// -------------------------------------------------------------------------

	// Overwrites every existing bit with `val`. Num is unchanged.
	void Fill(bool val) noexcept;

	// Replaces this array's contents with a copy of `other`.
	void Assign(const TBitArray& other) noexcept;

	// Replaces this array's contents by taking `other`'s.
	// * `other` is left empty.
	void Assign(TBitArray&& other) noexcept;

	// Query
	// -------------------------------------------------------------------------

	// Returns the index of the first match, or KOR_INDEX_NONE
	SizeType FindIndex(bool val) const noexcept;

	// True if any element matches. Never asserts; false on an empty array.
	bool Contains(bool val) const noexcept;

	// Iterators
	// -------------------------------------------------------------------------

	IteratorType begin() noexcept;
	ConstIteratorType begin() const noexcept;
	IteratorType end() noexcept;
	ConstIteratorType end() const noexcept;

private:
	using StorageType = Detail::TBitArrayStorage<WordType, AllocatorType>;
	StorageType _storage;
};

#include "Kor/Container/Detail/BitArray.inl"

// Convenience type for default bit array
using CBitArray = TBitArray<>;

// [ Is TBitArray ]
// Checks if type is TBitArray type

template<typename T> inline constexpr bool IsTBitArray_V = false;
template<typename ElementT, typename AllocatorT> inline constexpr bool IsTBitArray_V<TBitArray<ElementT, AllocatorT>> = true;
template<typename T> struct TIsTBitArray : TBoolValue<IsTBitArray_V<T>> {};

KOR_NAMESPACE_END
