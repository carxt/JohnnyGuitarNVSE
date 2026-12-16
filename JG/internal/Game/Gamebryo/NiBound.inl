#pragma once

#include "NiBound.hpp"

// GAME - 0x6240D0
inline constexpr NiBound::NiBound() noexcept {}

inline constexpr NiBound::NiBound(const NiPoint3& arCenter, float afRadius) noexcept : m_kCenter(arCenter), m_fRadius(afRadius) {}

// GAME - 0x4A5250
inline constexpr void NiBound::operator=(const NiBound& arOther) noexcept {
	SetCenterAndRadius(arOther.m_kCenter, arOther.m_fRadius);
}

// GAME - 0xA92660
inline constexpr bool NiBound::operator==(const NiBound& arOther) const noexcept {
	return m_kCenter == arOther.m_kCenter && m_fRadius == arOther.m_fRadius;
}

// GAME - 0x6815C0
inline constexpr const NiPoint3& NiBound::GetCenter() const noexcept {
	return m_kCenter;
}

// GAME - 0x6397F0
inline constexpr void NiBound::SetCenter(float afX, float afY, float afZ) noexcept {
	m_kCenter = NiPoint3(afX, afY, afZ);
}

// GAME - 0x98DDD0
inline constexpr void NiBound::SetCenter(const NiPoint3& arCenter) noexcept {
	m_kCenter = arCenter;
}

// GAME - 0x84D030
inline constexpr float NiBound::GetRadius() const noexcept {
	return m_fRadius;
}

// GAME - 0x63F790
inline constexpr void NiBound::SetRadius(float afRadius) noexcept {
	m_fRadius = afRadius;
}

// GAME - 0x4A51D0
inline constexpr void NiBound::SetCenterAndRadius(const NiPoint3& arCenter, float afRadius) noexcept {
	m_kCenter = arCenter;
	m_fRadius = afRadius;
}

// GAME - 0x4B6100
// GECK - 0x523060
inline constexpr NiPlane::Side NiBound::WhichSide(const NiPlane& arPlane) const noexcept {
	float fDistance = arPlane.Distance(m_kCenter);
	return (fDistance > -m_fRadius) ? static_cast<NiPlane::Side>(m_fRadius <= fDistance) : NiPlane::Side::NEGATIVE;
}

inline constexpr bool NiBound::IsPointWithin(const NiPoint3& arPoint) const noexcept {
	float fDistance = m_kCenter.Distance(arPoint);
	return fDistance <= m_fRadius;
}

inline constexpr bool NiBound::IsBoundWithin(const NiBound& arBound) const noexcept {
	float fDistance = m_kCenter.Distance(arBound.m_kCenter) + arBound.m_fRadius;
	return fDistance <= m_fRadius;
}
