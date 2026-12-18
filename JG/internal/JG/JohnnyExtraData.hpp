#pragma once

#include "ExtraData/JGExtraData.hpp"
#include "ExtraData/JGLeveledItemBase.hpp"
#ifdef GAME
#include "ExtraData/JGExtraEmittanceSource.hpp"
#include "ExtraData/JGTopicInfoExtra.hpp"
#endif

namespace JohnnyExtraData {

	SPEC_NOINLINE void __fastcall Init(NVSEDataInterface* apNVSEData);

}