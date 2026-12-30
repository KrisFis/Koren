// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Math/Minimal.h"

#include "Kor/TypeTrait/Integer.h"
#include "Kor/Utility/Assert.h"

#include KOR_PLATFORM_HEADER_FROM(Kor/Platform, Math)

KOR_NAMESPACE_BEGIN

// Platform typedefs
using SPlatformMathOps = KOR_PLATFORM_STRUCT(MathOps);

// [SMathOps]
// - Stateless scalar and bit math helpers.
// - Bit operations accept unsigned types only.
struct SMathOps
{
	// Predicates
	// * Requires min <= max; a NaN value is never within.
	// -------------------------------------------------------------------------

	// Integers only; false for 0 and negatives.
	template<typename T> static constexpr bool IsPowerOfTwo(T value) noexcept;

	// Includes both bounds
	template<typename T> static constexpr bool IsWithin(T value, T min, T max) noexcept;

	// Includes neither bounds
	template<typename T> static constexpr bool IsWithinExclusive(T value, T min, T max) noexcept;

	// Ranges
	// -------------------------------------------------------------------------

	template<typename T> static constexpr T Min(T valueA, T valueB) noexcept;
	template<typename T> static constexpr T Max(T valueA, T valueB) noexcept;

	// Requires min <= max.
	template<typename T> static constexpr T Clamp(T value, T min, T max) noexcept;

	// The most negative signed value overflows.
	template<typename T> static constexpr T Abs(T value) noexcept;

	// Interpolation
	// * Intended for floating-point types; unclamped (extrapolates).
	// -------------------------------------------------------------------------

	// Alpha 0 yields low, 1 yields high.
	template<typename T> static constexpr T Lerp(T alpha, T low, T high) noexcept;

	// Remaps value from [lowA, highA] to [lowB, highB]; requires lowA != highA.
	template<typename T> static constexpr T Map(T value, T lowA, T highA, T lowB, T highB) noexcept;

	// Rounding, powers, roots, and logarithms
	// -------------------------------------------------------------------------

	// Koren integer inputs are returned exactly and support constant evaluation.
	// Floating-point rounding is runtime only.
	template<typename T> static constexpr T Floor(T value) noexcept;
	template<typename T> static constexpr T Ceil(T value) noexcept;

	// For finite inputs, a negative base requires a whole-number exponent
	// and a zero base requires a nonnegative exponent for a finite result.
	template<typename T> static T Pow(T value, T exp) noexcept;

	// The real-valued domain is value >= 0.
	template<typename T> static T Sqrt(T value) noexcept;

	// A positive argument is required for a finite logarithm.
	template<typename T> static T LogE(T value) noexcept;
	template<typename T> static T Log2(T value) noexcept;

	// Intended for floating-point types. Use value > 0 and base > 0 with base != 1.
	template<typename T> static T LogX(T base, T value) noexcept;

	// Bit scans
	// * Counts are relative to the width of the argument type.
	// * A zero input yields the full width.
	// * Leading: count from the most significant bit.
	// * Trailing: count from the least significant bit.
	// -------------------------------------------------------------------------

	template<typename T> static constexpr uint32 CountLeadingZeros(T value) noexcept;
	template<typename T> static constexpr uint32 CountTrailingZeros(T value) noexcept;

	// Base-2 rounding
	// * Logs of 0 yield 0.
	// -------------------------------------------------------------------------

	template<typename T> static constexpr uint32 FloorLog2(T value) noexcept;
	template<typename T> static constexpr uint32 CeilLog2(T value) noexcept;

	// * CeilToPowerOfTwo(0) yields 1
	// * Requires value <= highest power of two in T.
	template<typename T> static constexpr T CeilToPowerOfTwo(T value) noexcept;

	// * FloorToPowerOfTwo(0) yields 0.
	template<typename T> static constexpr T FloorToPowerOfTwo(T value) noexcept;
};

#include "Kor/Math/Detail/MathOps.inl"

KOR_NAMESPACE_END
