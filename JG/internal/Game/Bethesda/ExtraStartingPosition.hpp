#pragma once

#include "BSExtraData.hpp"
#include "Gamebryo/NiPoint3.hpp"

class ExtraStartingPosition : public BSExtraData {
public:
	ExtraStartingPosition();
	~ExtraStartingPosition();

	NiPoint3 kPos;
	NiPoint3 kRot;

	BSEXTRA_TYPE(ExtraStartingPosition);
};

ASSERT_SIZE(ExtraStartingPosition, 0x24);