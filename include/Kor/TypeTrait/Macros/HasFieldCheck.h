// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/TypeTrait/Minimal.h"

#include "Kor/TypeTrait/Detail/FieldTypeFallback.h"
#include "Kor/Utility/Forward.h"

// HAS CHECK TRAITS (GLOBAL METHOD / MEMBER METHOD / MEMBER ADDRESS)
// -------------------------------------------------------------------------
// * Each HAS macro generates a trait struct deriving from STrueValue or SFalseValue ("Value")
// * "Value" is true if the tested expression is well-formed for T, false otherwise
// * Detection uses the TVoid SFINAE idiom: the specialization only matches
//   when the tested expression compiles, falling back to the primary (false) template otherwise
// * T is tested as given: cv/ref qualifiers are NOT stripped (wrap with TClean<T>::Type at
//   the call site if needed)
// * @param1 -> Name of the generated trait
// * @param2 -> Expression or member name to test (see per-macro notes below)

// KOR_DEFINE_HAS_GLOBAL_METHOD_TRAIT(TraitName, MethodName)
// KOR_DEFINE_HAS_GLOBAL_METHOD_ARGS_TRAIT(TraitName, MethodName, ...)
// -------------------------------------------------------------------------
// Tests whether a free/global function call MethodName(args...) is well-formed
// Generates: template<typename T, typename ArgsT = <default args>> struct TraitName
//
// - Default args come from the macro: none, or the listed types ("T" is the trait's own parameter)
// - Override at the use site with TArgs<...> to test a different overload
// - Args are forwarded via DeclVal<Arg>(): T& = lvalue, T = rvalue, const T& = const lvalue
// - Qualified names (Kor::Begin) disable ADL; unqualified names find class-type overloads via ADL
//
// Example: KOR_DEFINE_HAS_GLOBAL_METHOD_ARGS_TRAIT(THasGlobalSwap, Swap, T&, T&);
//          THasGlobalSwap<SMyType>::Value                    // Swap(SMyType&, SMyType&)
//          THasGlobalSwap<SMyType, TArgs<SMyType&, SOther&>>::Value
//
//          KOR_DEFINE_HAS_GLOBAL_METHOD_TRAIT(THasGlobalInit, Init);
//          THasGlobalInit<void>::Value                       // Init(), T is just a tag

#define KOR_DEFINE_HAS_GLOBAL_METHOD_TRAIT(TraitName, MethodName)												\
	template<typename T, typename ArgsT = TArgs<>, typename = void> struct TraitName : SFalseValue {};			\
	template<typename T, typename... ArgsT> struct TraitName<T, TArgs<ArgsT...>,								\
		TVoid<decltype(MethodName(DeclVal<ArgsT>()...))>> : STrueValue {};

#define KOR_DEFINE_HAS_GLOBAL_METHOD_ARGS_TRAIT(TraitName, MethodName, ...)											\
	template<typename T, typename ArgsT = TArgs<__VA_ARGS__>, typename = void> struct TraitName : SFalseValue {};	\
	template<typename T, typename... ArgsT> struct TraitName<T, TArgs<ArgsT...>,									\
		TVoid<decltype(MethodName(DeclVal<ArgsT>()...))>> : STrueValue {};

// KOR_DEFINE_HAS_METHOD_TRAIT(TraitName, MethodName)
// KOR_DEFINE_HAS_METHOD_ARGS_TRAIT(TraitName, MethodName, ...)
// -------------------------------------------------------------------------
// Tests whether T has a member method callable as obj.MethodName(args...)
// Generates: template<typename T, typename ArgsT = <default args>> struct TraitName
//
// - Default args come from the macro: none, or the listed types ("T" is the trait's own parameter)
// - Override at the use site with TArgs<...> to test a different overload
// - Args are forwarded via DeclVal<Arg>(): T& = lvalue, T = rvalue, const T& = const lvalue
// - The object is tested as an lvalue (DeclVal<T&>): &-qualified overloads match, &&-qualified do not
// - Pass "const T" to test const-callability
//
// Example: KOR_DEFINE_HAS_METHOD_TRAIT(THasIsSharedInitialized, IsSharedInitialized);
//          THasIsSharedInitialized<SMyType>::Value           // obj.IsSharedInitialized()
//
//          KOR_DEFINE_HAS_METHOD_ARGS_TRAIT(THasSwap, Swap, T&);
//          THasSwap<SMyType>::Value                          // obj.Swap(SMyType&)
//          THasSwap<SMyType, TArgs<SOther&>>::Value          // obj.Swap(SOther&)

#define KOR_DEFINE_HAS_METHOD_TRAIT(TraitName, MethodName)													\
	template<typename T, typename ArgsT = TArgs<>, typename = void> struct TraitName : SFalseValue {};		\
	template<typename T, typename... ArgsT> struct TraitName<T, TArgs<ArgsT...>,							\
		TVoid<decltype(DeclVal<T&>().MethodName(DeclVal<ArgsT>()...))>> : STrueValue {};

#define KOR_DEFINE_HAS_METHOD_ARGS_TRAIT(TraitName, MethodName, ...)												\
	template<typename T, typename ArgsT = TArgs<__VA_ARGS__>, typename = void> struct TraitName : SFalseValue {};	\
	template<typename T, typename... ArgsT> struct TraitName<T, TArgs<ArgsT...>,									\
		TVoid<decltype(DeclVal<T&>().MethodName(DeclVal<ArgsT>()...))>> : STrueValue {};

// KOR_DEFINE_HAS_MEMBER_TRAIT(TraitName, MemberName)
// -------------------------------------------------------------------------
// Tests whether &T::MemberName is well-formed (data member, static member or method)

// NOTE:
// Fails for overloaded methods (ambiguous address), bit-fields and members that are not accessible.
// Use KOR_DEFINE_HAS_METHOD_TRAIT for overloaded methods.
//
// Example: KOR_DEFINE_HAS_MEMBER_TRAIT(THasCount, Count)
//          THasCount<SMyType>::Value

#define KOR_DEFINE_HAS_MEMBER_TRAIT(TraitName, MemberName)															\
	template<typename T, typename = void> struct TraitName : SFalseValue {};										\
	template<typename T> struct TraitName<T, TVoid<decltype(&T::MemberName)>> : STrueValue {};

// KOR_DEFINE_GET_TYPE_TRAIT(TraitName, TypeName[, FallbackType])
// -------------------------------------------------------------------------
// Exposes T::TypeName as Type if accessible, or FallbackType (defaults to void).
// Found is true when the nested type is available, even if it equals the fallback.
//
// Example: KOR_DEFINE_GET_TYPE_TRAIT(TSizeTypeOrVoid, SizeType)
//          TSizeTypeOrVoid<SMyType>::Type
//          TSizeTypeOrVoid<SMyType>::Found

#define KOR_DEFINE_GET_TYPE_TRAIT(TraitName, TypeName, ...) \
	template<typename T> struct TraitName : KOR_NAMESPACE::Detail::TFieldTypeFallback<__VA_ARGS__> {}; \
	template<typename T> requires requires { typename T::TypeName; } \
	struct TraitName<T> \
	{ \
		using Type = typename T::TypeName; \
		static constexpr bool Found = true; \
	};

// KOR_DEFINE_GET_TEMPLATE_TYPE_TRAIT(TraitName, TemplateName[, FallbackType])
// -------------------------------------------------------------------------
// Exposes T::TemplateName<ArgsT...> as Type if well-formed, or FallbackType (defaults to void).
// Found is true when the supplied type arguments form a valid specialization.
//
// Example: KOR_DEFINE_GET_TEMPLATE_TYPE_TRAIT(TTypedOrVoid, Typed)
//          TTypedOrVoid<SMyType, int>::Type
//          TTypedOrVoid<SMyType, int>::Found

#define KOR_DEFINE_GET_TEMPLATE_TYPE_TRAIT(TraitName, TemplateName, ...) \
	template<typename T, typename... ArgsT> \
	struct TraitName : KOR_NAMESPACE::Detail::TFieldTypeFallback<__VA_ARGS__> {}; \
	template<typename T, typename... ArgsT> requires requires { typename T::template TemplateName<ArgsT...>; } \
	struct TraitName<T, ArgsT...> \
	{ \
		using Type = typename T::template TemplateName<ArgsT...>; \
		static constexpr bool Found = true; \
	};
