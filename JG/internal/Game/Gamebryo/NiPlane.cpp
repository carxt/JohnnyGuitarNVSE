#include "NiPlane.hpp"

// GAME - 0xA69990
NiPlane::NiPlane(const NiPoint3& arNormal, const NiPoint3& arPoint) noexcept : m_kNormal(arNormal), m_fConstant(arNormal.Dot(arPoint)) {}

// GAME - 0xA699D0
NiPlane::NiPlane(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) noexcept {
	const NiPoint3 kDiff1 = arPoint1 - arPoint0;
	const NiPoint3 kDiff2 = arPoint2 - arPoint1;
	m_kNormal = kDiff1.UnitCross(kDiff2);
	m_fConstant = m_kNormal * arPoint0;
}