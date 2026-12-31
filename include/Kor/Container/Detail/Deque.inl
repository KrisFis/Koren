// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE constexpr TDeque<ElementT, AllocatorFamilyT>::TDeque() noexcept
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE constexpr TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator) noexcept
	: _storage(Move(allocator))
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE consteval TDeque<ElementT, AllocatorFamilyT>::TDeque(Init::SConstEval) noexcept
	: TDeque()
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(const TDeque& other) noexcept
	: TDeque()
{
	ReserveExact(other.GetNum());
	Append(other);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(TDeque&& other) noexcept
	: TDeque()
{
	*this = Move(other);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(const ILType& list) noexcept
	: TDeque(list.begin(), StorageType::CheckedSize(list.size()))
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator, const ILType& list) noexcept
	: TDeque(Move(allocator), list.begin(), StorageType::CheckedSize(list.size()))
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(const ElementType* data, SizeType num) noexcept
	: TDeque()
{
	ReserveExact(num);
	Append(data, num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator, const ElementType* data, SizeType num) noexcept
	: TDeque(Move(allocator))
{
	ReserveExact(num);
	Append(data, num);
}

template<typename ElementT, typename AllocatorFamilyT>
template<usize N>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(const ElementType (&data)[N]) noexcept
	: TDeque(data, StorageType::CheckedSize(N))
{}

template<typename ElementT, typename AllocatorFamilyT>
template<usize N>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator, const ElementType (&data)[N]) noexcept
	: TDeque(Move(allocator), data, StorageType::CheckedSize(N))
{}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE TDeque<ElementT, AllocatorFamilyT>::~TDeque() noexcept
{
	Empty();
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::operator=(const TDeque& other) noexcept -> TDeque&
{
	if (this == &other) return *this;
	Reset();
	ReserveExact(other.GetNum());
	Append(other);
	return *this;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::operator=(TDeque&& other) noexcept -> TDeque&
{
	if (this == &other) return *this;
	if constexpr (IsEmpty_V<AllocatorType>)
	{
		_storage.TakeAllocation(other._storage);
	}
	else
	{
		Reset();
		ReserveExact(other.GetNum());
		Append(Move(other));
	}
	return *this;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::operator=(const ILType& list) noexcept -> TDeque&
{
	const SizeType num = StorageType::CheckedSize(list.size());
	Reset();
	ReserveExact(num);
	Append(list.begin(), num);
	return *this;
}

template<typename ElementT, typename AllocatorFamilyT>
inline bool TDeque<ElementT, AllocatorFamilyT>::operator==(const TDeque& other) const noexcept
{
	if (this == &other) return true;
	if (GetNum() != other.GetNum()) return false;
	for (SizeType idx = 0; idx < GetNum(); ++idx)
	{
		if (!((*this)[idx] == other[idx])) return false;
	}
	return true;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TDeque<ElementT, AllocatorFamilyT>::operator!=(const TDeque& other) const noexcept
{
	return !(*this == other);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG auto TDeque<ElementT, AllocatorFamilyT>::operator[](SizeType idx) noexcept -> ElementType&
{
	KOR_ASSERT(IsValidIndex(idx));
	return _storage.Data[_storage.PhysicalIndex(idx)];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetAllocator() noexcept -> AllocatorType&
{
	return _storage.Allocator;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG auto TDeque<ElementT, AllocatorFamilyT>::operator[](SizeType idx) const noexcept -> const ElementType&
{
	KOR_ASSERT(IsValidIndex(idx));
	return _storage.Data[_storage.PhysicalIndex(idx)];
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetAllocator() const noexcept -> const AllocatorType&
{
	return _storage.Allocator;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetNum() const noexcept -> SizeType
{
	return _storage.Num;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetReservedNum() const noexcept -> SizeType
{
	return _storage.ReservedNum;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TDeque<ElementT, AllocatorFamilyT>::IsEmpty() const noexcept
{
	return GetNum() == 0;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TDeque<ElementT, AllocatorFamilyT>::IsValidIndex(SizeType idx) const noexcept
{
	return idx >= 0 && idx < GetNum();
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG auto TDeque<ElementT, AllocatorFamilyT>::GetAt(SizeType idx) noexcept -> ElementType*
{
	return IsValidIndex(idx) ? _storage.Data + _storage.PhysicalIndex(idx) : nullptr;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetFirst() noexcept -> ElementType*
{
	return GetAt(0);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetLast() noexcept -> ElementType*
{
	return GetAt(GetNum() - 1);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE_DEBUG auto TDeque<ElementT, AllocatorFamilyT>::GetAt(SizeType idx) const noexcept -> const ElementType*
{
	return IsValidIndex(idx) ? _storage.Data + _storage.PhysicalIndex(idx) : nullptr;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetFirst() const noexcept -> const ElementType*
{
	return GetAt(0);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::GetLast() const noexcept -> const ElementType*
{
	return GetAt(GetNum() - 1);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TDeque<ElementT, AllocatorFamilyT>::Reserve(SizeType num) noexcept
{
	_storage.Reserve(num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TDeque<ElementT, AllocatorFamilyT>::ReserveExact(SizeType num) noexcept
{
	if (num > GetReservedNum()) _storage.Reallocate(num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TDeque<ElementT, AllocatorFamilyT>::ShrinkToFit() noexcept
{
	_storage.Reallocate(GetNum());
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TDeque<ElementT, AllocatorFamilyT>::Reset() noexcept
{
	_storage.Reset();
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TDeque<ElementT, AllocatorFamilyT>::Empty() noexcept
{
	_storage.Empty();
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::AddFront(const ElementType& val) noexcept -> SizeType
{
	EmplaceFront(val);
	return 0;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::AddFront(ElementType&& val) noexcept -> SizeType
{
	EmplaceFront(Move(val));
	return 0;
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename... ArgTypes>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::EmplaceFront(ArgTypes&&... args) noexcept -> ElementType&
{
	return _storage.template Emplace<true>(Forward<ArgTypes>(args)...);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TDeque<ElementT, AllocatorFamilyT>::RemoveFront() noexcept
{
	_storage.template Remove<true>();
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::RemoveFront_GetCopy() noexcept -> ElementType
{
	KOR_ASSERT(!IsEmpty());
	ElementType value(*GetFirst());
	RemoveFront();
	return value;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TDeque<ElementT, AllocatorFamilyT>::TryRemoveFront(ElementType* out) noexcept
{
	return _storage.template TryRemove<true>(out);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::AddBack(const ElementType& val) noexcept -> SizeType
{
	const SizeType idx = GetNum();
	EmplaceBack(val);
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::AddBack(ElementType&& val) noexcept -> SizeType
{
	const SizeType idx = GetNum();
	EmplaceBack(Move(val));
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename... ArgTypes>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::EmplaceBack(ArgTypes&&... args) noexcept -> ElementType&
{
	return _storage.template Emplace<false>(Forward<ArgTypes>(args)...);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE void TDeque<ElementT, AllocatorFamilyT>::RemoveBack() noexcept
{
	_storage.template Remove<false>();
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::RemoveBack_GetCopy() noexcept -> ElementType
{
	KOR_ASSERT(!IsEmpty());
	ElementType value(*GetLast());
	RemoveBack();
	return value;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE bool TDeque<ElementT, AllocatorFamilyT>::TryRemoveBack(ElementType* out) noexcept
{
	return _storage.template TryRemove<false>(out);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Append(const TDeque& other) noexcept -> SizeType
{
	return _storage.template Insert<false>(other.GetNum(), [&](ElementType* dest, SizeType idx)
	{
		SMemoryOps::CopyConstruct(dest, other.GetAt(idx));
	});
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Append(TDeque&& other) noexcept -> SizeType
{
	if (this == &other || other.IsEmpty()) return KOR_INDEX_NONE;
	const SizeType idx = _storage.template Insert<false>(other.GetNum(), [&](ElementType* dest, SizeType srcIdx)
	{
		SMemoryOps::MoveConstruct(dest, other.GetAt(srcIdx));
	});
	other.Empty();
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Append(const ILType& list) noexcept -> SizeType
{
	return Append(list.begin(), StorageType::CheckedSize(list.size()));
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Append(const ElementType* data, SizeType num) noexcept -> SizeType
{
	return _storage.template InsertCopy<false>(data, num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Prepend(const TDeque& other) noexcept -> SizeType
{
	return _storage.template Insert<true>(other.GetNum(), [&](ElementType* dest, SizeType idx)
	{
		SMemoryOps::CopyConstruct(dest, other.GetAt(idx));
	});
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Prepend(TDeque&& other) noexcept -> SizeType
{
	if (this == &other || other.IsEmpty()) return KOR_INDEX_NONE;
	const SizeType idx = _storage.template Insert<true>(other.GetNum(), [&](ElementType* dest, SizeType srcIdx)
	{
		SMemoryOps::MoveConstruct(dest, other.GetAt(srcIdx));
	});
	other.Empty();
	return idx;
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Prepend(const ILType& list) noexcept -> SizeType
{
	return Prepend(list.begin(), StorageType::CheckedSize(list.size()));
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::Prepend(const ElementType* data, SizeType num) noexcept -> SizeType
{
	return _storage.template InsertCopy<true>(data, num);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::begin() noexcept -> IteratorType
{
	return IteratorType(*this, 0);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::begin() const noexcept -> ConstIteratorType
{
	return ConstIteratorType(*this, 0);
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::end() noexcept -> IteratorType
{
	return IteratorType(*this, GetNum());
}

template<typename ElementT, typename AllocatorFamilyT>
KOR_FORCEINLINE auto TDeque<ElementT, AllocatorFamilyT>::end() const noexcept -> ConstIteratorType
{
	return ConstIteratorType(*this, GetNum());
}
