// Copyright (c) 2025 Alternity Arts. All rights reserved.

#pragma once

#include "Kor/Utility/Minimal.h"

#include "Kor/TypeTrait/Qualifier.h"

KOR_NAMESPACE_BEGIN

// [AddressOf]
// * Returns the object's address even when operator& is overloaded.

template<typename T>
KOR_FORCEINLINE constexpr T* AddressOf(T& obj) noexcept
{
	return __builtin_addressof(obj);
}

// [Move]
// * Indicates that a specific object should be "moved"

template<typename T>
KOR_FORCEINLINE constexpr typename TRemoveReference<T>::Type&& Move(T& obj) noexcept
{
	return static_cast<typename TRemoveReference<T>::Type&&>(obj);
}

template<typename T>
KOR_FORCEINLINE constexpr typename TRemoveReference<T>::Type&& Move(T&& obj) noexcept
{
	return static_cast<typename TRemoveReference<T>::Type&&>(obj);
}

// [MoveIfPossible]
// * Indicates that a specific object should be "moved"
// * Does NOT enforce move if it is not possible in the context
// * Useful when we are not sure whether type is x-value or not, but still want to support move schematics

template <typename T>
KOR_FORCEINLINE constexpr typename TRemoveReference<T>::Type&& MoveIfPossible(T&& obj) noexcept
{
	return (typename TRemoveReference<T>::Type&&)obj;
}

// [Forward]
// * "Forwards" object's "passed by" type

template<typename T>
KOR_FORCEINLINE constexpr T&& Forward(typename TRemoveReference<T>::Type& obj) noexcept
{
	return (T&&)obj;
}

template<typename T>
KOR_FORCEINLINE constexpr T&& Forward(typename TRemoveReference<T>::Type&& obj) noexcept
{
	return (T&&)obj;
}

// [Exchange]
// * Replaces an object's value and returns its previous value.

template<typename T, typename U = T>
KOR_FORCEINLINE constexpr T Exchange(T& obj, U&& value)
	noexcept(noexcept(T(Move(obj))) && noexcept(obj = Forward<U>(value)))
{
	T previous = Move(obj);
	obj = Forward<U>(value);
	return previous;
}

// [Decl Val]
// * Converts to a reference type, making it possible to use member functions in decltype expressions without the need to go through constructors.

template<typename T>
T&& DeclVal() noexcept;

KOR_NAMESPACE_END
