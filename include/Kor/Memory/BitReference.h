// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"
#include "Kor/TypeTrait/Category.h"
#include "Kor/TypeTrait/Property.h"

KOR_NAMESPACE_BEGIN

// [Is Bit Safe Type]
// Checks whether specific `WordT` is a `safe` type for holding bit array
// * Safe word type is a type that can safely and predictably hold bits in expected format
// * In practice must be unsigned integer (uint8, uint16, uint32, uint64)

template<typename WordT>
struct TIsBitSafeWord : TBoolValue<TIsInteger<WordT>::Value && TIsUnsigned<WordT>::Value> {};

// [ Bit Reference ]
// Mutable proxy reference to a single bit stored inside an unsigned integer word.
// * `mask` identifies the addressed bit and must be non-zero for meaningful access.
// * Assigning or setting updates only the masked bit, preserving all other bits in the word.
template<typename WordT>
class TBitReference
{
	static_assert(TIsBitSafeWord<WordT>::Value, "WordT must be an unsigned integer type");

public:
	using WordType = WordT;

	// Constructors
	// -------------------------------------------------------------------------

	constexpr TBitReference(WordType& data, WordType mask) noexcept;
	constexpr TBitReference(const TBitReference&) noexcept = default;

	// Conversion Operators
	// -------------------------------------------------------------------------

	constexpr operator bool() const noexcept;

	// Assignment operators
	// -------------------------------------------------------------------------

	// Like a real reference, assignment never rebinds: it writes through to the referenced bit.
	// `a = b` copies the value of b's bit into a's bit.
	constexpr TBitReference& operator=(const TBitReference& other) noexcept;
	constexpr TBitReference& operator=(bool value) noexcept;

	// Bit operators
	// -------------------------------------------------------------------------

	constexpr TBitReference& operator|=(bool value) noexcept;
	constexpr TBitReference& operator&=(bool value) noexcept;

	// Get/Set
	// -------------------------------------------------------------------------

	constexpr bool Get() const noexcept;
	constexpr void Set(bool value) noexcept;

private:
	WordType& _data;
	WordType _mask;
};

// [ Const Bit Reference ]
// Read-only proxy reference to a single bit stored inside an unsigned integer word.
// * `mask` identifies the addressed bit and must be non-zero for meaningful access.
// * Provides bool conversion and Get access without allowing mutation of the underlying word.
template<typename WordT>
class TConstBitReference
{
	static_assert(TIsBitSafeWord<WordT>::Value, "WordT must be an unsigned integer type");

public:
	using WordType = WordT;

	// Constructors
	// -------------------------------------------------------------------------

	constexpr TConstBitReference(const WordType& data, WordType mask) noexcept;
	constexpr TConstBitReference(const TConstBitReference&) noexcept = default;

	// Conversion Operators
	// -------------------------------------------------------------------------

	constexpr operator bool() const noexcept;

	// Get
	// -------------------------------------------------------------------------

	constexpr bool Get() const noexcept;

private:
	const WordType& _data;
	WordType _mask;
};

// Make Bit Reference
// Creates a mutable bit-reference proxy for the bit selected by `mask` in `data`.
// * Returned proxy can read and modify the masked bit of the referenced word.
template<typename WordT>
KOR_NODISCARD KOR_FORCEINLINE static constexpr auto MakeBitReference(WordT& data, WordT mask) noexcept
	-> TBitReference<WordT>
{
	return TBitReference<WordT>(data, mask);
}

// Make Const Bit Reference
// Creates a read-only bit-reference proxy for the bit selected by `mask` in `data`.
// * Returned proxy can read the masked bit without modifying the referenced word.
template<typename WordT>
KOR_NODISCARD KOR_FORCEINLINE static constexpr auto MakeBitReference(const WordT& data, WordT mask) noexcept
	-> TConstBitReference<WordT>
{
	return TConstBitReference<WordT>(data, mask);
}

#include "Kor/Memory/Detail/BitReference.inl"

KOR_NAMESPACE_END