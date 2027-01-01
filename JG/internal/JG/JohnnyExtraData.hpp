#pragma once

#include "ExtraData/JGExtraData.hpp"
#include "ExtraData/JGLeveledItemBase.hpp"
#include "ExtraData/JGKeywordsData.hpp"
#ifdef GAME
#include "ExtraData/JGExtraEmittanceSource.hpp"
#include "ExtraData/JGTopicInfoExtra.hpp"
#include "ExtraData/JGExtraLOD.hpp"
#include "ExtraData/JGExtraMapMarkerIcon.hpp"
#endif

namespace JohnnyExtraData {

	SPEC_NOINLINE void __fastcall Init(NVSEDataInterface* apNVSEData);

}