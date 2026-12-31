// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/TypeTrait/Composite.h"
#include "Kor/TypeTrait/Macros/HasFieldCheck.h"
#include "Kor/TypeTrait/MemberFunction.h"
#include "Kor/TypeTrait/Relationship.h"

KOR_NAMESPACE_BEGIN

// See Allocator.h for model concept

namespace Detail::Allocator
{
	template<typename T>
	using TAllocateFunctionTraits = TMemberFunctionTraits<decltype(&T::Allocate), false>;

	template<typename T>
	using TAllocateSizeType = typename TAllocateFunctionTraits<T>::template ArgType<0>;

	template<typename T>
	using TAllocatePointerType = typename TAllocateFunctionTraits<T>::ReturnType;

	template<typename T>
	concept HasAllocateSignature_C = requires
	{
		requires TAllocateFunctionTraits<T>::Arity == 1 || TAllocateFunctionTraits<T>::Arity == 2;
		requires IsIntegral_V<TAllocateSizeType<T>>;
		requires IsPointer_V<TAllocatePointerType<T>>;
	};

	template<typename T>
	inline constexpr bool NeedsAlignment_V = TAllocateFunctionTraits<T>::Arity == 2;

	// TAllocatorOps passes either no alignment argument or a single uint32 alignment.
	template<typename T, typename... AlignmentArgsT>
	concept HasRequiredCalls_C = requires(T& allocator, TAllocatePointerType<T> ptr, TAllocateSizeType<T> num,
		AlignmentArgsT... alignment)
	{
		allocator.Allocate(num, alignment...);
		allocator.Deallocate(ptr, alignment...);
	};

	template<typename T, typename... AlignmentArgsT>
	concept CanReallocate_C = requires(T& allocator, TAllocatePointerType<T> ptr, TAllocateSizeType<T> num,
		AlignmentArgsT... alignment)
	{
		requires IsConvertible_V<decltype(allocator.Reallocate(ptr, num, alignment...)), TAllocatePointerType<T>>;
	};

	template<typename T, typename... AlignmentArgsT>
	concept CanCalculateGrow_C = requires(T& allocator, TAllocateSizeType<T> newNum, TAllocateSizeType<T> oldNum,
		AlignmentArgsT... alignment)
	{
		requires IsConvertible_V<decltype(allocator.CalculateGrow(newNum, oldNum, alignment...)), TAllocateSizeType<T>>;
	};

	template<typename T, typename... AlignmentArgsT>
	concept CanCalculateShrink_C = requires(T& allocator, TAllocateSizeType<T> newNum, TAllocateSizeType<T> oldNum,
		AlignmentArgsT... alignment)
	{
		requires IsConvertible_V<decltype(allocator.CalculateShrink(newNum, oldNum, alignment...)), TAllocateSizeType<T>>;
	};

	template<typename T>
	concept IsAllocator_C = HasAllocateSignature_C<T> &&
		(NeedsAlignment_V<T> ? HasRequiredCalls_C<T, uint32> : HasRequiredCalls_C<T>);

	template<IsAllocator_C T>
	inline constexpr bool SupportsReallocate_V = NeedsAlignment_V<T> ? CanReallocate_C<T, uint32> : CanReallocate_C<T>;

	template<IsAllocator_C T>
	inline constexpr bool SupportsGrowPolicy_V = NeedsAlignment_V<T> ? CanCalculateGrow_C<T, uint32> : CanCalculateGrow_C<T>;

	template<IsAllocator_C T>
	inline constexpr bool SupportsShrinkPolicy_V = NeedsAlignment_V<T> ? CanCalculateShrink_C<T, uint32> : CanCalculateShrink_C<T>;

	template<IsAllocator_C T>
	inline constexpr bool IsStateful_V = IsEmpty_V<T> || requires
	{
		requires TBoolValue<static_cast<bool>(T::IsStateful)>::Value;
	};

	KOR_DEFINE_GET_TYPE_TRAIT(TUntypedOf, Untyped)
	KOR_DEFINE_GET_TEMPLATE_TYPE_TRAIT(TTypedOf, Typed)

	template<typename FamilyT>
	concept IsAllocatorFamily_C = requires { typename FamilyT::SizeType; } &&
		!IsVoid_V<typename FamilyT::SizeType> &&
		(!IsVoid_V<typename TUntypedOf<FamilyT>::Type> || !IsVoid_V<typename TTypedOf<FamilyT, uint8>::Type>);

	template<typename FamilyT>
	struct TUntypedOfValidated
	{
		using Type = typename TUntypedOf<FamilyT>::Type;

	private:
		static constexpr bool Supported = !IsVoid_V<Type>;

		static_assert(Supported,
			"Allocator Family does not support untyped allocator (FamilyT::Untyped undefined)");

		static_assert(!Supported || IsAllocator_C<Type>,
			"Allocator must provide Allocate(size[, alignment]) and Deallocate(ptr[, alignment])");
	};

	template<typename FamilyT, typename ElementT>
	struct TTypedOfValidated
	{
		using Type = typename TTypedOf<FamilyT, ElementT>::Type;

	private:
		static constexpr bool Supported = !IsVoid_V<Type>;

		static_assert(Supported,
			"Allocator Family does not support typed allocator (FamilyT::Typed<T> undefined)");

		static_assert(!Supported || IsAllocator_C<Type>,
			"Allocator must provide Allocate(size[, alignment]) and Deallocate(ptr[, alignment])");
	};
}

KOR_NAMESPACE_END
