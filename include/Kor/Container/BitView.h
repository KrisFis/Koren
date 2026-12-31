// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Container/ArrayView.h"
#include "Kor/Memory/Algo.h"
#include "Kor/Memory/BitIterator.h"

KOR_NAMESPACE_BEGIN

// [ TBitView ]
// A non-owning view of packed bits, ordered from least to most significant within each word.
// * `WordT` must be an unsigned integer type and `SizeT` a signed integer type.
// * Copies and subviews share the same storage. The buffer must remain valid for their lifetime.
// * A const view object can still write through to mutable words. Use `TConstBitView` for read-only access.
// * Counts and offsets are in bits. Indices start at zero within each view.
//
// Example:
//   uint32 words[2] = {};
//   CBitView bits(words);
//   auto pair = bits.SubView(31, 2);
//   pair[1] = true; // Sets the least significant bit of words[1].
//
template<typename WordT, typename SizeT>
class TBitView
{
	using CleanWordType = typename TRemoveConst<WordT>::Type;

	static_assert(TIsBitSafeWord<CleanWordType>::Value, "WordT must be an unsigned integer type");
	static_assert(IsInteger_V<SizeT> && IsSigned_V<SizeT>, "SizeT must be a signed integer type");

	static constexpr SizeT BitsPerWord = TLimits<CleanWordType>::Bits;

public:
	using ElementType = bool;
	using WordType = WordT;
	using SizeType = SizeT;
	using IteratorType = TBitIterator<WordType, SizeType>;
	using ReferenceType = typename IteratorType::ReferenceType;

	// Constructors
	// -------------------------------------------------------------------------

	// Creates an empty view with a null buffer.
	constexpr TBitView() noexcept = default;
	constexpr TBitView(nulltype) noexcept;

	// Views `num` bits of `data` starting at `offset`, or at bit zero if omitted.
	// * The caller must provide enough words to cover the entire range.
	// * `offset` and `num` must be nonnegative and their sum must fit in `SizeType`.
	// * `data` may be `nullptr` only when both are zero.
	explicit constexpr TBitView(WordType* data, SizeType num) noexcept;
	explicit constexpr TBitView(WordType* data, SizeType offset, SizeType num) noexcept;

	// Views every bit of the array. The total bit count must fit in `SizeType`.
	template<usize N>
	explicit constexpr TBitView(WordType (&data)[N]) noexcept;

	// Same as the array overload for a compatible view of words.
	template<typename OtherWordT>
	requires (IsSame_V<OtherWordT, WordT> || IsSame_V<OtherWordT, typename TRemoveConst<WordT>::Type>)
	explicit constexpr TBitView(TArrayView<OtherWordT, SizeType> words) noexcept;

	// Converts a mutable view to a read-only view of the same range.
	template<typename OtherWordT>
	requires (IsConst_V<WordT> && IsSame_V<OtherWordT, typename TRemoveConst<WordT>::Type>)
	constexpr TBitView(TBitView<OtherWordT, SizeType> other) noexcept;

	// Comparison Operators
	// -------------------------------------------------------------------------

	// True if both views have the same length and bit sequence.
	// * Starting offsets and bits outside each range do not affect equality.
	constexpr bool operator==(const TBitView& other) const noexcept;

	// Index Operators
	// -------------------------------------------------------------------------

	// Returns a proxy for the bit at `idx`.
	// * Requires `IsValidIndex(idx)`. Asserts on an invalid index when assertions are enabled.
	constexpr ReferenceType operator[](SizeType idx) const noexcept;

	// Property Getters
	// -------------------------------------------------------------------------

	// Returns the original buffer pointer, even for a subview or an empty range.
	constexpr WordType* GetData() const noexcept;

	// Returns the starting bit offset from `GetData()`. It can span multiple words.
	constexpr SizeType GetBitOffset() const noexcept;

	// Returns the number of bits in the view.
	constexpr SizeType GetNum() const noexcept;

	// Validation
	// -------------------------------------------------------------------------

	// True if the view contains no bits.
	constexpr bool IsEmpty() const noexcept;

	// True if `idx` is in [0, GetNum()).
	constexpr bool IsValidIndex(SizeType idx) const noexcept;

	// GetAt / SetAt / FlipAt
	// These operations handle out-of-range indices without accessing the buffer.
	// -------------------------------------------------------------------------

	// Returns the bit at `idx`, or `fallback` if the index is invalid.
	constexpr bool GetAt(SizeType idx, bool fallback = false) const noexcept;

	// Sets the bit at `idx` to `val` and returns `true`.
	// * An invalid index returns `false` and leaves the buffer unchanged.
	constexpr bool SetAt(SizeType idx, bool val) const noexcept requires (!IsConst_V<WordType>);

	// Same as `SetAt`, but inverts the bit at `idx`.
	constexpr bool FlipAt(SizeType idx) const noexcept requires (!IsConst_V<WordType>);

	// Subviews
	// Ranges may start or end within a word. Requires `0 <= num <= GetNum()`.
	// -------------------------------------------------------------------------

	// Returns `num` bits starting at `idx` within this view.
	// * Requires `0 <= idx <= GetNum() - num`. An empty range may start at `GetNum()`.
	constexpr TBitView SubView(SizeType idx, SizeType num) const noexcept;

	// Returns a view of the first `num` bits.
	constexpr TBitView LeftView(SizeType num) const noexcept;

	// Returns a view of the last `num` bits.
	constexpr TBitView RightView(SizeType num) const noexcept;

	// Search
	// -------------------------------------------------------------------------

	// Returns the first index of `val` relative to this view, or `KOR_INDEX_NONE` if absent.
	constexpr SizeType FindIndex(bool val) const noexcept;

	// Iterators
	// Dereferencing returns a bit proxy by value.
	// Use `for (auto bit : view)` to write through the proxy when the words are mutable.
	// -------------------------------------------------------------------------

	constexpr IteratorType begin() const noexcept;
	constexpr IteratorType end() const noexcept;

private:
	WordType* _data = nullptr;
	SizeType _offset = 0;
	SizeType _num = 0;
};

#include "Kor/Container/Detail/BitView.inl"

// Read-only view of packed bits.
template<typename WordT = uint32, typename SizeT = int32>
using TConstBitView = TBitView<const WordT, SizeT>;

// Mutable and read-only views with `uint32` words and `int32` indices.
using CBitView = TBitView<>;
using CConstBitView = TConstBitView<>;

KOR_NAMESPACE_END
