// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/Utility/Forward.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	template<typename To> void ConvertSink(To);

	template<typename From, typename To, typename = void>
	inline constexpr bool CanPassArgument_V = false;

	template<typename From, typename To>
	inline constexpr bool CanPassArgument_V<From, To, TVoid<decltype(ConvertSink<To>(DeclVal<From>()))>> = true;
}

KOR_NAMESPACE_END
