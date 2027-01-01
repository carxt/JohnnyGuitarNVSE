#pragma once

#include "Bethesda/BSMemObject.hpp"

class SPEC_EMPTY_BASES JGSharedArraySmallBase : public BSMemObject {
public:
	uint16_t	Count		: 15	= 0;
	uint16_t	Shared		: 1		= 0;
	uint16_t	RefCount			= 0;

protected:
	inline uint16_t IncRefCount();
	inline uint16_t DecRefCount();
};

class SPEC_EMPTY_BASES JGSharedArrayLargeBase : public BSMemObject {
public:
	uint32_t	Count		: 31	= 0;
	uint32_t	Shared		: 1		= 0;
	uint32_t	RefCount			= 0;

protected:
	inline uint32_t IncRefCount();
	inline uint32_t DecRefCount();
};

template<class T, class PARENT, bool uniqueItems = true>
class SPEC_EMPTY_BASES JGSharedArray : public PARENT {
public:
	JGSharedArray();
	~JGSharedArray();

	enum class Result : int8_t {
		ALREADY_EXISTS	= -1,
		FAILURE			= 0,
		SUCCESS			= 1,
		SUCCESS_ALIASED = 2,
	};

	enum class Type : uint32_t {
		EMPTY = 0,
		SINGLE,
		ARRAY,
	};

	union {
		T	tValue;
		T*	pArray;
	};

	T& __fastcall At(uint32_t auiIndex);
	const T& __fastcall At(uint32_t auiIndex) const;

	T& __fastcall operator[](uint32_t auiIndex);
	const T& __fastcall operator[](uint32_t auiIndex) const;

	Result __fastcall Add(const T& arItem);

	Result __fastcall Remove(const T& arItem);

	bool __fastcall Find(const T& arItem) const;

	uint32_t GetCount() const;

	uint32_t GetMemoryUsed() const;

	bool IsEmpty() const;

	bool IsSingle() const;

	bool IsArray() const;

	bool IsShared() const;

	void MakeShared();

	void Clear();

	bool __fastcall IsEqual(const JGSharedArray* apOther) const;

	[[nodiscard]] JGSharedArray* CreateCopy() const;

	uint32_t GetRefCount() const;
	void IncRefCount();
	void DecRefCount();

	template <bool ignoreSingle = false, typename FUNC>
	bool __fastcall ForEach(FUNC&& func) const;

protected:
	Type GetType() const;
	static Type __fastcall GetType(uint32_t auiCount);

	static T* __fastcall AllocateArray(uint32_t auiCount);
	static void __fastcall DeallocateArray(T* apArray);
};

#include "JGSharedArray.inl"

template<class T>
using JGSmallSharedArray = JGSharedArray<T, JGSharedArraySmallBase>;

template<class T>
using JGLargeSharedArray = JGSharedArray<T, JGSharedArrayLargeBase>;