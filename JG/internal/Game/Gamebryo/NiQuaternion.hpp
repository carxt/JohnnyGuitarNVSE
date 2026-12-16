#pragma once

#include "Bethesda/BSMemObject.hpp"

class NiPoint3;
class NiMatrix3;

class SPEC_EMPTY_BASES NiQuaternion : public BSMemObject {
public:
	constexpr NiQuaternion() noexcept;
	constexpr NiQuaternion(float afW, float afX, float afY, float afZ) noexcept;
	NiQuaternion(float afAngle, const NiPoint3& arAxis) noexcept;

	float m_fW;
	float m_fX;
	float m_fY;
	float m_fZ;

	static const NiQuaternion ZERO;
	static const NiQuaternion IDENTITY;

	constexpr explicit operator float*() noexcept;

	constexpr bool operator==(const NiQuaternion& arOther) const noexcept;

	constexpr NiQuaternion operator-() const noexcept;

	constexpr NiQuaternion operator+(const NiQuaternion& arOther) const noexcept;
	constexpr NiQuaternion operator-(const NiQuaternion& arOther) const noexcept;
	constexpr NiQuaternion operator*(const NiQuaternion& arOther) const noexcept;

	constexpr NiQuaternion operator*(float afVal) const noexcept;
	constexpr NiQuaternion operator/(float afVal) const noexcept;

	constexpr NiQuaternion& operator+=(const NiQuaternion& arOther) noexcept;
	constexpr NiQuaternion& operator-=(const NiQuaternion& arOther) noexcept;

	constexpr NiQuaternion& operator*=(float afVal) noexcept;

	constexpr NiQuaternion& operator/=(float afVal) noexcept;

	constexpr friend NiQuaternion operator*(float afVal, const NiQuaternion& arOther) noexcept;

	constexpr NiQuaternion& operator=(const NiQuaternion& arOther) noexcept;
	constexpr NiQuaternion& operator=(float afVal) noexcept;

	void Snap() noexcept;

	void Normalize() noexcept;

	void FastNormalize() noexcept;

	void ToAngleAxis(float& afAngle, NiPoint3& arAxis) const noexcept;

	void FromAngleAxis(float afAngle, const NiPoint3& arAxis) noexcept;

	void ToRotation(NiMatrix3& arMatrix) const noexcept;

	void FromRotation(const NiMatrix3& arMatrix) noexcept;

	void Slerp(float afT, const NiQuaternion& arA, const NiQuaternion& arB) noexcept;
};

ASSERT_SIZE(NiQuaternion, 0x10);

#include "NiQuaternion.inl"