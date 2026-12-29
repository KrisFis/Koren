// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Build.h"

// Compiler Primitives
// -------------------------------------------------------------------------
// Helpers for resolving compiler-specific headers and type names.
// KOR_COMPILER_NAME expands to the active platform identifier (e.g. Clang).
//
// Header resolution:
//   KOR_COMPILER_HEADER(name)            - relative to current include root
//   KOR_COMPILER_HEADER_FROM(root, name) - relative to explicit root
// -------------------------------------------------------------------------

#if KOR_COMPILER_MSVC
	#define KOR_COMPILER_NAME MSVC
#elif KOR_COMPILER_CLANG
	#define KOR_COMPILER_NAME Clang
#elif KOR_COMPILER_GCC
	#define KOR_COMPILER_NAME GCC
#else
	#error "Unsupported compiler"
#endif

#define KOR_COMPILER_HEADER(name) KOR_PP_STRINGIFY_EXPAND(KOR_COMPILER_NAME/KOR_PP_CONCAT_EXPAND(KOR_COMPILER_NAME, name.h))
#define KOR_COMPILER_HEADER_FROM(root, name) KOR_PP_STRINGIFY_EXPAND(root/KOR_COMPILER_NAME/KOR_PP_CONCAT_EXPAND(KOR_COMPILER_NAME, name.h))

// Has checks
// -------------------------------------------------------------------------

#ifdef __has_builtin
	#define KOR_HAS_BUILTIN(name) __has_builtin(name)
#else
	#define KOR_HAS_BUILTIN(name) 0
#endif

#ifdef __has_cpp_attribute
	#define KOR_HAS_CPP_ATTRIBUTE(name) __has_cpp_attribute(name)
#else
	#define KOR_HAS_CPP_ATTRIBUTE(name) 0
#endif

#ifdef __has_include
	#define KOR_HAS_INCLUDE(file) __has_include(file)
#else
	#define KOR_HAS_INCLUDE(file) 0
#endif

// Main compiler include
// -------------------------------------------------------------------------

#include KOR_COMPILER_HEADER_FROM(Kor/Core, Compiler)

// Other macros
// -------------------------------------------------------------------------

#if KOR_BUILD_DEBUG
	#define KOR_FORCEINLINE_DEBUG inline
#else
	#define KOR_FORCEINLINE_DEBUG KOR_FORCEINLINE
#endif

// Conditionally noexcept if expr is noexcept.
#define KOR_NOEXCEPT_EXPR(...) noexcept(noexcept(__VA_ARGS__))
#define KOR_NOEXCEPT_EXPR_RET(...) noexcept(noexcept(__VA_ARGS__)) -> decltype(__VA_ARGS__)
#define KOR_NOEXCEPT_EXPR_RET_BODY(...) noexcept(noexcept(__VA_ARGS__)) -> decltype(__VA_ARGS__) { return __VA_ARGS__; }