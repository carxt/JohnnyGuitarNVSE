#pragma once

#include "Bethesda/BSMemObject.hpp"

class SPEC_EMPTY_BASES NiRTTI : public BSMemObject {
public:
	constexpr NiRTTI(const char* apName, const NiRTTI* const apBase);
	constexpr NiRTTI(const char* apName, const NiRTTI& arBase);

	const char*		m_pcName;
	const NiRTTI*	m_pkBaseRTTI;

	constexpr const char* GetName() const;

	constexpr const NiRTTI* GetBase() const;

	constexpr bool IsKindOf(const NiRTTI* const apRTTI) const;

	template <typename T>
	constexpr bool IsKindOf() const { return IsKindOf(&T::ms_RTTI);  }

	constexpr bool IsExactKindOf(const NiRTTI* const apRTTI) const;

	template <typename T>
	constexpr bool IsExactKindOf() const { return IsExactKindOf(&T::ms_RTTI); }
};

#include "NiRTTI.inl"

ASSERT_SIZE(NiRTTI, 0x8);

#define NIRTTI_ROOT(name) \
    static inline const NiRTTI ms_RTTI = { #name, nullptr };

#define NIRTTI_DEF(name, baseName) \
    static inline const NiRTTI ms_RTTI = { #name, baseName##::ms_RTTI };

#define NIRTTI_GET(name) \
	inline const NiRTTI* _GetRTTI() { return &name##::ms_RTTI; }

#define NIRTTI_NEW(name, baseName) \
	NIRTTI_DEF(name, baseName) \
	NIRTTI_GET(name)

#define NIRTTI_ADDRESS(address) \
	static constexpr AddressPtr<NiRTTI, address> const ms_RTTI;