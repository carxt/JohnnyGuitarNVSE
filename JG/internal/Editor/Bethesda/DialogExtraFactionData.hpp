#pragma once

#include "Bethesda/BSExtraData.hpp"

class FactionRankData;

class DialogExtraFactionData : public BSExtraData {
public:
	FactionRankData*	pRank;
	uint32_t			uiRankIndex;

	BSEXTRA_TYPE(DialogExtraFactionData);
};

ASSERT_SIZE(DialogExtraFactionData, 0x14);