#pragma once

#include "NiPoint3.hpp"

class NiPlane {
public:
	constexpr NiPlane() noexcept;
	constexpr NiPlane(const NiPoint3& arNormal, float afConstant) noexcept;
	NiPlane(const NiPoint3& arNormal, const NiPoint3& arPoint) noexcept;
	NiPlane(const NiPoint3& arPoint0, const NiPoint3& arPoint1, const NiPoint3& arPoint2) noexcept;

	struct _Side {
		enum Side : uint32_t {
			NONE		= 0,
			POSITIVE	= 1,
			NEGATIVE	= 2,
		};
	};
	using Side = _Side::Side;

	NiPoint3	m_kNormal;
	float		m_fConstant;

	constexpr float Distance(const NiPoint3& arPoint) const noexcept;

	constexpr Side WhichSide(const NiPoint3& arPoint) const noexcept;
};

#include "NiPlane.inl"

ASSERT_SIZE(NiPlane, 0x10);