// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/KorMinimal.h"

#include "Kor/Memory/MemoryOps.h"

KOR_NAMESPACE_BEGIN

template<typename ElementT>
class TOptional
{
public:

	// Typedefs
	// -------------------------------------------------------------------------

	typedef ElementT ElementType;

	// Asserts
	// -------------------------------------------------------------------------

	static_assert(!IsSame_V<ElementType, void> && !IsReference_V<ElementType>, "Element type is not valid");

	// Constructors
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE TOptional() noexcept = default;
	KOR_FORCEINLINE TOptional(const TOptional& other) noexcept { FillToEmpty(other); }
	KOR_FORCEINLINE TOptional(TOptional&& other) noexcept { FillToEmpty(Move(other)); }
	KOR_FORCEINLINE TOptional(const ElementType& InValue) noexcept { FillToEmpty(InValue); }
	KOR_FORCEINLINE TOptional(ElementType&& InValue) noexcept { FillToEmpty(Move(InValue)); }

	// Destructor
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE ~TOptional() noexcept { Reset(); }

	// Comparison operators
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE bool operator==(const TOptional& other) const noexcept { return ComparePrivate(*this, other); }
	KOR_FORCEINLINE bool operator!=(const TOptional& other) const noexcept { return !ComparePrivate(*this, other); }

	// Assign operators
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE TOptional& operator=(const TOptional& other) noexcept { Reset(); FillToEmpty(other); return *this; }
	KOR_FORCEINLINE TOptional& operator=(TOptional&& other) noexcept { Reset(); FillToEmpty(Move(other)); return *this; }

	KOR_FORCEINLINE TOptional& operator=(const ElementType& InValue) noexcept { Reset(); FillToEmpty(InValue); return *this; }
	KOR_FORCEINLINE TOptional& operator=(ElementType&& InValue) noexcept { Reset(); FillToEmpty(Move(InValue)); return *this; }

	// Dereference operators
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE const ElementType* operator->() const noexcept { return _data; }
	KOR_FORCEINLINE ElementType* operator->() noexcept { return _data; }

	// Checks
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE bool IsValid() const noexcept { return !!_data; }
	KOR_FORCEINLINE bool IsSet() const noexcept { return IsValid(); }

	// Getters
	// -------------------------------------------------------------------------

	// Gets copy
	KOR_FORCEINLINE ElementType Get(const ElementType& defaultValue) const KOR_NOEXCEPT_EXPR(ElementType(defaultValue)) { return IsSet() ? *_data : defaultValue; }
	KOR_FORCEINLINE ElementType Get() const KOR_NOEXCEPT_EXPR(GetDefaultedImpl()) { return GetDefaultedImpl(); }

	// Gets reference, but can crash
	KOR_FORCEINLINE const ElementType& GetRef() const noexcept { return *_data; }
	KOR_FORCEINLINE ElementType& GetRef() noexcept { return *_data; }

	// Manipulation
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE void Set(const ElementType& InValue) noexcept { Reset(); FillToEmpty(InValue); }
	KOR_FORCEINLINE void Set(ElementType&& InValue) noexcept { Reset(); FillToEmpty(Move(InValue)); }

	void Reset() noexcept
	{
		if(_data)
		{
			SMemoryOps::Destruct(_data);
			SMemoryOps::Free(_data);
			_data = nullptr;
		}
	}

private:

	void FillToEmpty(const ElementType& InValue) noexcept
	{
		_data = SMemoryOps::Malloc<ElementType>();
		SMemoryOps::CopyConstruct(_data, &InValue);
	}

	void FillToEmpty(ElementType&& InValue) noexcept
	{
		_data = SMemoryOps::Malloc<ElementType>();
		SMemoryOps::MoveConstruct(_data, &InValue);
	}

	KOR_FORCEINLINE void FillToEmpty(const TOptional& other) noexcept
	{
		if(other.IsSet())
		{
			FillToEmpty(*other._data);
		}
	}

	KOR_FORCEINLINE void FillToEmpty(TOptional&& other) noexcept
	{
		if(other.IsSet())
		{
			_data = other._data;
			other._data = nullptr;
		}
	}

	ElementType GetDefaultedImpl() const KOR_NOEXCEPT_EXPR(IsSet() ? *_data : ElementType())
	{
		if constexpr(IsConstructible_V<ElementType>)
		{
			return IsSet() ? *_data : ElementType();
		}
		else
		{
			static_assert(sizeof(ElementType) < 0, "Unsuppported type for default construction");
			return DeclVal<ElementType>();
		}
	}

	static bool ComparePrivate(const TOptional& Lhs, const TOptional& Rhs) noexcept
	{
		if(Lhs.IsSet() == Rhs.IsSet())
		{
			return Lhs.IsSet() && SMemoryOps::IsEqual(Lhs._data, Rhs._data) == 0;
		}

		return false;
	}

	ElementType* _data = nullptr;
};

// Archive operator<< && operator>>
// -------------------------------------------------------------------------

template<typename T>
KOR_FORCEINLINE_DEBUG static SArchive& operator<<(SArchive& ar, const TOptional<T>& optional)
{
	if (optional.IsSet())
	{
		ar << optional.GetRef();
	}

	return ar;
}

template<typename T>
KOR_FORCEINLINE_DEBUG static SArchive& operator>>(SArchive& ar, TOptional<T>& optional)
{
	if (optional.IsSet())
	{
		ar >> optional.GetRef();
	}

	return ar;
}

KOR_NAMESPACE_END