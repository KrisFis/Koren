// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE constexpr TArray<ElementT, AllocatorFamilyT>::TArray() noexcept
	: _storage()
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE constexpr TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator) noexcept
	: _storage(Move(allocator))
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE consteval TArray<ElementT, AllocatorFamilyT>::TArray(Init::SConstEval) noexcept
	: _storage(Init::ConstEval)
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(const TArray& other) noexcept
	: TArray()
{
	if (other._storage.Num == 0) return;
	_storage.template CopyFromOther<false>(other._storage);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(TArray&& other) noexcept
	: TArray()
{
	_storage.template MoveFromOther<false>(Move(other._storage));
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(const ILType& list) noexcept
	: TArray()
{
	const SizeType num = (SizeType)list.size();
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::CopyConstruct(_storage.Data, list.begin(), num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator, const ILType& list) noexcept
	: TArray(Move(allocator))
{
	const SizeType num = (SizeType)list.size();
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::CopyConstruct(_storage.Data, list.begin(), num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(SizeType num, Init::SNoInit) noexcept
	: TArray()
{
	if (num <= 0) return;

	_storage.template Reallocate<false>(num);
	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator, SizeType num, Init::SNoInit) noexcept
	: TArray(Move(allocator))
{
	if (num <= 0) return;

	_storage.template Reallocate<false>(num);
	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(SizeType num, Init::SDefault) noexcept
	: TArray()
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::DefaultConstruct(_storage.Data, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator, SizeType num, Init::SDefault) noexcept
	: TArray(Move(allocator))
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::DefaultConstruct(_storage.Data, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(SizeType num, Init::SZero) noexcept
	: TArray()
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::ZeroConstruct(_storage.Data, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator, SizeType num, Init::SZero) noexcept
	: TArray(Move(allocator))
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::ZeroConstruct(_storage.Data, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(const ElementType* data, SizeType num) noexcept
	: TArray()
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::CopyConstruct(_storage.Data, data, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator, const ElementType* data, SizeType num) noexcept
	: TArray(Move(allocator))
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::CopyConstruct(_storage.Data, data, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
template<usize N>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(const ElementType(& data)[N]) noexcept
	: TArray(static_cast<const ElementType*>(data), N)
{}

template<typename ElementT, typename AllocatorFamilyT>
template<usize N>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator, const ElementType(& data)[N]) noexcept
	: TArray(Move(allocator), static_cast<const ElementType*>(data), N)
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(const ElementType& val, SizeType num) noexcept
	: TArray()
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::FillConstruct(_storage.Data, val, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::TArray(AllocatorType&& allocator, const ElementType& val, SizeType num) noexcept
	: TArray(Move(allocator))
{
	if (num == 0) return;

	_storage.template Reallocate<false>(num);
	SMemoryOps::FillConstruct(_storage.Data, val, num);

	_storage.Num = num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::~TArray() noexcept
{
	if (_storage.ReservedNum == 0) return;
	_storage.Deallocate();
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>& TArray<ElementT, AllocatorFamilyT>::operator=(const TArray& other) noexcept
{
	Assign(other);
	return *this;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>& TArray<ElementT, AllocatorFamilyT>::operator=(TArray&& other) noexcept
{
	Assign(Move(other));
	return *this;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>& TArray<ElementT, AllocatorFamilyT>::operator=(const ILType& list) noexcept
{
	Assign(list.begin(), list.size());
	return *this;
}

template<typename ElementT, typename AllocatorFamilyT>
inline bool TArray<ElementT, AllocatorFamilyT>::operator==(const TArray& other) const noexcept
{
	if (_storage.Num != other._storage.Num) return false;
	if (_storage.Num == 0) return true;

	return SMemoryOps::IsEqual(_storage.Data, other._storage.Data, _storage.Num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::operator!=(const TArray& other) const noexcept
{
	return !operator==(other);
}

template<typename ElementT, typename AllocatorFamilyT>
inline bool TArray<ElementT, AllocatorFamilyT>::operator==(const ILType& other) const noexcept
{
	if (_storage.Num != (SizeType)other.size()) return false;
	if (_storage.Num == 0) return true;

	return SMemoryOps::IsEqual(_storage.Data, other.begin(), _storage.Num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::operator!=(const ILType& other) const noexcept
{
	return !operator==(other);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT* TArray<ElementT, AllocatorFamilyT>::operator*() noexcept
{
	return _storage.Data;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE const ElementT* TArray<ElementT, AllocatorFamilyT>::operator*() const noexcept
{
	return _storage.Data;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG ElementT& TArray<ElementT, AllocatorFamilyT>::operator[](SizeType idx) noexcept
{
	KOR_ASSERT(IsValidIndex(idx));
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG const ElementT& TArray<ElementT, AllocatorFamilyT>::operator[](SizeType idx) const noexcept
{
	KOR_ASSERT(IsValidIndex(idx));
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::AllocatorType& TArray<ElementT, AllocatorFamilyT>::GetAllocator() noexcept
{
	return _storage.Allocator;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE const TArray<ElementT, AllocatorFamilyT>::AllocatorType& TArray<ElementT, AllocatorFamilyT>::GetAllocator() const noexcept
{
	return _storage.Allocator;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT* TArray<ElementT, AllocatorFamilyT>::GetData() noexcept
{
	return _storage.Data;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE const ElementT* TArray<ElementT, AllocatorFamilyT>::GetData() const noexcept
{
	return _storage.Data;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::GetNum() const noexcept
{
	return _storage.Num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::GetReservedNum() const noexcept
{
	return _storage.ReservedNum;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::IsEmpty() const noexcept
{
	return _storage.Num == 0;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::IsValidIndex(SizeType idx) const noexcept
{
	return SMathOps::IsWithin(idx, (SizeType)0, _storage.Num - 1);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::View() noexcept
{
	return TArrayView<ElementType, SizeType>(_storage.Data, _storage.Num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TConstArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::View() const noexcept
{
	return TConstArrayView<ElementType, SizeType>(_storage.Data, _storage.Num);
}

template<typename ElementT, typename AllocatorFamilyT>
inline TArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::SubView(SizeType idx, SizeType num) noexcept
{
	KOR_ASSERT(_storage.IsValidRange(idx, num));
	return TArrayView<ElementType, SizeType>(_storage.Data + idx, num);
}

template<typename ElementT, typename AllocatorFamilyT>
inline TConstArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::SubView(SizeType idx, SizeType num) const noexcept
{
	KOR_ASSERT(_storage.IsValidRange(idx, num));
	return TConstArrayView<ElementType, SizeType>(_storage.Data + idx, num);
}

template<typename ElementT, typename AllocatorFamilyT>
inline TArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::LeftView(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0 && num <= _storage.Num);
	return TArrayView<ElementType, SizeType>(_storage.Data, num);
}

template<typename ElementT, typename AllocatorFamilyT>
inline TConstArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::LeftView(SizeType num) const noexcept
{
	KOR_ASSERT(num >= 0 && num <= _storage.Num);
	return TConstArrayView<ElementType, SizeType>(_storage.Data, num);
}

template<typename ElementT, typename AllocatorFamilyT>
inline TArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::RightView(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0 && num <= _storage.Num);
	return TArrayView<ElementType, SizeType>(_storage.Data + (_storage.Num - num), num);
}

template<typename ElementT, typename AllocatorFamilyT>
inline TConstArrayView<ElementT, typename TArray<ElementT, AllocatorFamilyT>::SizeType> TArray<ElementT, AllocatorFamilyT>::RightView(SizeType num) const noexcept
{
	KOR_ASSERT(num >= 0 && num <= _storage.Num);
	return TConstArrayView<ElementType, SizeType>(_storage.Data + (_storage.Num - num), num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG ElementT* TArray<ElementT, AllocatorFamilyT>::GetAt(SizeType idx) noexcept
{
	return IsValidIndex(idx) ? _storage.Data + idx : nullptr;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG const ElementT* TArray<ElementT, AllocatorFamilyT>::GetAt(SizeType idx) const noexcept
{
	return IsValidIndex(idx) ? _storage.Data + idx : nullptr;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::SetAt(SizeType idx, const ElementType& val) noexcept
{
	if (!IsValidIndex(idx)) return false;
	_storage.Data[idx] = val;
	return true;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::SetAt(SizeType idx, ElementType&& val) noexcept
{
	if (!IsValidIndex(idx)) return false;
	_storage.Data[idx] = Move(val);
	return true;
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename KeyType>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::FindIndex(const KeyType& key) const noexcept
{
	return Algo::FindIndexBy(*this,
		[&key](const ElementType& el) noexcept -> bool
		{
			return el == key;
		}
	);
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::FindIndexBy(PredT&& pred) const
{
	return Algo::FindIndexBy(*this, Forward<PredT>(pred));
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename KeyType>
KOR_FORCEINLINE ElementT* TArray<ElementT, AllocatorFamilyT>::Find(const KeyType& key) noexcept
{
	return Algo::FindBy(*this,
		[&key](const ElementType& el) noexcept -> bool
		{
			return el == key;
		}
	);
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename KeyType>
KOR_FORCEINLINE const ElementT* TArray<ElementT, AllocatorFamilyT>::Find(const KeyType& key) const noexcept
{
	return Algo::FindBy(*this,
		[&key](const ElementType& el) noexcept -> bool
		{
			return el == key;
		}
	);
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE ElementT* TArray<ElementT, AllocatorFamilyT>::FindBy(PredT&& pred)
{
	return Algo::FindBy(*this, Forward<PredT>(pred));
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE const ElementT* TArray<ElementT, AllocatorFamilyT>::FindBy(PredT&& pred) const
{
	return Algo::FindBy(*this, Forward<PredT>(pred));
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename KeyType>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::Contains(const KeyType& key) const noexcept
{
	return Algo::ContainsBy(*this,
		[&key](const ElementType& el) noexcept -> bool
		{
			return el == key;
		}
	);
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE bool TArray<ElementT, AllocatorFamilyT>::ContainsBy(PredT&& pred) const
{
	return Algo::ContainsBy(*this, Forward<PredT>(pred));
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Reserve(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num <= _storage.ReservedNum) return;
	_storage.Grow(num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::ReserveExact(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num <= _storage.ReservedNum) return;
	_storage.Reallocate(num);
}

template<typename ElementT, typename AllocatorFamilyT>
inline void TArray<ElementT, AllocatorFamilyT>::SetNum(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num > _storage.Num)
	{
		if (num > _storage.ReservedNum) _storage.Grow(num);
		SMemoryOps::DefaultConstruct(_storage.Data + _storage.Num, num - _storage.Num);
		_storage.Num = num;
	}
	else if (num < _storage.Num)
	{
		SMemoryOps::Destruct(_storage.Data + num, _storage.Num - num);
		_storage.Num = num;
	}
}

template<typename ElementT, typename AllocatorFamilyT>
inline void TArray<ElementT, AllocatorFamilyT>::SetNumZeroed(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num > _storage.Num)
	{
		if (num > _storage.ReservedNum) _storage.Grow(num);
		SMemoryOps::ZeroConstruct(_storage.Data + _storage.Num, num - _storage.Num);
		_storage.Num = num;
	}
	else if (num < _storage.Num)
	{
		SMemoryOps::Destruct(_storage.Data + num, _storage.Num - num);
		_storage.Num = num;
	}
}

template<typename ElementT, typename AllocatorFamilyT>
inline void TArray<ElementT, AllocatorFamilyT>::SetNumUninitialized(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num > _storage.Num)
	{
		if (num > _storage.ReservedNum) _storage.Grow(num);
		_storage.Num = num;
	}
	else if (num < _storage.Num)
	{
		SMemoryOps::Destruct(_storage.Data + num, _storage.Num - num);
		_storage.Num = num;
	}
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::ShrinkToFit() noexcept
{
	if (_storage.Num == _storage.ReservedNum) return;

	if (_storage.Num > 0)
	{
		_storage.Reallocate(_storage.Num);
	}
	else
	{
		_storage.Deallocate();
	}
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Reset() noexcept
{
	if (_storage.Num == 0) return;

	SMemoryOps::Destruct(_storage.Data, _storage.Num);
	_storage.Num = 0;
}

template<typename ElementT, typename AllocatorFamilyT>
inline void TArray<ElementT, AllocatorFamilyT>::Empty(SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num > 0)
	{
		_storage.ResetAndReallocate(num);
	}
	else if (_storage.ReservedNum > 0)
	{
		_storage.Deallocate();
	}
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Fill(const ElementType& val) noexcept
{
	if (_storage.Num == 0) return;
	SMemoryOps::FillAssign(_storage.Data, val, _storage.Num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Assign(const TArray& other) noexcept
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

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Assign(TArray&& other) noexcept
{
	if (this == &other) return;
	_storage.MoveFromOther(Move(other._storage));
}

template<typename ElementT, typename AllocatorFamilyT>
inline void TArray<ElementT, AllocatorFamilyT>::Assign(const ElementType& val, SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num > 0)
	{
		KOR_ASSERT(_storage.CheckData(AddressOf(val)));
		_storage.template ResetAndReallocate<false>(num);
		SMemoryOps::FillConstruct(_storage.Data, val, num);
		_storage.Num = num;
	}
	else if (_storage.ReservedNum > 0)
	{
		_storage.Deallocate();
	}
}

template<typename ElementT, typename AllocatorFamilyT>
inline void TArray<ElementT, AllocatorFamilyT>::Assign(const ElementType* data, SizeType num) noexcept
{
	KOR_ASSERT(num >= 0);
	if (num > 0)
	{
		KOR_ASSERT(data && _storage.CheckData(data));

		_storage.template ResetAndReallocate<false>(num);
		SMemoryOps::CopyConstruct(_storage.Data, data, num);
		_storage.Num = num;
	}
	else if (_storage.ReservedNum > 0)
	{
		_storage.Deallocate();
	}
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Add(const ElementType& val, SizeType num) noexcept
{
	if (num == 0) return KOR_INDEX_NONE;

	KOR_ASSERT(_storage.CheckData(AddressOf(val)));
	const SizeType idx = _storage.Num;
	_storage.Add(num);
	SMemoryOps::FillConstruct(_storage.Data + idx, val, num);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Add(ElementType&& val) noexcept
{
	KOR_ASSERT(_storage.CheckData(AddressOf(val)));
	const SizeType idx = _storage.Num;
	_storage.Add();
	SMemoryOps::MoveConstruct(_storage.Data + (_storage.Num - 1), AddressOf(val));
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::Add_GetRef(const ElementType& val, SizeType num) noexcept
{
	KOR_ASSERT(num > 0);
	const SizeType idx = Add(val, num);
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::Add_GetRef(ElementType&& val) noexcept
{
	const SizeType idx = Add(Move(val));
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::AddUnique(const ElementType& val) noexcept
{
	if (const SizeType foundIdx = FindIndex(val); foundIdx != KOR_INDEX_NONE)
	{
		return foundIdx;
	}

	return Add(val);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::AddUnique(ElementType&& val) noexcept
{
	if (const SizeType foundIdx = FindIndex(val); foundIdx != KOR_INDEX_NONE)
	{
		return foundIdx;
	}

	return Add(Move(val));
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::AddUnique_GetRef(const ElementType& val) noexcept
{
	const SizeType idx = AddUnique(val);
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::AddUnique_GetRef(ElementType&& val) noexcept
{
	const SizeType idx = AddUnique(Move(val));
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::AddDefaulted(SizeType num) noexcept
{
	const SizeType idx = _storage.Num;
	_storage.Add(num);
	SMemoryOps::DefaultConstruct(_storage.Data + idx, num);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::AddDefaulted_GetRef(SizeType num) noexcept
{
	KOR_ASSERT(num > 0);
	const SizeType idx = AddDefaulted(num);
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::AddZeroed(SizeType num) noexcept
{
	const SizeType idx = _storage.Num;
	_storage.Add(num);
	SMemoryOps::ZeroConstruct(_storage.Data + idx, num);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::AddZeroed_GetRef(SizeType num) noexcept
{
	KOR_ASSERT(num > 0);
	const SizeType idx = AddZeroed(num);
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::AddUninitialized(SizeType num) noexcept
{
	const SizeType idx = _storage.Num;
	_storage.Add(num);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::AddUninitialized_GetRef(SizeType num) noexcept
{
	KOR_ASSERT(num > 0);
	const SizeType idx = AddUninitialized(num);
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Push(const ElementType& val) noexcept
{
	Add(val);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Push(ElementType&& val) noexcept
{
	Add(Move(val));
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename ... ArgTypes>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Emplace(ArgTypes&&... args) noexcept
{
	KOR_ASSERT((_storage.CheckData(AddressOf(args)) && ...));
	const SizeType idx = _storage.Num;
	_storage.Add();
	SMemoryOps::Construct(_storage.Data + idx, Forward<ArgTypes>(args)...);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename ... ArgTypes>
KOR_FORCEINLINE ElementT& TArray<ElementT, AllocatorFamilyT>::Emplace_GetRef(ArgTypes&&... args) noexcept
{
	const SizeType idx = Emplace(Forward<ArgTypes>(args)...);
	return _storage.Data[idx];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Insert(SizeType idx, const ElementType& val) noexcept
{
	KOR_ASSERT(_storage.CheckData(AddressOf(val)));
	_storage.Insert(idx);
	SMemoryOps::CopyConstruct(_storage.Data + idx, AddressOf(val));
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Insert(SizeType idx, ElementType&& val) noexcept
{
	KOR_ASSERT(_storage.CheckData(AddressOf(val)));
	_storage.Insert(idx);
	SMemoryOps::MoveConstruct(_storage.Data + idx, AddressOf(val));
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Insert(SizeType idx, const ElementType* data, SizeType num) noexcept
{
	if (num == 0) return;

	KOR_ASSERT(data && _storage.CheckData(data));
	_storage.Insert(idx, num);
	SMemoryOps::CopyConstruct(_storage.Data + idx, data, num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Insert(SizeType idx, const ILType& list) noexcept
{
	Insert(idx, list.begin(), list.size());
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Append(const TArray& other) noexcept
{
	if (other._storage.Num == 0) return KOR_INDEX_NONE;

	const SizeType idx = _storage.Num;
	_storage.AppendFromOther(other._storage);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Append(TArray&& other) noexcept
{
	if (other._storage.Num == 0) return KOR_INDEX_NONE;

	const SizeType idx = _storage.Num;
	_storage.AppendFromOther(Move(other._storage));
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Append(const ILType& list) noexcept
{
	const SizeType num = (SizeType)list.size();
	if (num == 0) return KOR_INDEX_NONE;

	const SizeType idx = _storage.Num;
	_storage.Add(num);
	SMemoryOps::CopyConstruct(_storage.Data + idx, list.begin(), num);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Append(const ElementType* data, SizeType num) noexcept
{
	if (num == 0) return KOR_INDEX_NONE;

	KOR_ASSERT(data && _storage.CheckData(data));

	const SizeType idx = _storage.Num;
	_storage.Add(num);
	SMemoryOps::CopyConstruct(_storage.Data + idx, data, num);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::Remove(const ElementType& val) noexcept
{
	KOR_ASSERT(_storage.CheckData(AddressOf(val)));
	return _storage.RemoveBy(
		[&val](const ElementType& el) noexcept -> bool
		{
			return el == val;
		}
	);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::RemoveSingle(const ElementType& val) noexcept
{
	const SizeType idx = Algo::FindIndexBy(*this,
		[&val](const ElementType& el) noexcept -> bool
		{
			return el == val;
		}
	);

	if (idx == KOR_INDEX_NONE) return 0;

	_storage.RemoveAt(idx);
	return 1;
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::RemoveBy(PredT&& pred)
{
	return _storage.RemoveBy(Forward<PredT>(pred));
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::RemoveSingleBy(PredT&& pred)
{
	const SizeType idx = Algo::FindIndexBy(*this, Forward<PredT>(pred));
	if (idx == KOR_INDEX_NONE) return 0;

	_storage.RemoveAt(idx);
	return 1;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::RemoveSwap(const ElementType& val) noexcept
{
	KOR_ASSERT(_storage.CheckData(AddressOf(val)));
	return _storage.RemoveSwapBy(
		[&val](const ElementType& el) noexcept -> bool
		{
			return el == val;
		}
	);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::RemoveSwapSingle(const ElementType& val) noexcept
{
	const SizeType idx = Algo::FindIndexBy(*this,
		[&val](const ElementType& el) noexcept -> bool
		{
			return el == val;
		}
	);

	if (idx == KOR_INDEX_NONE) return 0;

	_storage.RemoveAtSwap(idx);
	return 1;
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::RemoveSwapBy(PredT&& pred)
{
	return _storage.RemoveSwapBy(Forward<PredT>(pred));
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename PredT>
KOR_FORCEINLINE typename TArray<ElementT, AllocatorFamilyT>::SizeType TArray<ElementT, AllocatorFamilyT>::RemoveSwapSingleBy(PredT&& pred)
{
	const SizeType idx = Algo::FindIndexBy(*this, Forward<PredT>(pred));
	if (idx == KOR_INDEX_NONE) return 0;

	_storage.RemoveAtSwap(idx);
	return 1;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::RemoveAt(SizeType idx, SizeType num) noexcept
{
	_storage.RemoveAt(idx, num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::RemoveAtSwap(SizeType idx, SizeType num) noexcept
{
	_storage.RemoveAtSwap(idx, num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT TArray<ElementT, AllocatorFamilyT>::RemoveAt_GetCopy(SizeType idx) noexcept
{
	ElementT copy = *GetAt(idx);
	_storage.RemoveAt(idx);
	return copy;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT TArray<ElementT, AllocatorFamilyT>::RemoveAtSwap_GetCopy(SizeType idx) noexcept
{
	ElementT copy = *GetAt(idx);
	_storage.RemoveAtSwap(idx);
	return copy;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE ElementT TArray<ElementT, AllocatorFamilyT>::Pop() noexcept
{
	KOR_ASSERT(_storage.Num > 0);
	ElementT copy = Move(_storage.Data[_storage.Num - 1]);
	_storage.RemoveFromBack();
	return copy;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Swap(TArray& other) noexcept
{
	_storage.Swap(other._storage);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TArray<ElementT, AllocatorFamilyT>::Swap(SizeType firstIdx, SizeType secondIdx) noexcept
{
	return SwapRange(firstIdx, secondIdx, 1);
}

template<typename ElementT, typename AllocatorFamilyT>
inline void TArray<ElementT, AllocatorFamilyT>::SwapRange(SizeType firstIdx, SizeType secondIdx, SizeType num) noexcept
{
	if (firstIdx == secondIdx || num == 0) return;

	KOR_ASSERT(_storage.IsValidRange(firstIdx, num));
	KOR_ASSERT(_storage.IsValidRange(secondIdx, num));
	KOR_ASSERT(num <= secondIdx - firstIdx || num <= firstIdx - secondIdx);

	KOR_NAMESPACE::Swap(_storage.Data[firstIdx], _storage.Data[secondIdx], num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::IteratorType TArray<ElementT, AllocatorFamilyT>::begin() noexcept
{
	return _storage.Data;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::ConstIteratorType TArray<ElementT, AllocatorFamilyT>::begin() const noexcept
{
	return _storage.Data;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::IteratorType TArray<ElementT, AllocatorFamilyT>::end() noexcept
{
	return _storage.Data + _storage.Num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TArray<ElementT, AllocatorFamilyT>::ConstIteratorType TArray<ElementT, AllocatorFamilyT>::end() const noexcept
{
	return _storage.Data + _storage.Num;
}
