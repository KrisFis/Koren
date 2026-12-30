// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Memory/BitReference.h"
#include "Kor/TypeTrait/Integer.h"
#include "Kor/TypeTrait/Property.h"
#include "Kor/TypeTrait/Qualifier.h"
#include "Kor/Utility/Assert.h"

KOR_NAMESPACE_BEGIN

// [ Bit Iterator ]
// Non-owning random access iterator over bits packed in a buffer of unsigned integer words.
// * Const WordT makes the bits read-only (see TConstBitIterator).
// * Doesn't know the number of bits, so it never checks the upper bound.
// * Difference and ordering are meaningful only between iterators over the same buffer.
//
// Dereferencing returns a proxy by value, not a real reference:
//   for (auto bit : bits) { bit = true; } // writes to the buffer
//   for (auto& bit : bits) {}             // doesn't compile, use `auto` or `auto&&`
//
template<typename WordT, typename SizeT>
class TBitIterator
{
	using CleanWordType = typename TRemoveConst<WordT>::Type;
	static_assert(TIsBitSafeWord<CleanWordType>::Value, "WordT must be an unsigned integer type");

public:
	using WordType = WordT;
	using SizeType = SizeT;
	using USizeType = typename TMakeUnsigned<SizeT>::Type;

	using ReferenceType = TChoose<
		IsConst_V<WordT>,
		TConstBitReference<CleanWordType>,
		TBitReference<CleanWordType>
	>::Type;

	// Constants
	// -------------------------------------------------------------------------

	// Iterator subtraction uses SizeType, so signed distance requires a signed integer size.
	static constexpr bool IsRandomAccess = []
	{
		if constexpr (IsInteger_V<SizeType>)
			return IsSigned_V<SizeType>;
		return false;
	}();

	static constexpr USizeType BitsPerWord = TLimits<CleanWordType>::Bits;
	static_assert((BitsPerWord & (BitsPerWord - 1)) == 0, "BitsPerWord must be a power of two");

	// Constructors
	// -------------------------------------------------------------------------

	constexpr TBitIterator() noexcept = default;

	// @param data - word buffer
	// @param startIdx - index of the pointed-to bit, counted from the start of `data`
	explicit constexpr TBitIterator(WordType* data, SizeType index = 0) noexcept;

	// Implicit conversion from mutable to const iterator
	template<typename OtherWordT, typename = typename TEnableIf<
		IsConst_V<WordT> &&
		IsSame_V<OtherWordT, typename TRemoveConst<WordT>::Type>>::Type>
	constexpr TBitIterator(const TBitIterator<OtherWordT, SizeT>& other) noexcept;

	// Access Operators
	// -------------------------------------------------------------------------

	constexpr ReferenceType operator*() const noexcept;
	constexpr ReferenceType operator[](SizeType offset) const noexcept;

	// Arithmetic Operators
	// -------------------------------------------------------------------------

	constexpr TBitIterator& operator++() noexcept;
	constexpr TBitIterator operator++(int) noexcept;
	constexpr TBitIterator& operator+=(SizeType offset) noexcept;

	constexpr TBitIterator& operator--() noexcept;
	constexpr TBitIterator operator--(int) noexcept;
	constexpr TBitIterator& operator-=(SizeType offset) noexcept;

	KOR_NODISCARD KOR_FORCEINLINE friend constexpr TBitIterator operator+(TBitIterator it, SizeType offset) noexcept { it += offset; return it; }
	KOR_NODISCARD KOR_FORCEINLINE friend constexpr TBitIterator operator+(SizeType offset, TBitIterator it) noexcept { it += offset; return it; }
	KOR_NODISCARD KOR_FORCEINLINE friend constexpr TBitIterator operator-(TBitIterator it, SizeType offset) noexcept { it -= offset; return it; }
	KOR_NODISCARD KOR_FORCEINLINE_DEBUG friend constexpr SizeType operator-(const TBitIterator& a, const TBitIterator& b) noexcept { KOR_ASSERT_DEBUG(a._data == b._data); return (SizeType)(a._idx - b._idx); }
	KOR_NODISCARD KOR_FORCEINLINE_DEBUG friend constexpr SizeType operator+(const TBitIterator& a, const TBitIterator& b) noexcept { KOR_ASSERT_DEBUG(a._data == b._data); return (SizeType)(a._idx + b._idx); }

	// Comparison Operators
	// -------------------------------------------------------------------------

	KOR_NODISCARD KOR_FORCEINLINE friend constexpr bool operator==(const TBitIterator& a, const TBitIterator& b) noexcept { return a._idx == b._idx && a._data == b._data; }
	KOR_NODISCARD KOR_FORCEINLINE_DEBUG friend constexpr bool operator<(const TBitIterator& a, const TBitIterator& b) noexcept { KOR_ASSERT_DEBUG(a._data == b._data); return a._idx < b._idx; }
	KOR_NODISCARD KOR_FORCEINLINE friend constexpr bool operator!=(const TBitIterator& a, const TBitIterator& b) noexcept { return !(a == b); }
	KOR_NODISCARD KOR_FORCEINLINE friend constexpr bool operator>(const TBitIterator& a, const TBitIterator& b) noexcept { return b < a; }
	KOR_NODISCARD KOR_FORCEINLINE friend constexpr bool operator<=(const TBitIterator& a, const TBitIterator& b) noexcept { return !(b < a); }
	KOR_NODISCARD KOR_FORCEINLINE friend constexpr bool operator>=(const TBitIterator& a, const TBitIterator& b) noexcept { return !(a < b); }

	// Getters
	// -------------------------------------------------------------------------

	// Reference to the current bit. Iterator must point to a valid bit.
	constexpr ReferenceType GetValue() const noexcept;

	// First word of the buffer, not the word containing the current bit
	constexpr WordType* GetData() const noexcept;

	// Index of the current bit, counted from the start of the buffer
	constexpr SizeType GetIndex() const noexcept;

private:
	WordType* _data = nullptr; // buffer of stored bits
	SizeType _idx = 0; // current bit index (global, not word bit idx)
};

#include "Kor/Memory/Detail/BitIterator.inl"

// [ Const Bit Iterator ]
// Bit iterator over read-only bits
template<typename WordT, typename SizeT = int32>
using TConstBitIterator = TBitIterator<const WordT, SizeT>;

KOR_NAMESPACE_END
