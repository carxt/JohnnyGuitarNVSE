#pragma once

#include "JGSharedArray.hpp"

inline uint16_t JGSharedArraySmallBase::IncRefCount() {
	return InterlockedIncrement16(&reinterpret_cast<SHORT&>(RefCount));
}

inline uint16_t JGSharedArraySmallBase::DecRefCount() {
	return InterlockedDecrement16(&reinterpret_cast<SHORT&>(RefCount));
}

inline uint32_t JGSharedArrayLargeBase::IncRefCount() {
	return InterlockedIncrement(&RefCount);
}

inline uint32_t JGSharedArrayLargeBase::DecRefCount() {
	return InterlockedDecrement(&RefCount);
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline JGSharedArray<T, PARENT, uniqueItems>::JGSharedArray() {
	pArray = nullptr;
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline JGSharedArray<T, PARENT, uniqueItems>::~JGSharedArray() {
	Clear();
	this->Shared = false;
	this->RefCount = 0;
}

template<class T, class PARENT, bool uniqueItems>
inline T& __fastcall JGSharedArray<T, PARENT, uniqueItems>::At(uint32_t auiIndex) {
	return IsArray() ? pArray[auiIndex] : tValue;
}

template<class T, class PARENT, bool uniqueItems>
inline const T& __fastcall JGSharedArray<T, PARENT, uniqueItems>::At(uint32_t auiIndex) const {
	return IsArray() ? pArray[auiIndex] : tValue;
}

template<class T, class PARENT, bool uniqueItems>
inline T& __fastcall JGSharedArray<T, PARENT, uniqueItems>::operator[](uint32_t auiIndex) {
	return At(auiIndex);
}

template<class T, class PARENT, bool uniqueItems>
inline const T& __fastcall JGSharedArray<T, PARENT, uniqueItems>::operator[](uint32_t auiIndex) const {
	return At(auiIndex);
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline JGSharedArray<T, PARENT, uniqueItems>::Result __fastcall JGSharedArray<T, PARENT, uniqueItems>::Add(const T& arItem) {
	const uint32_t uiCount = GetCount();
	switch (GetType(uiCount)) {
		case Type::EMPTY: [[likely]]
			tValue = arItem;
			this->Count = 1;
			return Result::SUCCESS;
		case Type::SINGLE:
			if constexpr (uniqueItems) {
				if (tValue == arItem)
					return Result::ALREADY_EXISTS;
			}
			break;
		case Type::ARRAY:
			if constexpr (uniqueItems) {
				for (uint32_t i = 0; i < uiCount; ++i) {
					if (pArray[i] == arItem)
						return Result::ALREADY_EXISTS;
				}
			}
			break;
		default:
			std::unreachable();
	}

	const uint32_t uiNewCount = uiCount + 1;
	T* pNewArray = AllocateArray(uiNewCount);
	pNewArray[0] = arItem;

	if (uiCount == 1) [[likely]] {
		pNewArray[1] = std::move(tValue);
	}
	else {
		for (uint32_t i = 0; i < uiCount; ++i) {
			pNewArray[i + 1] = std::move(pArray[i]);
		}

		DeallocateArray(pArray);
	}

	pArray = pNewArray;
	this->Count = uiNewCount;
	return Result::SUCCESS;
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline JGSharedArray<T, PARENT, uniqueItems>::Result __fastcall JGSharedArray<T, PARENT, uniqueItems>::Remove(const T& arItem) {
	const uint32_t uiCount = GetCount();
	switch (GetType(uiCount)) {
		case Type::EMPTY:
			return Result::FAILURE;
		case Type::SINGLE:
			if (tValue == arItem) {
				tValue = nullptr;
				this->Count = 0;

				return Result::SUCCESS;
			}
			return Result::FAILURE;
		case Type::ARRAY:
			for (uint32_t i = 0; i < uiCount; ++i) {
				if (pArray[i] == arItem) {
					pArray[i] = nullptr;

					const uint32_t uiNewCount = uiCount - 1;
					if (uiNewCount == 1) [[likely]] {
						const T strTemp = std::move(pArray[!i]);

						DeallocateArray(pArray);
						pArray = nullptr;

						tValue = std::move(strTemp);
						this->Count = 1;
					}
					else {
						T* pNewArray = AllocateArray(uiNewCount);
						uint32_t k = 0;
						for (uint32_t j = 0; j < uiCount; ++j) {
							if (pArray[j]) {
								pNewArray[k] = std::move(pArray[j]);
								++k;
							}
						}
						DeallocateArray(pArray);

						pArray = pNewArray;
						this->Count = uiNewCount;

						assert(k = uiNewCount);
					}

					return Result::SUCCESS;
				}
			}
			return Result::FAILURE;
		default:
			std::unreachable();
	}
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline bool __fastcall JGSharedArray<T, PARENT, uniqueItems>::Find(const T& arItem) const {
	switch (GetType()) {
		case Type::EMPTY:
			return false;
		case Type::SINGLE:
			return tValue == arItem;
		case Type::ARRAY:
			for (uint32_t i = 0; i < GetCount(); ++i) {
				if (pArray[i] == arItem)
					return true;
			}
			return false;
		default:
			std::unreachable();
	}
}

template<class T, class PARENT, bool uniqueItems>
inline uint32_t JGSharedArray<T, PARENT, uniqueItems>::GetCount() const {
	return this->Count;
}

template<class T, class PARENT, bool uniqueItems>
inline uint32_t JGSharedArray<T, PARENT, uniqueItems>::GetMemoryUsed() const {
	const uint32_t uiCount = GetCount();
	if (uiCount <= 1)
		return sizeof(JGSharedArray);

	return uiCount * sizeof(T) + sizeof(JGSharedArray);
}

template<class T, class PARENT, bool uniqueItems>
inline bool JGSharedArray<T, PARENT, uniqueItems>::IsEmpty() const {
	return GetCount() == 0;
}

template<class T, class PARENT, bool uniqueItems>
inline bool JGSharedArray<T, PARENT, uniqueItems>::IsSingle() const {
	return GetCount() == 1;
}

template<class T, class PARENT, bool uniqueItems>
inline bool JGSharedArray<T, PARENT, uniqueItems>::IsArray() const {
	return GetCount() > 1;
}

template<class T, class PARENT, bool uniqueItems>
inline bool JGSharedArray<T, PARENT, uniqueItems>::IsShared() const {
	return this->Shared;
}

template<class T, class PARENT, bool uniqueItems>
inline void JGSharedArray<T, PARENT, uniqueItems>::MakeShared() {
	this->Shared = true;
}

template<class T, class PARENT, bool uniqueItems>
inline void JGSharedArray<T, PARENT, uniqueItems>::Clear() {
	if (IsArray())
		DeallocateArray(pArray);
	else if (IsSingle())
		tValue = nullptr;
	pArray = nullptr;
	this->Count = 0;
}

template<class T, class PARENT, bool uniqueItems>
inline JGSharedArray<T, PARENT, uniqueItems>::Type JGSharedArray<T, PARENT, uniqueItems>::GetType() const {
	return GetType(GetCount());
}

template<class T, class PARENT, bool uniqueItems>
inline JGSharedArray<T, PARENT, uniqueItems>::Type __fastcall JGSharedArray<T, PARENT, uniqueItems>::GetType(uint32_t auiCount) {
	switch (auiCount) {
		case 0:
			return Type::EMPTY;
		case 1:
			return Type::SINGLE;
		default:
			return Type::ARRAY;
	}
}

template<class T, class PARENT, bool uniqueItems>
inline T* __fastcall JGSharedArray<T, PARENT, uniqueItems>::AllocateArray(uint32_t auiCount) {
	return new T[auiCount];
}

template<class T, class PARENT, bool uniqueItems>
inline void __fastcall JGSharedArray<T, PARENT, uniqueItems>::DeallocateArray(T* apArray) {
	delete[] apArray;
}

template<class T, class PARENT, bool uniqueItems>
inline uint32_t JGSharedArray<T, PARENT, uniqueItems>::GetRefCount() const {
	return this->RefCount;
}

template<class T, class PARENT, bool uniqueItems>
inline void JGSharedArray<T, PARENT, uniqueItems>::IncRefCount() {
	PARENT::IncRefCount();
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline void JGSharedArray<T, PARENT, uniqueItems>::DecRefCount() {
	if (!PARENT::DecRefCount())
		delete this;
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline bool __fastcall JGSharedArray<T, PARENT, uniqueItems>::IsEqual(const JGSharedArray* apOther) const {
	if (!apOther)
		return false;
	
	if (this == apOther)
		return true;

	if (this->Count != apOther->Count)
		return false;

	if (IsSingle()) {
		return tValue == apOther->tValue;
	}
	else if (IsArray()) {
		for (uint32_t i = 0; i < GetCount(); ++i) {
			if (pArray[i] != apOther->pArray[i])
				return false;
		}
	}
	return true;
}

template<class T, class PARENT, bool uniqueItems>
SPEC_NOINLINE inline JGSharedArray<T, PARENT, uniqueItems>* JGSharedArray<T, PARENT, uniqueItems>::CreateCopy() const {
	auto pNew = new JGSharedArray();
	pNew->Count = this->Count;
	if (IsEmpty()) {
		return pNew;
	}
	else if (IsSingle()) {
		pNew->tValue = tValue;
	}
	else if (IsArray()) {
		pNew->pArray = AllocateArray(this->Count);
		for (uint32_t i = 0; i < this->Count; ++i) {
			pNew->pArray[i] = pArray[i];
		}
	}
	return pNew;
}

template<class T, class PARENT, bool uniqueItems>
template<bool ignoreSingle, typename FUNC>
inline bool __fastcall JGSharedArray<T, PARENT, uniqueItems>::ForEach(FUNC&& func) const {
	const uint32_t uiCount = GetCount();
	if (uiCount == 0)
		return false;
	else if (uiCount == 1) {
		if constexpr (ignoreSingle) {
			return false;
		}
		else {
			return func(tValue);
		}
	}
	else {
		T* pIter = pArray;
		T* const pEnd = &pArray[uiCount];
		while (pIter != pEnd) {
			if (func(*pIter++))
				return true;
		}
		return false;
	}
};