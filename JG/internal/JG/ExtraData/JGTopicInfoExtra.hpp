#pragma once

#include <nvse/FormExtraData.hpp>

#include "Bethesda/BSEnums.hpp"

#include <memory>
#include <map>

class TESIdleForm;
class TESResponse;

#define JG_USE_RESPONSE_CACHE 0

class JGTopicInfoExtra final : public NVSE::FormExtraData {
public:
	NVSE_FED_DEFAULTS(JGTopicInfoExtra);

	struct Override {
		DIALOGUE_EMOTION	eEmotion		: 4; // Values 0 - 8
		uint32_t			uiEmotionValue	: 7; // Values 0 - 100
		uint32_t			ucFlags			: 8; // UINT8
		TESIdleForm*		pSpeakerIdle;
		TESIdleForm*		pListenerIdle;
	};

	struct CachedResponse {
		CachedResponse(const TESResponse& arResponse);

		DIALOGUE_EMOTION	eEmotion		: 4; // Values 0 - 8
		uint32_t			uiEmotionValue	: 7; // Values 0 - 100
		BOOL				bUseEmotion		: 1; // bool
		uint32_t			ucResponseID	: 8; // UINT8
		TESIdleForm*		pSpeakerIdle;
		TESIdleForm*		pListenerIdle;
		TESSound*			pVoiceSound;
		TESTopic*			pTopic;
		NiFixedString		strText;
	};

	virtual uint32_t GetOverrideCount() const;
	virtual bool GetOverride(uint32_t auiID, Override& arOverride) const;
	virtual bool SetOverride(uint32_t auiID, const Override& arOverride);
	virtual bool RemoveOverride(uint32_t auiID);

	virtual uint32_t GetCachedResponseCount() const;
	virtual bool GetCachedResponse(uint32_t auiID, CachedResponse& arResponse) const;
	virtual bool SetCachedResponse(uint32_t auiID, const CachedResponse& arResponse);
	virtual bool RemoveCachedResponse(uint32_t auiID);

private:
	std::unique_ptr<std::map<uint32_t, Override>> spOverrides;
#if JG_USE_RESPONSE_CACHE
	std::unique_ptr<std::map<uint32_t, CachedResponse>> spCachedResponses;
#endif
};