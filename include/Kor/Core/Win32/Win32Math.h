// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Minimal.h"

#include <intrin.h>

KOR_NAMESPACE_BEGIN

struct SWin32MathOps
{
	// [Bit scans]
	// - Count zeros from the named end.
	// - IMPORTANT: v must be non-zero, the index is undefined for 0.
	// NOTE: _BitScanReverse returns a bit index, not a zero count.
	KOR_FORCEINLINE static uint32 CountLeadingZeros(uint32 v) noexcept
	{
		unsigned long idx;
		_BitScanReverse(&idx, v);
		return 31u - (uint32)idx;
	}

	static uint32 CountLeadingZeros(uint64 v) noexcept
	{
#if KOR_ARCHITECTURE_64
		unsigned long idx;
		_BitScanReverse64(&idx, v);
		return 63u - (uint32)idx;
#else
		const uint32 high = (uint32)(v >> 32);
		return high ? CountLeadingZeros(high) : 32u + CountLeadingZeros((uint32)v);
#endif
	}

	KOR_FORCEINLINE static uint32 CountTrailingZeros(uint32 v) noexcept
	{
		unsigned long idx;
		_BitScanForward(&idx, v);
		return (uint32)idx;
	}

	static uint32 CountTrailingZeros(uint64 v) noexcept
	{
#if KOR_ARCHITECTURE_64
		unsigned long idx;
		_BitScanForward64(&idx, v);
		return (uint32)idx;
#else
		const uint32 low = (uint32)v;
		return low ? CountTrailingZeros(low) : 32u + CountTrailingZeros((uint32)(v >> 32));
#endif
	}
};

KOR_NAMESPACE_END