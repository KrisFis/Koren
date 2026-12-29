// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Core/Minimal.h"

KOR_NAMESPACE_BEGIN

enum class ESearchDir : uint8;
enum class ESearchCase : uint8;
enum class EFloatFormat : uint8;

template<typename CharType> struct TCharConstant;
template<typename T> struct TCharOps;
template<typename T> struct TStringOps;

template<typename CharT> class TString;
template<typename CharT> class TStringView;

KOR_NAMESPACE_END
