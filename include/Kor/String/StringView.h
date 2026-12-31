// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/String/Minimal.h"

#include "Kor/Archive/Archive.h"
#include "Kor/Container/Array.h"
#include "Kor/Math/MathOps.h"
#include "Kor/String/CharOps.h"
#include "Kor/String/StringOps.h"

KOR_NAMESPACE_BEGIN

// [ TStringView ]
// Non-owning, read-only view into a character buffer.
// * CharType must satisfy TIsCharacter
// * Does not own the buffer; lifetime is the caller's responsibility
// * Trivially copyable; prefer passing by value over const ref
//
// Example:
//   void Log(TStringView<char> msg);
//   Log(myString.View());
template<typename CharT>
class TStringView
{
	static_assert(IsCharacter_V<CharT>, "CharType must be character type");

	using CharConstant = TCharConstant<CharT>;
	using CharOps = TCharOps<CharT>;
	using StringOps = TStringOps<CharT>;

public:
	using CharType = CharT;
	using ElementType = CharType;

	using DataType = TConstArrayView<CharType>;
	using SizeType = typename DataType::SizeType;

	using IteratorType = typename DataType::IteratorType;

	enum { IsContiguous = true };

	// Constructors
	// -------------------------------------------------------------------------

	constexpr TStringView() noexcept;

	// Copy and move
	constexpr TStringView(const TStringView& other) noexcept = default;
	constexpr TStringView(TStringView&& other) noexcept = default;

	// Completely uninitialized view (not even '\0')
	explicit constexpr TStringView(Init::SNoInit) noexcept;

	// From literal text, optionally cut at 'length'
	TStringView(const CharType* text) noexcept;
	TStringView(const CharType* text, SizeType length) noexcept;
	template<usize N> TStringView(const CharType (&text)[N]) noexcept;

	// Assignment operators
	// -------------------------------------------------------------------------

	TStringView& operator=(const TStringView& other) noexcept = default;
	TStringView& operator=(TStringView&& other) noexcept = default;

	// Comparison operators
	// Performs case-sensitive comparison.
	// Use Equals() for case-insensitive comparison.
	// -------------------------------------------------------------------------

	bool operator==(const TStringView& other) const noexcept;
	bool operator!=(const TStringView& other) const noexcept;

	// Dereference / subscript
	// operator* - Returns raw const char pointer, equivalent to GetChars().
	// operator[] - Returns character at index, no bounds checking.
	// -------------------------------------------------------------------------

	const CharType* operator*() const noexcept;
	CharType operator[](SizeType idx) const noexcept;

	// Property getters
	// -------------------------------------------------------------------------

	// Returns true if `idx` is within [0, GetLength()).
	bool IsValidIndex(SizeType idx) const noexcept;

	// Returns true if the view has no characters.
	bool IsEmpty() const noexcept;

	// Returns the number of characters, excluding null terminator.
	SizeType GetLength() const noexcept;

	// Returns a pointer to the character buffer.
	// Note: not guaranteed to be null-terminated unless constructed from
	// a null-terminated source and not sliced.
	const CharType* GetChars() const noexcept;

	// Sub-views
	// All return non-owning views. Zero allocation.
	// Valid as long as the source buffer is alive and unmodified.
	// -------------------------------------------------------------------------

	// Returns a view of `length` characters starting at `start`.
	TStringView Sub(SizeType start, SizeType length) const noexcept;

	// Returns a view of the first `count` characters.
	TStringView Left(SizeType count) const noexcept;

	// Returns a view of the last `count` characters.
	TStringView Right(SizeType count) const noexcept;

	// Int conversions
	// -------------------------------------------------------------------------

	// Parses the viewed string as an integer. `base` defaults to 10.
	int64 ToInt(int32 base = 10) const noexcept;
	uint64 ToUInt(int32 base = 10) const noexcept;

	// Float conversions
	// -------------------------------------------------------------------------

	// Parses the viewed string as a double.
	double ToFloat() const noexcept;

	// Query
	// -------------------------------------------------------------------------

	// Returns true if all characters are in the ASCII range (0-127).
	bool IsAscii() const noexcept;

	// Returns true if all characters are numeric digits.
	bool IsNumeric() const noexcept;

	// Returns true if all characters are whitespace.
	bool IsWhitespace() const noexcept;

	// Returns true if all characters are uppercase.
	bool IsUpper() const noexcept;

	// Returns true if all characters are lowercase.
	bool IsLower() const noexcept;

	// Compares this view with `other`. Returns 0 if equal, <0 if less, >0 if greater.
	template<ESearchCase Case = ESearchCase::Sensitive>
	int32 Compare(const TStringView& other) const noexcept;
	int32 Compare(const TStringView& other, ESearchCase searchCase = ESearchCase::Sensitive) const noexcept;

	// Returns true if this view is equal to `other`.
	template<ESearchCase Case = ESearchCase::Sensitive>
	bool Equals(const TStringView& other) const noexcept;
	bool Equals(const TStringView& other, ESearchCase searchCase = ESearchCase::Sensitive) const noexcept;

	// Returns true if this view begins with `val`.
	template<ESearchCase Case = ESearchCase::Sensitive>
	bool StartsWith(const TStringView& val) const noexcept;
	bool StartsWith(const TStringView& val, ESearchCase searchCase = ESearchCase::Sensitive) const noexcept;

	// Returns true if this view ends with `val`.
	template<ESearchCase Case = ESearchCase::Sensitive>
	bool EndsWith(const TStringView& val) const noexcept;
	bool EndsWith(const TStringView& val, ESearchCase searchCase = ESearchCase::Sensitive) const noexcept;

	// Returns true if this view contains `val`.
	template<ESearchCase Case = ESearchCase::Sensitive, ESearchDir Dir = ESearchDir::Forward>
	bool Contains(const TStringView& val) const noexcept;
	bool Contains(const TStringView& val, ESearchCase searchCase = ESearchCase::Sensitive, ESearchDir searchDir = ESearchDir::Forward) const noexcept;

	// Returns true if this view contains `val` starting from `index`.
	template<ESearchCase Case = ESearchCase::Sensitive>
	bool ContainsAt(const TStringView& val, SizeType index) const noexcept;
	bool ContainsAt(const TStringView& val, SizeType index, ESearchCase searchCase = ESearchCase::Sensitive) const noexcept;

	// Returns the index of the first occurrence of `val`, or KOR_INDEX_NONE if not found.
	template<ESearchCase Case = ESearchCase::Sensitive, ESearchDir Dir = ESearchDir::Forward>
	SizeType Find(const TStringView& val) const noexcept;
	SizeType Find(const TStringView& val, ESearchCase searchCase = ESearchCase::Sensitive, ESearchDir searchDir = ESearchDir::Forward) const noexcept;

	// Returns the index of the first occurrence of `c`, or KOR_INDEX_NONE if not found.
	template<ESearchCase Case = ESearchCase::Sensitive, ESearchDir Dir = ESearchDir::Forward>
	SizeType Find(CharType c) const noexcept;
	SizeType Find(CharType c, ESearchCase searchCase = ESearchCase::Sensitive, ESearchDir searchDir = ESearchDir::Forward) const noexcept;

	// Split
	// Produces owned TStrings since views cannot guarantee lifetime of split results.
	// -------------------------------------------------------------------------

	// Splits at the first occurrence of `delim`.
	// Returns false if `delim` was not found. outLeft/outRight may be null.
	template<ESearchCase Case = ESearchCase::Sensitive, ESearchDir Dir = ESearchDir::Forward>
	bool Split(const TStringView& delim, TStringView* outLeft, TStringView* outRight) const noexcept;
	bool Split(const TStringView& delim, TStringView* outLeft, TStringView* outRight, ESearchCase searchCase = ESearchCase::Sensitive, ESearchDir searchDir = ESearchDir::Forward) const noexcept;

	// Splits into an array of owned substrings divided by `delim`.
	// `discardEmpty` - if true, empty strings between consecutive delimiters are skipped.
	template<ESearchCase Case = ESearchCase::Sensitive>
	TArray<TStringView> SplitToArray(const TStringView& delim, bool discardEmpty = true) const noexcept;
	TArray<TStringView> SplitToArray(const TStringView& delim, bool discardEmpty = true, ESearchCase searchCase = ESearchCase::Sensitive) const noexcept;

	// Iteration
	// -------------------------------------------------------------------------

	constexpr IteratorType begin() const noexcept;
	constexpr IteratorType end() const noexcept;

private:
	DataType _data;
};

#include "Kor/String/Detail/StringView.inl"
using CStringView = TStringView<tchar>;

// [ Is TString View ]
// Checks if type is TStringView type

template<typename T> inline constexpr bool IsTStringView_V = false;
template<typename CharT> inline constexpr bool IsTStringView_V<TStringView<CharT>> = true;
template<typename T> struct TIsTStringView : TBoolValue<IsTStringView_V<T>> {};

// Archive operator<< && operator>>
// -------------------------------------------------------------------------

template<typename CharType>
KOR_FORCEINLINE_DEBUG static CArchive& operator<<(CArchive& ar, const TStringView<CharType>& str)
{
	ar.Write(str.GetChars(), str.GetLength());
	return ar;
}

template<typename CharType>
KOR_FORCEINLINE_DEBUG static CArchive& operator>>(CArchive& ar, TStringView<CharType>& str)
{
	typename TString<CharType>::DataType newData;
	ar >> newData;
	str = TString<CharType>(Move(newData));
	return ar;
}

// Utilities
// -------------------------------------------------------------------------

template<typename CharT>
KOR_NODISCARD KOR_FORCEINLINE typename TStringView<CharT>::SizeType NumOf(const TStringView<CharT>& str) noexcept
{
	return str.GetLength();
}

template<typename CharT>
KOR_NODISCARD KOR_FORCEINLINE const CharT* DataOf(const TStringView<CharT>& str) noexcept
{
	return *str;
}

KOR_NAMESPACE_END
