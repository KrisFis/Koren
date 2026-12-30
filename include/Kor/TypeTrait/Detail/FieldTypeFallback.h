// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	template<typename FallbackT = void>
	struct TFieldTypeFallback
	{
		using Type = FallbackT;
		static constexpr bool Found = false;
	};
}

KOR_NAMESPACE_END
