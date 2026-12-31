// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once // silence tooling

template<typename ElementT, typename AllocatorFamilyT>
constexpr TDeque<ElementT, AllocatorFamilyT>::TDeque() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
constexpr TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
consteval TDeque<ElementT, AllocatorFamilyT>::TDeque(Init::SConstEval) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>::TDeque(const TDeque& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>::TDeque(TDeque&& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>::TDeque(const ILType& list) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator, const ILType& list) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>::TDeque(const ElementType* data, SizeType num) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator, const ElementType* data, SizeType num) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
template<usize N>
TDeque<ElementT, AllocatorFamilyT>::TDeque(const ElementType(& data)[N]) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
template<usize N>
TDeque<ElementT, AllocatorFamilyT>::TDeque(AllocatorType&& allocator, const ElementType(& data)[N]) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>::~TDeque() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>& TDeque<ElementT, AllocatorFamilyT>::operator=(const TDeque& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>& TDeque<ElementT, AllocatorFamilyT>::operator=(TDeque&& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
TDeque<ElementT, AllocatorFamilyT>& TDeque<ElementT, AllocatorFamilyT>::operator=(const ILType& list) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
bool TDeque<ElementT, AllocatorFamilyT>::operator==(const TDeque& other) const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
bool TDeque<ElementT, AllocatorFamilyT>::operator!=(const TDeque& other) const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType& TDeque<ElementT, AllocatorFamilyT>::operator[](SizeType idx) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
const typename TDeque<ElementT, AllocatorFamilyT>::ElementType& TDeque<ElementT, AllocatorFamilyT>::operator[](SizeType idx) const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::AllocatorType& TDeque<ElementT, AllocatorFamilyT>::GetAllocator() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
const typename TDeque<ElementT, AllocatorFamilyT>::AllocatorType& TDeque<ElementT, AllocatorFamilyT>::GetAllocator() const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::GetNum() const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::GetReservedNum() const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
bool TDeque<ElementT, AllocatorFamilyT>::IsEmpty() const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
bool TDeque<ElementT, AllocatorFamilyT>::IsValidIndex(SizeType idx) const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType* TDeque<ElementT, AllocatorFamilyT>::GetAt(SizeType idx) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
const typename TDeque<ElementT, AllocatorFamilyT>::ElementType* TDeque<ElementT, AllocatorFamilyT>::GetAt(SizeType idx) const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType* TDeque<ElementT, AllocatorFamilyT>::GetFirst() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
const typename TDeque<ElementT, AllocatorFamilyT>::ElementType* TDeque<ElementT, AllocatorFamilyT>::GetFirst() const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType* TDeque<ElementT, AllocatorFamilyT>::GetLast() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
const typename TDeque<ElementT, AllocatorFamilyT>::ElementType* TDeque<ElementT, AllocatorFamilyT>::GetLast() const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
void TDeque<ElementT, AllocatorFamilyT>::Reserve(SizeType num) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
void TDeque<ElementT, AllocatorFamilyT>::ReserveExact(SizeType num) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
void TDeque<ElementT, AllocatorFamilyT>::ShrinkToFit() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
void TDeque<ElementT, AllocatorFamilyT>::Reset() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
void TDeque<ElementT, AllocatorFamilyT>::Empty() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::AddFront(const ElementType& val) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::AddFront(ElementType&& val) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::AddBack(const ElementType& val) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::AddBack(ElementType&& val) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename ... ArgTypes>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType& TDeque<ElementT, AllocatorFamilyT>::EmplaceFront(ArgTypes&&... args) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
template<typename ... ArgTypes>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType& TDeque<ElementT, AllocatorFamilyT>::EmplaceBack(ArgTypes&&... args) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
void TDeque<ElementT, AllocatorFamilyT>::RemoveFront() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
void TDeque<ElementT, AllocatorFamilyT>::RemoveBack() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType TDeque<ElementT, AllocatorFamilyT>::RemoveFront_GetCopy() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ElementType TDeque<ElementT, AllocatorFamilyT>::RemoveBack_GetCopy() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
bool TDeque<ElementT, AllocatorFamilyT>::TryRemoveFront(ElementType* out) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
bool TDeque<ElementT, AllocatorFamilyT>::TryRemoveBack(ElementType* out) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Append(const TDeque& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Append(TDeque&& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Append(const ILType& list) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Append(const ElementType* data, SizeType num) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Prepend(const TDeque& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Prepend(TDeque&& other) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Prepend(const ILType& list) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::SizeType TDeque<ElementT, AllocatorFamilyT>::Prepend(const ElementType* data, SizeType num) noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::IteratorType TDeque<ElementT, AllocatorFamilyT>::begin() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ConstIteratorType TDeque<ElementT, AllocatorFamilyT>::begin() const noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::IteratorType TDeque<ElementT, AllocatorFamilyT>::end() noexcept
{
}

template<typename ElementT, typename AllocatorFamilyT>
typename TDeque<ElementT, AllocatorFamilyT>::ConstIteratorType TDeque<ElementT, AllocatorFamilyT>::end() const noexcept
{
}