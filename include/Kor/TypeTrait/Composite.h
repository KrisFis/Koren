// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"
#include "Kor/TypeTrait/Category.h"
#include "Kor/TypeTrait/MemberPointer.h"

KOR_NAMESPACE_BEGIN

// [Is Integral]
// * Checks whether specific type is integral

template<typename T> struct TIsIntegral
	: TBoolValue<
		IsInteger_V<T> ||
		IsCharacter_V<T>
	>
{};

// [Is Arithmetic]
// * Checks whether specific type is arithmetic

template<typename T> struct TIsArithmetic
	: TBoolValue<
		TIsIntegral<T>::Value ||
		IsFloating_V<T> ||
		IsBool_V<T>
	>
{};

// [Is Fundamental]
// * Checks whether specific type is a fundamental type
// * Fundamental type is any type that is fundamental to cpp (not user-defined)

template<typename T> struct TIsFundamental
	: TBoolValue<
		IsVoid_V<T> ||
		IsNullptr_V<T> ||
		TIsArithmetic<T>::Value
	>
{};

// [Is Compound]
// * Checks whether specific type is a compound type
// * Compound type is any type that is NOT fundamental to cpp

template<typename T> struct TIsCompound
	: TBoolValue<!TIsFundamental<T>::Value>
{};

// [Is Scalar]
// * Checks whether specific type is scalar type
// * Scalar type is any type whose value can used as single indivisible value without containing subobjects

template<typename T> struct TIsScalar
	: TBoolValue<
		TIsArithmetic<T>::Value ||
		IsEnum_V<T> ||
		IsPointer_V<T> ||
		IsMemberPointer_V<T> ||
		IsNullptr_V<T>
	>
{};

KOR_NAMESPACE_END
