// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Minimal.h"
#include "Kor/Memory/Minimal.h"

// Required std include
#include <initializer_list>

KOR_NAMESPACE_BEGIN

template<typename ElementT, typename SizeT = int32> class TArrayView;
template<typename ElementT, typename AllocatorFamilyT = SAllocator> class TArray;
template<typename WordT = uint32, typename SizeT = int32> class TBitView;
template<typename WordT = uint32, typename AllocatorFamilyT = SAllocator> class TBitArray;
template<typename ElementT, typename AllocatorFamilyT = SAllocator> class TDeque;
template<typename ElementT, typename AllocatorT = TQueueAllocator<ElementT>> class TQueue;

KOR_NAMESPACE_END
