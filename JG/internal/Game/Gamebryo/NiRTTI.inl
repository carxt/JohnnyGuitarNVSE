#pragma once

#include "NiRTTI.hpp"

// GAME - 0xA7B610
inline constexpr NiRTTI::NiRTTI(const char* apName, const NiRTTI* const apBase) : m_pcName(apName), m_pkBaseRTTI(apBase) {}

inline constexpr NiRTTI::NiRTTI(const char* apName, const NiRTTI& arBase) : m_pcName(apName), m_pkBaseRTTI(&arBase) {}

// GAME - 0xACBB60
inline constexpr const char* NiRTTI::GetName() const {
	return m_pcName;
}

// GAME - 0x726070
inline constexpr const NiRTTI* NiRTTI::GetBase() const {
	return m_pkBaseRTTI;
}

inline constexpr bool NiRTTI::IsKindOf(const NiRTTI* const apRTTI) const {
	for (const NiRTTI* i = this; i; i = i->GetBase()) {
		if (i == apRTTI)
			return true;
	}
	return false;
}

inline constexpr bool NiRTTI::IsExactKindOf(const NiRTTI* const apRTTI) const {
	return this == apRTTI;
}