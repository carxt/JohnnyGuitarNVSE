#pragma once

#include "Bethesda/BSMemObject.hpp"

template <class T> 
class SPEC_EMPTY_BASES NiRect : public BSMemObject {
public:
	constexpr NiRect(T aLeft = T(0), T aRight = T(0), T aTop = T(0), T aBottom = T(0)) :
		m_left(aLeft), m_right(aRight), m_top(aTop), m_bottom(aBottom) {}

	T m_left;
	T m_right;
	T m_top;
	T m_bottom;
};

ASSERT_SIZE(NiRect<float>, 0x10);