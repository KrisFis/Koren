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
	_storage.Add(num);
	_storage.FillRange(0, num, val);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>::TBitArray(AllocatorType&& allocator, bool val, SizeType num) noexcept
	: TBitArray(Move(allocator))
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	_storage.Add(num);
	_storage.FillRange(0, num, val);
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
	Assign(other);
	return *this;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitArray<WordT, AllocatorFamilyT>& TBitArray<WordT, AllocatorFamilyT>::operator=(TBitArray&& other) noexcept
{
	Assign(Move(other));
	return *this;
}

template<typename WordT, typename AllocatorFamilyT>
inline bool TBitArray<WordT, AllocatorFamilyT>::operator==(const TBitArray& other) const noexcept
{
	if (_storage.Num != other._storage.Num) return false;
	if (_storage.Num == 0) return true;

	// Whole words can be compared, unused bits of the last one are always zero
	return SMemoryOps::IsEqual(_storage.Data, other._storage.Data, StorageType::ToWordNum(_storage.Num));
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

	WordType& word = _storage.Data[StorageType::ToWordIndex(idx)];
	const WordType mask = WordType(1) << StorageType::ToWordBitIndex(idx);

	return MakeBitReference(word, mask);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG typename TBitArray<WordT, AllocatorFamilyT>::ConstReferenceType TBitArray<WordT, AllocatorFamilyT>::operator[](SizeType idx) const noexcept
{
	KOR_ASSERT(IsValidIndex(idx));

	const WordType& word = _storage.Data[StorageType::ToWordIndex(idx)];
	const WordType mask = WordType(1) << StorageType::ToWordBitIndex(idx);

	return MakeBitReference(word, mask);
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
	return (USizeType)idx < (USizeType)_storage.Num; // negative wraps above any valid Num
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::View() noexcept
{
	return TBitView<WordType, SizeType>(GetData(), GetNum());
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TConstBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::View() const noexcept
{
	return TConstBitView<WordType, SizeType>(GetData(), GetNum());
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::SubView(SizeType idx, SizeType num) noexcept
{
	return View().SubView(idx, num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TConstBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::SubView(SizeType idx, SizeType num) const noexcept
{
	return View().SubView(idx, num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::LeftView(SizeType num) noexcept
{
	return View().LeftView(num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TConstBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::LeftView(SizeType num) const noexcept
{
	return View().LeftView(num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::RightView(SizeType num) noexcept
{
	return View().RightView(num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE TConstBitView<WordT, typename TBitArray<WordT, AllocatorFamilyT>::SizeType>
TBitArray<WordT, AllocatorFamilyT>::RightView(SizeType num) const noexcept
{
	return View().RightView(num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG bool TBitArray<WordT, AllocatorFamilyT>::GetAt(SizeType idx, bool fallback) const noexcept
{
	if (!IsValidIndex(idx)) return fallback;

	return StorageType::ReadBit(_storage.Data, (USizeType)idx);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG bool TBitArray<WordT, AllocatorFamilyT>::SetAt(SizeType idx, bool val) noexcept
{
	if (!IsValidIndex(idx)) return false;

	StorageType::WriteBit(_storage.Data, (USizeType)idx, val);
	return true;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG bool TBitArray<WordT, AllocatorFamilyT>::FlipAt(SizeType idx) noexcept
{
	if (!IsValidIndex(idx)) return false;

	const SizeType wordIdx = StorageType::ToWordIndex(idx);
	const SizeType bitIdx = StorageType::ToWordBitIndex(idx);

	_storage.Data[wordIdx] ^= (WordType)(WordType(1) << bitIdx);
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
inline void TBitArray<WordT, AllocatorFamilyT>::SetNum(SizeType num, bool val) noexcept
{
	const SizeType oldNum = _storage.Num;
	if (num > oldNum)
	{
		_storage.Add(num - oldNum);
		_storage.FillRange(oldNum, num - oldNum, val);
	}
	else if (num < oldNum)
	{
		_storage.RemoveFromBack(oldNum - num);
	}
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::ShrinkToFit() noexcept
{
	if (_storage.Num > 0)
	{
		_storage.Reallocate(_storage.Num); // no-op if word count matches
	}
	else if (_storage.ReservedNum > 0)
	{
		_storage.Deallocate();
	}
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Reset() noexcept
{
	_storage.Num = 0; // no used words left, nothing to clear
}

template<typename WordT, typename AllocatorFamilyT>
inline void TBitArray<WordT, AllocatorFamilyT>::Empty(SizeType num) noexcept
{
	if (num > 0)
	{
		_storage.ResetAndReallocate(num);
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
	if (num == 1) // resolved at compile time for the default argument
	{
		_storage.AddBit(val);
		return idx;
	}

	_storage.Add(num);
	_storage.FillRange(idx, num, val);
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
	_storage.AddBit(val);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Insert(SizeType idx, bool val) noexcept
{
	_storage.Insert(idx);
	StorageType::WriteBit(_storage.Data, (USizeType)idx, val);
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
	_storage.AppendFromOther(Move(other._storage));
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
	if (num == 1) // resolved at compile time for the default argument
	{
		_storage.RemoveAtSwapBit(idx);
		return;
	}

	_storage.RemoveAtSwap(idx, num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TBitArray<WordT, AllocatorFamilyT>::Pop() noexcept
{
	KOR_ASSERT(_storage.Num > 0);

	const bool val = StorageType::ReadBit(_storage.Data, (USizeType)(_storage.Num - 1));
	_storage.RemoveFromBack();
	return val;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Swap(TBitArray& other) noexcept
{
	_storage.Swap(other._storage);
}

template<typename WordT, typename AllocatorFamilyT>
inline void TBitArray<WordT, AllocatorFamilyT>::SwapRange(SizeType firstIdx, SizeType secondIdx, SizeType num) noexcept
{
	if (firstIdx == secondIdx) return;

	KOR_ASSERT(firstIdx + num <= secondIdx);
	KOR_ASSERT(0 <= firstIdx && firstIdx + (num - 1) <= _storage.Num - 1);
	KOR_ASSERT(0 <= secondIdx && secondIdx + (num - 1) <= _storage.Num - 1);

	_storage.SwapRange(firstIdx, secondIdx, num);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Fill(bool val) noexcept
{
	_storage.FillRange(0, _storage.Num, val);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Assign(const TBitArray& other) noexcept
{
	if (this == &other) return;

	if (other._storage.Num > 0)
	{
		_storage.CopyFromOther(other._storage);
	}
	else
	{
		Reset();
	}
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TBitArray<WordT, AllocatorFamilyT>::Assign(TBitArray&& other) noexcept
{
	if (this == &other) return;
	_storage.MoveFromOther(Move(other._storage));
}

template<typename WordT, typename AllocatorFamilyT>
inline typename TBitArray<WordT, AllocatorFamilyT>::SizeType TBitArray<WordT, AllocatorFamilyT>::FindIndex(bool val) const noexcept
{
	return Algo::FindBitIndex(_storage.Data, SizeType(0), _storage.Num, val);
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TBitArray<WordT, AllocatorFamilyT>::Contains(bool val) const noexcept
{
	return FindIndex(val) != KOR_INDEX_NONE;
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::IteratorType TBitArray<WordT, AllocatorFamilyT>::begin() noexcept
{
	return View().begin();
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::ConstIteratorType TBitArray<WordT, AllocatorFamilyT>::begin() const noexcept
{
	return View().begin();
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::IteratorType TBitArray<WordT, AllocatorFamilyT>::end() noexcept
{
	return View().end();
}

template<typename WordT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TBitArray<WordT, AllocatorFamilyT>::ConstIteratorType TBitArray<WordT, AllocatorFamilyT>::end() const noexcept
{
	return View().end();
}
