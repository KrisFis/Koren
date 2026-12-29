// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

namespace Detail
{
	// Floating-point inputs keep their precision. Other inputs use double.
	template<typename T>
	using TMathArgument = typename TChoose<TIsFloating<T>::Value, T, double>::Type;

	enum class EBitCountDir : uint8 { Leading = 0, Trailing };

	template<EBitCountDir Dir = EBitCountDir::Leading, typename T>
	static constexpr uint32 CountZeros(T value) noexcept
	{
		static_assert(TIsUnsigned<T>::Value, "Unsigned word types only");
		constexpr uint32 bits = TLimits<T>::Bits;
		if (value == 0) return bits;

		// Up to 32 bits scan as uint32
		using ScanType = typename TChoose<(sizeof(T) > 4), uint64, uint32>::Type;
		const ScanType scanValue = value;

		if constexpr (Dir == EBitCountDir::Leading)
		{
			if (KOR_IS_CONSTANT_EVALUATED)
			{
				// Shift down to the highest set bit
				ScanType rest = scanValue;
				uint32 n = 0;
				while (rest >>= 1) { ++n; }
				return bits - 1 - n;
			}
			// Remove the zeros introduced by widening to ScanType
			constexpr uint32 padding = sizeof(ScanType) * 8 - bits;
			return SPlatformMathOps::CountLeadingZeros(scanValue) - padding;
		}
		else
		{
			if (KOR_IS_CONSTANT_EVALUATED)
			{
				// Shift until the lowest set bit reaches position 0
				ScanType rest = scanValue;
				uint32 n = 0;
				while ((rest & 1u) == 0) { rest >>= 1; ++n; }
				return n;
			}
			// Widening does not affect trailing zeros
			return SPlatformMathOps::CountTrailingZeros(scanValue);
		}
	}
}

template<typename T>
KOR_FORCEINLINE constexpr bool SMathOps::IsPowerOfTwo(T value) noexcept
{
	// A power of two has one set bit, which value & (value - 1) clears
	return value > (T)0 && (value & (value - 1)) == (T)0;
}

template<typename T>
KOR_FORCEINLINE constexpr bool SMathOps::IsWithin(T value, T min, T max) noexcept
{
	// Positive comparisons so that NaN fails
	return value >= min && value <= max;
}

template<typename T>
KOR_FORCEINLINE constexpr bool SMathOps::IsWithinExclusive(T value, T min, T max) noexcept
{
	return value > min && value < max;
}

template<typename T>
KOR_FORCEINLINE constexpr T SMathOps::Min(T valueA, T valueB) noexcept
{
	return valueA > valueB ? valueB : valueA;
}

template<typename T>
KOR_FORCEINLINE constexpr T SMathOps::Max(T valueA, T valueB) noexcept
{
	return valueA > valueB ? valueA : valueB;
}

template<typename T>
KOR_FORCEINLINE constexpr T SMathOps::Clamp(T value, T min, T max) noexcept
{
	return value > max ? max : (min > value ? min : value);
}

template<typename T>
KOR_FORCEINLINE constexpr T SMathOps::Abs(T value) noexcept
{
	return value >= (T)0 ? value : -value;
}

template<typename T>
KOR_FORCEINLINE constexpr T SMathOps::Lerp(T alpha, T low, T high) noexcept
{
	// Two-product form lands exactly on high when alpha == 1
	return (1 - alpha) * low + alpha * high;
}

template<typename T>
KOR_FORCEINLINE constexpr T SMathOps::Map(T value, T lowA, T highA, T lowB, T highB) noexcept
{
	// Normalize within A, then interpolate within B
	return Lerp((value - lowA) / (highA - lowA), lowB, highB);
}

template<typename T>
KOR_INLINE constexpr T SMathOps::Floor(T value) noexcept
{
	if constexpr (TIsInteger<T>::Value) return value;
	else return SPlatformMathOps::Floor(static_cast<Detail::TMathArgument<T>>(value));
}

template<typename T>
KOR_INLINE constexpr T SMathOps::Ceil(T value) noexcept
{
	if constexpr (TIsInteger<T>::Value) return value;
	else return SPlatformMathOps::Ceil(static_cast<Detail::TMathArgument<T>>(value));
}

template<typename T>
KOR_INLINE T SMathOps::Pow(T value, T exp) noexcept
{
	using ArgumentT = Detail::TMathArgument<T>;
	return SPlatformMathOps::Pow(static_cast<ArgumentT>(value), static_cast<ArgumentT>(exp));
}

template<typename T>
KOR_INLINE T SMathOps::Sqrt(T value) noexcept
{
	return SPlatformMathOps::Sqrt(static_cast<Detail::TMathArgument<T>>(value));
}

template<typename T>
KOR_INLINE T SMathOps::LogE(T value) noexcept
{
	return SPlatformMathOps::LogE(static_cast<Detail::TMathArgument<T>>(value));
}

template<typename T>
KOR_INLINE T SMathOps::Log2(T value) noexcept
{
	return SPlatformMathOps::Log2(static_cast<Detail::TMathArgument<T>>(value));
}

template<typename T>
KOR_INLINE T SMathOps::LogX(T base, T value) noexcept
{
	// Change of base
	return LogE(value) / LogE(base);
}

template<typename T>
KOR_FORCEINLINE constexpr uint32 SMathOps::CountLeadingZeros(T value) noexcept
{
	return Detail::CountZeros<Detail::EBitCountDir::Leading>(value);
}

template<typename T>
KOR_FORCEINLINE constexpr uint32 SMathOps::CountTrailingZeros(T value) noexcept
{
	return Detail::CountZeros<Detail::EBitCountDir::Trailing>(value);
}

template<typename T>
KOR_INLINE constexpr uint32 SMathOps::FloorLog2(T value) noexcept
{
	// Index of the highest set bit
	return value == 0 ? 0u : TLimits<T>::Bits - 1 - CountLeadingZeros(value);
}

template<typename T>
KOR_INLINE constexpr uint32 SMathOps::CeilLog2(T value) noexcept
{
	// value - 1 keeps exact powers of two from rounding up
	return value <= 1 ? 0u : FloorLog2(T(value - 1)) + 1;
}

template<typename T>
KOR_INLINE constexpr T SMathOps::CeilToPowerOfTwo(T value) noexcept
{
	// Shift in T's width so 64-bit values are not truncated
	return static_cast<T>(T(1) << CeilLog2(value));
}

template<typename T>
KOR_INLINE constexpr T SMathOps::FloorToPowerOfTwo(T value) noexcept
{
	return value == 0 ? T(0) : static_cast<T>(T(1) << FloorLog2(value));
}
