// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Minimal.h"

// Required std include
#include <new>

KOR_NAMESPACE_BEGIN

// Memory constants
// -------------------------------------------------------------------------

#define KOR_BUFFER_SIZE_SMALL (1024)
#define KOR_BUFFER_SIZE_LARGE (4096)

#define KOR_CHAR_BUFFER_SIZE_Int32 (10+1+1) // 2147483648 + sign + null
#define KOR_CHAR_BUFFER_SIZE_UInt32 (10+1) // 4294967295 + null

#define KOR_CHAR_BUFFER_SIZE_Int64 (19+1+1) // 9223372036854775808 + sign + null
#define KOR_CHAR_BUFFER_SIZE_UInt64 (20+1) // 18446744073709551615 + null

#define KOR_CHAR_BUFFER_SIZE_Double (309+40) // _CVTBUFSIZE

// Namespace containing tags for explicit initialization control.
// Types opt in by adding constructor overloads for the relevant tag types.
namespace Init
{
	// Request default-initialization (default construction performed)
	struct SDefault {};
	inline constexpr SDefault Default {};

	// Request zero-initialization (all bytes set to zero)
	struct SZero {};
	inline constexpr SZero Zero {};

	// Request uninitialized 'initialization' (no initialization performed)
	struct SNoInit {};
	inline constexpr SNoInit NoInit {};

	// Request consteval 'initialization' (initialization for compile-time only)
	struct SConstEval {};
	inline constexpr SConstEval ConstEval {};
}

struct SMemoryConstant;
struct SMemoryOps;

struct CAllocator;
template<typename AllocatorT> struct TAllocatorOps;
template<uint32 NumLimit> struct TFixedAllocator;

template<int32 Size, uint32 Alignment> struct TBytes;
template<typename T, uint32 Alignment> struct TTypedBytes;

template<typename AllocatorT, typename ElementT> class TTypedAllocator;
template<typename ElementT> class TQueueAllocator;

template<typename WordT> class TBitReference;
template<typename WordT> class TConstBitReference;

template<typename WordT, typename SizeT = int32> class TBitIterator;

template<typename T> class TSharedClass;
template<typename T> class TSharedPtr;
template<typename T> class TWeakPtr;

KOR_NAMESPACE_END
