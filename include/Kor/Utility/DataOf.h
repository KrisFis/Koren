// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Utility/Minimal.h"

#include "Kor/Utility/Detail/DataOfHelper.h"

KOR_NAMESPACE_BEGIN

// Returns the data pointer from `range`.
// Prefers pointer-returning `GetData()` and falls back to pointer-returning `data()`.
template<typename RangeT>
KOR_NODISCARD KOR_FORCEINLINE constexpr auto DataOf(RangeT& range) noexcept
	-> decltype(Detail::TDataOfTrait<RangeT>::Get(range))
{
	return Detail::TDataOfTrait<RangeT>::Get(range);
}

// A const temporary can otherwise bind to RangeT& with a const-qualified RangeT.
template<typename RangeT>
auto DataOf(const RangeT&& range) noexcept -> decltype(Detail::TDataOfTrait<const RangeT>::Get(range)) = delete;

template<typename T, usize N>
KOR_NODISCARD KOR_FORCEINLINE constexpr T* DataOf(T(&range)[N]) noexcept
{
	return range;
}

KOR_NAMESPACE_END
