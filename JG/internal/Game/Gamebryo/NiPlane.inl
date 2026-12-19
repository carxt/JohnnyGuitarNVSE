#pragma once

#include "NiPlane.hpp"

// GAME - 0xA69940
inline constexpr NiPlane::NiPlane() noexcept : m_kNormal(NiPoint3::ZERO), m_fConstant(0.f) {}

// GAME - 0xA69970
inline constexpr NiPlane::NiPlane(const NiPoint3& arNormal, float afConstant) noexcept : m_kNormal(arNormal), m_fConstant(afConstant) {}

// GAME - 0x4B6160
inline constexpr float NiPlane::Distance(const NiPoint3& arPoint) const noexcept {
	return m_kNormal * arPoint - m_fConstant;
}

// GAME - 0x49DA80
// GECK - 0x5120B0
inline constexpr NiPlane::Side NiPlane::WhichSide(const NiPoint3& arPoint) const noexcept {
	const float fDistance = m_kNormal.Dot(arPoint) - m_fConstant;
	if (fDistance >= 0.f)
		return static_cast<Side>(fDistance > 0.f);
	else
		return Side::NEGATIVE;
}