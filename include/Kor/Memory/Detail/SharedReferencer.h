// Copyright Jan Kristian Fisera. All Rights Reserved.
// Licensed under the MIT License. See LICENSE in the repository root.

#pragma once

#include "Kor/Memory/Minimal.h"

#include "Kor/Utility/Assert.h"
#include "Kor/Utility/Invoke.h"

KOR_NAMESPACE_BEGIN

namespace Detail
{
	struct SNullType {};

	class CReferencerBase
	{
	public:
		virtual ~CReferencerBase() noexcept = default;

		// Getters
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE bool HasAnyReference() const noexcept { return _sharedNum + _weakCount > 0; }
		KOR_FORCEINLINE uint16 GetSharedNum() const noexcept { return _sharedNum; }
		KOR_FORCEINLINE uint16 GetWeakCount() const noexcept { return _weakCount; }

		template<typename T>
		KOR_FORCEINLINE T* GetObject() const noexcept { return static_cast<T*>(GetObjectImpl()); }

		KOR_FORCEINLINE bool HasObject() const noexcept { return GetObjectImpl() != nullptr; }

		// Setters [Add]
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE void AddShared() noexcept
		{
			KOR_ASSERT(_sharedNum < UINT16_MAX);
			++_sharedNum;
		}

		KOR_FORCEINLINE void AddWeak() noexcept
		{
			KOR_ASSERT(_weakCount < UINT16_MAX); // overflow
			++_weakCount;
		}

		// Setters [REMOVE]
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE void RemoveShared() noexcept
		{
			KOR_ASSERT(_sharedNum > 0); // underflow
			if(_sharedNum == 1) DeconstructObjectImpl();
			--_sharedNum;
		}

		KOR_FORCEINLINE void RemoveWeak() noexcept
		{
			KOR_ASSERT(_weakCount > 0); // underflow
			--_weakCount;
		}

	protected:

		virtual void* GetObjectImpl() const noexcept = 0;
		virtual void DeconstructObjectImpl() noexcept = 0;

		uint16 _sharedNum = 0;
		uint16 _weakCount = 0;
	};

	template<typename T, typename DeleterT>
	class TCustomReferencer : public CReferencerBase
	{
	public:
		// Typedefs
		// -------------------------------------------------------------------------

		typedef T ObjectType;
		typedef DeleterT DeleterType;

		// Constructors
		// -------------------------------------------------------------------------

		TCustomReferencer() = delete;

		template<typename OtherDeleterT>
		KOR_FORCEINLINE TCustomReferencer(ObjectType* object, OtherDeleterT&& deleter) KOR_NOEXCEPT_EXPR(DeleterType(MoveIfPossible(deleter)))
			: CReferencerBase()
			, _object(object)
			, _deleter(MoveIfPossible(deleter))
		{}

		virtual ~TCustomReferencer() noexcept override {	DestructObjectImpl(); }

	protected:

		// ~BEGIN CReferencerBase interface
		KOR_FORCEINLINE virtual void* GetObjectImpl() const noexcept override { return _object; }
		KOR_FORCEINLINE virtual void DeconstructObjectImpl() noexcept override { DestructObjectImpl(); }
		// ~END CReferencerBase interface

	private: // Fields
		void DestructObjectImpl() noexcept
		{
			if(_object)
			{
				Invoke(_deleter, _object);
				_object = nullptr;
			}
		}

		ObjectType* _object;
		DeleterType _deleter;
	};

	template<typename ObjectT>
	void DefaultDeleteObjectFunc(ObjectT* obj) noexcept
	{
		delete obj;
	}

	template<typename ObjectType, typename DeleterType>
	KOR_FORCEINLINE static CReferencerBase* NewCustomReferencerWithDeleter(ObjectType* obj, DeleterType&& deleter)
	{
		return new TCustomReferencer<ObjectType, DeleterType>(obj, MoveIfPossible(deleter));
	}

	template<typename ObjectType>
	KOR_FORCEINLINE_DEBUG static CReferencerBase* NewCustomReferencer(ObjectType* obj)
	{
		return NewCustomReferencerWithDeleter(obj, &DefaultDeleteObjectFunc<ObjectType>);
	}

	KOR_FORCEINLINE static void DeleteReferencer(CReferencerBase* referencer) noexcept
	{
		delete referencer;
	}

	// Contains helper methods for referencer
	// * Should be used Detailly
	// * Handles even deconstruction of referencer
	class CReferencerProxy
	{
	public:
		// Constructors
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE CReferencerProxy(CReferencerBase* InReferencer) noexcept
			: _inner(InReferencer)
		{}

		// Compare operators
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE bool operator==(const CReferencerProxy& other) const noexcept { return _inner == other._inner; }
		KOR_FORCEINLINE bool operator!=(const CReferencerProxy& other) const noexcept { return !operator==(other); }

		// Pointer operators
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE CReferencerBase* operator->() noexcept { return Get(); }
		KOR_FORCEINLINE const CReferencerBase* operator->() const noexcept { return Get(); }

		KOR_FORCEINLINE CReferencerBase& operator*() noexcept { return *Get(); }
		KOR_FORCEINLINE const CReferencerBase& operator*() const noexcept { return *Get(); }

		// Checkers
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE bool IsValid() const noexcept { return _inner != nullptr; }
		KOR_FORCEINLINE bool IsUnique() const noexcept { return _inner != nullptr && _inner->GetSharedNum() == 1; }
		KOR_FORCEINLINE bool IsSafeToDereference() const noexcept { return _inner != nullptr && _inner->GetSharedNum() > 0; }

		// Getters
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE CReferencerBase* Get() const noexcept { return _inner; }

		// Setters
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE void Set(CReferencerBase* referencer) noexcept { _inner = referencer; }

		// Helper methods [Add]
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE void AddShared() noexcept
		{
			if(!IsValid()) return;

			_inner->AddShared();
		}

		KOR_FORCEINLINE void AddWeak() noexcept
		{
			if(!IsValid()) return;

			_inner->AddWeak();
		}

		// Helper methods [Remove]
		// -------------------------------------------------------------------------

		KOR_FORCEINLINE void RemoveShared() noexcept
		{
			if(!IsValid()) return;

			_inner->RemoveShared();
			if(!_inner->HasAnyReference())
			{
				DeleteReferencer(_inner);
				_inner = nullptr;
			}
		}

		KOR_FORCEINLINE void RemoveWeak() noexcept
		{
			if(!IsValid()) return;

			_inner->RemoveWeak();
			if (!_inner->HasAnyReference())
			{
				DeleteReferencer(_inner);
				_inner = nullptr;
			}
		}

	private:

		CReferencerBase* _inner = nullptr;
	};
}

KOR_NAMESPACE_END