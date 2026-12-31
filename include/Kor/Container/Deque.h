// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Container/Detail/DequeStorage.h"
#include "Kor/Memory/Allocator.h"
#include "Kor/Memory/AllocatorTraits.h"
#include "Kor/TypeTrait/Property.h"
#include "Kor/TypeTrait/Qualifier.h"

KOR_NAMESPACE_BEGIN

// [ TDeque ]
// A double-ended queue backed by a growable ring buffer.
// * Index 0 is the front. Indexed access takes constant time, including when the ring wraps.
// * Removing one element at either end takes constant time. Adding one does too if capacity is available.
//
// Example
//   TDeque<int32> values{ 1, 2, 3 };
//   values.AddFront(0);
//   int32 value;
//   while (values.TryRemoveFront(&value)) { /* use value */ }
//
template<typename ElementT, typename AllocatorFamilyT>
class TDeque
{
	using AllocatorFamilyTraits = TAllocatorFamilyTraits<AllocatorFamilyT>;

	static_assert(!IsVoid_V<ElementT> && IsClean_V<ElementT>,
		"ElementType must be non-void clean type (no qualifiers)"
	);

	static_assert(IsSigned_V<typename AllocatorFamilyTraits::SizeType>,
		"Allocator SizeType must be signed"
	);

public:
	using ElementType = ElementT;
	using AllocatorFamilyType = AllocatorFamilyT;

	using SizeType = typename AllocatorFamilyTraits::SizeType;
	using AllocatorType = typename AllocatorFamilyTraits::template TypedAllocator<ElementType>::Type;

	using ILType = std::initializer_list<ElementType>;

	using ConstIteratorType = Detail::TDequeIterator<const TDeque, const ElementType>;
	using IteratorType = Detail::TDequeIterator<TDeque, ElementType>;

	enum { IsContiguous = false };

	// Constructors
	// -------------------------------------------------------------------------

	// Empty deque, no allocation.
	constexpr TDeque() noexcept;
	explicit constexpr TDeque(AllocatorType&& allocator) noexcept;

	// Constructs an empty deque during constant evaluation.
	explicit consteval TDeque(Init::SConstEval) noexcept;

	// Copies elements in front-to-back order. Capacity becomes the number of copied elements.
	TDeque(const TDeque& other) noexcept;

	// Takes the contents of `other`, leaving it empty.
	TDeque(TDeque&& other) noexcept;

	// Copies the initializer list in order.
	explicit TDeque(const ILType& list) noexcept;
	explicit TDeque(AllocatorType&& allocator, const ILType& list) noexcept;

	// Copies `num` contiguous elements from `data`. `data` may be null when `num == 0`.
	explicit TDeque(const ElementType* data, SizeType num) noexcept;
	explicit TDeque(AllocatorType&& allocator, const ElementType* data, SizeType num) noexcept;

	// Copies all elements from a C array.
	template<usize N> explicit TDeque(const ElementType (&data)[N]) noexcept;
	template<usize N> explicit TDeque(AllocatorType&& allocator, const ElementType (&data)[N]) noexcept;

	// Destructor
	// -------------------------------------------------------------------------

	~TDeque() noexcept;

	// Assignment and Comparison Operators
	// -------------------------------------------------------------------------

	TDeque& operator=(const TDeque& other) noexcept;
	TDeque& operator=(TDeque&& other) noexcept;
	TDeque& operator=(const ILType& list) noexcept;

	// Compares the number and logical order of elements, regardless of where the ring wraps.
	bool operator==(const TDeque& other) const noexcept;
	bool operator!=(const TDeque& other) const noexcept;

	// Access
	// -------------------------------------------------------------------------

	// Accesses the element at logical index `idx`. Requires 0 <= idx < GetNum().
	ElementType& operator[](SizeType idx) noexcept;
	const ElementType& operator[](SizeType idx) const noexcept;

	// Allocator instance backing this deque.
	AllocatorType& GetAllocator() noexcept;
	const AllocatorType& GetAllocator() const noexcept;

	// Number of live elements and total capacity, including occupied slots.
	SizeType GetNum() const noexcept;
	SizeType GetReservedNum() const noexcept;
	bool IsEmpty() const noexcept;
	bool IsValidIndex(SizeType idx) const noexcept;

	// Returns a pointer to the element at `idx`, or nullptr if the index is invalid.
	ElementType* GetAt(SizeType idx) noexcept;
	const ElementType* GetAt(SizeType idx) const noexcept;

	// Returns a pointer to the front or back element, or nullptr if empty.
	ElementType* GetFirst() noexcept;
	const ElementType* GetFirst() const noexcept;
	ElementType* GetLast() noexcept;
	const ElementType* GetLast() const noexcept;

	// Capacity
	// Increasing capacity preserves the element count and logical order and can move up to GetNum() elements.
	// * A new block receives the elements in order, starting at slot zero.
	// * If the allocator returns the same block, the high segment of a wrapped ring moves to
	//   the new end of the block and the low segment stays in place.
	// * A failed allocation terminates the program.
	// -------------------------------------------------------------------------

	// Ensures capacity for at least `num` elements, using the allocator's growth policy.
	// * No-op if capacity already satisfies the request.
	void Reserve(SizeType num) noexcept;

	// Grows capacity to exactly `num` elements if current capacity is smaller.
	void ReserveExact(SizeType num) noexcept;

	// Reduces capacity to GetNum(). Releases the allocation if the deque is empty.
	void ShrinkToFit() noexcept;

	// Destroys all elements and retains capacity.
	void Reset() noexcept;

	// Destroys all elements and releases storage to the allocator. Capacity becomes zero.
	void Empty() noexcept;

	// Add and Emplace
	// -------------------------------------------------------------------------

	// Inserts one element. Returns zero at the front or the previous GetNum() at the back.
	SizeType AddFront(const ElementType& val) noexcept;
	SizeType AddFront(ElementType&& val) noexcept;
	SizeType AddBack(const ElementType& val) noexcept;
	SizeType AddBack(ElementType&& val) noexcept;

	// Constructs one element from `args` and returns a reference to it.
	template<typename... ArgTypes>
	ElementType& EmplaceFront(ArgTypes&&... args) noexcept;

	template<typename... ArgTypes>
	ElementType& EmplaceBack(ArgTypes&&... args) noexcept;

	// Remove
	// -------------------------------------------------------------------------

	// Destroys the front or back element. Requires a nonempty deque and asserts if empty.
	void RemoveFront() noexcept;
	void RemoveBack() noexcept;

	// Copies the front or back element, removes it, and returns the copy.
	// * Requires a nonempty deque and asserts if empty.
	ElementType RemoveFront_GetCopy() noexcept;
	ElementType RemoveBack_GetCopy() noexcept;

	// Removes the front or back element. Returns true on success.
	// * If empty, returns false and leaves the output object unchanged.
	// * If `out` is nullptr, discards the element. Otherwise, move-assigns it to `*out` before removal.
	// * A non-null `out` must point to a live, move-assignable object distinct from the element being removed.
	bool TryRemoveFront(ElementType* out = nullptr) noexcept;
	bool TryRemoveBack(ElementType* out = nullptr) noexcept;

	// Append and Prepend
	// Inserts the source sequence in order at the back or front. Returns the first inserted index.
	// * Returns KOR_INDEX_NONE for empty input or an attempt to move from the deque into itself.
	// * Moving from another deque leaves the source empty.
	// * Pointer inputs must cover `num` contiguous elements. `data` may be null when `num == 0`.
	// -------------------------------------------------------------------------

	SizeType Append(const TDeque& other) noexcept;
	SizeType Append(TDeque&& other) noexcept;
	SizeType Append(const ILType& list) noexcept;
	SizeType Append(const ElementType* data, SizeType num) noexcept;

	SizeType Prepend(const TDeque& other) noexcept;
	SizeType Prepend(TDeque&& other) noexcept;
	SizeType Prepend(const ILType& list) noexcept;
	SizeType Prepend(const ElementType* data, SizeType num) noexcept;

	// Iterators
	// Traverse by logical index from front to back, including across the wrap boundary.
	// * Front insertion or removal invalidates iterators by changing logical indices.
	// * Back insertion or removal preserves iterators to surviving elements. Reacquire end() after any size change.
	// * Changing capacity alone preserves element iterators. Reacquire pointers and references because elements may move.
	// * Without a capacity change, insertion and removal preserve pointers and references to surviving elements.
	// * Clearing, replacing, or moving from the deque invalidates its iterators.
	// -------------------------------------------------------------------------

	IteratorType begin() noexcept;
	ConstIteratorType begin() const noexcept;
	IteratorType end() noexcept;
	ConstIteratorType end() const noexcept;

private:
	using StorageType = Detail::TDequeStorage<ElementType, AllocatorType>;
	StorageType _storage;
};

#include "Kor/Container/Detail/Deque.inl"

// [ Is TDeque ]
// Checks if type is TDeque type

template<typename T> inline constexpr bool IsTDeque_V = false;
template<typename ElementT, typename AllocatorT> inline constexpr bool IsTDeque_V<TDeque<ElementT, AllocatorT>> = true;
template<typename T> struct TIsTDeque : TBoolValue<IsTDeque_V<T>> {};


KOR_NAMESPACE_END
