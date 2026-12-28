// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Container/Minimal.h"

#include "Kor/Container/ContainerTraits.h"
#include "Kor/Utility/Invoke.h"

KOR_NAMESPACE_BEGIN

namespace Algo
{
	// Returns the index of the first element matching `pred`, or KOR_INDEX_NONE.
	// Predicate: bool(const ElementType&)
	template<typename ContainerT, typename PredT>
	auto FindIndexBy(const ContainerT& container, PredT&& pred)
	{
		using ContainerCleanT = TClean<ContainerT>::Type;
		static_assert(TIsContainer<ContainerCleanT>::Value, "ContainerT must be container type");

		using Traits = TContainerTraits<ContainerT>;
		using SizeType = typename Traits::SizeType;
		using ElementType = typename Traits::ElementType;
		static_assert(TIsInvocable<PredT, const ElementType&>::Value, "PredT format must be bool(const ElementT&)");

		if constexpr (Traits::InlineMemory)
		{
			for (const auto& el : container)
			{
				if (Invoke(pred, el))
				{
					return KOR_PTR_TYPED_DIFF(SizeType, &el, &*container.begin());
				}
			}
		}
		else
		{
			SizeType index = 0;
			for (const auto& el : container)
			{
				if (Invoke(pred, el)) { return index; }
				++index;
			}
		}

		return (SizeType)KOR_INDEX_NONE;
	}

	// Returns a pointer to the first element matching `pred`, or nullptr.
	// Predicate: bool(const ElementType&)
	template<typename ContainerT, typename PredT>
	auto FindBy(ContainerT& container, PredT&& pred)
	{
		using ContainerCleanT = TClean<ContainerT>::Type;
		static_assert(TIsContainer<ContainerCleanT>::Value, "ContainerT must be container type");

		using Traits = TContainerTraits<ContainerCleanT>;
		using ElementType = typename Traits::ElementType;
		using RetType = decltype(&*container.begin());
		static_assert(TIsInvocable<PredT, const ElementType&>::Value, "PredT format must be bool(const ElementT&)");

		for (auto& el : container)
		{
			if (Invoke(pred, el)) { return &el; }
		}

		return RetType{nullptr};
	}

	// Returns whether container contains element by predicate
	// Predicate: bool(const ElementType&)
	template<typename ContainerT, typename PredT>
	KOR_FORCEINLINE bool ContainsBy(const ContainerT& container, PredT&& pred)
	{
		return FindIndexBy(container, Forward<PredT>(pred)) != KOR_INDEX_NONE;
	}
}

KOR_NAMESPACE_END