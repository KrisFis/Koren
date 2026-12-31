// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Minimal.h"

// Required std include
#include <initializer_list>

KOR_NAMESPACE_BEGIN

template<typename T>
using TInitializerList = std::initializer_list<T>;

template<typename T>
KOR_NODISCARD KOR_FORCEINLINE constexpr const T* DataOf(const TInitializerList<T>& list) noexcept
{
	return list.begin();
}

KOR_NAMESPACE_END
