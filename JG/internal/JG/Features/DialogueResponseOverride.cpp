#include "DialogueResponseOverride.hpp"

#include "Bethesda/AutoMemContext.hpp"
#include "Bethesda/DialogueResponse.hpp"
#include "Bethesda/GameSettingCollection.hpp"
#include "Bethesda/TESDataHandler.hpp"

#include "JG/JohnnyGameSettings.hpp"
#include "JG/JohnnyExtraData.hpp"

#include "Shared/SafeWrite/SafeWrite.hpp"

namespace DialogueResponseOverride {
	
	namespace Hooks {

#if JG_USE_RESPONSE_CACHE
		static HookUtils::CallDetour kSortAllListsDetour;
#endif

		struct Hook {
#if JG_USE_RESPONSE_CACHE
			void InitResponses() {
				ThisCall(kSortAllListsDetour, this);
				MEMORY_CONTEXT(MC_DIALOGUE);
				TESDataHandler* pThis = reinterpret_cast<TESDataHandler*>(this);
				auto pIter = &pThis->kTopicInfos;
				while (pIter && !pIter->IsEmpty()) {
					TESTopicInfo* pInfo = pIter->GetItem();
					pIter = pIter->GetNext();
					ResponseListWrapper* pList = pInfo->GetResponseList();
					if (pList && pList->pHead) {
						NiPointer spExtra = JGTopicInfoExtra::GetOrCreate(pInfo);
						for (auto pResponseIter = pList->pHead; pResponseIter; pResponseIter = pResponseIter->GetNext()) {
							spExtra->SetCachedResponse(pResponseIter->GetResponseID(), *pResponseIter);
						}
					}
				}
			}
#endif	

			DialogueResponse* OverrideValues(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apTopicInfo, Actor* apSpeaker, TESResponse* apResponse) {
				DialogueResponse* pThis = reinterpret_cast<DialogueResponse*>(this);
				NiPointer spExtra = JGTopicInfoExtra::Get(apTopicInfo);
				if (spExtra) [[unlikely]] {
					JGTopicInfoExtra::Override kOverride;
					if (spExtra->GetOverride(apResponse->GetResponseID(), kOverride)) {
						if (kOverride.eEmotion < DIALOGUE_EMOTION::COUNT)
							pThis->uiEmotionType = kOverride.eEmotion;

						if (kOverride.uiEmotionValue <= 100)
							pThis->uiEmotionValue = kOverride.uiEmotionValue;

						if (pThis->uiEmotionValue && JohnnyGameSettings::iOverrideDialogueEmotionValues.Int() >= 1)
							pThis->uiEmotionValue = GameSettingCollection::iStandardEmotionValue->Int();

						if (!kOverride.pSpeakerIdle || IS_FORM_TYPE(kOverride.pSpeakerIdle, TESIdleForm))
							pThis->pSpeakerAnimation = kOverride.pSpeakerIdle;

						if (!kOverride.pListenerIdle || IS_FORM_TYPE(kOverride.pListenerIdle, TESIdleForm))
							pThis->pListenerAnimation = kOverride.pListenerIdle;

						if (kOverride.ucFlags != UINT8_MAX)
							pThis->ucFlags = kOverride.ucFlags;
					}
				}

				return pThis;
			}
		};

		static SPEC_NAKED void OverrideValues_Asm() {
			__asm {
				mov ecx, eax
				jmp Hook::OverrideValues
			}
		}

		static void Init() {
#if JG_USE_RESPONSE_CACHE
			kSortAllListsDetour.ReplaceCall(0x464CC5, &Hook::InitResponses);
#endif
			HookUtils::WriteRelJump(0x83D413, OverrideValues_Asm);
		}

	}

	void Install() {
		Hooks::Init();
	}

	bool __fastcall Set(TESTopicInfo* apInfo, uint32_t auiResponseID, DIALOGUE_EMOTION aeEmotion, uint32_t auiEmotionValue, TESIdleForm* apSpeakerIdle, TESIdleForm* apListenerIdle, uint32_t auiFlags) {
		NiPointer spExtra = JGTopicInfoExtra::GetOrCreate(apInfo);
		if (spExtra)
			return spExtra->SetOverride(auiResponseID, { aeEmotion, auiEmotionValue, auiFlags, apSpeakerIdle, apListenerIdle });
		return false;
	}

	bool __fastcall Remove(TESTopicInfo* apInfo, uint32_t auiResponseID) {
		NiPointer spExtra = JGTopicInfoExtra::Get(apInfo);
		if (spExtra && spExtra->RemoveOverride(auiResponseID))
			return true;
		return false;
	}

	uint32_t __fastcall GetResponseAmount(const TESTopicInfo* apInfo) {
		NiPointer spExtra = JGTopicInfoExtra::Get(apInfo);
		if (spExtra)
			return spExtra->GetCachedResponseCount();
		return 0;
	}

};