// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Container/Detail/ContainerTraitsDetail.h"
#include "Kor/TypeTrait/Property.h"

KOR_NAMESPACE_BEGIN

// [Container Traits Base]
// * Shared defaults for container trait specializations.
// * Specializations of TContainerTraits should inherit from this and override as needed.

template<typename T>
struct TContainerTraitsBase
{
	using ElementType = void;
	using AllocatorType = void;
	using SizeType = void;

	enum
	{
		InlineMemory = false,
	};
};

// [Container Traits]
// * Defines meta about a container type.
// * Is intentionally left as forward declare
//
// Example Declaration:
//
// template<>
// struct TContainerTraits<MyContainer> : TContainerTraitsBase<MyContainer>
// {
//    using AllocatorType = typename MyContainer::AllocatorType;
//    enum { InlineMemory = true }
// }
template<typename T>
struct TContainerTraits;

// [Is Container]
// * Checks whether specific type is a container (defines TContainerTraits)
template<typename T>
inline constexpr bool IsContainer_V = IsComplete_V<TContainerTraits<T>>;

template<typename T>
struct TIsContainer : TBoolValue<IsContainer_V<T>> {};

KOR_NAMESPACE_END
