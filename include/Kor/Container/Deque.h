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

// Growable Ring buffer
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

	constexpr TDeque() noexcept;
	explicit constexpr TDeque(AllocatorType&& allocator) noexcept;

	explicit consteval TDeque(Init::SConstEval) noexcept;

	TDeque(const TDeque& other) noexcept;
	TDeque(TDeque&& other) noexcept;

	explicit TDeque(const ILType& list) noexcept;
	explicit TDeque(AllocatorType&& allocator, const ILType& list) noexcept;

	explicit TDeque(const ElementType* data, SizeType num) noexcept;
	explicit TDeque(AllocatorType&& allocator, const ElementType* data, SizeType num) noexcept;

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

	bool operator==(const TDeque& other) const noexcept;
	bool operator!=(const TDeque& other) const noexcept;

	// Access
	// -------------------------------------------------------------------------

	ElementType& operator[](SizeType idx) noexcept;
	const ElementType& operator[](SizeType idx) const noexcept;

	AllocatorType& GetAllocator() noexcept;
	const AllocatorType& GetAllocator() const noexcept;
	SizeType GetNum() const noexcept;
	SizeType GetReservedNum() const noexcept;
	bool IsEmpty() const noexcept;
	bool IsValidIndex(SizeType idx) const noexcept;

	ElementType* GetAt(SizeType idx) noexcept;
	const ElementType* GetAt(SizeType idx) const noexcept;
	ElementType* GetFirst() noexcept;
	const ElementType* GetFirst() const noexcept;
	ElementType* GetLast() noexcept;
	const ElementType* GetLast() const noexcept;

	// Capacity
	// -------------------------------------------------------------------------

	void Reserve(SizeType num) noexcept;
	void ReserveExact(SizeType num) noexcept;
	void ShrinkToFit() noexcept;
	void Reset() noexcept;
	void Empty() noexcept;

	// Add and Emplace
	// -------------------------------------------------------------------------

	SizeType AddFront(const ElementType& val) noexcept;
	SizeType AddFront(ElementType&& val) noexcept;
	SizeType AddBack(const ElementType& val) noexcept;
	SizeType AddBack(ElementType&& val) noexcept;

	template<typename... ArgTypes>
	ElementType& EmplaceFront(ArgTypes&&... args) noexcept;

	template<typename... ArgTypes>
	ElementType& EmplaceBack(ArgTypes&&... args) noexcept;

	// Remove
	// -------------------------------------------------------------------------

	void RemoveFront() noexcept;
	void RemoveBack() noexcept;

	ElementType RemoveFront_GetCopy() noexcept;
	ElementType RemoveBack_GetCopy() noexcept;

	bool TryRemoveFront(ElementType* out = nullptr) noexcept;
	bool TryRemoveBack(ElementType* out = nullptr) noexcept;

	// Append and Prepend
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
