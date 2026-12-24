// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

namespace Detail
{
	template<typename CharT, typename FmtT>
	struct TTStringFormatTraits
	{
		static_assert(TIsCharacter<CharT>::Value, "CharT must be character type");

	private:
		using RawFmtT = typename TClean<FmtT>::Type;
		using PureFmt = typename TClean<typename TRemovePointer<typename TRemoveExtent<RawFmtT>::Type>::Type>::Type;

	public:
		enum
		{
			IsCString = (TIsPointer<RawFmtT>::Value && TIsSame<PureFmt, CharT>::Value),
			IsCArray = (TIsArray<RawFmtT>::Value && TIsSame<PureFmt, CharT>::Value),

			IsTString = TIsSame<RawFmtT, TString<CharT>>::Value,

			IsValid = IsCArray || IsCString || IsTString
		};
	};
}

template<typename CharT>
template<typename FmtT, typename ... VarTypes>
KOR_INLINE TString<CharT> TString<CharT>::Format(const FmtT& fmt, const VarTypes&... args) noexcept
{
	using StringTraits = Detail::TTStringFormatTraits<CharT, FmtT>;
	static_assert(sizeof...(VarTypes) > 0, "No arguments provided. Use construction from fmt directly instead");
	static_assert(StringTraits::IsValid, "Format variable is not valid");

	const CharType* format = nullptr;
	if constexpr (StringTraits::IsTString) { format = fmt.GetChars(); }
	else if constexpr (StringTraits::IsCArray || StringTraits::IsCString) { format = fmt; }

	// Pre-allocate 512 chars — covers the majority of format strings without reallocation
	constexpr int32 InlineBufferSize = 512;

	// Upper bound for guessing the size, only used when the platform doesn't report it
	constexpr int32 MaxGuessedBufferSize = 1 << 20;

	TString result;
	int32 bufferSize = InlineBufferSize;
	int32 written = 0;
	while (true)
	{
		result._data.SetNumUninitialized(bufferSize);

		written = StringOps::Format(result._data.GetData(), format, bufferSize, args...);
		if ((uint32)written < (uint32)bufferSize) [[ likely ]] break; // negative wraps above

		if (written >= bufferSize)
		{
			// Buffer was too small, required size is known
			bufferSize = written + 1;
		}
		else if (bufferSize < MaxGuessedBufferSize)
		{
			// Either an error or truncation, wide variants (and MSVC) report both as negative
			bufferSize *= 4;
		}
		else
		{
			return TString::GetEmpty();
		}
	}

	// Shrink to actual size
	result._data.SetNumUninitialized(written + 1);

	// MSVC wide does not null terminate on truncation, ensure null terminator explicitly
	result._data[written] = CharConstant::Null;
	return result;
}

template<typename CharT>
template<typename StringT, typename ... ArgTypes>
KOR_FORCEINLINE void TString<CharT>::AppendFormat(const StringT& fmt, const ArgTypes&... args) noexcept
{
	Append(TString::Format(fmt, args...));
}