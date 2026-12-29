// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Minimal.h"

KOR_NAMESPACE_BEGIN

struct SUnixMathOps
{
	// [Bit scans]
	// - Count zeros from the named end.
	// - IMPORTANT: v must be non-zero, the builtins are undefined for 0.
	KOR_FORCEINLINE static uint32 CountLeadingZeros(uint32 v) noexcept { return (uint32)__builtin_clz(v); }
	KOR_FORCEINLINE static uint32 CountLeadingZeros(uint64 v) noexcept { return (uint32)__builtin_clzll(v); }

	KOR_FORCEINLINE static uint32 CountTrailingZeros(uint32 v) noexcept { return (uint32)__builtin_ctz(v); }
	KOR_FORCEINLINE static uint32 CountTrailingZeros(uint64 v) noexcept { return (uint32)__builtin_ctzll(v); }
};

KOR_NAMESPACE_END