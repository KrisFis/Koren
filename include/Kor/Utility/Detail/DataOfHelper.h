// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Utility/Minimal.h"

#include "Kor/TypeTrait/Category.h"
#include "Kor/Utility/Forward.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	// Priority system
	// 1 - GetData
	// 2 - data

	template<typename T, typename = void>
	struct TDataOfViaData {};

	template<typename T>
	struct TDataOfViaData<T, typename TEnableIf<IsPointer_V<decltype(DeclVal<T&>().data())>>::Type>
	{
		KOR_FORCEINLINE static constexpr auto Get(T& range)
			-> decltype(range.data())
		{
			return range.data();
		}
	};

	template<typename T, typename = void>
	struct TDataOfViaGetData : TDataOfViaData<T> {};

	template<typename T>
	struct TDataOfViaGetData<T, typename TEnableIf<IsPointer_V<decltype(DeclVal<T&>().GetData())>>::Type>
	{
		KOR_FORCEINLINE static constexpr auto Get(T& range)
			-> decltype(range.GetData())
		{
			return range.GetData();
		}
	};

	template<typename T>
	struct TDataOfTrait : TDataOfViaGetData<T> {};
}

KOR_NAMESPACE_END
