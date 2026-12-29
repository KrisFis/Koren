// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

// Build mode
// -------------------------------------------------------------------------
// Defines the active build mode. Exactly one must be set to 1.
// Set via compiler flags: -DKOR_BUILD_DEBUG=1 or -DKOR_BUILD_RELEASE=1
//
// Supported: Debug, Release
// Example: KOR_BUILD_RELEASE
// -------------------------------------------------------------------------

#ifndef KOR_BUILD_RELEASE
	#define KOR_BUILD_RELEASE 0
#endif

#ifndef KOR_BUILD_DEBUG
	#define KOR_BUILD_DEBUG 0
#endif

#if KOR_BUILD_RELEASE == KOR_BUILD_DEBUG
	#error "Koren requires exactly one build mode. Set either KOR_BUILD_DEBUG=1 or KOR_BUILD_RELEASE=1 and leave the other undefined or set to 0."
#endif

// Compiler
// -------------------------------------------------------------------------
// Detected automatically from predefined compiler macros.
//
// Supported: MSVC, CLANG, GCC
// Example: KOR_COMPILER_CLANG
// -------------------------------------------------------------------------

#ifdef _MSC_VER
	#define KOR_COMPILER_MSVC 1
#elif defined(__clang__)
	#define KOR_COMPILER_CLANG 1
#elif defined(__GNUC__)
	#define KOR_COMPILER_GCC 1
#else
	#error "Koren could not identify the compiler. Use MSVC, Clang, or GCC and enable the compiler's predefined macros."
#endif

#ifndef KOR_COMPILER_MSVC
	#define KOR_COMPILER_MSVC 0
#endif

#ifndef KOR_COMPILER_CLANG
	#define KOR_COMPILER_CLANG 0
#endif

#ifndef KOR_COMPILER_GCC
	#define KOR_COMPILER_GCC 0
#endif

// Architecture
// -------------------------------------------------------------------------
// Detected automatically. Exactly one will be set to 1.
//
// Supported: 32, 64
// Example: KOR_ARCHITECTURE_64
// -------------------------------------------------------------------------

#if defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__)
	#define KOR_ARCHITECTURE_64 1
#elif defined(_WIN32) || defined(__i386__)
	#define KOR_ARCHITECTURE_32 1
#else
	#error "Koren could not identify the target architecture. Select a 32-bit or 64-bit Windows target, or target x86, x86-64, or AArch64."
#endif

#ifndef KOR_ARCHITECTURE_32
	#define KOR_ARCHITECTURE_32 0
#endif

#ifndef KOR_ARCHITECTURE_64
	#define KOR_ARCHITECTURE_64 0
#endif

// C++ language standard
// -------------------------------------------------------------------------

#ifdef _MSVC_LANG
	#define KOR_CPP_VERSION _MSVC_LANG
#else
	#define KOR_CPP_VERSION __cplusplus
#endif

#define KOR_CPP_11 (KOR_CPP_VERSION >= 201103L)
#define KOR_CPP_14 (KOR_CPP_VERSION >= 201402L)
#define KOR_CPP_17 (KOR_CPP_VERSION >= 201703L)
#define KOR_CPP_20 (KOR_CPP_VERSION >= 202002L)
#define KOR_CPP_23 (KOR_CPP_VERSION >= 202302L)

#if !KOR_CPP_20
	#error "Koren requires C++20 or later. Use -std=c++20 with GCC or Clang, or /std:c++20 /Zc:__cplusplus with MSVC."
#endif

// Target platform
// -------------------------------------------------------------------------
// Detected automatically
//
// Supported: Windows, Linux, Apple, Unix
// Example: KOR_PLATFORM_WINDOWS
// -------------------------------------------------------------------------

#if defined(_WIN32) || defined(_WIN64)
	#define KOR_PLATFORM_WINDOWS 1
#elif defined(__linux__)
	#define KOR_PLATFORM_LINUX 1
	#define KOR_PLATFORM_UNIX 1
#elif defined(__APPLE__)
	#define KOR_PLATFORM_APPLE 1
	#define KOR_PLATFORM_UNIX 1
#elif defined(__unix__) || defined(__unix)
	#define KOR_PLATFORM_UNIX 1
#else
	#error "Koren could not identify the target platform. Configure the compiler to target Windows, Linux, an Apple platform, or another Unix system."
#endif

#ifndef KOR_PLATFORM_WINDOWS
	#define KOR_PLATFORM_WINDOWS 0
#endif

#ifndef KOR_PLATFORM_LINUX
	#define KOR_PLATFORM_LINUX 0
#endif

#ifndef KOR_PLATFORM_APPLE
	#define KOR_PLATFORM_APPLE 0
#endif

#ifndef KOR_PLATFORM_UNIX
	#define KOR_PLATFORM_UNIX 0
#endif

// Configuration options
// -------------------------------------------------------------------------
// Define an option as 0 or 1 before including this header to override
// its default. Use consistent settings across translation units.
// -------------------------------------------------------------------------

// Use wide characters for tchar. Enabled by default on Windows only.
#ifndef KOR_USE_UNICODE
	#define KOR_USE_UNICODE KOR_PLATFORM_WINDOWS
#endif

// Check runtime assertions. Enabled by default in debug builds only.
#ifndef KOR_USE_ASSERT
	#define KOR_USE_ASSERT KOR_BUILD_DEBUG
#endif

// Include compile-time tests that use static_assert. Enabled by default.
#ifndef KOR_ALLOW_STATIC_TESTS
	#define KOR_ALLOW_STATIC_TESTS 1
#endif

// Apply the platform's default warning suppressions. Enabled by default.
#ifndef KOR_DEFAULT_WARNING_SUPPRESS
	#define KOR_DEFAULT_WARNING_SUPPRESS 1
#endif

// Place library declarations in the Kor namespace. Enabled by default.
#ifndef KOR_USE_NAMESPACE
	#define KOR_USE_NAMESPACE 1
#endif

// Namespace helpers
// -------------------------------------------------------------------------
// Wrap declarations in KOR_NAMESPACE_BEGIN and KOR_NAMESPACE_END.
// Use KOR_NAMESPACE::Name to qualify a name. When KOR_USE_NAMESPACE is 0,
// the macros expand to nothing and the qualified name becomes ::Name.
// -------------------------------------------------------------------------

#if KOR_USE_NAMESPACE
#define KOR_NAMESPACE Kor
#define KOR_NAMESPACE_BEGIN namespace KOR_NAMESPACE {
#define KOR_NAMESPACE_END }
#else
#define KOR_NAMESPACE
#define KOR_NAMESPACE_BEGIN
#define KOR_NAMESPACE_END
#endif

// Preprocessor utilities
// -------------------------------------------------------------------------
// Use these helpers to expand arguments, form string literals, and
// generate identifiers during preprocessing.
// -------------------------------------------------------------------------

// Force an extra expansion pass for the legacy MSVC preprocessor.
#define KOR_PP_EXPAND(x) x

// Stringify the argument as written. The _EXPAND form expands it first.
#define KOR_PP_STRINGIFY(x) #x
#define KOR_PP_STRINGIFY_EXPAND(x) KOR_PP_STRINGIFY(x)

// Paste two tokens together. The _EXPAND form expands both arguments first.
#define KOR_PP_CONCAT(x, y) x##y
#define KOR_PP_CONCAT_EXPAND(x, y) KOR_PP_CONCAT(x,y)

// Both forms expand three arguments and paste them into a single token.
#define KOR_PP_CONCAT3(x, y, z) KOR_PP_CONCAT_EXPAND(KOR_PP_CONCAT_EXPAND(x, y), z)
#define KOR_PP_CONCAT3_EXPAND(x, y, z) KOR_PP_CONCAT3(x, y, z)

// Append a counter to the prefix. When only __LINE__ is available,
// use each prefix at most once per line to avoid duplicate names.
#ifdef __COUNTER__
	#define KOR_PP_UNIQUE_NAME(prefix) KOR_PP_CONCAT_EXPAND(prefix, __COUNTER__)
#else
	#define KOR_PP_UNIQUE_NAME(prefix) KOR_PP_CONCAT_EXPAND(prefix, __LINE__)
#endif

// Variadic argument counting
// -------------------------------------------------------------------------
// KOR_PP_ARG_NUM and KOR_PP_NARG use the same counting technique
// attributed to Jens Gustedt and Laurent Deniau. The selector has
// room for 1 to 64 arguments.
// -------------------------------------------------------------------------

#define KOR_PP_ARG_NUM(...) KOR_PP_NARG(__VA_ARGS__)
#define KOR_PP_NARG(...) KOR_PP_NARG_IMPL((__VA_ARGS__, KOR_PP_RSEQ_N_IMPL()))

// Pass the expanded list in parentheses so legacy MSVC separates the arguments.
#define KOR_PP_NARG_IMPL(args) KOR_PP_ARG_N_IMPL args

#define KOR_PP_ARG_N_IMPL( \
		_1, _2, _3, _4, _5, _6, _7, _8, _9,_10,	\
		_11,_12,_13,_14,_15,_16,_17,_18,_19,_20,\
		_21,_22,_23,_24,_25,_26,_27,_28,_29,_30,\
		_31,_32,_33,_34,_35,_36,_37,_38,_39,_40,\
		_41,_42,_43,_44,_45,_46,_47,_48,_49,_50,\
		_51,_52,_53,_54,_55,_56,_57,_58,_59,_60,\
		_61,_62,_63,_64,N,...) N

#define KOR_PP_RSEQ_N_IMPL() \
		64,63,62,61,60,					\
		59,58,57,56,55,54,53,52,51,50,	\
		49,48,47,46,45,44,43,42,41,40,	\
		39,38,37,36,35,34,33,32,31,30,	\
		29,28,27,26,25,24,23,22,21,20,	\
		19,18,17,16,15,14,13,12,11,10,	\
		9,8,7,6,5,4,3,2,1,0
