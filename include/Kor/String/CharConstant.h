// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/String/Minimal.h"

#include "Kor/TypeTrait/Category.h"

KOR_NAMESPACE_BEGIN

// [ Char Constant ]
// Per-type character constants for all standard ASCII control, whitespace,
// linebreak, and operator characters.
// * All values are cast to CharType at compile time - safe for any character width
// * Bogus degrades to '?' for narrow types that cannot represent U+FFFD
template <typename CharType>
struct TCharConstant
{
	static_assert(TIsCharacter<CharType>::Value, "CharType must be a character");

	// Control
	// -------------------------------------------------------------------------

	// '\0' - string terminator in C-style strings
	static constexpr CharType Null				= (CharType)0x0;
	// '\b' - moves cursor one position back
	static constexpr CharType Backspace			= (CharType)0x8;
	// '\e' - begins escape sequences (e.g. ANSI terminal codes)
	static constexpr CharType Escape			= (CharType)0x1b;
	// DEL - opposite of Null, often used as "invalid" sentinel
	static constexpr CharType Delete			= (CharType)0x7f;

	// Sentinel
	// -------------------------------------------------------------------------

	// U+FFFD for wide types, '?' for narrow (ANSI cannot represent U+FFFD)
	static constexpr CharType Bogus = TIsSame<CharType, achar>::Value
		? (CharType)0x3F
		: (CharType)0xFFFD;

	// Linebreak
	// -------------------------------------------------------------------------

	// '\n' - Unix/Linux/macOS line ending
	static constexpr CharType LineFeed			= (CharType)0xa;
	// '\v' - legacy vertical tab, treated as whitespace by C standard
	static constexpr CharType VerticalTab		= (CharType)0xb;
	// '\f' - legacy page break, treated as whitespace by C standard
	static constexpr CharType FormFeed			= (CharType)0xc;
	// '\r' - part of Windows CRLF, alone on old Mac Classic
	static constexpr CharType CarriageReturn	= (CharType)0xd;

	// '\r\n' | '\n' - line terminator per platform
#if KOR_PLATFORM_WINDOWS
	static constexpr CharType LineTerminator[] = { CarriageReturn, LineFeed, Null };
#else
	static constexpr CharType LineTerminator[] = { LineFeed, Null };
#endif

	// Whitespace
	// -------------------------------------------------------------------------

	// ' ' - standard space
	static constexpr CharType Space				= (CharType)0x20;
	// '\t' - horizontal tab, commonly 4 or 8 spaces wide
	static constexpr CharType Tab				= (CharType)0x9;

	// Arithmetic & Punctuation
	// -------------------------------------------------------------------------

	// '+' - positive sign / addition operator
	static constexpr CharType Plus				= (CharType)0x2B;
	// '-' - negative sign / subtraction operator
	static constexpr CharType Minus				= (CharType)0x2D;
	// '*' - multiplication operator
	static constexpr CharType Asterisk			= (CharType)0x2A;
	// '/' - division operator / path separator
	static constexpr CharType Slash				= (CharType)0x2F;
	// '\' - escape character / path separator
	static constexpr CharType Backslash			= (CharType)0x5C;
	// '%' - modulo operator
	static constexpr CharType Percent			= (CharType)0x25;
	// '=' - assignment / equality operator
	static constexpr CharType Equal				= (CharType)0x3D;
	// '<' - less than operator
	static constexpr CharType Less				= (CharType)0x3C;
	// '>' - greater than operator
	static constexpr CharType Greater			= (CharType)0x3E;
	// '!' - logical not operator
	static constexpr CharType Exclamation		= (CharType)0x21;
	// '&' - bitwise and / reference operator
	static constexpr CharType Ampersand			= (CharType)0x26;
	// '|' - bitwise or operator
	static constexpr CharType Pipe				= (CharType)0x7C;
	// '^' - bitwise xor operator
	static constexpr CharType Caret				= (CharType)0x5E;
	// '~' - bitwise not operator
	static constexpr CharType Tilde				= (CharType)0x7E;
	// '.' - dot / decimal point / member access operator
	static constexpr CharType Dot				= (CharType)0x2E;
	// ',' - comma / separator
	static constexpr CharType Comma				= (CharType)0x2C;
	// ';' - semicolon / statement terminator
	static constexpr CharType Semicolon			= (CharType)0x3B;
	// ':' - colon / scope resolution
	static constexpr CharType Colon				= (CharType)0x3A;
	// '?' - question mark
	static constexpr CharType Question			= (CharType)0x3F;

	// Numbers
	// -------------------------------------------------------------------------

	// '0' - digit zero
	static constexpr CharType Zero				= (CharType)0x30;
	// '1' - digit one
	static constexpr CharType One				= (CharType)0x31;
	// '2' - digit two
	static constexpr CharType Two				= (CharType)0x32;
	// '3' - digit three
	static constexpr CharType Three				= (CharType)0x33;
	// '4' - digit four
	static constexpr CharType Four				= (CharType)0x34;
	// '5' - digit five
	static constexpr CharType Five				= (CharType)0x35;
	// '6' - digit six
	static constexpr CharType Six				= (CharType)0x36;
	// '7' - digit seven
	static constexpr CharType Seven				= (CharType)0x37;
	// '8' - digit eight
	static constexpr CharType Eight				= (CharType)0x38;
	// '9' - digit nine
	static constexpr CharType Nine				= (CharType)0x39;
};

// Convenience typedefs for tchar
using SCharConstant = TCharConstant<tchar>;

KOR_NAMESPACE_END
