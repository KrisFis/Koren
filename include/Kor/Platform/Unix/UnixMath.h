// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Math/Minimal.h"

KOR_NAMESPACE_BEGIN

struct SUnixMathOps
{
	KOR_FORCEINLINE static float Floor(float value) noexcept { return __builtin_floorf(value); }
	KOR_FORCEINLINE static double Floor(double value) noexcept { return __builtin_floor(value); }
	KOR_FORCEINLINE static long double Floor(long double value) noexcept { return __builtin_floorl(value); }

	KOR_FORCEINLINE static float Ceil(float value) noexcept { return __builtin_ceilf(value); }
	KOR_FORCEINLINE static double Ceil(double value) noexcept { return __builtin_ceil(value); }
	KOR_FORCEINLINE static long double Ceil(long double value) noexcept { return __builtin_ceill(value); }

	KOR_FORCEINLINE static float Sqrt(float value) noexcept { return __builtin_sqrtf(value); }
	KOR_FORCEINLINE static double Sqrt(double value) noexcept { return __builtin_sqrt(value); }
	KOR_FORCEINLINE static long double Sqrt(long double value) noexcept { return __builtin_sqrtl(value); }

	KOR_FORCEINLINE static float LogE(float value) noexcept { return __builtin_logf(value); }
	KOR_FORCEINLINE static double LogE(double value) noexcept { return __builtin_log(value); }
	KOR_FORCEINLINE static long double LogE(long double value) noexcept { return __builtin_logl(value); }

	KOR_FORCEINLINE static float Log2(float value) noexcept { return __builtin_log2f(value); }
	KOR_FORCEINLINE static double Log2(double value) noexcept { return __builtin_log2(value); }
	KOR_FORCEINLINE static long double Log2(long double value) noexcept { return __builtin_log2l(value); }

	KOR_FORCEINLINE static float Pow(float value, float exp) noexcept { return __builtin_powf(value, exp); }
	KOR_FORCEINLINE static double Pow(double value, double exp) noexcept { return __builtin_pow(value, exp); }
	KOR_FORCEINLINE static long double Pow(long double value, long double exp) noexcept { return __builtin_powl(value, exp); }

	KOR_FORCEINLINE static uint32 CountLeadingZeros(uint32 v) noexcept { return (uint32)__builtin_clz(v); }
	KOR_FORCEINLINE static uint32 CountLeadingZeros(uint64 v) noexcept { return (uint32)__builtin_clzll(v); }

	KOR_FORCEINLINE static uint32 CountTrailingZeros(uint32 v) noexcept { return (uint32)__builtin_ctz(v); }
	KOR_FORCEINLINE static uint32 CountTrailingZeros(uint64 v) noexcept { return (uint32)__builtin_ctzll(v); }
};

KOR_NAMESPACE_END
