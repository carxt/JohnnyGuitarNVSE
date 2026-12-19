#pragma once

#include "Bethesda/BSEnums.hpp"

class TESTopicInfo;
class TESIdleForm;

namespace DialogueResponseOverride {

	void Install();

	bool __fastcall Set(TESTopicInfo* apInfo, uint32_t auiResponseID, DIALOGUE_EMOTION aeEmotion, uint32_t auiEmotionValue, TESIdleForm* apSpeakerIdle, TESIdleForm* apListenerIdle, uint32_t auiFlags);
	
	bool __fastcall Remove(TESTopicInfo* apInfo, uint32_t auiResponseID);

	uint32_t __fastcall GetResponseAmount(const TESTopicInfo* apInfo);
};