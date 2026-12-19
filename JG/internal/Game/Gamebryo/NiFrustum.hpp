#pragma once

class NiFrustum {
public:
	constexpr NiFrustum(bool abOrtho = false);
	constexpr NiFrustum(float afLeft, float afRight, float afTop, float afBottom, float afNear, float afFar, bool abOrtho = false);

	float	m_fLeft;
	float	m_fRight;
	float	m_fTop;
	float	m_fBottom;
	float	m_fNear;
	float	m_fFar;
	bool	m_bOrtho;
};

#include "NiFrustum.inl"

ASSERT_SIZE(NiFrustum, 0x1C);