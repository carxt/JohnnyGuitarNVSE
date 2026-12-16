#include "fn_dial.h"
#include "Bethesda/TESDataHandler.hpp"

#include "Shared/BSMemory/BSMemoryUtils.hpp"

#include "JG/Features/DialogueResponseOverride.hpp"
#include "JG/ScriptUtils.hpp"
using namespace ScriptUtils;

template<typename T>
using ScrapVector = std::vector<T, BSScrapAllocator<T>>;

enum class ConversationTopicType {
	NONE = -1,
	LINK_FROM = 0,
	LINK_TO,
	FOLLOW_UP,
	COUNT
};

SCRIPT_FN_EXECUTE(DialogResponseGetResponseAmount) {
	TESTopicInfo* pInfo = nullptr;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pInfo) && pInfo && IS_FORM_TYPE(pInfo, TESTopicInfo))
		arResult.dVal = DialogueResponseOverride::GetResponseAmount(pInfo);
	return true;
}

SCRIPT_FN_EXECUTE(SetDialogResponseOverrideValues) {
	TESTopicInfo* pInfo = nullptr;
	uint32_t uiResponseID = 0;
	BOOL bSet = 0;
	DIALOGUE_EMOTION eEmotion = DIALOGUE_EMOTION::COUNT;
	int32_t  iEmotionValue = -1;
	uint32_t uiFlags = UINT32_MAX;
	TESIdleForm* pSpeakerIdle  = pXMarker.ReadAs<TESIdleForm*>(); // Using to X-Marker (TESObjectSTAT) as a "keep default" value
	TESIdleForm* pListenerIdle = pXMarker.ReadAs<TESIdleForm*>();

	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pInfo, &uiResponseID, &bSet, &eEmotion, &iEmotionValue, &pSpeakerIdle, &pListenerIdle, &uiFlags) && pInfo && IS_FORM_TYPE(pInfo, TESTopicInfo)) {
		if (bSet > 0)
			DialogueResponseOverride::Set(pInfo, uiResponseID, eEmotion, iEmotionValue, pSpeakerIdle, pListenerIdle, uiFlags);
		else
			DialogueResponseOverride::Remove(pInfo, uiResponseID);
	}
	return true;
}


SCRIPT_FN_EXECUTE(DialogResponseAddRelatedTopic) {
	TESTopicInfo* pInfo = nullptr;
	TESTopic* pTopic = nullptr;
	ConversationTopicType eType = ConversationTopicType::NONE;
	int32_t iPosition = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pInfo, &pTopic, &eType, &iPosition) && pInfo && IS_FORM_TYPE(pInfo, TESTopicInfo) && InRange(eType)) {
		if (!pInfo->GetConversationData())
			pInfo->SetConversationData(nullptr);

		TESConversationData* pConvData = pInfo->GetConversationData();
		switch (eType) {
			case ConversationTopicType::LINK_FROM:
				pConvData->GetLinkFrom()->AddAt(iPosition, pTopic);
				break;
			case ConversationTopicType::LINK_TO:
				pConvData->GetLinkTo()->AddAt(iPosition, pTopic);
				break;
			case ConversationTopicType::FOLLOW_UP:
				pConvData->GetFollowUp()->AddAt(iPosition, pTopic);
				break;
			default:
				std::unreachable();
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(DialogResponseRelatedGetAll) {
	TESTopicInfo* pInfo = nullptr;
	ConversationTopicType eType = ConversationTopicType::NONE;
	ScrapVector<NVSEArrayElement> kTopics;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pInfo, &eType) && pInfo && IS_FORM_TYPE(pInfo, TESTopicInfo) && InRange(eType)) {
		TESConversationData* pConvData = pInfo->GetConversationData();
		if (pConvData) {
			auto addToArray = [&kTopics](BSSimpleList<TESTopic*>* apIter) {
				TESTopic* pTopic = apIter->GetItem();
				if (pTopic)
					kTopics.push_back(NVSEArrayElement(pTopic));
			};
			switch (eType) {
				case ConversationTopicType::LINK_FROM:
					pConvData->GetLinkFrom()->ForEach(addToArray);
					break;
				case ConversationTopicType::LINK_TO:
					pConvData->GetLinkTo()->ForEach(addToArray);
					break;
				case ConversationTopicType::FOLLOW_UP:
					pConvData->GetFollowUp()->ForEach(addToArray);
					break;
				default:
					std::unreachable();
			}
		}
	}
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(kTopics.data(), kTopics.size(), apScript);
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;

}

SPEC_NOINLINE SCRIPT_FN_CONDITION(GetSaidOnce) {
	arResult.dVal = -1;
	TESTopicInfo* pInfo = aParam1.As<TESTopicInfo*>();
	if (pInfo && IS_FORM_TYPE(pInfo, TESTopicInfo))
		arResult.dVal = pInfo->GetSaidOnce();
	return true;
}

SCRIPT_FN_EXECUTE(GetSaidOnce) {
	TESTopicInfo* pInfo = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pInfo);
	return SCRIPT_FN_CONDITION_NAME(GetSaidOnce)(nullptr, pInfo, nullptr, arResult);;
}

SCRIPT_FN_EXECUTE(SetSaidOnce) {
	arResult.Reset();
	TESTopicInfo* pInfo = nullptr;
	BOOL bSaidOnce = FALSE;
	BOOL bSave = TRUE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pInfo, &bSaidOnce, &bSave) && pInfo && IS_FORM_TYPE(pInfo, TESTopicInfo)) {
		if (bSave) {
			if (bSaidOnce)
				pInfo->SetSaidOnce();
			else
				pInfo->ResetSaidOnceFlags();
		}
		else {
			pInfo->bSaidOnce = bSaidOnce;
		}
	}
	return true;
}

static void __fastcall GatherTopicInfos(TESTopic* apTargetTopic, TESQuest* apQuest, ScrapVector<NVSEArrayElement>& arInfos) {
	if (apQuest && !IS_FORM_TYPE(apQuest, TESQuest)) //exclude xMarker 
		return;

	if (apTargetTopic && !IS_FORM_TYPE(apTargetTopic, TESTopic)) {
		if (!apQuest)
			return;
		else
			apTargetTopic = nullptr;
	}

	if (apTargetTopic) {
		if (apQuest) {
			const TopicInfoArray* pInfos = apTargetTopic->GetInfoArray(apQuest);
			if (pInfos) {
				for (uint32_t i = 0; i < pInfos->GetSize(); i++) {
					TESTopicInfo* pInfo = pInfos->GetAt(i);
					if (pInfo)
						arInfos.push_back(NVSEArrayElement(pInfo));
				}
			}
		}
		else {
			auto pIter = apTargetTopic->GetQuestInfoList();
			while (pIter && !pIter->IsEmpty()) {
				const QuestInfo* pQuestInfo = pIter->GetItem();
				pIter = pIter->GetNext();

				if (!pQuestInfo)
					continue;

				auto pInfos = pQuestInfo->GetTopicInfos();
				for (uint32_t i = 0; i < pInfos->GetSize(); i++) {
					TESTopicInfo* pInfo = pInfos->GetAt(i);
					if (pInfo)
						arInfos.push_back(NVSEArrayElement(pInfo));
				}
			}
		}
	}
	else {
		auto pIter = TESDataHandler::GetSingleton()->kTopics.GetHead();
		while (pIter && !pIter->IsEmpty()) {
			const TESTopic* pTopic = pIter->GetItem();
			pIter = pIter->GetNext();

			const TopicInfoArray* pInfos = pTopic->GetInfoArray(apQuest);
			if (!pInfos)
				continue;

			for (uint32_t i = 0; i < pInfos->GetSize(); i++) {
				TESTopicInfo* pInfo = pInfos->GetAt(i);
				if (pInfo)
					arInfos.push_back(NVSEArrayElement(pInfo));
			}
		}
	}
}

SCRIPT_FN_EXECUTE(GetTopicInfo) {
	arResult.Reset();
	TESTopic* pTargetTopic = nullptr;
	TESQuest* pQuest = nullptr;
	ScrapVector<NVSEArrayElement> kInfos;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTargetTopic, &pQuest))
		GatherTopicInfos(pTargetTopic, pQuest, kInfos);

	NVSEArrayVar* pStoredInfos = g_arrInterface->CreateArray(kInfos.data(), kInfos.size(), apScript);
	g_arrInterface->AssignCommandResult(pStoredInfos, arResult);
	return true;
}

SCRIPT_FN_EXECUTE(GetParentTopic) {
	arResult.Reset();
	TESTopicInfo* pInfo = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pInfo) && pInfo && IS_FORM_TYPE(pInfo, TESTopicInfo)) {
		TESTopic* pParentTopic = pInfo->GetParentTopic();
		if (pParentTopic)
			arResult.SetForm(pParentTopic);
	}
	return true;
}