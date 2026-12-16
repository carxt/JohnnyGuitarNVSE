#pragma once

#include "NiFrustum.hpp"

// GAME - 0xA71B70
inline constexpr NiFrustum::NiFrustum(bool abOrtho) : m_bOrtho(abOrtho) {};

// GAME - 0xA71B80
inline constexpr NiFrustum::NiFrustum(float afLeft, float afRight, float afTop, float afBottom, float afNear, float afFar, bool abOrtho)
	: m_fLeft(afLeft), m_fRight(afRight), m_fTop(afTop), m_fBottom(afBottom), m_fNear(afNear), m_fFar(afFar), m_bOrtho(abOrtho) {}
