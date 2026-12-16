#pragma once

#include "NiTransform.hpp"
#include "NiPlane.hpp"
#include "Bethesda/BSMemObject.hpp"

class SPEC_EMPTY_BASES NiBound : public BSMemObject {
public:
	constexpr NiBound() noexcept;
	constexpr NiBound(const NiPoint3& arCenter, float afRadius) noexcept;

	NiPoint3	m_kCenter;
	union {
		int32_t		m_iRadius;
		float		m_fRadius;
	};

	constexpr void operator=(const NiBound& arOther) noexcept;
	constexpr bool operator==(const NiBound& arOther) const noexcept;

	constexpr const NiPoint3& GetCenter() const noexcept;
	constexpr void SetCenter(float afX, float afY, float afZ) noexcept;
	constexpr void SetCenter(const NiPoint3& arCenter) noexcept;

	constexpr float GetRadius() const noexcept;
	constexpr void SetRadius(float afRadius) noexcept;
	constexpr void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius) noexcept;

	constexpr NiPlane::Side WhichSide(const NiPlane& arPlane) const noexcept;

	void Merge(const NiBound* apBound) noexcept;

	void ComputeFromData(uint32_t aiVertexCount, const NiPoint3* apVertexArray) noexcept;

	void Update(const NiTransform& arTransform) noexcept;
	void Update(const NiBound& arBound, const NiTransform& arTransform) noexcept;

	constexpr bool IsPointWithin(const NiPoint3& arPoint) const noexcept;
	constexpr bool IsBoundWithin(const NiBound& arBound) const noexcept;
};

#include "NiBound.inl"

ASSERT_SIZE(NiBound, 0x10);