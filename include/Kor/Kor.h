// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

// Main PCH
// * Should include all features and functionality of Kor
// -------------------------------------------------------------------------

// Look at "Build.h" to see defines that affect features provided

#include "Kor/KorMinimal.h"

// Archive
// -------------------------------------------------------------------------

#include "Kor/Archive/Archive.h"
#include "Kor/Archive/ArrayArchive.h"
#include "Kor/Archive/FileArchive.h"
#include "Kor/Archive/StdoutArchive.h"

// Container
// -------------------------------------------------------------------------

#include "Kor/Container/Algo.h"
#include "Kor/Container/Array.h"
#include "Kor/Container/ArrayView.h"
#include "Kor/Container/BitArray.h"
#include "Kor/Container/BitView.h"
#include "Kor/Container/ContainerTraits.h"
#include "Kor/Container/Deque.h"
#include "Kor/Container/Queue.h"

// IO
// -------------------------------------------------------------------------

#include "Kor/IO/IOOps.h"

// Math
// -------------------------------------------------------------------------

#include "Kor/Math/MathOps.h"

// Memory
// -------------------------------------------------------------------------

#include "Kor/Memory/Algo.h"
#include "Kor/Memory/Allocator.h"
#include "Kor/Memory/AllocatorOps.h"
#include "Kor/Memory/AllocatorTraits.h"
#include "Kor/Memory/BitIterator.h"
#include "Kor/Memory/BitReference.h"
#include "Kor/Memory/Bytes.h"
#include "Kor/Memory/FixedAllocator.h"
#include "Kor/Memory/IteratorTraits.h"
#include "Kor/Memory/MemoryOps.h"
#include "Kor/Memory/QueueAllocator.h"
#include "Kor/Memory/SharedClass.h"
#include "Kor/Memory/SharedPtr.h"
#include "Kor/Memory/WeakPtr.h"

// String
// -------------------------------------------------------------------------

#include "Kor/String/CharConstant.h"
#include "Kor/String/CharOps.h"
#include "Kor/String/String.h"
#include "Kor/String/StringOps.h"
#include "Kor/String/StringView.h"

// TypeTrait
// -------------------------------------------------------------------------

#include "Kor/TypeTrait/CallTraits.h"
#include "Kor/TypeTrait/Category.h"
#include "Kor/TypeTrait/Composite.h"
#include "Kor/TypeTrait/Construct.h"
#include "Kor/TypeTrait/Decay.h"
#include "Kor/TypeTrait/Integer.h"
#include "Kor/TypeTrait/MemberFunction.h"
#include "Kor/TypeTrait/MemberPointer.h"
#include "Kor/TypeTrait/Pack.h"
#include "Kor/TypeTrait/Property.h"
#include "Kor/TypeTrait/Qualifier.h"
#include "Kor/TypeTrait/Relationship.h"
#include "Kor/TypeTrait/String.h"
#include "Kor/TypeTrait/Macros/HasFieldCheck.h"
#include "Kor/TypeTrait/Macros/VariadicIterator.h"

// Utility
// -------------------------------------------------------------------------

#include "Kor/Utility/Assert.h"
#include "Kor/Utility/Forward.h"
#include "Kor/Utility/Functional.h"
#include "Kor/Utility/Invoke.h"
#include "Kor/Utility/IsValid.h"
#include "Kor/Utility/NumOf.h"
#include "Kor/Utility/Optional.h"
#include "Kor/Utility/SizeAlignOf.h"
#include "Kor/Utility/Swap.h"
