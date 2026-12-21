// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE constexpr TBitArray<WordT, AllocatorFamilyT>::TBitArray() noexcept
	: _storage()
{}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE constexpr TBitArray<WordT, AllocatorFamilyT>::TBitArray(AllocatorType&& allocator) noexcept
	: _storage(Move(allocator))
{}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE consteval TBitArray<WordT, AllocatorFamilyT>::TBitArray(Init::SConstEval) noexcept
	: _storage(Init::ConstEval)
{}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>::TBitArray(const TBitArray& other) noexcept
	: TBitArray()
{
	if (other._storage.Num == 0) return;
	_storage.template CopyFromOther<false>(other._storage);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>::TBitArray(TBitArray&& other) noexcept
	: TBitArray()
{
	if (other._storage.Num == 0) return;
	_storage.template MoveFromOther<false>(Move(other._storage));
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>::TBitArray(bool val, SizeType num) noexcept
	: TBitArray()
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	TODO_IMPLEMENT(); // Bit-based Fill(_storage.Data, (uint8)val, num * sizeof(WordType))

	_storage.Num = num;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>::TBitArray(AllocatorType&& allocator, bool val, SizeType num) noexcept
	: TBitArray(Move(allocator))
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	TODO_IMPLEMENT(); // Bit-based Fill(_storage.Data, (uint8)val, num);

	_storage.Num = num;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>::~TBitArray() noexcept
{
	if (_storage.ReservedNum == 0) return;
	_storage.Deallocate();
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>& TBitArray<WordT, AllocatorFamilyT>::operator=(const TBitArray& other) noexcept
{
	if (this != &other)
	{
		_storage.CopyFromOther(other._storage);
	}
	return *this;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>& TBitArray<WordT, AllocatorFamilyT>::operator=(TBitArray&& other) noexcept
{
	if (this != &other)
	{
		_storage.MoveFromOther(Move(other._storage));
	}
	return *this;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_INLINE bool TBitArray<WordT, AllocatorFamilyT>::operator==(const TBitArray& other) const noexcept
{
	return
		_storage.Num == other._storage.Num &&
		SMemoryOps::IsEqual((void*)_storage.Data, (void*)other._storage.Data, _storage.Num); // NOTE: will only work if bits are masked
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TBitArray<WordT, AllocatorFamilyT>::operator!=(const TBitArray& other) const noexcept
{
	return !operator==(other);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::WordType* TBitArray<WordT, AllocatorFamilyT>::operator*() noexcept
{
	return _storage.Data;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE const typename TBitArray<WordT, AllocatorFamilyT>::WordType* TBitArray<WordT, AllocatorFamilyT>::operator*() const noexcept
{
	return _storage.Data;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG typename TBitArray<WordT, AllocatorFamilyT>::ReferenceType TBitArray<WordT, AllocatorFamilyT>::operator[](SizeType idx) noexcept
{
	KOR_ASSERT(IsValidIndex(idx));
	return StorageType::CreateReference(_storage.Data, idx);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG typename TBitArray<WordT, AllocatorFamilyT>::ConstReferenceType TBitArray<WordT, AllocatorFamilyT>::operator[](SizeType idx) const noexcept
{
	KOR_ASSERT(IsValidIndex(idx));
	return StorageType::CreateReference(_storage.Data, idx);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::AllocatorType& TBitArray<WordT, AllocatorFamilyT>::GetAllocator() noexcept
{
	return _storage.Allocator;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE const typename TBitArray<WordT, AllocatorFamilyT>::AllocatorType& TBitArray<WordT, AllocatorFamilyT>::GetAllocator() const noexcept
{
	return _storage.Allocator;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::WordType* TBitArray<WordT, AllocatorFamilyT>::GetData() noexcept
{
	return _storage.Data;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE const typename TBitArray<WordT, AllocatorFamilyT>::WordType* TBitArray<WordT, AllocatorFamilyT>::GetData() const noexcept
{
	return _storage.Data;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::GetNum() const noexcept
{
	return _storage.Num;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::GetReservedNum() const noexcept
{
	return _storage.ReservedNum;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TBitArray<WordT, AllocatorFamilyT>::IsEmpty() const noexcept
{
	return _storage.Num == 0;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TBitArray<WordT, AllocatorFamilyT>::IsValidIndex(SizeType idx) const noexcept
{
	return idx >= 0 && idx < _storage.Num;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG bool TBitArray<WordT, AllocatorFamilyT>::GetAt(SizeType idx, bool fallback) const noexcept
{
	if (!IsValidIndex(idx)) return fallback;

	const SizeType wordIdx = StorageType::ToWordIndex(idx);
	const SizeType bitIdx = StorageType::ToWordBitIndex(idx);

	return (_storage.Data[wordIdx] >> bitIdx) & WordType(1);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG bool TBitArray<WordT, AllocatorFamilyT>::SetAt(SizeType idx, bool val) noexcept
{
	if (!IsValidIndex(idx)) return false;

	const USizeType uidx = (USizeType)idx;
	const USizeType wordIdx = StorageType::ToWordIndex(uidx);
	const USizeType bitIdx = StorageType::ToWordBitIndex(uidx);

	WordType mask = WordType(1) << bitIdx;
	WordType& word = _storage.Data[wordIdx];

	word = (WordType)(val ? (word | mask) : (word & ~mask));
	return true;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG bool TBitArray<WordT, AllocatorFamilyT>::FlipAt(SizeType idx) noexcept
{
	if (!IsValidIndex(idx)) return false;

	const SizeType wordIdx = StorageType::ToWordIndex(idx);
	const SizeType bitIdx = StorageType::ToWordBitIndex(idx);

	_storage.Data[wordIdx] ^= WordType(1) << bitIdx;
	return true;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Reserve(SizeType num) noexcept
{
	if (num <= _storage.ReservedNum) return;
	_storage.Grow(num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::ReserveExact(SizeType num) noexcept
{
	if (num <= _storage.ReservedNum) return;
	_storage.Reallocate(num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_INLINE void TBitArray<WordT, AllocatorFamilyT>::SetNum(SizeType num, bool val) noexcept
{
	if (num > _storage.Num)
	{
		if (num > _storage.ReservedNum) _storage.Grow(num);
		TODO_IMPLEMENT(); // Bit-based Zero(_storage.Data + _storage.Num, (num - _storage.Num) * sizeof(WordType));
		_storage.Num = num;
	}
	else if (num < _storage.Num)
	{
		_storage.Num = num;
		TODO_IMPLEMENT(); // Mask unused
	}
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::ShrinkToFit() noexcept
{
	if (_storage.Num == _storage.ReservedNum) return;
	_storage.Reallocate(_storage.Num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Reset() noexcept
{
	_storage.Num = 0;
	TODO_IMPLEMENT(); // Mask unused
}

template<typename WordT, typename AllocatorFamilyT>
KOR_INLINE void TBitArray<WordT, AllocatorFamilyT>::Empty(SizeType num) noexcept
{
	if (_storage.Num == 0) return;

	if (num > 0)
	{
		_storage.Num = 0;
		_storage.Reallocate(num);
		TODO_IMPLEMENT(); // Mask unused
	}
	else if (_storage.ReservedNum > 0)
	{
		_storage.Deallocate();
	}
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::Add(bool val, SizeType num) noexcept
{
	if (num == 0) return KOR_INDEX_NONE;

	const SizeType idx = _storage.Num;
	_storage.Add(num);
	TODO_IMPLEMENT(); // Bit-based Fill(_storage.Data + idx, val, num * sizeof(WordType));
	return idx;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::ReferenceType TBitArray<WordT, AllocatorFamilyT>::Add_GetRef(bool val, SizeType num) noexcept
{
	const SizeType idx = Add(val, num);
	return StorageType::CreateReference(_storage.Data, idx);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::AddUninitialized(SizeType num) noexcept
{
	if (num == 0) return KOR_INDEX_NONE;

	const SizeType idx = _storage.Num;
	_storage.Add(num);
	return idx;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::ReferenceType TBitArray<WordT, AllocatorFamilyT>::AddUninitialized_GetRef(SizeType num) noexcept
{
	const SizeType idx = AddUninitialized(num);
	return StorageType::CreateReference(_storage.Data, idx);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Push(bool val) noexcept
{
	Add(val);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Insert(SizeType idx, bool val) noexcept
{
	_storage.Insert(idx);
	TODO_IMPLEMENT(); // Bit-based Fill(_storage.Data + idx, val, sizeof(WordType));
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::Append(const TBitArray& other) noexcept
{
	if (other._storage.Num == 0) return KOR_INDEX_NONE;

	const SizeType idx = _storage.Num;
	_storage.AppendFromOther(other._storage);
	return idx;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::Append(TBitArray&& other) noexcept
{
	if (other._storage.Num == 0) return KOR_INDEX_NONE;

	const SizeType idx = _storage.Num;
	_storage.AppendFromOther(other._storage);
	return idx;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::RemoveAt(SizeType idx, SizeType num) noexcept
{
	_storage.RemoveAt(idx, num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::RemoveAtSwap(SizeType idx, SizeType num) noexcept
{
	_storage.RemoveAtSwap(idx, num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TBitArray<WordT, AllocatorFamilyT>::Pop() noexcept
{
	const bool val = *GetAt(_storage.Num - 1);
	_storage.RemoveFromBack();
	return val;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Swap(TBitArray& other) noexcept
{
	_storage.Swap(other._storage);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_INLINE void TBitArray<WordT, AllocatorFamilyT>::SwapRange(SizeType firstIdx, SizeType secondIdx, SizeType num) noexcept
{
	if (firstIdx == secondIdx) return;

	KOR_ASSERT(firstIdx + num <= secondIdx);
	KOR_ASSERT(0 <= firstIdx && firstIdx + (num - 1) <= _storage.Num - 1);
	KOR_ASSERT(0 <= secondIdx && secondIdx + (num - 1) <= _storage.Num - 1);

	KOR_NAMESPACE::Swap(_storage.Data[firstIdx], _storage.Data[secondIdx], num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Fill(bool val) noexcept
{
	if (_storage.Num == 0) return;
	TODO_IMPLEMENT(); // Bit-based Fill(_storage.Data, (uint8)val, _storage.Num * sizeof(WordType))
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Assign(const TBitArray& other) noexcept
{
	if (this == &other) return;
	_storage.CopyFromOther(other._storage);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Assign(TBitArray&& other) noexcept
{
	if (this == &other) return;
	_storage.MoveFromOther(Move(other._storage));
}

template<typename WordT, typename AllocatorFamilyT>
typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::FindIndex(bool val) const noexcept
{
	TODO_IMPLEMENT();
}

template<typename WordT, typename AllocatorFamilyT>
bool TBitArray<WordT, AllocatorFamilyT>::Contains(bool val) const noexcept
{
	TODO_IMPLEMENT();
}

// Container traits
// -------------------------------------------------------------------------

template<typename WordT, typename AllocatorFamilyT>
struct TContainerTraits<TBitArray<WordT, AllocatorFamilyT>>
	: TContainerTraitsBase<TBitArray<WordT, AllocatorFamilyT>>
{
	using Type = TBitArray<AllocatorFamilyT>;

	using ElementType = bool;
	using AllocatorFamilyType = AllocatorFamilyT;
	using SizeType = typename Type::SizeType;

	enum { InlineMemory = false };
};