#pragma once

#include "Bethesda/BSMemObject.hpp"

template <class T>
class SPEC_EMPTY_BASES NiPointer : public BSMemObject {
public:
	// GAME - 0x6694E0
	constexpr NiPointer() : m_pObject(nullptr) {}

	// GAME - 0x559A40
	NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	
	// GAME - 0x45CEC0
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

	T* m_pObject;

	// GAME - 0x559450
	constexpr operator T*() const { return m_pObject; }
	constexpr T& operator*() const { return *m_pObject; }
	constexpr T* operator->() const { return m_pObject; }

	// GAME - 0xC46270, 0xA5F860
	NiPointer<T>& operator=(const NiPointer& arOther) {
		if (m_pObject != arOther.m_pObject) {
			if (m_pObject)
				m_pObject->DecRefCount();
			m_pObject = arOther.m_pObject;
			if (m_pObject)
				m_pObject->IncRefCount();
		}
		return *this;
	}

	// GAME - 0x66B0D0
	NiPointer<T>& operator=(T* apObject) {
		if (m_pObject != apObject) {
			if (m_pObject)
				m_pObject->DecRefCount();
			m_pObject = apObject;
			if (m_pObject)
				m_pObject->IncRefCount();
		}
		return *this;
	}

	// GAME - 0x822510
	constexpr bool operator==(T* apObject) const { return m_pObject == apObject; }

	constexpr bool operator==(const NiPointer& arOther) const { return m_pObject == arOther.m_pObject; }

	// GAME - 0x52AA80
	constexpr operator bool() const { return m_pObject != nullptr; }
};

#define NiSmartPointer(className) \
    class className; \
    using className##Ptr = NiPointer<className>;