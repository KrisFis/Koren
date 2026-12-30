// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Archive/Minimal.h"

#include "Kor/Container/ContainerTraits.h"
#include "Kor/Math/MathOps.h"
#include "Kor/Memory/MemoryOps.h"
#include "Kor/String/CharOps.h"
#include "Kor/String/StringOps.h"

KOR_NAMESPACE_BEGIN
enum class EArchiveType : uint8
{
	Binary = 0,
	String
};

enum class EArchiveMode : uint8
{
	Read = 0,
	Write,
	ReadWrite
};

class CArchive
{
public:
	// Types
	// -------------------------------------------------------------------------

	typedef int64 SizeType;

	// Constructors
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE CArchive() = delete;
	KOR_FORCEINLINE CArchive(EArchiveType type, EArchiveMode mode)
		: _type(type)
		, _mode(mode)
	{}

	KOR_FORCEINLINE CArchive(const CArchive& other) = delete;
	KOR_FORCEINLINE CArchive(CArchive&& other) = delete;

	KOR_FORCEINLINE virtual ~CArchive() = default;

	// Type & Mode
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE EArchiveType GetType() const { return _type; }
	KOR_FORCEINLINE bool IsBinary() const { return _type == EArchiveType::Binary; }
	KOR_FORCEINLINE bool IsString() const { return _type == EArchiveType::String; }

	KOR_FORCEINLINE EArchiveMode GetMode() const { return _mode; }
	KOR_FORCEINLINE bool AllowsRead() const { return _mode == EArchiveMode::Read || _mode == EArchiveMode::ReadWrite; }
	KOR_FORCEINLINE bool AllowsWrite() const { return _mode == EArchiveMode::Write || _mode == EArchiveMode::ReadWrite; }

	// Essentials
	// -------------------------------------------------------------------------

	virtual bool IsValid() const = 0;
	virtual void Flush() = 0;

	// Position
	// -------------------------------------------------------------------------

	KOR_FORCEINLINE bool GetIsBegin() const { return GetBytesOffset() <= 0; }
	KOR_FORCEINLINE bool GetIsEnd() const { return GetBytesOffset() >= GetTotalBytes(); }

	// Gets number of bytes
	KOR_FORCEINLINE bool IsEmpty() const { return GetTotalBytes() <= 0; }

	template<typename T = uint8>
	KOR_FORCEINLINE_DEBUG SizeType GetTotal() const
	{
		if constexpr (sizeof(T) == sizeof(uint8))
		{
			return GetTotalBytes();
		}
		else
		{
			const SizeType bytes = GetTotalBytes();
			return bytes >= sizeof(T) ? bytes / sizeof(T) : 0;
		}
	}

	// Gets remaining offset in T size (aka. how many Ts till the end of the archive)
	template<typename T = uint8>
	KOR_FORCEINLINE_DEBUG SizeType GetRemainingOffset() const
	{
		if constexpr (sizeof(T) == sizeof(uint8))
		{
			return GetTotalBytes() - GetBytesOffset();
		}
		else
		{
			const SizeType offsetBytes = GetBytesOffset();
			const SizeType offsetElements = offsetBytes >= sizeof(T) ? offsetBytes / sizeof(T) : 0;

			return GetTotal<T>() - offsetElements;
		}
	}

	template<typename T = uint8>
	KOR_FORCEINLINE_DEBUG SizeType GetOffset() const
	{
		if constexpr (sizeof(T) == sizeof(uint8))
		{
			return GetBytesOffset();
		}
		else
		{
			const SizeType bytes = GetBytesOffset();
			return bytes >= sizeof(T) ? bytes / sizeof(T) : 0;
		}
	}

	// Sets offset for T size
	template<typename T = uint8>
	KOR_FORCEINLINE_DEBUG void SetOffset(SizeType num)
	{
		SetBytesOffset(num * sizeof(T));
	}

	// Gets end position
	virtual SizeType GetTotalBytes() const = 0;
	KOR_FORCEINLINE SizeType GCount() const { return GetTotalBytes(); }

	// Gets current position (tell)
	virtual SizeType GetBytesOffset() const = 0;
	KOR_FORCEINLINE SizeType Tell() const { return GetBytesOffset(); }

	// Moves to position (seek)
	virtual bool SetBytesOffset(SizeType offset) = 0;
	KOR_FORCEINLINE bool Seek(SizeType offset) { return SetBytesOffset(offset); }

	// Read / Write
	// -------------------------------------------------------------------------

	// Reads bytes and moves while doing so
	virtual SizeType ReadBytes(void* ptr, SizeType size) = 0;

	template<typename T>
	KOR_FORCEINLINE_DEBUG SizeType Read(T* ptr, SizeType num)
	{
		const SizeType bytesRead = ReadBytes(ptr, sizeof(T) * num);
		return bytesRead >= sizeof(T) ? bytesRead / sizeof(T) : 0;
	}

	// Writes bytes and moves while doing so
	virtual SizeType WriteBytes(const void* ptr, SizeType size) = 0;

	template<typename T>
	KOR_FORCEINLINE_DEBUG SizeType Write(const T* ptr, SizeType num)
	{
		const SizeType bytesWritten = WriteBytes(ptr, sizeof(T) * num);
		return bytesWritten >= sizeof(T) ? bytesWritten / sizeof(T) : 0;
	}

	// Packet
	// * Packet is a bunch of bytes basically
	// -------------------------------------------------------------------------

	// Func: (const void* packet, SizeType numOfBytes) -> bool
	template<SizeType MaxPacketSize, typename FuncType>
	bool ReadPacketsUntil(FuncType&& func)
	{
		uint8 packet[MaxPacketSize];
		while(true)
		{
			const SizeType readBytes = ReadBytes(&packet, MaxPacketSize);
			if (readBytes > 0)
			{
				if (func((const void*)&packet, readBytes)) break;
			}

			if (readBytes < MaxPacketSize)
			{
				break;
			}
		}

		return true;
	}

	// Func: (const void* packet, SizeType numOfBytes) -> bool
	template<SizeType MaxPacketSize, typename FuncType>
	KOR_FORCEINLINE_DEBUG bool ReadPacketsUntil(SizeType startOffset, FuncType&& func)
	{
		if (!SetBytesOffset(startOffset)) return false;
		return ReadPacketsUntil<MaxPacketSize>(Forward(func));
	}

	// Container
	// * Takes all data and copies to provided container
	// -------------------------------------------------------------------------

	template<typename ContainerT>
	bool CopyToContainer(ContainerT& outContainer)
	{
		static_assert(TIsContainer<ContainerT>::Value, "Invalid container type");

		if (!AllowsRead()) return false;

		const SizeType oldOffset = GetBytesOffset();

		SetBytesOffset(0);
		*this >> outContainer;
		SetBytesOffset(oldOffset);

		return true;
	}

	// Reads string with defined memory pool
	// -------------------------------------------------------------------------

	template<typename ArchiveT, typename PredT>
	const tchar* ReadPooledStringByPred(ArchiveT& ar, PredT&& predicate)
	{
		if (!AllowsRead()) return nullptr;
		else if (!IsString()) return nullptr;

		// pooled pointer
		thread_local tchar buffer[KOR_BUFFER_SIZE_LARGE];

		const SizeType oldOffset = ar.template GetOffset<tchar>();
		const SizeType expectedReadNum = SMathOps::Min<SizeType>(KOR_BUFFER_SIZE_LARGE, GetTotal<tchar>());

		if (expectedReadNum <= 0) return nullptr;

		// Copy to buffer
		const SizeType readNum = ar.Read(&buffer, expectedReadNum);

		uint16 usedNum = 0;
		while(usedNum < readNum)
		{
			const tchar& character = buffer[usedNum];
			if (!predicate(character))
			{
				break;
			}

			++usedNum;
		}

		ar.template SetOffset<tchar>(oldOffset + usedNum);

		buffer[usedNum] = KTEXT('\0');
		return buffer;
	}

private:
	EArchiveType _type = EArchiveType::Binary;
	EArchiveMode _mode = EArchiveMode::ReadWrite;
};

// Archive operator<< && operator>>
// -------------------------------------------------------------------------

static CArchive& operator<<(CArchive& ar, CArchive& otherAr)
{
	if (ar.GetMode() == otherAr.GetMode() && otherAr.AllowsRead())
	{
		const uint32 remainingBytes = (otherAr.GetTotalBytes() - otherAr.GetBytesOffset());
		if (remainingBytes > 0)
		{
			uint8* buffer = SMemoryOps::Malloc<uint8>(remainingBytes);
			{
				otherAr.ReadBytes(buffer, remainingBytes);
				ar.WriteBytes(buffer, remainingBytes);
			}
			SMemoryOps::Free(buffer);
		}
	}

	return ar;
}

KOR_FORCEINLINE_DEBUG static CArchive& operator>>(CArchive& ar, CArchive& otherAr)
{
	otherAr << ar; // just switch streaming
	return ar;
}

template<IsContainer_C ContainerT>
inline static CArchive& operator<<(CArchive& ar, const ContainerT& container)
{
	using ContainerTT = TContainerTraits<ContainerT>;
	if constexpr (ContainerTT::IsContiguous && IsPointer_V<typename ContainerTT::ConstIteratorType>)
	{
		ar.Write(container.begin(), KOR_PTR_TYPED_DIFF(CArchive::SizeType, container.end(), container.begin()));
	}
	else
	{
		auto end = container.end();
		for (auto it = container.begin(); it != end; ++it)
		{
			ar << *it;
		}
	}

	return ar;
}

template<IsContainer_C ContainerT>
	requires requires(ContainerT& container, typename TContainerTraits<ContainerT>::SizeType count)
	{
		container.SetNum(count);
	}
inline static CArchive& operator>>(CArchive& ar, ContainerT& container)
{
	using ContainerTT = TContainerTraits<ContainerT>;
	container.SetNum(ar.GetRemainingOffset<typename ContainerTT::ElementType>());

	if constexpr (ContainerTT::IsContiguous && IsPointer_V<typename ContainerTT::IteratorType>)
	{
		ar.Read(container.begin(), KOR_PTR_TYPED_DIFF(CArchive::SizeType, container.end(), container.begin()));
	}
	else
	{
		auto end = container.end();
		for (auto it = container.begin(); it != end; ++it)
		{
			ar >> *it;
		}
	}

	return ar;
}

static CArchive& operator<<(CArchive& ar, const int32 val)
{
	if (ar.IsBinary())
	{
		ar.Write(&val, 1);
	}
	else if (ar.IsString())
	{
		thread_local tchar buffer[KOR_CHAR_BUFFER_SIZE_Int32];
		if (SStringOps::FromInt(buffer, val, KOR_CHAR_BUFFER_SIZE_Int32, 10))
		{
			ar.Write(buffer, SStringOps::Length(buffer));
		}
	}

	return ar;
}

static CArchive& operator>>(CArchive& ar, int32& val)
{
	if (ar.IsBinary())
	{
		ar.Read(&val, 1);
	}
	else if (ar.IsString())
	{
		const tchar* buffer = ar.ReadPooledStringByPred(
			ar,
			[](const tchar& c) -> bool
			{
				return SCharOps::IsSign(c) | SCharOps::IsDigit(c);
			}
		);

		val = buffer ? SStringOps::ToInt(buffer) : 0;
	}

	return ar;
}

static CArchive& operator<<(CArchive& ar, const int64 val)
{
	if (ar.IsBinary())
	{
		ar.Write(&val, 1);
	}
	else if (ar.IsString())
	{
		thread_local tchar buffer[KOR_CHAR_BUFFER_SIZE_Int64];
		if (SStringOps::FromInt(buffer, val, KOR_CHAR_BUFFER_SIZE_Int64, 10))
		{
			ar.Write(buffer, SStringOps::Length(buffer));
		}
	}

	return ar;
}

static CArchive& operator>>(CArchive& ar, int64& val)
{
	if (ar.IsBinary())
	{
		ar.Read(&val, 1);
	}
	else if (ar.IsString())
	{
		const tchar* buffer = ar.ReadPooledStringByPred(
			ar,
			[](const tchar& c) -> bool
			{
				return SCharOps::IsSign(c) | SCharOps::IsDigit(c);
			}
		);

		val = buffer ? SStringOps::ToInt(buffer) : 0;
	}

	return ar;
}

static CArchive& operator<<(CArchive& ar, const double val)
{
	if (ar.IsBinary())
	{
		ar.Write(&val, 1);
	}
	else if (ar.IsString())
	{
		thread_local tchar buffer[KOR_CHAR_BUFFER_SIZE_Double];
		if (SStringOps::FromFloat(buffer, val, KOR_CHAR_BUFFER_SIZE_Double, 4))
		{
			ar.Write(buffer, SStringOps::Length(buffer));
		}
	}

	return ar;
}

static CArchive& operator>>(CArchive& ar, double& val)
{
	if (ar.IsBinary())
	{
		ar.Read(&val, 1);
	}
	else if (ar.IsString())
	{
		const tchar* buffer = ar.ReadPooledStringByPred(
			ar,
			[](const tchar& c) -> bool
			{
				return SCharOps::IsSign(c) | SCharOps::IsDigit(c) | (c == SCharConstant::Dot);
			}
		);

		val = buffer ? SStringOps::ToFloat(buffer) : 0.0;
	}

	return ar;
}

KOR_FORCEINLINE_DEBUG static CArchive& operator<<(CArchive& ar, tchar val)
{
	ar.Write(&val, 1);
	return ar;
}

KOR_FORCEINLINE_DEBUG static CArchive& operator>>(CArchive& ar, tchar& val)
{
	ar.Read(&val, 1);
	return ar;
}

KOR_FORCEINLINE_DEBUG static CArchive& operator<<(CArchive& ar, const tchar* val)
{
	ar.Write(val, SStringOps::Length(val));
	return ar;
}

KOR_FORCEINLINE_DEBUG static CArchive& operator>>(CArchive& ar, tchar* val)
{
	ar.Read(val, SStringOps::Length(val));
	return ar;
}

KOR_NAMESPACE_END
