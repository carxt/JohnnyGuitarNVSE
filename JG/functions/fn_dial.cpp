#include "fn_dial.h"
#include "Bethesda/TESDataHandler.hpp"

#include "JG/Features/DialogueResponseOverride.hpp"
#include "JG/ScriptUtils.hpp"
using namespace ScriptUtils;

enum class ConversationTopicType {
	NONE = -1,
	LINK_FROM = 0,
	LINK_TO,
	FOLLOW_UP,
	COUNT
};


SCRIPT_FN_EXECUTE(DialogResponseGetResponseAmount)
{
	TESTopicInfo* dialogResponse = nullptr;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &dialogResponse) && dialogResponse && IS_FORM_TYPE(dialogResponse, TESTopicInfo))
	{
		arResult.dVal = DialogueResponseOverride::GetResponseAmount(dialogResponse->GetFormID());
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetDialogResponseOverrideValues) {
	TESTopicInfo* dialogResponse = nullptr;
	uint32_t responseNumber = 0;
	int32_t setOrRemove = 0;

	uint32_t responseEmotion = 0;
	int32_t responseEmotionValue = 0;
	uint32_t flags = UINT32_MAX;
	//Init to xMarker
	TESIdleForm* speakerAnim = *(TESIdleForm**)0x11CA244;
	TESIdleForm* listenerAnim = *(TESIdleForm**)0x11CA244;

	if (ExtractArgsEx(EXTRACT_ARGS_EX, &dialogResponse, &responseNumber, &setOrRemove, &responseEmotion, &responseEmotionValue, &speakerAnim, &listenerAnim, &flags) && dialogResponse && IS_FORM_TYPE(dialogResponse, TESTopicInfo))
	{
		if (setOrRemove > 0)
		{
			DialogueResponseOverride::Set(dialogResponse->GetFormID(), responseNumber, responseEmotion, responseEmotionValue, speakerAnim, listenerAnim, flags);
		}

		else
		{
			DialogueResponseOverride::Remove(dialogResponse->GetFormID(), responseNumber);
		}

	}
	return true;
}


SCRIPT_FN_EXECUTE(DialogResponseAddRelatedTopic) {
	TESTopicInfo* pTopicInfo = nullptr;
	TESTopic* pTopic = nullptr;
	ConversationTopicType eType = ConversationTopicType::NONE;
	int32_t iPosition = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTopicInfo, &pTopic, &eType, &iPosition) && pTopicInfo && IS_FORM_TYPE(pTopicInfo, TESTopicInfo) && InRange(eType)) {
		if (!pTopicInfo->GetConversationData())
			pTopicInfo->SetConversationData(nullptr);

		TESConversationData* pConvData = pTopicInfo->GetConversationData();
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
	TESTopicInfo* pTopicInfo = nullptr;
	ConversationTopicType eType = ConversationTopicType::NONE;
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);

	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTopicInfo, &eType) && pTopicInfo && IS_FORM_TYPE(pTopicInfo, TESTopicInfo) && InRange(eType)) {
		TESConversationData* pConvData = pTopicInfo->GetConversationData();
		if (pConvData) {
			auto addToArray = [pArray](BSSimpleList<TESTopic*>* apIter) {
				TESTopic* pTopic = apIter->GetItem();
				if (pTopic)
					g_arrInterface->AppendElement(pArray, NVSEArrayElement(pTopic));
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
	uint32_t bSaidOnce = false;
	uint32_t bSave = true;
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

SCRIPT_FN_EXECUTE(GetTopicInfo) {
	arResult.Reset();
	TESTopic* pTargetTopic = nullptr;
	TESQuest* pQuest = nullptr;

	NVSEArrayVar* pStoredInfos = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTargetTopic, &pQuest)) {

		if (pQuest && !IS_FORM_TYPE(pQuest, TESQuest)) //exclude xMarker 
		{

			return true;
		}


		if (pTargetTopic && !IS_FORM_TYPE(pTargetTopic, TESTopic))
		{
			if (!pQuest)
			{
				return true;
			}
			else
			{
				pTargetTopic = nullptr;
			}

		}
		if (pTargetTopic) {
			if (pQuest)
			{
				const TopicInfoArray* pTopicInfos = pTargetTopic->GetInfoArray(pQuest);
				if (pTopicInfos) {
					for (uint32_t i = 0; i < pTopicInfos->GetSize(); i++) {
						TESTopicInfo* pTopicInfo = pTopicInfos->GetAt(i);
						if (pTopicInfo)
							g_arrInterface->AppendElement(pStoredInfos, NVSEArrayElement(pTopicInfo));
					}
				}
			}
			else
			{
				auto pIter = pTargetTopic->GetQuestInfoList();
				while (pIter && !pIter->IsEmpty()){
					const QuestInfo* pQuestInfo = pIter->GetItem();
					if (pQuestInfo) {
						auto pTopicInfos = pQuestInfo->GetTopicInfos();
						for (uint32_t i = 0; i < pTopicInfos->GetSize(); i++) {
							TESTopicInfo* pTopicInfo = pTopicInfos->GetAt(i);
							if (pTopicInfo)
								g_arrInterface->AppendElement(pStoredInfos, NVSEArrayElement(pTopicInfo));
						}
					}
					pIter = pIter->GetNext();
				}
			}

		}
		else {
			auto pIter = TESDataHandler::GetSingleton()->kTopics.GetHead();
			while (pIter && !pIter->IsEmpty()) {
				TESTopic* pTopic = pIter->GetItem();
				pIter = pIter->GetNext();
				const TopicInfoArray* pTopicInfos = pTopic->GetInfoArray(pQuest);
				if (pTopicInfos) {
					for (uint32_t i = 0; i < pTopicInfos->GetSize(); i++) {
						TESTopicInfo* pTopicInfo = pTopicInfos->GetAt(i);
						if (pTopicInfo)
							g_arrInterface->AppendElement(pStoredInfos, NVSEArrayElement(pTopicInfo));
					}
				}
			}
		}

	}
	g_arrInterface->AssignCommandResult(pStoredInfos, arResult);

	return true;
}

SCRIPT_FN_EXECUTE(GetParentTopic) {
	arResult.Reset();
	TESTopicInfo* pTopicInfo = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTopicInfo) && pTopicInfo && IS_FORM_TYPE(pTopicInfo, TESTopicInfo)) {
		TESTopic* pParentTopic = pTopicInfo->pParentTopic;
		if (pParentTopic) {
			arResult.SetForm(pParentTopic);
		}
	}
	return true;
}