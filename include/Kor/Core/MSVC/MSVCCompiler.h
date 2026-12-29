// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Build.h"

// BUILD
// -------------------------------------------------------------------------

#define KOR_DO_PRAGMA(command) __pragma(command)

#define KOR_ASSEMBLY(code) __asm(code)

#define KOR_DEPRECATED __declspec(deprecated)
#define KOR_DEPRECATED_MSG(msg) __declspec(deprecated(msg))

#define KOR_NODISCARD [[nodiscard]]
#define KOR_NORETURN __declspec(noreturn)

#define KOR_FORCEINLINE __forceinline
#define KOR_FORCENOINLINE __declspec(noinline)

#define KOR_UNREACHABLE() __assume(false)

#define KOR_DEBUG_BREAK() __debugbreak()

#define KOR_DLL_EXPORT __declspec(dllexport)
#define KOR_DLL_IMPORT __declspec(dllimport)

#define KOR_VARARGS __cdecl
#define KOR_CDECL __cdecl
#define KOR_STDCALL __stdcall

#if KOR_HAS_CPP_ATTRIBUTE(msvc::no_unique_address)
	#define KOR_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#elif KOR_HAS_CPP_ATTRIBUTE(no_unique_address)
	#define KOR_NO_UNIQUE_ADDRESS [[no_unique_address]]
#else
	#define KOR_NO_UNIQUE_ADDRESS
#endif

// DIAGNOSTICS
// -------------------------------------------------------------------------

#define KOR_DIAG_WARNINGS_PUSH() KOR_DO_PRAGMA( warning( push ) )
#define KOR_DIAG_WARNINGS_POP() KOR_DO_PRAGMA( warning( pop ) )
#define KOR_DIAG_WARNINGS_SUPPRESS(value) KOR_DO_PRAGMA( warning( disable : value ) )

#define KOR_DIAG_WARNING_UNUSED_VALUE 4101
#define KOR_DIAG_WARNING_NULL_DEREFERENCE 6011
#define KOR_DIAG_WARNING_IMPLICIT_NARROWING 4244
#define KOR_DIAG_WARNING_SHIFT_OVERFLOW 4293
#define KOR_DIAG_WARNING_SHIFT_NEGATIVE_VALUE 4146

#if KOR_DEFAULT_WARNING_SUPPRESS
	KOR_DIAG_WARNINGS_SUPPRESS(KOR_DIAG_WARNING_IMPLICIT_NARROWING)
#endif

// Prediction
// -------------------------------------------------------------------------

#define KOR_LIKELY(x) (x)
#define KOR_UNLIKELY(x) (x)

// OPTIMIZATIONS
// -------------------------------------------------------------------------

#define KOR_OPTIMIZATIONS_DISABLE() KOR_DO_PRAGMA( optimize("", off) )
#define KOR_OPTIMIZATIONS_RESET() KOR_DO_PRAGMA( optimize("", on) )

// Utility
// -------------------------------------------------------------------------

// Consteval helper check. Pre-cpp23 consteval
// if (KOR_IS_CONSTANT_EVALUATED) { /* consteval only logic */ }
#define KOR_IS_CONSTANT_EVALUATED __builtin_is_constant_evaluated()