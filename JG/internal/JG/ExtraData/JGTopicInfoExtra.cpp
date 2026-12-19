#include "JGTopicInfoExtra.hpp"

#include "Bethesda/TESResponse.hpp"
#include <Bethesda/AutoMemContext.hpp>

SPEC_NOINLINE uint32_t __fastcall JGTopicInfoExtra::GetOverrideCount() const {
	return spOverrides ? spOverrides->size() : 0;
}

SPEC_NOINLINE bool __fastcall JGTopicInfoExtra::GetOverride(uint32_t auiID, Override& arOverride) const {
	if (!spOverrides)
		return false;

	auto it = spOverrides->find(auiID);
	if (it == spOverrides->end())
		return false;

	arOverride = it->second;
	return true;
}

SPEC_NOINLINE bool __fastcall JGTopicInfoExtra::SetOverride(uint32_t auiID, const Override& arOverride) {
	if (!spOverrides)
		spOverrides = std::make_unique<std::map<uint32_t, Override>>();

	spOverrides->insert_or_assign(auiID, arOverride);
	return true;
}

SPEC_NOINLINE bool __fastcall JGTopicInfoExtra::RemoveOverride(uint32_t auiID) {
	if (spOverrides)
		spOverrides->erase(auiID);
	return true;
}

SPEC_NOINLINE uint32_t __fastcall JGTopicInfoExtra::GetCachedResponseCount() const {
#if JG_USE_RESPONSE_CACHE
	if (spCachedResponses)
		return spCachedResponses->size();
#endif
	return 0;
}

SPEC_NOINLINE bool __fastcall JGTopicInfoExtra::GetCachedResponse(uint32_t auiID, CachedResponse& arResponse) const {
#if JG_USE_RESPONSE_CACHE
	if (!spCachedResponses)
		return false;

	auto it = spCachedResponses->find(auiID);
	if (it == spCachedResponses->end())
		return false;

	arResponse = it->second;
	return true;
#else
	return false;
#endif
}

SPEC_NOINLINE bool __fastcall JGTopicInfoExtra::SetCachedResponse(uint32_t auiID, const CachedResponse& arResponse) {
#if JG_USE_RESPONSE_CACHE
	if (!spCachedResponses)
		spCachedResponses = std::make_unique<std::map<uint32_t, CachedResponse>>();

	spCachedResponses->insert_or_assign(auiID, arResponse);
	return true;
#else
	return false;
#endif
}

SPEC_NOINLINE bool __fastcall JGTopicInfoExtra::RemoveCachedResponse(uint32_t auiID) {
#if JG_USE_RESPONSE_CACHE
	if (!spCachedResponses)
		spCachedResponses->erase(auiID);
	return true;
#else
	return false;
#endif
}

JGTopicInfoExtra::CachedResponse::CachedResponse(const TESResponse& arResponse) {
	eEmotion = arResponse.GetEmotion();
	uiEmotionValue = arResponse.GetEmotionValue();
	bUseEmotion = arResponse.GetUseEmotion();
	ucResponseID = arResponse.GetResponseID();
	pSpeakerIdle = arResponse.GetSpeakerIdle();
	pListenerIdle = arResponse.GetListenerIdle();
	pVoiceSound = arResponse.GetVoiceSound();
	pTopic = arResponse.GetData()->pTopic;
	strText = arResponse.GetResponseText();
}
