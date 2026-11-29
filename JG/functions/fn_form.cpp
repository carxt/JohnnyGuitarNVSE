#include "fn_form.h"
#include "GameRTTI.h"
#include "GameUI.h"
#include "GameTasks.h"
#include "PluginAPI.h"

#include "Bethesda/AILinearTaskThreadManager.hpp"
#include "Bethesda/Animation.hpp"
#include "Bethesda/BGSLoadGameSubBuffer.hpp"
#include "Bethesda/BGSPrimitive.hpp"
#include "Bethesda/BGSSaveFormBuffer.hpp"
#include "Bethesda/BSFaceGenManager.hpp"
#include "Bethesda/BSFadeNode.hpp"
#include "Bethesda/BSShaderManager.hpp"
#include "Bethesda/BSUtilities.hpp"
#include "Bethesda/ExtraActivateRef.hpp"
#include "Bethesda/ExtraHotkey.hpp"
#include "Bethesda/ExtraPrimitive.hpp"
#include "Bethesda/FalloutRadio.hpp"
#include "Bethesda/GameSettingCollection.hpp"
#include "Bethesda/GrenadeProjectile.hpp"
#include "Bethesda/HighProcess.hpp"
#include "Bethesda/INIPrefSettingCollection.hpp"
#include "Bethesda/Interface.hpp"
#include "Bethesda/ItemChange.hpp"
#include "Bethesda/PlayerCharacter.hpp"
#include "Bethesda/ProcessLists.hpp"
#include "Bethesda/TES.hpp"
#include "Bethesda/TESDataHandler.hpp"
#include "Bethesda/TESImageSpaceModifier.hpp"
#include "Bethesda/TESMain.hpp"
#include "Bethesda/TESObjectList.hpp"
#include "Bethesda/MenuConsole.hpp"

#include "NVSE/InventoryRef.hpp"

#include "Shared/BSMemory/BSMemoryUtils.hpp"
#include "Shared/Utils/StackObject.hpp"

#include "events/LambdaVariableContext.h"
#include "JG/AnimActivationHeight.hpp"
#include "JG/BarterFilter.hpp"
#include "JG/ExternalEmittanceOnBases.hpp"
#include "JG/JGSetList.hpp"
#include "JG/JohnnyExtraData.hpp"
#include "JG/LandRemapping.hpp"
#include "JG/TaskQueue.hpp"

#include <numbers>
#include <unordered_map>

#include "JG/ScriptUtils.hpp"
using namespace ScriptUtils;

extern bool (*CallUDF)(class Script* funcScript, class TESObjectREFR* callingObj, uint8_t numArgs, ...);
extern _InventoryReferenceGetForRefID InventoryRefGetForID;

float(*GetWeaponDPS)(ActorValueOwner* avOwner, TESObjectWEAP* weapon, float condition, uint8_t arg4, ItemChange* entry, uint8_t arg6, uint8_t arg7, int arg8, float arg9, float arg10, uint8_t arg11, uint8_t arg12, TESForm* ammo) =
(float(*)(ActorValueOwner*, TESObjectWEAP*, float, uint8_t, ItemChange*, uint8_t, uint8_t, int, float, float, uint8_t, uint8_t, TESForm*))0x645380;

bool Cmd_RemoveNoteQuest_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	TESQuest* pQuest = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &pQuest) && pNote && IS_TYPE(pNote, BGSNote) && IS_TYPE(pQuest, TESQuest)) {
		pNote->kOwnerQuests.Remove(pQuest);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_AddNoteQuest_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	TESQuest* pQuest = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &pQuest) && pNote && IS_TYPE(pNote, BGSNote) && IS_TYPE(pQuest, TESQuest)) {
		pNote->kOwnerQuests.AddTail(pQuest);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetNoteQuestList_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	NVSEArrayVar* pQuests = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote) && pNote && IS_TYPE(pNote, BGSNote) && !pNote->kOwnerQuests.IsEmpty()) {
		auto pIter = pNote->kOwnerQuests.GetHead();
		while (pIter && !pIter->IsEmpty()) {
			TESQuest* pQuest = pIter->GetItem();
			if (pQuest)
				g_arrInterface->AppendElement(pQuests, NVSEArrayElement(pQuest->GetFormID()));
			pIter = pIter->GetNext();
		}
	}
	g_arrInterface->AssignCommandResult(pQuests, arResult);
	return true;
}

bool Cmd_SetNoteImage_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &cPath) && pNote && IS_TYPE(pNote, BGSNote)) {
		TESTexture* pImage = pNote->GetNoteImage();
		if (pImage) {
			pImage->SetTextureName(cPath);
			arResult.dVal = 1;
		}
	}
	return true;
}

bool Cmd_GetNoteImage_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote) && pNote && IS_TYPE(pNote, BGSNote)) {
		const TESTexture* pImage = pNote->GetNoteImage();
		if (pImage)
			g_strInterface->Assign(PASS_COMMAND_ARGS, pImage->GetTextureName());
	}
	return true;
}
bool Cmd_SetNoteTopic_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	TESTopic* pTopic = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &pTopic) && pNote && IS_TYPE(pNote, BGSNote) && IS_TYPE(pTopic, TESTopic) && pNote->GetNoteType() == BGSNote::Type::VOICE) {
		pNote->SetNoteTopic(pTopic);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetNoteTopic_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote) && pNote && IS_TYPE(pNote, BGSNote)) {
		const TESTopic* pTopic = pNote->GetNoteTopic();
		if (pTopic)
			arResult.SetForm(pTopic);
	}
	return true;
}

bool Cmd_SetNoteSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	TESSound* pSound = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &pSound) && pNote && IS_TYPE(pNote, BGSNote) && pNote->GetNoteType() == BGSNote::Type::SOUND) {
		pNote->SetNoteSound(pSound);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetNoteSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote) && pNote && IS_TYPE(pNote, BGSNote)) {
		const TESSound* pSound = pNote->GetNoteSound();
		if (pSound)
			arResult.SetForm(pSound);
	}
	return true;
}

bool Cmd_SetNoteType_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	BGSNote::Type eType;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &eType) && pNote && IS_TYPE(pNote, BGSNote) && eType >= BGSNote::Type::SOUND && eType <= BGSNote::Type::VOICE) {
		pNote->SetNoteType(eType);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetNoteType_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote) && pNote && IS_TYPE(pNote, BGSNote)) {
		arResult.dVal = pNote->GetNoteType();
	}
	return true;
}

bool Cmd_SetNoteSpeaker_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	TESActorBase* pSpeaker = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &pSpeaker) && pNote && IS_TYPE(pNote, BGSNote) && pNote->GetNoteType() == BGSNote::Type::VOICE) {
		pNote->SetNoteSpeaker(pSpeaker);
		arResult.dVal = 1;
	}
	return true;
}
bool Cmd_GetNoteSpeaker_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote) && pNote && IS_TYPE(pNote, BGSNote)) {
		const TESActorBase* pSpeaker = pNote->GetNoteSpeaker();
		if (pSpeaker)
			arResult.SetForm(pSpeaker);
	}
	return true;
}

bool Cmd_GetCurrentFurnitureRef_Execute(COMMAND_ARGS) {
	arResult.Reset();
	if (apCallerRef && apCallerRef->IsActor()) {
		const BaseProcess* pAIProcess = static_cast<Actor*>(apCallerRef)->GetCurrentAIProcess();
		if (pAIProcess) {
			const TESObjectREFR* pFurniture = pAIProcess->GetCurrentFurniture();
			if (pFurniture)
				arResult.SetForm(pFurniture);
		}
	}
	return true;
}

bool Cmd_HideItemBarterEx_Execute(COMMAND_ARGS) {
	const TESForm* pItem = nullptr;
	const TESForm* pSeller = nullptr;
	BOOL bAdd = TRUE;
	uint32_t uiFlags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pItem, &bAdd, &uiFlags, &pSeller) && pItem) {
		const FormID uiFormID = pItem->GetFormID();
		const FormID uiSellerFormID = pSeller ? pSeller->GetFormID() : 0;

		if (bAdd)
			arResult.dVal = BarterFilter::Add(uiFormID, uiFlags, uiSellerFormID);
		else
			arResult.dVal = BarterFilter::Remove(uiFormID, uiFlags, uiSellerFormID);
	}
	return true;
}

bool Cmd_IsItemBarterHiddenEx_Execute(COMMAND_ARGS) {
	arResult.Reset();
	const TESForm* pItem = nullptr;
	const TESForm* pSeller = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pItem, &pSeller) && pItem) {
		const FormID uiFormID = pItem->GetFormID();
		const FormID uiSellerFormID = pSeller ? pSeller->GetFormID() : 0;

		arResult.dVal = BarterFilter::IsHidden(uiFormID, uiSellerFormID);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("IsItemBarterHiddenEx >> %f", arResult);
	}
	return true;
}

SPEC_NOINLINE bool Cmd_IsRadioRefPlaying_Eval(COMMAND_ARGS_EVAL) {
	arResult.Reset();
	if (apCallerRef && apCallerRef->GetObjectReference() && IS_TYPE(apCallerRef->GetObjectReference(), TESObjectACTI)) {
		TESObjectACTI* pActivator = static_cast<TESObjectACTI*>(apCallerRef->GetObjectReference());
		if (pActivator->GetRadioStation())
			arResult.dVal = FalloutRadio::GetActiveReceiver(apCallerRef) != nullptr;
	}
	return true;
}

bool Cmd_IsRadioRefPlaying_Execute(COMMAND_ARGS) {
	return Cmd_IsRadioRefPlaying_Eval(apCallerRef, nullptr, nullptr, arResult);
}

bool Cmd_TuneRadioRef_Execute(COMMAND_ARGS) {
	BGSTalkingActivator* pTalkingActivator = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTalkingActivator) && apCallerRef && apCallerRef->GetObjectReference() && IS_TYPE(apCallerRef->GetObjectReference(), TESObjectACTI)) {
		TESObjectACTI* pActivator = static_cast<TESObjectACTI*>(apCallerRef->GetObjectReference());
		if (pActivator) {
			BGSTalkingActivator* pRadio = pActivator->GetRadioStation();
			if (!pTalkingActivator) {
				pTalkingActivator = pRadio;
			}
			if (IS_TYPE(pTalkingActivator, BGSTalkingActivator)) {
				const BGSOpenCloseForm::OpenCloseState eState = BGSOpenCloseForm::GetOpenState(apCallerRef);
				const bool bActive = (eState == BGSOpenCloseForm::OpenCloseState::OPEN || eState == BGSOpenCloseForm::OpenCloseState::OPENING);
				if (FalloutRadio::GetActiveReceiver(apCallerRef) || bActive) {
					FalloutRadio::ActivateRadio(apCallerRef, false);
					pActivator->SetRadioStation(pTalkingActivator);
					FalloutRadio::ActivateRadio(apCallerRef, true);
					pActivator->SetRadioStation(pRadio);
				}
			}
		}
	}
	return true;
}

bool Cmd_GetFormRecipesAlt_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	NVSEArrayVar* pRecipes = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm) && pForm) {
		auto pIter = TESDataHandler::GetSingleton()->kRecipes.GetHead();
		while (pIter && !pIter->IsEmpty()) {
			TESRecipe* pRecipe = pIter->GetItem();
			if (pRecipe && !pRecipe->GetOutputList()->IsEmpty()) {
				auto pOutputsIter = pRecipe->GetOutputList();
				while (pOutputsIter && !pOutputsIter->IsEmpty()) {
					TESRecipeComponent* pComponent = pOutputsIter->GetItem();
					if (pComponent && pComponent->GetItem() && (pComponent->GetItem()->GetFormID() == pForm->GetFormID())) {
						g_arrInterface->AppendElement(pRecipes, NVSEArrayElement(pRecipe));
						break;
					}
					pOutputsIter = pOutputsIter->GetNext();
				}
			}
			pIter = pIter->GetNext();
		}
	}
	g_arrInterface->AssignCommandResult(pRecipes, arResult);
	return true;
}

bool Cmd_SetFactionFlags_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESFaction* pFaction = nullptr;
	uint32_t uiFlags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pFaction, &uiFlags) && pFaction && IS_ID(pFaction, TESFaction)) {
		pFaction->kData.uiFlags = uiFlags;
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetFactionFlags_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESFaction* pFaction = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pFaction) && pFaction && IS_ID(pFaction, TESFaction)) {
		arResult.dVal = pFaction->kData.uiFlags;
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetFactionFlags >> %.f", arResult);
	}
	return true;
}

bool Cmd_RemoveScopeModelPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon) && pWeapon && IS_ID(pWeapon, TESObjectWEAP)) {
		if (pWeapon && pWeapon->GetHasScope()) {
			pWeapon->GetScopeModel()->SetModel("");
			arResult.dVal = 1;
		}
	}

	return true;
}

bool Cmd_SetLightingTemplateCell_Execute(COMMAND_ARGS) {
	arResult.Reset();
	return true;
}

bool Cmd_GetLightingTemplateCell_Execute(COMMAND_ARGS) {
	arResult.Reset();
	return true;
}

namespace {

	struct ALIGN4 RGBA {
		uint8_t r;
		uint8_t g;
		uint8_t b;
		uint8_t a;
	};

	struct _LightingTemplateTraits {
		enum Traits {
			NONE = 0,

			AMBIENT_RED = 1,
			AMBIENT_GREEN = 2,
			AMBIENT_BLUE = 3,

			DIRECTIONAL_RED = 4,
			DIRECTIONAL_GREEN = 5,
			DIRECTIONAL_BLUE = 6,

			FOG_RED = 7,
			FOG_GREEN = 8,
			FOG_BLUE = 9,

			FOG_NEAR = 10,
			FOG_FAR = 11,

			DIRECTIONAL_XY = 12,
			DIRECTIONAL_Z = 13,
			DIRECTIONAL_FADE = 14,

			CLIP_DISTANCE = 15,

			FOG_POWER = 16,

			COUNT
		};
	};
	using LightingTemplateTraits = _LightingTemplateTraits::Traits;

	struct _InteriorDataTraits {
		enum Traits {
			NONE = -1,

			AMBIENT_RED = 0,
			AMBIENT_GREEN = 1,
			AMBIENT_BLUE = 2,

			DIRECTIONAL_RED = 3,
			DIRECTIONAL_GREEN = 4,
			DIRECTIONAL_BLUE = 5,

			DIRECTIONAL_XY = 6,
			DIRECTIONAL_Z = 7,
			DIRECTIONAL_FADE = 8,

			FOG_RED = 9,
			FOG_GREEN = 10,
			FOG_BLUE = 11,

			FOG_NEAR = 12,
			FOG_FAR = 13,

			FOG_POWER = 14,

			CLIP_DISTANCE = 15,

			COUNT
		};
	};
	using InteriorDataTraits = _InteriorDataTraits::Traits;

	static constexpr int8_t kLightingToInteriorData[LightingTemplateTraits::COUNT] = {
		InteriorDataTraits::NONE,				// 0
		InteriorDataTraits::AMBIENT_RED,		// 1
		InteriorDataTraits::AMBIENT_GREEN,		// 2
		InteriorDataTraits::AMBIENT_BLUE,		// 3
		InteriorDataTraits::DIRECTIONAL_RED,	// 4
		InteriorDataTraits::DIRECTIONAL_GREEN,	// 5
		InteriorDataTraits::DIRECTIONAL_BLUE,	// 6
		InteriorDataTraits::FOG_RED,			// 7
		InteriorDataTraits::FOG_GREEN,			// 8
		InteriorDataTraits::FOG_BLUE,			// 9
		InteriorDataTraits::FOG_NEAR,			// 10
		InteriorDataTraits::FOG_FAR,			// 11
		InteriorDataTraits::DIRECTIONAL_XY,		// 12
		InteriorDataTraits::DIRECTIONAL_Z,		// 13
		InteriorDataTraits::DIRECTIONAL_FADE,	// 14
		InteriorDataTraits::CLIP_DISTANCE,		// 15
		InteriorDataTraits::FOG_POWER,			// 17
	};

	static SPEC_INLINE InteriorDataTraits __fastcall ConvertTemplateType(LightingTemplateTraits aeType) {
		return static_cast<InteriorDataTraits>(kLightingToInteriorData[aeType]);
	}

	static SPEC_NOINLINE float __fastcall GetInteriorDataValue(InteriorCellData* apData, InteriorDataTraits aeType) {
		if (!apData)
			return 0.f;

		switch (aeType) {
			case InteriorDataTraits::AMBIENT_RED:
				return reinterpret_cast<RGBA&>(apData->uiAmbientColor).r;
			case InteriorDataTraits::AMBIENT_GREEN:
				return reinterpret_cast<RGBA&>(apData->uiAmbientColor).g;
			case InteriorDataTraits::AMBIENT_BLUE:
				return reinterpret_cast<RGBA&>(apData->uiAmbientColor).b;
			case InteriorDataTraits::DIRECTIONAL_RED:
				return reinterpret_cast<RGBA&>(apData->uiDirectionalColor).r;
			case InteriorDataTraits::DIRECTIONAL_GREEN:
				return reinterpret_cast<RGBA&>(apData->uiDirectionalColor).g;
			case InteriorDataTraits::DIRECTIONAL_BLUE:
				return reinterpret_cast<RGBA&>(apData->uiDirectionalColor).b;
			case InteriorDataTraits::DIRECTIONAL_XY:
				return apData->iDirectionalXY;
			case InteriorDataTraits::DIRECTIONAL_Z:
				return apData->iDirectionalZ;
			case InteriorDataTraits::DIRECTIONAL_FADE:
				return apData->fDirectionalFade;
			case InteriorDataTraits::FOG_RED:
				return reinterpret_cast<RGBA&>(apData->uiFogColor).r;
			case InteriorDataTraits::FOG_GREEN:
				return reinterpret_cast<RGBA&>(apData->uiFogColor).g;
			case InteriorDataTraits::FOG_BLUE:
				return reinterpret_cast<RGBA&>(apData->uiFogColor).b;
			case InteriorDataTraits::FOG_NEAR:
				return apData->fFogNear;
			case InteriorDataTraits::FOG_FAR:
				return apData->fFogFar;
			case InteriorDataTraits::FOG_POWER:
				return apData->fFogPower;
			case InteriorDataTraits::CLIP_DISTANCE:
				return apData->fClipDist;
			default:
				return 0.f;
		}
	}

	static SPEC_NOINLINE bool __fastcall SetInteriorDataValue(InteriorCellData* apData, InteriorDataTraits aeType, float afValue) {
		if (!apData)
			return false;

		switch (aeType) {
			case InteriorDataTraits::AMBIENT_RED:
				reinterpret_cast<RGBA&>(apData->uiAmbientColor).r = afValue;
				break;
			case InteriorDataTraits::AMBIENT_GREEN:
				reinterpret_cast<RGBA&>(apData->uiAmbientColor).g = afValue;
				break;
			case InteriorDataTraits::AMBIENT_BLUE:
				reinterpret_cast<RGBA&>(apData->uiAmbientColor).b = afValue;
				break;
			case InteriorDataTraits::DIRECTIONAL_RED:
				reinterpret_cast<RGBA&>(apData->uiDirectionalColor).r = afValue;
				break;
			case InteriorDataTraits::DIRECTIONAL_GREEN:
				reinterpret_cast<RGBA&>(apData->uiDirectionalColor).g = afValue;
				break;
			case InteriorDataTraits::DIRECTIONAL_BLUE:
				reinterpret_cast<RGBA&>(apData->uiDirectionalColor).b = afValue;
				break;
			case InteriorDataTraits::DIRECTIONAL_XY:
				apData->iDirectionalXY = afValue;
				break;
			case InteriorDataTraits::DIRECTIONAL_Z:
				apData->iDirectionalZ = afValue;
				break;
			case InteriorDataTraits::DIRECTIONAL_FADE:
				apData->fDirectionalFade = afValue;
				break;
			case InteriorDataTraits::FOG_RED:
				reinterpret_cast<RGBA&>(apData->uiFogColor).r = afValue;
				break;
			case InteriorDataTraits::FOG_GREEN:
				reinterpret_cast<RGBA&>(apData->uiFogColor).g = afValue;
				break;
			case InteriorDataTraits::FOG_BLUE:
				reinterpret_cast<RGBA&>(apData->uiFogColor).b = afValue;
				break;
			case InteriorDataTraits::FOG_NEAR:
				apData->fFogNear = afValue;
				break;
			case InteriorDataTraits::FOG_FAR:
				apData->fFogFar = afValue;
				break;
			case InteriorDataTraits::FOG_POWER:
				apData->fFogPower = afValue;
				break;
			case InteriorDataTraits::CLIP_DISTANCE:
				apData->fClipDist = afValue;
				break;
			default:
				return false;
		}
		return true;
	}

	static SPEC_INLINE float __fastcall GetLightingTemplateValue(BGSLightingTemplate* apTemplate, LightingTemplateTraits aeType) {
		return GetInteriorDataValue(&apTemplate->kData, ConvertTemplateType(aeType));
	}

	static SPEC_INLINE bool __fastcall SetLightingTemplateValue(BGSLightingTemplate* apTemplate, LightingTemplateTraits aeType, float afValue) {
		return SetInteriorDataValue(&apTemplate->kData, ConvertTemplateType(aeType), afValue);
	}
}

bool Cmd_SetLightingTemplateTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	LightingTemplateTraits eTrait = LightingTemplateTraits::NONE;
	BGSLightingTemplate* pTemplate = nullptr;
	float fValue = 0.f;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTemplate, &eTrait, &fValue) && InRange(eTrait) && pTemplate && IS_TYPE(pTemplate, BGSLightingTemplate)) {
		arResult.dVal = SetLightingTemplateValue(pTemplate, eTrait, fValue);
	}
	return true;
}

bool Cmd_GetLightingTemplateTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	LightingTemplateTraits eTrait = LightingTemplateTraits::NONE;
	BGSLightingTemplate* pTemplate = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTemplate, &eTrait) && InRange(eTrait) && pTemplate && IS_TYPE(pTemplate, BGSLightingTemplate)) {
		arResult.dVal = GetLightingTemplateValue(pTemplate, eTrait);
	}
	return true;
}

bool Cmd_GetInteriorLightingTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectCELL* pCell = nullptr;
	InteriorDataTraits eTrait = InteriorDataTraits::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCell, &eTrait) && InRange(eTrait) && pCell && IS_TYPE(pCell, TESObjectCELL)) {
		arResult.dVal = GetInteriorDataValue(pCell->GetInteriorData(), eTrait);

		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetInteriorLightingTraitNumeric %d >> %.2f", eTrait, arResult);
	}
	return true;
}

bool Cmd_SetInteriorLightingTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectCELL* pCell = nullptr;
	InteriorDataTraits eTrait = InteriorDataTraits::NONE;
	float fValue = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCell, &eTrait, &fValue) && InRange(eTrait) && pCell && IS_TYPE(pCell, TESObjectCELL)) {
		arResult.dVal = SetInteriorDataValue(pCell->GetInteriorData(), eTrait, fValue);

		if (Script::GetConsoleOuput())
			Interface::PrintLine("SetInteriorLightingTraitNumeric %d >> %.2f", eTrait, fValue);
	}
	return true;
}

bool Cmd_SetWorldspaceEncounterZone_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSEncounterZone* pZone = nullptr;
	TESWorldSpace* pWorld = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pWorld, &pZone);
	if (!pWorld || !IS_TYPE(pWorld, TESWorldSpace))
		return true;

	if (!pZone || IS_TYPE(pZone, BGSEncounterZone)) {
		pWorld->SetEncouterZone(pZone);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetWorldspaceEncounterZone_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESWorldSpace* pWorld = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWorld) && pWorld && IS_TYPE(pWorld, TESWorldSpace)) {
		const BGSEncounterZone* pZone = pWorld->GetEncounterZone();
		if (pZone)
			arResult.SetForm(pZone);
	}
	return true;
}

bool Cmd_SetCellEncounterZone_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSEncounterZone* pZone = nullptr;
	TESObjectCELL* pCell = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pCell, &pZone);
	if (!pCell || !IS_TYPE(pCell, TESObjectCELL))
		return true;

	if (!pZone || IS_TYPE(pZone, BGSEncounterZone)) {
		pCell->SetEncounterZone(pZone);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_SetRefEncounterZone_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSEncounterZone* pZone = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pZone);
	if (!pZone || IS_TYPE(pZone, BGSEncounterZone)) {
		apCallerRef->GetExtra()->SetEncounterZone(pZone);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetRefEncounterZone_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSEncounterZone* pZone = apCallerRef->GetExtra()->GetEncounterZone();
	if (pZone)
		arResult.SetForm(pZone);
	return true;
}

bool Cmd_SetRefActivationPromptOverride_Execute(COMMAND_ARGS) {
	arResult.Reset();
	char cPrompt[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cPrompt)) {
		apCallerRef->GetExtra()->SetActivateTextOverride(cPrompt);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetRefActivationPromptOverride_Execute(COMMAND_ARGS) {
	arResult.Reset();
	ExtraActivateRef* pActivateRef = apCallerRef->GetExtra()->GetExtraData<ExtraActivateRef>();
	if (pActivateRef) {
		g_strInterface->Assign(PASS_COMMAND_ARGS, pActivateRef->strActivationPrompt.c_str());
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetRefActivationPromptOverride >> %s", pActivateRef->strActivationPrompt.c_str());
	}
	return true;
}

bool Cmd_GetWeaponAltTextures_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP)) {
		auto pIter = pWeapon->GetTexSwapList();
		while (pIter && !pIter->IsEmpty()) {
			TEX_SWAP* pEntry = pIter->GetItem();
			pIter = pIter->GetNext();
			if (pEntry && pEntry->pTextureSet) {
				g_arrInterface->AppendElement(pArray, NVSEArrayElement(pEntry->pTextureSet));
			}
		}
	}
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}

bool Cmd_GetIdleMarkerAnimations_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSIdleMarker* pMarker = nullptr;
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMarker) && pMarker && IS_TYPE(pMarker, BGSIdleMarker) && pMarker->GetIdleCount() > 0) {
		for (uint32_t i = 0; i < pMarker->GetIdleCount(); i++) {
			g_arrInterface->AppendElement(pArray, NVSEArrayElement(pMarker->ppIdles[i]));
		}
	}
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}

bool Cmd_SetIdleMarkerAnimation_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSIdleMarker* pMarker = nullptr;
	TESIdleForm* pIdle = nullptr;
	uint32_t uiIndex;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMarker, &uiIndex, &pIdle) && pMarker && IS_TYPE(pMarker, BGSIdleMarker) && pMarker->GetIdleCount() > uiIndex) {
		pMarker->ppIdles[uiIndex] = pIdle;
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_SetIdleMarkerAnimations_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSIdleMarker* pMarker = nullptr;
	uint32_t uiArrayID = UINT32_MAX;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMarker, &uiArrayID) && pMarker && IS_TYPE(pMarker, BGSIdleMarker)) {
		NVSEArrayVar* pArray = g_arrInterface->LookupArrayByID(uiArrayID);
		if (!pArray) 
			return true;

		uint32_t uiArraySize = g_arrInterface->GetArraySize(pArray);
		if (!uiArraySize) 
			return true;

		assert(uiArraySize < UINT8_MAX);

		BSScrapBuffer<NVSEArrayElement> kElements(uiArraySize);
		g_arrInterface->GetElements(pArray, kElements.get(), nullptr);
		TESIdleForm** ppNewIdles = BSMemory::malloc<TESIdleForm*>(uiArraySize);
		for (uint32_t i = 0; i < uiArraySize; i++) {
			ppNewIdles[i] = static_cast<TESIdleForm*>(kElements[i].GetTESForm());
		}

		if (pMarker->ppIdles) 
			BSMemory::free(pMarker->ppIdles);
		pMarker->ppIdles = ppNewIdles;
		pMarker->ucIdleCount = uiArraySize;
		arResult.dVal = 1;
	}

	return true;
}

bool Cmd_GetIdleMarkerTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSIdleMarker* pMarker = nullptr;
	uint32_t uiTrait = UINT32_MAX;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMarker, &uiTrait) && pMarker && IS_TYPE(pMarker, BGSIdleMarker)) {
		switch (uiTrait) {
		case 1:
			arResult.dVal = pMarker->ucIdleFlags.Get();
			break;
		case 2:
			arResult.dVal = pMarker->fTimerCheckForIdle;
			break;
		case 3:
			arResult.dVal = pMarker->GetIdleCount();
			break;
		default:
			return true;
		}
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetIdleMarkerTraitNumeric %d >> %.2f", uiTrait, arResult);
	}
	return true;
}

bool Cmd_SetIdleMarkerTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSIdleMarker* pMarker = nullptr;
	uint32_t uiTrait = UINT32_MAX;
	float fValue;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMarker, &uiTrait, &fValue) && pMarker && IS_TYPE(pMarker, BGSIdleMarker)) {
		switch (uiTrait) {
		case 1:
			pMarker->ucIdleFlags = fValue;
			break;
		case 2:
			pMarker->fTimerCheckForIdle = fValue;
			break;
		default:
			return true;
		}
		arResult.dVal = 1;
	}
	return true;
}
TESModelTextureSwap* __fastcall GetArmorModel(TESObjectARMO* apArmor, uint32_t auiType) {
	switch (auiType) {
	case 1:
		return &apArmor->kBipedModels[SEX::MALE];
	case 2:
		return &apArmor->kBipedModels[SEX::FEMALE];
	case 3:
		return &apArmor->kWorldModels[SEX::MALE];
	case 4:
		return &apArmor->kWorldModels[SEX::FEMALE];
	default:
		return nullptr;
	}
}

bool Cmd_GetAltTexturesEx_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	uint32_t uiWhichModel;
	NVSEArrayVar* pMap = g_arrInterface->CreateMap(nullptr, nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &uiWhichModel) && pForm) {
		const TESModelTextureSwap* pModel = nullptr;
		if (IS_ID(pForm, TESObjectARMO) || IS_ID(pForm, TESObjectARMA)) {
			TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pForm);
			pModel = GetArmorModel(pArmor, uiWhichModel);
		}
		else if (IS_ID(pForm, TESObjectWEAP)) {
			TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(pForm);
			pModel = pWeapon;
		}

		if (pModel) {
			auto pIter = pModel->GetTexSwapList();
			while (pIter && !pIter->IsEmpty()) {
				TEX_SWAP* pEntry = pIter->GetItem();
				pIter = pIter->GetNext();
				if (pEntry && pEntry->pTextureSet) {
					g_arrInterface->SetElement(pMap, NVSEArrayElement(pEntry->iObjectIndex), NVSEArrayElement(pEntry->pTextureSet));
				}
			}
		}
	}
	g_arrInterface->AssignCommandResult(pMap, arResult);
	return true;
}

bool Cmd_GetArmorAltTextures_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectARMO* pArmor = nullptr;
	uint32_t uiWhichModel;
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pArmor, &uiWhichModel) && pArmor && IS_TYPE(pArmor, TESObjectARMO)) {
		TESModelTextureSwap* pModel = GetArmorModel(pArmor, uiWhichModel);
		if (pModel) {
			auto pIter = pModel->GetTexSwapList();
			while (pIter && !pIter->IsEmpty()) {
				TEX_SWAP* pEntry = pIter->GetItem();
				pIter = pIter->GetNext();
				if (pEntry && pEntry->pTextureSet) {
					g_arrInterface->AppendElement(pArray, NVSEArrayElement(pEntry->pTextureSet));
				}
			}
		}
	}
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}

bool Cmd_SetWeaponAltTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	BGSTextureSet* pTextureSet = nullptr;
	int32_t iIndex = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon, &iIndex, &pTextureSet) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP) && pTextureSet && IS_TYPE(pTextureSet, BGSTextureSet)) {
		TEX_SWAP* pSwap = pWeapon->GetTexSwap(iIndex);
		if (pSwap) {
			pSwap->pTextureSet = pTextureSet;
			arResult.dVal = 1;
		}
		else {
			pWeapon->AddTexSwap("", iIndex, pTextureSet);
			arResult.dVal = 1;
		}
	}
	return true;
}

bool Cmd_SetArmorAltTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSTextureSet* pTextureSet = nullptr;
	TESObjectARMO* pArmor = nullptr;
	int32_t iIndex = -1;
	uint32_t uiWhichModel;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pArmor, &uiWhichModel, &iIndex, &pTextureSet) && pTextureSet && IS_TYPE(pTextureSet, BGSTextureSet) && pArmor && IS_TYPE(pArmor, TESObjectARMO)) {
		TESModelTextureSwap* pModel = GetArmorModel(pArmor, uiWhichModel);
		if (!pModel)
			return true;

		TEX_SWAP* pSwap = pModel->GetTexSwap(iIndex);
		if (pSwap) {
			pSwap->pTextureSet = pTextureSet;
			arResult.dVal = 1;
		}
		else {
			pModel->AddTexSwap("", iIndex, pTextureSet);
			arResult.dVal = 1;
		}
	}
	return true;
}

bool Cmd_ClearWeaponAltTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon;
	int32_t iIndex = -2;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon, &iIndex) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP)) {
		if (iIndex == -1) {
			pWeapon->ClearTexSwapList();
			arResult.dVal = 1;
			return true;
		}
		else {
			pWeapon->RemoveTexSwap(iIndex);
			arResult.dVal = 1;
			return true;
		}
	}
	return true;
}

bool Cmd_ClearArmorAltTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectARMO* pArmor = nullptr;
	int32_t iIndex = -2;
	uint32_t uiWhichModel;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pArmor, &uiWhichModel, &iIndex) && pArmor && IS_TYPE(pArmor, TESObjectARMO)) {
		TESModelTextureSwap* pModel = GetArmorModel(pArmor, uiWhichModel);
		if (!pModel)
			return true;

		if (iIndex == -1) {
			pModel->ClearTexSwapList();
			arResult.dVal = 1;
			return true;
		}
		else {
			pModel->RemoveTexSwap(iIndex);
			arResult.dVal = 1;
			return true;
		}
	}
	return true;
}

bool Cmd_SetEffectShaderTexturePath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESEffectShader* pShader = nullptr;
	uint32_t uiTexture;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pShader, &uiTexture, &cPath) && pShader && IS_TYPE(pShader, TESEffectShader) && uiTexture >= 0 && uiTexture <= 2) {
		switch (uiTexture) {
			case 0:
				pShader->SetFillTexture(cPath);
				break;
			case 1:
				pShader->SetParticleTexture(cPath);
				break;
			case 2:
				pShader->SetHolesTexture(cPath);
				break;
		}
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetEffectShaderTexturePath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESEffectShader* pShader = nullptr;
	uint32_t uiTexture;
	const char* pPath = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pShader, &uiTexture) && pShader && IS_TYPE(pShader, TESEffectShader) && uiTexture >= 0 && uiTexture <= 2) {
		switch (uiTexture) {
			case 0:
				pPath = pShader->GetFillTexture()->GetTextureName();
				break;
			case 1:
				pPath = pShader->GetParticleTexture()->GetTextureName();
				break;
			case 2:
				pPath = pShader->GetHolesTexture()->GetTextureName();
				break;
		}
		g_strInterface->Assign(PASS_COMMAND_ARGS, pPath);
	}
	return true;
}

static uint32_t __fastcall SwapRGB(uint32_t rgbhex) {
	const uint32_t r = (rgbhex >> 0x10) & 0xFF;
	const uint32_t g = (rgbhex >> 0x8) & 0xFF;
	const uint32_t b = (rgbhex) & 0xFF;
	return (b << 0x10) + (g << 0x8) + r;
}

bool Cmd_SetEffectShaderTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESEffectShader* pShader = nullptr;
	uint32_t uiTrait = UINT32_MAX;
	float fValue = 0.f;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pShader, &uiTrait, &fValue) && pShader && IS_TYPE(pShader, TESEffectShader) && uiTrait >= 0 && uiTrait <= 76) {
		switch (uiTrait) {
		case 0:
			pShader->GetData()->ucFlags = static_cast<uint8_t>(fValue);
			break;
		case 61:
		{
			TESForm* pFoundForm = TESForm::GetFormByNumericID(fValue);
			if (pFoundForm && IS_TYPE(pFoundForm, BGSDebris))
				pShader->SetAddonModels(static_cast<BGSDebris*>(pFoundForm));
		}
		break;
		case 4:
		case 14:
		case 47:
		case 48:
		case 49:
			reinterpret_cast<uint32_t*>(pShader)[6 + uiTrait] = SwapRGB(static_cast<uint32_t>(fValue));
			break;
		case 1:
		case 2:
		case 3:
		case 23:
		case 24:
		case 25:
		case 26:
		case 27:
		case 67:
		case 69:
		case 70:
			reinterpret_cast<uint32_t*>(pShader)[6 + uiTrait] = static_cast<uint32_t>(fValue);
			break;
		default:
			reinterpret_cast<float*>(pShader)[6 + uiTrait] = fValue;
			break;
		}
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetEffectShaderTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESEffectShader* pShader = nullptr;
	uint32_t uiTrait = UINT32_MAX;
	uint32_t uiColor;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pShader, &uiTrait) && pShader && IS_TYPE(pShader, TESEffectShader) && uiTrait >= 0 && uiTrait <= 76) {
		switch (uiTrait) {
		case 0:
			arResult.dVal = pShader->GetData()->ucFlags;
			break;
		case 61:
			if (pShader->GetAddonModels())
				arResult.SetForm(pShader->GetAddonModels());
			break;
		case 4:
		case 14:
		case 47:
		case 48:
		case 49:
			uiColor = SwapRGB(reinterpret_cast<uint32_t*>(pShader)[6 + uiTrait]);
			arResult.dVal = uiColor;
			if (Script::GetConsoleOuput()) 
				Interface::PrintLine("GetEffectShaderTraitNumeric %d >> 0x%08X", uiTrait, uiColor);
			return true;
			break;
		case 1:
		case 2:
		case 3:
		case 23:
		case 24:
		case 25:
		case 26:
		case 27:
		case 67:
		case 69:
		case 70:
			arResult.dVal = reinterpret_cast<uint32_t*>(pShader)[6 + uiTrait];
			break;
		default:
			arResult.dVal = reinterpret_cast<float*>(pShader)[6 + uiTrait];
			break;
		}
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetEffectShaderTraitNumeric %d >> %.2f", uiTrait, arResult);
	}
	return true;
}

bool Cmd_GetAvailablePerks_Execute(COMMAND_ARGS) {
	arResult.Reset();
	Actor* pTarget = PlayerCharacter::GetSingleton();
	if (apCallerRef && apCallerRef->IsActor())
		pTarget = static_cast<Actor*>(apCallerRef);

	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);

	if (pTarget) {
		const int32_t iActorLevel = pTarget->GetActorLevel();
		auto pIter = TESDataHandler::GetSingleton()->kPerks.GetHead();
		while (pIter && !pIter->IsEmpty()) {
			BGSPerk* pPerk = pIter->GetItem();
			pIter = pIter->GetNext();

			if (pPerk->GetLevel() <= 0)
				continue;

			const uint8_t ucRank = pTarget->GetPerkRank(pPerk, false);
			if (ucRank < pPerk->GetNumRanks() && !pPerk->GetIsTrait() && pPerk->IsPerkAttainable(pTarget) && pPerk->GetIsPlayable()) {
				if (pPerk->IsPerkAvailable(pTarget) && pPerk->GetLevel() <= iActorLevel)
					g_arrInterface->AppendElement(pArray, NVSEArrayElement(pPerk));
			}
		}
	}

	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}

bool Cmd_FaceGenRefreshAppearance_Execute(COMMAND_ARGS) {
	arResult.Reset();
	if (apCallerRef && apCallerRef->IsCharacter()) {
		static_cast<Character*>(apCallerRef)->Reset3D();
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_FaceGenGetNthProperty_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESNPC* pNPC = nullptr;
	uint32_t uiData = 0;
	uint32_t uiCtrlID = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNPC, &uiData, &uiCtrlID) && pNPC && IS_TYPE(pNPC, TESNPC) && uiData < 3) {
		const FaceGenCoords* pCoords = pNPC->GetOffsetFaceCoord();
		if (pCoords) {
			const FaceGenSymmetryType eSymmetry = static_cast<FaceGenSymmetryType>(uiData % FaceGenSymmetryType::COUNT);
			const FaceGenDataType eType = static_cast<FaceGenDataType>((uiCtrlID - eSymmetry) / FaceGenDataType::COUNT);
			arResult.dVal = BSFaceGenManager::GetFaceCoordValue(pCoords, eType, eSymmetry, uiCtrlID);
		}
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetFaceGenNthProperty %.2f", arResult);
	}
	return true;
}

bool Cmd_FaceGenSetNthProperty_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESNPC* pNPC = nullptr;
	uint32_t uiData = 0;
	uint32_t uiCtrlID = 0;
	float fValue = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNPC, &uiData, &uiCtrlID, &fValue) && pNPC && IS_TYPE(pNPC, TESNPC) && uiData < 3) {
		FaceGenCoords* pCoords = pNPC->GetOffsetFaceCoord();
		if (pCoords) {
			const FaceGenSymmetryType eSymmetry = static_cast<FaceGenSymmetryType>(uiData % FaceGenSymmetryType::COUNT);
			const FaceGenDataType eType = static_cast<FaceGenDataType>((uiCtrlID - eSymmetry) / FaceGenDataType::COUNT);
			BSFaceGenManager::SetFaceCoordValue(pCoords, eType, eSymmetry, uiCtrlID, fValue);
			arResult.dVal = 1;
		}
	}
	return true;
}

bool Cmd_GetPlayerKarmaTitle_Execute(COMMAND_ARGS) {
	arResult.Reset();
	const char* pTitle = "";
	BOOL bUseAlignment = 0;
	ExtractArgsEx(EXTRACT_ARGS_EX, &bUseAlignment);
	if (bUseAlignment == 1) {
		int karmaTier = TESActorBaseData::GetAlignmentForKarma(PlayerCharacter::GetSingleton()->GetActorValueF(ActorValue::Index::KARMA));
		switch (karmaTier) {
		case 0:
			pTitle = GameSettingCollection::sAlignGood;
			break;
		case 1:
			pTitle = GameSettingCollection::sAlignNeutral;
			break;
		case 2:
			pTitle = GameSettingCollection::sAlignEvil;
			break;
		case 3:
			pTitle = GameSettingCollection::sAlignVeryGood;
			break;
		case 4:
			pTitle = GameSettingCollection::sAlignVeryEvil;
			break;
		}
	}
	else {
		pTitle = TESActorBaseData::GetKarmicTitle(PlayerCharacter::GetSingleton());
	}
	if (Script::GetConsoleOuput()) Interface::PrintLine("GetPlayerKarmaTitle >> %s", pTitle);
	g_strInterface->Assign(PASS_COMMAND_ARGS, pTitle);
	return true;
}

bool Cmd_GetTalkingActivatorActor_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSTalkingActivator* activator = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &activator) && activator && IS_TYPE(activator, BGSTalkingActivator)) {
		if (activator->GetTempRef()) {
			arResult.SetForm(activator->GetTempRef());
		}
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetTalkingActivatorActor >> 0x%X", arResult);
	}
	return true;
}

bool Cmd_GetActorEffectType_Execute(COMMAND_ARGS) {
	arResult.Reset();
	SpellItem* pSpell = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pSpell) && pSpell && IS_TYPE(pSpell, SpellItem)) {
		arResult.dVal = pSpell->GetSpellType();
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetActorEffectType >> %.2f", arResult);
	}
	else {
		arResult.dVal = -1;
	}
	return true;
}

bool Cmd_GetBodyPartTraitString_Execute(COMMAND_ARGS) {
	arResult.Reset();
	const char* pText = nullptr;
	BGSBodyPartData* pPartData = nullptr;
	BODY_PART_TYPE ePartType;
	uint32_t uiStringType;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pPartData, &ePartType, &uiStringType) && pPartData && InRange(ePartType)) {
		if (IS_ID(pPartData, BGSBodyPartData) && (uiStringType <= 5)) {
			const BGSBodyPart* pBodyPart = pPartData->GetBodyPart(ePartType);
			if (pBodyPart) {
				switch (uiStringType) {
				case 1:
					pText = pBodyPart->GetNodeName();
					break;
				case 2:
					pText = pBodyPart->GetTargetName();
					break;
				case 3:
					pText = pBodyPart->GetIKStartNodeName();
					break;
				case 4:
					pText = pBodyPart->GetPartName();
					break;
				case 5:
					pText = pBodyPart->GetGoreObjectName();
					break;
				default:
					break;
				}
			}
		}

		if (!pText)
			pText = "";

		g_strInterface->Assign(PASS_COMMAND_ARGS, pText);
	}
	return true;
}

bool Cmd_GetMessageIconPath_Execute(COMMAND_ARGS) {
	BOOL bFemale = FALSE;
	TESForm* pForm = nullptr;
	const char* pPath = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &bFemale) && pForm) {
		TESBipedModelForm* pBiped = TESBipedModelForm::GetFormAsBipedModel(pForm);
		if (pBiped) {
			const SEX eSex = bFemale ? SEX::FEMALE : SEX::MALE;
			pPath = pBiped->kMessageIcons[eSex].GetMessageIconTextureName();
		}
		else {
			BGSMessageIcon* pIcon = DYNAMIC_CAST(pForm, TESForm, BGSMessageIcon);
			if (pIcon)
				pPath = pIcon->GetMessageIconTextureName();
		}
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetMessageIconPath >> %s", pPath);
		g_strInterface->Assign(PASS_COMMAND_ARGS, pPath);
	}
	return true;
}

bool Cmd_SetMessageIconPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	char cPath[MAX_PATH] = {};
	BOOL bFemale = FALSE;
	TESForm* pForm = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cPath, &pForm, &bFemale) && pForm) {
		TESBipedModelForm* pBiped = TESBipedModelForm::GetFormAsBipedModel(pForm);
		if (pBiped) {
			const SEX eSex = bFemale ? SEX::FEMALE : SEX::MALE;
			pBiped->SetMessageIcon(eSex, cPath);
			arResult.dVal = 1;
		}
		else {
			BGSMessageIcon* pIcon = DYNAMIC_CAST(pForm, TESForm, BGSMessageIcon);
			if (pIcon) {
				pIcon->SetMessageIconTextureName(cPath);
				arResult.dVal = 1;
			}
		}
	}
	return true;
}

bool Cmd_SetNoteRead_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSNote* pNote = nullptr;
	BOOL bRead = FALSE;
	BOOL bSave = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pNote, &bRead, &bSave) && pNote) {
		{
			AutoSaveFormChanges kChanges(bSave);
			pNote->SetHasBeenRead(bRead > 0);
		}
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetQuestDelay_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESQuest* pQuest = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pQuest) && pQuest && IS_TYPE(pQuest, TESQuest)) {
		arResult.dVal = pQuest->GetScriptProcessingDelay();
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetQuestDelay >> %.3f", arResult);
	}
	return true;
}

bool Cmd_GetWeaponVATSTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	uint32_t uiTrait = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon, &uiTrait) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP)) {
		switch (uiTrait) {
		case 1:
			arResult.dVal = pWeapon->GetVATSSpecialAttackSkillRequirement();
			break;
		case 2:
			arResult.dVal = pWeapon->GetVATSSpecialAttackDamageMultiplier();
			break;
		case 3:
			arResult.dVal = pWeapon->GetVATSSpecialAttackAPCost();
			break;
		case 4:
			arResult.dVal = pWeapon->GetVATSSpecialAttackSilent();
			break;
		case 5:
			arResult.dVal = pWeapon->GetVATSSpecialAttackModRequirement();
			break;
		}
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetWeaponVATSTraitNumeric %d >> %f", uiTrait, arResult);
	}
	return true;
}

bool Cmd_SetWeaponVATSTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	uint32_t uiTrait = 0;
	float fValue;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon, &uiTrait, &fValue) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP)) {
		arResult.dVal = 1;
		switch (uiTrait) {
		case 1:
			pWeapon->SetVATSSpecialAttackSkillRequirement(fValue);
			break;
		case 2:
			pWeapon->SetVATSSpecialAttackDamageMultiplier(fValue);
			break;
		case 3:
			pWeapon->SetVATSSpecialAttackAPCost(fValue);
			break;
		case 4:
			pWeapon->SetVATSSpecialAttackSilent(fValue > 0.f);
			break;
		case 5:
			pWeapon->SetVATSSpecialAttackModRequirement(fValue > 0.f);
			break;
		default:
			arResult.Reset();
			break;
		}
	}
	return true;
}

SPEC_NOINLINE bool Cmd_GetQuestFailed_Eval(COMMAND_ARGS_EVAL) {
	arResult.Reset();
	TESQuest* pQuest = aParam1.As<TESQuest*>();
	if (pQuest && pQuest->GetFormType() == FORM_TYPE::TESQuest)
		arResult.dVal = pQuest->GetFailed();
	return true;
}

bool Cmd_GetQuestFailed_Execute(COMMAND_ARGS) {
	TESQuest* pQuest = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pQuest);
	Cmd_GetQuestFailed_Eval(nullptr, pQuest, nullptr, arResult);
	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetQuestFailed >> %.2f", arResult);
	return true;
}

bool Cmd_GetWeaponWorldModelPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	const char* pPath = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP)) {
		pPath = pWeapon->kWorldModel.GetModel();
		g_strInterface->Assign(PASS_COMMAND_ARGS, pPath);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetWeaponWorldModelPath >> %s", pPath);
	}
	return true;
}

bool Cmd_SetWeaponWorldModelPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon, &cPath) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP)) {
		pWeapon->kWorldModel.SetModel(cPath);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_SetProjectileSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSProjectile* pProjectile = nullptr;
	TESSound* pSound = nullptr;
	int uiSoundType = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pProjectile, &uiSoundType, &pSound) && pProjectile && IS_TYPE(pProjectile, BGSProjectile) && pSound && IS_TYPE(pSound, TESSound) && uiSoundType <= 3) {
		arResult.dVal = 1;
		switch (uiSoundType) {
		case 1:
			pProjectile->SetActiveSound(pSound);
			break;
		case 2:
			pProjectile->SetCountdownSound(pSound);
			break;
		case 3:
			pProjectile->SetDeactivateSound(pSound);
			break;
		default:
			arResult.Reset();
			break;
		}
	}
	return true;
}

bool Cmd_SetExplosionSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSExplosion* pExplosion = nullptr;
	TESSound* pSound = nullptr;
	uint32_t uiSoundType = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pExplosion, &uiSoundType, &pSound) && pExplosion && IS_TYPE(pExplosion, BGSExplosion) && pSound && IS_TYPE(pSound, TESSound) && uiSoundType <= 2) {
		if (uiSoundType == 1)
			pExplosion->SetSound1(pSound);
		else
			pExplosion->SetSound2(pSound);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetCreatureCombatSkill_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESCreature* pCreature = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pCreature);

	if (!pCreature) {
		if (!apCallerRef || !apCallerRef->IsCreature()) 
			return true;
		
		pCreature = static_cast<TESCreature*>(static_cast<Actor*>(apCallerRef)->GetTemplateObjectReference());
	}

	if (pCreature && pCreature->GetFormType() == FORM_TYPE::TESCreature)
		arResult.dVal = pCreature->kData.ucCombatSkill;

	return true;
}

bool Cmd_SetContainerSound_Execute(COMMAND_ARGS) {
	int32_t iSoundType = -1;
	TESObjectCONT* pContainer = nullptr;
	TESSound* pSound = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pContainer, &iSoundType, &pSound) && pContainer && IS_ID(pContainer, TESObjectCONT)) {
		if (pSound && !IS_ID(pSound, TESSound))
			return true;

		arResult.dVal = 1;
		switch (iSoundType) {
		case 0:
			pContainer->SetOpenSound(pSound);
			break;
		case 1:
			pContainer->SetCloseSound(pSound);
			break;
		case 2:
			pContainer->SetLoopSound(pSound);
			break;
		default:
			arResult.Reset();
			break;
		}
	}
	return true;
}

bool Cmd_GetContainerSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	int32_t iSoundType = -1;
	TESObjectCONT* pContainer = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pContainer, &iSoundType) && pContainer && IS_ID(pContainer, TESObjectCONT)) {
		TESSound* pSound = nullptr;
		switch (iSoundType) {
		case 0:
			pSound = pContainer->GetOpenSound();
			break;
		case 1:
			pSound = pContainer->GetCloseSound();
			break;
		case 2:
			pSound = pContainer->GetLoopSound();
			break;
		}

		if (pSound)
			arResult.SetForm(pSound);
	}
	return true;
}

bool Cmd_GetRaceFlag_Execute(COMMAND_ARGS) {
	TESRace* pRace = nullptr;
	uint32_t uiBit = 32;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRace, &uiBit) && pRace && IS_TYPE(pRace, TESRace) && uiBit < 32) {
		arResult.dVal = pRace->kData.uiFlags.GetBit(uiBit);
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetRaceFlag >> %.f", arResult);
	}
	return true;
}

bool Cmd_SetRaceFlag_Execute(COMMAND_ARGS) {
	TESRace* pRace = nullptr;
	uint32_t uiBit = 32;
	BOOL bSet = FALSE;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRace, &uiBit, &bSet) && pRace && IS_TYPE(pRace, TESRace) && uiBit < 32) {
		pRace->kData.uiFlags.SetBit(uiBit, bSet);
		arResult.dVal = 1;
	}
	return true;
}

// 0 - alive, 1 - dying/ragdolled, 2 - dead, 3 - unconscious, 5 - restrained, 6 - essential unconscious
SPEC_NOINLINE bool Cmd_GetLifeState_Eval(COMMAND_ARGS_EVAL) {
	arResult.dVal = -1;
	if (apCallerRef && apCallerRef->IsActor())
		arResult.dVal = static_cast<Actor*>(apCallerRef)->GetLifeState();
	return true;
}

bool Cmd_GetLifeState_Execute(COMMAND_ARGS) {
	Cmd_GetLifeState_Eval(apCallerRef, nullptr, nullptr, arResult);
	if (Script::GetConsoleOuput()) 
		Interface::PrintLine("GetLifeState >> %.f", arResult);
	return true;
}

bool Cmd_GetFactionMembers_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESFaction* pFaction = nullptr;
	int32_t iRank = -1;
	NVSEArrayVar* factionMemberArr = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pFaction, &iRank) && pFaction) {
		TESDataHandler::GetSingleton()->pObjects->ForEach([&](TESObject* apObject) {
			if (!apObject || !apObject->IsActorBase())
				return;

			TESActorBase* pActorBase = static_cast<TESActorBase*>(apObject);
			if (pActorBase->GetFactionList()->IsEmpty())
				return;

			auto pIter = pActorBase->GetFactionList();
			while (pIter && !pIter->IsEmpty()) {
				FactionRank* pRank = pIter->GetItem();
				pIter = pIter->GetNext();
				if (pRank && pRank->pFaction == pFaction && (iRank == -1 || iRank == pRank->cRank))
					g_arrInterface->AppendElement(factionMemberArr, NVSEArrayElement(pActorBase));
			}
		});
	}
	g_arrInterface->AssignCommandResult(factionMemberArr, arResult);
	return true;
}

bool Cmd_SetEquipType_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	BGSEquipType::Type eType = BGSEquipType::Type::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &eType) && pForm && InRange(eType)) {
		BGSEquipType* pEquipType = DYNAMIC_CAST(GetTESObject(pForm), TESForm, BGSEquipType);
		if (pEquipType) {
			pEquipType->SetEquipType(eType);
			arResult.dVal = 1;
		}
	}
	return true;
}

bool Cmd_GetRaceHeadModelPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESRace* pRace = nullptr;
	TESRace::HeadPart ePart = TESRace::HeadPart::COUNT;
	SEX eSex = SEX::NONE;
	const char* pPath = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRace, &ePart, &eSex) && pRace && IS_TYPE(pRace, TESRace)) {
		if (InRange(eSex) && ePart < TESRace::HeadPart::COUNT) {
			pPath = pRace->GetHeadPartModel(eSex, ePart)->GetModel();
			g_strInterface->Assign(PASS_COMMAND_ARGS, pPath);
			if (Script::GetConsoleOuput()) {
				Interface::PrintLine("GetRaceHeadModelPath %i %i >> %s", ePart, eSex, pPath);
			}
		}
	}
	return true;
}

bool Cmd_GetRaceBodyModelPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESRace* pRace = nullptr;
	TESRace::BodyPart ePart = TESRace::BodyPart::COUNT;
	SEX eSex = SEX::NONE;
	const char* pPath = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRace, &ePart, &eSex) && pRace && IS_TYPE(pRace, TESRace)) {
		if (InRange(eSex) && ePart < TESRace::BodyPart::COUNT) {
			pPath = pRace->GetBodyPartModel(eSex, ePart)->GetModel();
			g_strInterface->Assign(PASS_COMMAND_ARGS, pPath);
			if (Script::GetConsoleOuput()) {
				Interface::PrintLine("GetRaceBodyModelPath %i %i >> %s", ePart, eSex, pPath);
			}
		}
	}
	return true;
}

bool Cmd_GetFacegenModelFlag_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	uint32_t uiBit = 8;
	BOOL bFemale = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &uiBit, &bFemale) && pForm && uiBit < 8) {
		TESBipedModelForm* pBipedModel = TESBipedModelForm::GetFormAsBipedModel(pForm);
		if (pBipedModel) {
			const SEX eSex = bFemale ? SEX::FEMALE : SEX::MALE;
			arResult.dVal = pBipedModel->kBipedModels[eSex].ucFlags.GetBit(uiBit);
			if (Script::GetConsoleOuput())
				Interface::PrintLine("GetFacegenModelFlag %i %i >> %.f", uiBit, bFemale, arResult);
		}
	}
	return true;
}

bool Cmd_SetFacegenModelFlag_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	uint32_t uiBit = 8;
	BOOL bFemale = FALSE;
	BOOL bEnable = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &uiBit, &bFemale, &bEnable) && pForm && uiBit < 8) {
		TESBipedModelForm* pBipedModel = TESBipedModelForm::GetFormAsBipedModel(pForm);
		if (pBipedModel) {
			const SEX eSex = bFemale ? SEX::FEMALE : SEX::MALE;
			pBipedModel->kBipedModels[eSex].ucFlags.SetBit(uiBit, bEnable);
			arResult.dVal = 1;
		}
	}
	return true;
}

SPEC_NOINLINE bool Cmd_GetBaseScale_Eval(COMMAND_ARGS_EVAL) {
	arResult.Reset();
	TESActorBase* pBase = aParam1.As<TESActorBase*>();
	if (pBase) {
		const FORM_TYPE eType = pBase->GetFormType();
		if (eType == FORM_TYPE::TESNPC)
			arResult.dVal = static_cast<TESNPC*>(pBase)->GetHeight();
		else if (eType == FORM_TYPE::TESCreature)
			arResult.dVal = static_cast<TESCreature*>(pBase)->GetBaseScale();
	}
	else if (apCallerRef) {
		arResult.dVal = apCallerRef->GetScale();
	}
	return true;
}

bool Cmd_GetBaseScale_Execute(COMMAND_ARGS) {
	TESActorBase* pBase = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pBase);
	Cmd_GetBaseScale_Eval(apCallerRef, pBase, nullptr, arResult);
	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetBaseScale : %0.2f", arResult);
	return true;
}

bool Cmd_RemovePrimitive_Execute(COMMAND_ARGS) {
	arResult.Reset();
	if (apCallerRef->GetExtra()->HasExtra<ExtraPrimitive>()) {
		ExtraPrimitive* pPrimitive = apCallerRef->GetExtra()->GetExtraData<ExtraPrimitive>();
		apCallerRef->GetExtra()->RemoveExtra(pPrimitive, true);
		UpdateReference3D(apCallerRef);
		arResult.dVal = 1;
	}
	return true;
}
bool Cmd_GetPrimitiveType_Execute(COMMAND_ARGS) {
	ExtraPrimitive* pPrimitive = apCallerRef->GetExtra()->GetExtraData<ExtraPrimitive>();
	arResult.dVal = (pPrimitive && pPrimitive->pPrimitive) ? pPrimitive->pPrimitive->GetType() : 0;
	return true;
}

bool Cmd_GetMusicTypePath_Execute(COMMAND_ARGS) {
	BGSMusicType* pMusic = nullptr;
	const char* pPath = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMusic) && pMusic && IS_TYPE(pMusic, BGSMusicType)) {
		pPath = pMusic->GetSoundFile();
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetMusicTypePath >> %s", pPath);
	}
	g_strInterface->Assign(PASS_COMMAND_ARGS, pPath);
	return true;
}

bool Cmd_GetMusicTypeDB_Execute(COMMAND_ARGS) {
	BGSMusicType* pMusic = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMusic) && pMusic && IS_TYPE(pMusic, BGSMusicType)) {
		arResult.dVal = pMusic->fAttenuation;
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetMusicTypeDB >> %f", arResult);
	}
	return true;
}

bool Cmd_SetMusicTypeDB_Execute(COMMAND_ARGS) {
	BGSMusicType* pMusic = nullptr;
	float fAttenuation = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMusic, &fAttenuation) && pMusic && IS_TYPE(pMusic, BGSMusicType)) {
		pMusic->fAttenuation = fAttenuation;
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_SetMusicTypePath_Execute(COMMAND_ARGS) {
	BGSMusicType* pMusic = nullptr;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMusic, &cPath) && pMusic && IS_TYPE(pMusic, BGSMusicType)) {
		pMusic->SetSoundFile(cPath);
		arResult.dVal = 1;
	}
	return true;
}

// JIP function with a fix for detrimental effects, deprecated
bool Cmd_GetActorValueModifierAlt_Execute(COMMAND_ARGS) {
	arResult.Reset();
	return true;
}

// JIP function with a sanity check to prevent errors, deprecated
bool Cmd_GetBufferedCellsAlt_Execute(COMMAND_ARGS) {
	arResult.Reset();
	return true;
}

bool Cmd_SetWeapon1stPersonModel_Execute(COMMAND_ARGS) {
	TESObjectWEAP* pWeapon = nullptr;
	uint32_t uiType = UINT32_MAX;
	TESObjectSTAT* pStatic = nullptr;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon, &uiType, &pStatic) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP) && (!pStatic || IS_TYPE(pStatic, TESObjectSTAT)) && uiType <= 7) {
		arResult.dVal = 1;
		switch (uiType) {
		case 0:
			pWeapon->p1stPersonObject = pStatic;
			break;
		case 1:
			pWeapon->p1stPersonModObjects[0] = pStatic;
			break;
		case 2:
			pWeapon->p1stPersonModObjects[1] = pStatic;
			break;
		case 3:
			pWeapon->p1stPersonModObjects[3] = pStatic;
			break;
		case 4:
			pWeapon->p1stPersonModObjects[2] = pStatic;
			break;
		case 5:
			pWeapon->p1stPersonModObjects[5] = pStatic;
			break;
		case 6:
			pWeapon->p1stPersonModObjects[4] = pStatic;
			break;
		case 7:
			pWeapon->p1stPersonModObjects[6] = pStatic;
			break;
		default:
			arResult.Reset();
			break;
		}
	}
	return true;
}

bool Cmd_GetWeapon1stPersonModel_Execute(COMMAND_ARGS) {
	TESObjectWEAP* pWeapon = nullptr;
	uint32_t uiType = UINT32_MAX;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon, &uiType) && pWeapon && IS_TYPE(pWeapon, TESObjectWEAP) && uiType <= 7) {
		TESObjectSTAT* pStatic = nullptr;
		switch (uiType) {
		case 0:
			pStatic = pWeapon->p1stPersonObject;
			break;
		case 1:
			pStatic = pWeapon->p1stPersonModObjects[0];
			break;
		case 2:
			pStatic = pWeapon->p1stPersonModObjects[1];
			break;
		case 3:
			pStatic = pWeapon->p1stPersonModObjects[3];
			break;
		case 4:
			pStatic = pWeapon->p1stPersonModObjects[2];
			break;
		case 5:
			pStatic = pWeapon->p1stPersonModObjects[5];
			break;
		case 6:
			pStatic = pWeapon->p1stPersonModObjects[4];
			break;
		case 7:
			pStatic = pWeapon->p1stPersonModObjects[6];
			break;
		}

		if (pStatic)
			arResult.SetForm(pStatic);
	}
	return true;
}

bool Cmd_GetIMODAnimatable_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESImageSpaceModifier* pModifier = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pModifier) && pModifier && IS_TYPE(pModifier, TESImageSpaceModifier)) {
		arResult.dVal = pModifier->GetAnimatable();
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetIMODAnimatable >> %.f", arResult);
	}
	return true;
}

bool Cmd_SetIMODAnimatable_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESImageSpaceModifier* pModifier = nullptr;
	BOOL bAnimatable = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pModifier, &bAnimatable) && pModifier && IS_TYPE(pModifier, TESImageSpaceModifier)) {
		pModifier->SetAnimatable(bAnimatable > 0);
		arResult.dVal = 1;
		if (Script::GetConsoleOuput())
			Interface::PrintLine("SetIMODAnimatable >> %d", pModifier->GetAnimatable());
	}
	return true;
}

// A modified version of GetCalculatedWeaponDamage, all credits go to JazzIsParis
bool Cmd_GetCalculatedWeaponDPS_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectWEAP* pWeapon = nullptr;
	if (!ExtractArgsEx(EXTRACT_ARGS_EX, &pWeapon)) 
		return true;

	float fCondition = 1.f;
	ExtraDataList* pExtraList = nullptr;
	if (!pWeapon) {
		if (!apCallerRef) 
			return true;
		
		InventoryRef* pInvRef = InventoryRefGetForID(apCallerRef->GetFormID());
		if (!pInvRef) {
			TESForm* pBaseForm = apCallerRef->GetObjectReference();
			if (!pBaseForm || !IS_ID(pBaseForm, TESObjectWEAP))
				return true;

			pWeapon = static_cast<TESObjectWEAP*>(pBaseForm);
			fCondition = apCallerRef->GetHealth();
		}
		else if (pInvRef->pForm && IS_ID(pInvRef->pForm, TESObjectWEAP)) {
			pWeapon = static_cast<TESObjectWEAP*>(pInvRef->pForm);
			if (pInvRef->pExtraDataList) {
				fCondition = pInvRef->pItemChange->GetItemHealth(true) / 100.0F;
				pExtraList = pInvRef->pExtraDataList;
			}
		}
	}

	if (!pWeapon || !IS_ID(pWeapon, TESObjectWEAP))
		return true;

	MiddleHighProcess* pAIProcess = static_cast<MiddleHighProcess*>(PlayerCharacter::GetSingleton()->GetCurrentAIProcess());

	ItemChange* pWeaponItem = pAIProcess->GetCurrentWeapon();

	TESForm* pAmmo = nullptr;
	if (!pExtraList && pWeaponItem && pWeaponItem->pObject == pWeapon && pAIProcess->GetCurrentAmmo())
		pAmmo = pAIProcess->GetCurrentAmmo()->pObject;

	if (!pAmmo)
		pAmmo = pWeapon->GetCurrentAmmo(nullptr);

	pAIProcess->pCurrentWeapon = nullptr;
	arResult.dVal = GetWeaponDPS(PlayerCharacter::GetSingleton(), pWeapon, fCondition, 1, pWeaponItem, 0, 0, -1, 0.0, 0.0, 0, 0, pAmmo);
	pAIProcess->pCurrentWeapon = pWeaponItem;

	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetCalculatedWeaponDPS >> %f", arResult);
	return true;
}

bool Cmd_IsCellVisited_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectCELL* pCell = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCell) && pCell && IS_TYPE(pCell, TESObjectCELL)) {
		if (pCell->GetSeenData())
			arResult.dVal = 1;

		if (Script::GetConsoleOuput())
			Interface::PrintLine("IsCellVisited >> %.0f", arResult);
	}
	return true;
}

bool Cmd_IsCellExpired_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectCELL* pCell = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCell) && pCell && IS_TYPE(pCell, TESObjectCELL)) {
		const uint32_t uiDetachTime = pCell->GetDetachTime();
		if (uiDetachTime == 0) {
			arResult.dVal = -1;
		}
		else if (uiDetachTime == static_cast<uint32_t>(-1) || uiDetachTime == static_cast<uint32_t>(-2)) { 
			// -1 is used by ResetInterior, -2 by ShowOff's ResetInteriorAlt.
			arResult.dVal = 1;
		}
		else {
			const uint32_t uiHoursToRespawnCell = TESObjectCELL::GetHoursToClearCorpses();
			const uint32_t uiGameHoursPassed = Calendar::GetSingleton()->GetHoursPassed();
			arResult.dVal = (uiGameHoursPassed - uiDetachTime) >= uiHoursToRespawnCell;
		}
		if (Script::GetConsoleOuput())
			Interface::PrintLine("IsCellExpired >> %.0f", arResult);
	}
	return true;
}

bool Cmd_GetBaseEffectAV_Execute(COMMAND_ARGS) {
	arResult.dVal = -1;
	EffectSetting* pEffect = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pEffect) && pEffect && IS_TYPE(pEffect, EffectSetting)) {
		if (pEffect->IsAssociatedActorValueUsed())
			arResult.dVal = pEffect->GetAssociatedActorValue();
	}
	return true;
}

bool Cmd_GetBaseEffectArchetype_Execute(COMMAND_ARGS) {
	arResult.dVal = -1;
	EffectSetting* pEffect = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pEffect) && pEffect && IS_TYPE(pEffect, EffectSetting))
		arResult.dVal = pEffect->GetEffectArchetype();
	return true;
}

bool Cmd_GetHotkeySlot_Execute(COMMAND_ARGS) {
	arResult.Reset();
	if (!apCallerRef)
		return true;

	const InventoryRef* pInvRef = InventoryRefGetForID(apCallerRef->GetFormID());
	if (!pInvRef || pInvRef->pContainerRef != PlayerCharacter::GetSingleton())
		return true;

	if (!pInvRef->pForm)
		return true;

	const FORM_TYPE eFormType = pInvRef->pForm->GetFormType();
	if (eFormType != FORM_TYPE::TESObjectARMO && eFormType != FORM_TYPE::TESObjectWEAP && eFormType != FORM_TYPE::AlchemyItem && eFormType != FORM_TYPE::TESObjectBOOK)
		return true;

	const ExtraDataList* pExtraData = pInvRef->pExtraDataList;
	if (!pExtraData)
		return true;

	const ExtraHotkey* pHotkey = pExtraData->GetExtraData<ExtraHotkey>();
	if (pHotkey)
		arResult.dVal = pHotkey->ucIndex + 1;

	return true;
}

bool Cmd_GetMineArmedEx_Execute(COMMAND_ARGS) {
	arResult.Reset();
	if (!IS_ID(apCallerRef, GrenadeProjectile))
		return true;

	const GrenadeProjectile* pGrenade = static_cast<GrenadeProjectile*>(apCallerRef);
	const BGSProjectile* pBase = pGrenade->GetProjectileBase();
	if (!pBase)
		return true;
	
	if (!pGrenade->uiProjectileFlags.bTurnedOff && pGrenade->IsMine() && pBase->GetCanTurnOff())
		arResult.dVal = 1;

	return true;
}

namespace {
	enum CameraShotTrait : int32_t {
		INVALID = -1,
		ACTION = 0,
		LOCATION = 1,
		TARGET = 2,
		PLAYER_TIME_MULT = 3,
		TARGET_TIME_MULT = 4,
		GLOBAL_TIME_MULT = 5,
		MAX_TIME = 6,
		MIN_TIME = 7,
		TARGET_PCT_BETWEEN_ACTORS = 8,
	};
}

bool Cmd_GetCameraShotTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	CameraShotTrait eTraitID = CameraShotTrait::INVALID;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot, &eTraitID) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot)) {
		BGSCameraShot::Data& rData = pCameraShot->kData;
		switch (eTraitID) {
		case CameraShotTrait::ACTION:
			arResult.dVal = rData.eAction;
			break;
		case CameraShotTrait::LOCATION:
			arResult.dVal = rData.eLocation;
			break;
		case CameraShotTrait::TARGET:
			arResult.dVal = rData.eTarget;
			break;
		case CameraShotTrait::PLAYER_TIME_MULT:
			arResult.dVal = rData.fPlayerTimeMult;
			break;
		case CameraShotTrait::TARGET_TIME_MULT:
			arResult.dVal = rData.fTargetTimeMult;
			break;
		case CameraShotTrait::GLOBAL_TIME_MULT:
			arResult.dVal = rData.fGlobalTimeMult;
			break;
		case CameraShotTrait::MAX_TIME:
			arResult.dVal = rData.fMaxTime;
			break;
		case CameraShotTrait::MIN_TIME:
			arResult.dVal = rData.fMinTime;
			break;
		case CameraShotTrait::TARGET_PCT_BETWEEN_ACTORS:
			arResult.dVal = rData.fTargetPercentBetweenActors;
			break;
		default:
			return true;
		}

		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetCameraShotTraitNumeric %d >> %.2f", eTraitID, arResult);
	}
	return true;
}

bool Cmd_SetCameraShotTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	CameraShotTrait eTraitID = CameraShotTrait::INVALID;
	float fValue = 0.0f;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot, &eTraitID, &fValue) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot)) {
		BGSCameraShot::Data& rData = pCameraShot->kData;
		arResult.dVal = 1;
		switch (eTraitID) {
		case CameraShotTrait::ACTION:
			rData.eAction = static_cast<BGSCameraShot::Action>(fValue);
			break;
		case CameraShotTrait::LOCATION:
			rData.eLocation = static_cast<BGSCameraShot::Object>(fValue);
			break;
		case CameraShotTrait::TARGET:
			rData.eTarget = static_cast<BGSCameraShot::Object>(fValue);
			break;
		case CameraShotTrait::PLAYER_TIME_MULT:
			rData.fPlayerTimeMult = fValue;
			break;
		case CameraShotTrait::TARGET_TIME_MULT:
			rData.fTargetTimeMult = fValue;
			break;
		case CameraShotTrait::GLOBAL_TIME_MULT:
			rData.fGlobalTimeMult = fValue;
			break;
		case CameraShotTrait::MAX_TIME:
			rData.fMaxTime = fValue;
			break;
		case CameraShotTrait::MIN_TIME:
			rData.fMinTime = fValue;
			break;
		case CameraShotTrait::TARGET_PCT_BETWEEN_ACTORS:
			rData.fTargetPercentBetweenActors = fValue;
			break;
		default:
			break;
		}
	}
	return true;
}

bool Cmd_GetCameraShotFlags_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot)) {
		arResult.dVal = pCameraShot->kData.uiFlags;
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetCameraShotFlags >> %08X", pCameraShot->kData.uiFlags);
	}
	return true;
}

bool Cmd_SetCameraShotFlags_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	uint32_t uiFlags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot, &uiFlags) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot)) {
		pCameraShot->kData.uiFlags = uiFlags;
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetCameraShotPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot)) {
		const char* pModel = pCameraShot->GetModel();
		g_strInterface->Assign(PASS_COMMAND_ARGS, pModel);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetCameraShotPath >> %s", pModel);
	}
	return true;
}

bool Cmd_SetCameraShotPath_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	char cNewPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot, &cNewPath) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot) && cNewPath[0]) {
		pCameraShot->SetModel(cNewPath);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetCameraShotImageSpaceModifier_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot)) {
		TESImageSpaceModifier* pIMOD = pCameraShot->GetFormImageSpaceModifier();
		if (pIMOD) {
			arResult.SetForm(pIMOD);
		}
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetCameraShotImageSpaceModifier >> %s", pIMOD ? pIMOD->GetFormEditorID() : "None");
	}
	return true;
}

bool Cmd_SetCameraShotImageSpaceModifier_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSCameraShot* pCameraShot = nullptr;
	TESImageSpaceModifier* pIMOD = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCameraShot, &pIMOD) && pCameraShot && IS_TYPE(pCameraShot, BGSCameraShot)) {
		if (pIMOD && !IS_TYPE(pIMOD, TESImageSpaceModifier))
			return true;

		pCameraShot->SetFormImageSpaceModifier(pIMOD);
		arResult.dVal = 1;
	}
	return true;
}

namespace RefWalker {
	using ReferenceFilterFunc = bool(__fastcall*)(const struct FilterData& arFilter, TESObjectREFR* apRef);

	template<typename T>
	using ScrapVector = std::vector<T, BSScrapAllocator<T>>;

	struct ALIGN16 FilterData {
		FilterData(TESObjectREFR* apCaller, Script* apScript, float afConeSize, float afHeading, const NiPoint4& akPosAndDist, const TESForm* apSpace = nullptr)
			: pCaller(apCaller), pScript(apScript), fConeSize(afConeSize * 0.017453292f), fHeading(afHeading), kPosAndDist(akPosAndDist), pSpace(apSpace) {}

		ScrapVector<ReferenceFilterFunc>	kFilterFunctions;
		Script*								pScript;
		ScrapVector<FORM_TYPE>				kTypeFilters;
		TESObjectREFR*						pCaller;
		float								fConeSize;
		float								fHeading;
		PROCESS_TYPE 						eProcessLevel;
		const TESForm*						pSpace;
		NiPoint4							kPosAndDist;

		bool __fastcall CheckFormType(TESObjectREFR* apRef) const {
			for (FORM_TYPE eTypeFilter : kTypeFilters) {
				if (apRef->GetFormType() == eTypeFilter || apRef->GetObjectReference()->GetFormType() == eTypeFilter)
					return true;
			}

			return false;
		}

		bool __fastcall CheckDistance(TESObjectREFR* apRef) const {
			const float fDistance = apRef->GetPosition().SqrDistance(NiPoint3(kPosAndDist));
			return fDistance <= kPosAndDist.w;
		}

		static float __fastcall GetAngle(const NiPoint3& arVector, float afHeading) {
			float fAngle = (CdeclCall<float>(0xA811F0, arVector.x, arVector.y) - afHeading);
			constexpr float fPi = std::numbers::pi_v<float>;
			constexpr float f2Pi = std::numbers::pi_v<float> * 2;
			if (fAngle < -fPi)
				fAngle += f2Pi;
			else if (fAngle > fPi)
				fAngle -= f2Pi;
			return fAngle;
		}

		bool __fastcall CheckAngle(TESObjectREFR* apRef) const {
			const NiPoint3 kVector = apRef->GetPosition() - NiPoint3(kPosAndDist);
			return std::abs(GetAngle(kVector, fHeading)) <= fConeSize;
		}

		bool __fastcall CheckDistanceAndAngle(TESObjectREFR* apRef) const {
			const NiPoint3 kVector = apRef->GetPosition() - NiPoint3(kPosAndDist);
			const float fDistance = kVector.SqrLength();
			if (fDistance > kPosAndDist.w)
				return false;

			return std::abs(GetAngle(kVector, fHeading)) <= fConeSize;
		}

		bool __fastcall CheckParentCell(TESObjectREFR* apRef) const {
			return apRef->GetParentCell() == pSpace;
		}

		bool __fastcall CheckParentWorld(TESObjectREFR* apRef) const {
			return apRef->GetWorldSpace() == pSpace;
		}

		bool __fastcall operator()(TESObjectREFR* apRef) const {
			if (kFilterFunctions.empty())
				return true;

			for (ReferenceFilterFunc pFunc : kFilterFunctions) {
				if (!pFunc(*this, apRef))
					return false;
			}
			return true;
		}
	};

	static uint32_t SPEC_NOINLINE __fastcall IterateCellReferencesFiltered(TESObjectCELL* apCell, const FilterData& arFilter) {
		uint32_t uiCount = 0;
		TESObjectREFR* pCaller = arFilter.pCaller;
		apCell->CellRefLockEnter();
		auto pIter = apCell->GetRefList();
		while (pIter && !pIter->IsEmpty()) {
			TESObjectREFR* pRef = pIter->GetItem();
			pIter = pIter->GetNext();

			if (pRef == pCaller)
				continue;

			constexpr uint32_t uiDisallowedFlags = TESForm::FormFlags::STILL_LOADING | TESForm::FormFlags::DELETED | TESForm::FormFlags::DISABLED;
			if (pRef && pRef->uiFormFlags.IsClear(uiDisallowedFlags) && pRef->GetInitialized() && pRef->GetObjectReference() && pRef->Get3DVerySimple()) {
				if (arFilter(pRef))
					uiCount += CallUDF(arFilter.pScript, pCaller, 1, pRef);
			}
		}
		apCell->CellRefLockLeave();
		return uiCount;
	}

	static uint32_t SPEC_NOINLINE __fastcall IterateCells(TESObjectCELL* apCell, const FilterData& arFilter) {
		if (apCell) {
			return IterateCellReferencesFiltered(apCell, arFilter);
		}
		else {
			uint32_t uiCount = 0;
			const GridCellArray* pArray = TES::GetSingleton()->pGridCellArray;
			const int32_t iGridSize = pArray->uiDimension;
			for (int32_t x = 0; x < iGridSize; x++) {
				for (int32_t y = 0; y < iGridSize; y++) {
					const GridCell* pGridCell = pArray->GetCell(x, y);
					if (pGridCell->pCell)
						uiCount += IterateCellReferencesFiltered(pGridCell->pCell, arFilter);
				}
			}
			return uiCount;
		}
	}

	static uint32_t SPEC_NOINLINE __fastcall IterateMobileObjects(PROCESS_TYPE aeProcessLevel, const FilterData& arFilter) {
		uint32_t uiCount = 0;
		TESObjectREFR* pCaller = arFilter.pCaller;
		ProcessArray* pProcesses = ProcessLists::GetSingleton()->GetProcessArray();

		const uint32_t uiBegin = pProcesses->GetHead(aeProcessLevel);
		const uint32_t uiEnd = pProcesses->GetTail(aeProcessLevel);

		for (uint32_t i = uiBegin; i < uiEnd; i++) {
			MobileObject* pObject = pProcesses->GetItem(i);
			if (pObject == pCaller)
				continue;

			constexpr uint32_t uiDisallowedFlags = TESForm::FormFlags::STILL_LOADING | TESForm::FormFlags::DELETED | TESForm::FormFlags::DISABLED;
			if (pObject && pObject->uiFormFlags.IsClear(uiDisallowedFlags) && pObject->GetInitialized() && pObject->GetObjectReference()) {
				if (arFilter(pObject))
					uiCount += CallUDF(arFilter.pScript, pCaller, 1, pObject);
			}
		}

		return uiCount;
	}

	static bool __fastcall DistanceFilter(const FilterData& arFilter, TESObjectREFR* apRef) {
		return arFilter.CheckDistance(apRef);
	}

	static bool __fastcall AngleFilter(const FilterData& arFilter, TESObjectREFR* apRef) {
		return arFilter.CheckAngle(apRef);
	}

	static bool __fastcall DistanceAndAngleFilter(const FilterData& arFilter, TESObjectREFR* apRef) {
		return arFilter.CheckDistanceAndAngle(apRef);
	}

	static bool __fastcall TypeFilter(const FilterData& arFilter, TESObjectREFR* apRef) {
		return arFilter.CheckFormType(apRef);
	}

	static bool __fastcall CellFilter(const FilterData& arFilter, TESObjectREFR* apRef) {
		return arFilter.CheckParentCell(apRef);
	}

	static bool __fastcall WorldFilter(const FilterData& arFilter, TESObjectREFR* apRef) {
		return arFilter.CheckParentWorld(apRef);
	}
}


bool Cmd_CallPerRef_Execute(COMMAND_ARGS) {
	using namespace RefWalker;
	arResult.Reset();
	Script* pScript = nullptr;
	TESObjectCELL* pCell = nullptr;
	FORM_TYPE eFormFilter = FORM_TYPE::NONE;
	float fDistanceFilter = 0.f;
	float fAngleFilter = -FLT_MAX;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pScript, &eFormFilter, &fDistanceFilter, &fAngleFilter, &pCell) && pScript && IS_TYPE(pScript, Script)) {
		if (fDistanceFilter < 0.f)
			fDistanceFilter = 0.f;

		TESObjectREFR* pCaller = apCallerRef ? apCallerRef : PlayerCharacter::GetSingleton();
		const NiPoint4 kPosAndDist(pCaller->GetPosition(), fDistanceFilter * fDistanceFilter);

		if (pCell && !IS_TYPE(pCell, TESObjectCELL))
			pCell = nullptr;

		if (!pCell && TES::GetSingleton()->GetInterior())
			pCell = TES::GetSingleton()->GetInterior();

		FilterData kFilterData(pCaller, pScript, fAngleFilter, pCaller->GetRotation().z, kPosAndDist);
		if (eFormFilter)
			kFilterData.kTypeFilters.push_back(eFormFilter);

		if (!kFilterData.kTypeFilters.empty())
			kFilterData.kFilterFunctions.push_back(TypeFilter);

		if (fAngleFilter > 0.f && kPosAndDist.w > 0.f)
			kFilterData.kFilterFunctions.push_back(DistanceAndAngleFilter);
		else if (fAngleFilter > 0.f)
			kFilterData.kFilterFunctions.push_back(AngleFilter);
		else if (kPosAndDist.w > 0.f)
			kFilterData.kFilterFunctions.push_back(DistanceFilter);

		{
			LambdaVariableContext kVarContext(pScript);
			arResult.dVal = IterateCells(pCell, kFilterData);
		}
	}
	return true;
}

bool Cmd_CallPerRefEx_Execute(COMMAND_ARGS) {
	using namespace RefWalker;

	arResult.Reset();
	PluginExpressionEvaluator kEval(PASS_COMMAND_ARGS);
	if (!kEval.ExtractArgs())
		return true;

	Script* pScript = reinterpret_cast<Script*>(kEval.GetNthArg(0)->GetTESForm());
	if (pScript && IS_TYPE(pScript, Script)) {
		NVSEArrayVar* pTypeArray = kEval.GetNthArg(1)->GetArrayVar();
		uint32_t uiArraySize = g_arrInterface->GetArraySize(pTypeArray);
		if (!uiArraySize)
			return true;

		float fDistanceFilter = 0.f;
		{
			PluginScriptToken* pToken = kEval.GetNthArg(2);
			if (pToken)
				fDistanceFilter = pToken->GetFloat();
		}

		float fAngleFilter = -FLT_MAX;
		{
			PluginScriptToken* pToken = kEval.GetNthArg(3);
			if (pToken)
				fAngleFilter = pToken->GetFloat();
		}
		TESObjectCELL* pCell = nullptr;
		{
			PluginScriptToken* pToken = kEval.GetNthArg(4);
			if (pToken)
				pCell = reinterpret_cast<TESObjectCELL*>(pToken->GetTESForm());
		}

		if (fDistanceFilter < 0.f)
			fDistanceFilter = 0.f;

		TESObjectREFR* pCaller = apCallerRef ? apCallerRef : PlayerCharacter::GetSingleton();
		const NiPoint4 kPosAndDist(pCaller->GetPosition(), fDistanceFilter * fDistanceFilter);

		if (pCell && !IS_TYPE(pCell, TESObjectCELL))
			pCell = nullptr;

		if (!pCell && TES::GetSingleton()->GetInterior())
			pCell = TES::GetSingleton()->GetInterior();

		FilterData kFilterData(pCaller, pScript, fAngleFilter, pCaller->GetRotation().z, kPosAndDist);
		BSScrapBuffer<NVSEArrayElement> kElements(uiArraySize);
		g_arrInterface->GetElements(pTypeArray, kElements.get(), nullptr);
		kFilterData.kTypeFilters.resize(uiArraySize);
		for (uint32_t i = 0; i < uiArraySize; i++) {
			kFilterData.kTypeFilters[i] = static_cast<FORM_TYPE>(kElements[i].GetNumber());
		}

		if (!kFilterData.kTypeFilters.empty())
			kFilterData.kFilterFunctions.push_back(TypeFilter);

		if (fAngleFilter > 0.f && kPosAndDist.w > 0.f)
			kFilterData.kFilterFunctions.push_back(DistanceAndAngleFilter);
		else if (fAngleFilter > 0.f)
			kFilterData.kFilterFunctions.push_back(AngleFilter);
		else if (kPosAndDist.w > 0.f)
			kFilterData.kFilterFunctions.push_back(DistanceFilter);

		{
			LambdaVariableContext kVarContext(pScript);
			arResult.dVal = IterateCells(pCell, kFilterData);
		}
	}
	return true;
}

bool Cmd_CallPerMobileObject_Execute(COMMAND_ARGS) {
	using namespace RefWalker;
	arResult.Reset();
	Script* pScript = nullptr;
	PROCESS_TYPE eProcessLevel = PROCESS_TYPE::INVALID;
	TESForm* pSpace = nullptr;
	FORM_TYPE eFormFilter = FORM_TYPE::NONE;
	float fDistanceFilter = 0.f;
	float fAngleFilter = -FLT_MAX;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pScript, &eProcessLevel, &eFormFilter, &fDistanceFilter, &fAngleFilter, &pSpace) && pScript && IS_TYPE(pScript, Script)) {
		if (fDistanceFilter < 0.f)
			fDistanceFilter = 0.f;

		TESObjectREFR* pCaller = apCallerRef ? apCallerRef : PlayerCharacter::GetSingleton();
		const NiPoint4 kPosAndDist(pCaller->GetPosition(), fDistanceFilter * fDistanceFilter);
		FilterData kFilterData(pCaller, pScript, fAngleFilter, pCaller->GetRotation().z, kPosAndDist, pSpace);
		if (eFormFilter)
			kFilterData.kTypeFilters.push_back(eFormFilter);

		if (!kFilterData.kTypeFilters.empty())
			kFilterData.kFilterFunctions.push_back(TypeFilter);

		if (pSpace) {
			if (pSpace->GetFormType() == FORM_TYPE::TESObjectCELL)
				kFilterData.kFilterFunctions.push_back(CellFilter);
			else if (pSpace->GetFormType() == FORM_TYPE::TESWorldSpace)
				kFilterData.kFilterFunctions.push_back(WorldFilter);

			if (fAngleFilter > 0.f && kPosAndDist.w > 0.f)
				kFilterData.kFilterFunctions.push_back(DistanceAndAngleFilter);
			else if (fAngleFilter > 0.f)
				kFilterData.kFilterFunctions.push_back(AngleFilter);
			else if (kPosAndDist.w > 0.f)
				kFilterData.kFilterFunctions.push_back(DistanceFilter);
		}

		{
			LambdaVariableContext kVarContext(pScript);
			arResult.dVal = IterateMobileObjects(eProcessLevel, kFilterData);
		}
	}
	return true;
}

bool Cmd_CallPerMobileObjectEx_Execute(COMMAND_ARGS) {
	using namespace RefWalker;

	arResult.Reset();
	PluginExpressionEvaluator kEval(PASS_COMMAND_ARGS);
	if (!kEval.ExtractArgs())
		return true;

	Script* pScript = reinterpret_cast<Script*>(kEval.GetNthArg(0)->GetTESForm());
	if (pScript && IS_TYPE(pScript, Script)) {
		NVSEArrayVar* pTypeArray = kEval.GetNthArg(2)->GetArrayVar();
		uint32_t uiArraySize = g_arrInterface->GetArraySize(pTypeArray);
		if (!uiArraySize)
			return true;

		PROCESS_TYPE eProcessLevel = PROCESS_TYPE(kEval.GetNthArg(1)->GetInt());
		float fDistanceFilter = 0.f;
		{
			PluginScriptToken* pToken = kEval.GetNthArg(3);
			if (pToken)
				fDistanceFilter = pToken->GetFloat();
		}

		float fAngleFilter = -FLT_MAX;
		{
			PluginScriptToken* pToken = kEval.GetNthArg(4);
			if (pToken)
				fAngleFilter = pToken->GetFloat();
		}

		TESForm* pSpace = nullptr;
		{
			PluginScriptToken* pToken = kEval.GetNthArg(5);
			if (pToken)
				pSpace = reinterpret_cast<TESObjectCELL*>(pToken->GetTESForm());
		}

		if (fDistanceFilter < 0.f)
			fDistanceFilter = 0.f;

		TESObjectREFR* pCaller = apCallerRef ? apCallerRef : PlayerCharacter::GetSingleton();
		const NiPoint4 kPosAndDist(pCaller->GetPosition(), fDistanceFilter * fDistanceFilter);
		FilterData kFilterData(pCaller, pScript, fAngleFilter, pCaller->GetRotation().z, kPosAndDist, pSpace);

		BSScrapBuffer<NVSEArrayElement> kElements(uiArraySize);
		g_arrInterface->GetElements(pTypeArray, kElements.get(), nullptr);
		kFilterData.kTypeFilters.resize(uiArraySize);
		for (uint32_t i = 0; i < uiArraySize; i++) {
			kFilterData.kTypeFilters[i] = static_cast<FORM_TYPE>(kElements[i].GetNumber());
		}

		if (!kFilterData.kTypeFilters.empty())
			kFilterData.kFilterFunctions.push_back(TypeFilter);

		if (pSpace) {
			if (pSpace->GetFormType() == FORM_TYPE::TESObjectCELL)
				kFilterData.kFilterFunctions.push_back(CellFilter);
			else if (pSpace->GetFormType() == FORM_TYPE::TESWorldSpace)
				kFilterData.kFilterFunctions.push_back(WorldFilter);

			if (fAngleFilter > 0.f && kPosAndDist.w > 0.f)
				kFilterData.kFilterFunctions.push_back(DistanceAndAngleFilter);
			else if (fAngleFilter > 0.f)
				kFilterData.kFilterFunctions.push_back(AngleFilter);
			else if (kPosAndDist.w > 0.f)
				kFilterData.kFilterFunctions.push_back(DistanceFilter);
		}

		{
			LambdaVariableContext kVarContext(pScript);
			arResult.dVal = IterateMobileObjects(eProcessLevel, kFilterData);
		}
	}
	return true;
}

enum UPDATE3D_FLAGS_EX {
	UPDATE_MODEL	= 1u << 0,
	UPDATE_SKIN		= 1u << 1,
	UPDATE_HEAD		= 1u << 2,
	UPDATE_FACE		= 1u << 3,
	UPDATE_SCALE	= 1u << 4,
	UPDATE_LIGHTS	= 1u << 5,
	UPDATE_POS		= 1u << 6,
};

static ShadowSceneNode* FindSceneNodeRecurse(const NiAVObject* apObject) {
	const NiNode* pParent = apObject->GetParent();
	if (!pParent)
		return nullptr;

	if (pParent->IsExactKindOf<ShadowSceneNode>())
		return static_cast<ShadowSceneNode*>(const_cast<NiNode*>(pParent));
	else
		return FindSceneNodeRecurse(pParent);
}

static void __fastcall RefreshReferenceModel(TESObjectREFR* apReference, uint32_t auiFlags) {
	if (auiFlags & UPDATE_MODEL) {
		BGSLoadGameSubBuffer kSavedAnim;
		SaveAnimation(kSavedAnim, apReference, apReference->GetAnimation());

		UpdateReference3D(apReference);
		ThisCall(0x456520, *reinterpret_cast<DWORD**>(0x1202D98));

		NiAVObject* pRoot = apReference->Get3DVerySimple();
		if (pRoot && pRoot->IsFadeNode())
			static_cast<BSFadeNode*>(pRoot)->TurnFadeNodeOn();

		LoadAnimation(kSavedAnim, apReference, apReference->GetAnimation());
	}

	if (auiFlags & UPDATE_SCALE)
		apReference->SetScale(apReference->GetRawScale());

	if (auiFlags & UPDATE_LIGHTS) {
		NiAVObject* pRoot = apReference->Get3DVerySimple();
		if (pRoot) {
			ShadowSceneNode* pSSN = FindSceneNodeRecurse(pRoot);
			if (pSSN)
				pSSN->UpdateObjectLighting(pRoot, false);
		}
	}

	if (auiFlags & UPDATE_POS) {
		apReference->Update3DPosition();
	}
}

static void __fastcall RequestModelUpdate(TESObjectREFR* apReference, uint32_t auiFlags, bool abQueue) {
	if (abQueue) {
		JGExtraData* pExtraData = JGExtraData::GetOrCreate(apReference);
		pExtraData->IncRefCount();

		QueuedTask kTask;
		kTask.kItems[0].p = pExtraData;
		kTask.kItems[1].ui = auiFlags;
		kTask.pFunction = QUEUED_TASK{
			JGExtraData* pData = reinterpret_cast<JGExtraData*>(arTask.kItems[0].p);
			TESObjectREFR* pRef = pData->GetOwner<TESObjectREFR>();
			if (pRef) {
				uint32_t uiFlags = arTask.kItems[1].ui;
				RefreshReferenceModel(pRef, uiFlags);
			}
			pData->DecRefCount();
		};
		TaskQueue::QueueTask(kTask);
	}
	else {
		RefreshReferenceModel(apReference, auiFlags);
	}
}

bool Cmd_Update3DAlt_Execute(COMMAND_ARGS) {
	constexpr uint32_t uiAddedFlags = UPDATE_LIGHTS | UPDATE_POS;

	arResult.Reset();
	uint32_t uiFlags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiFlags) && uiFlags) {
		if (!apCallerRef->Get3DVerySimple() || apCallerRef->IsStillLoading())
			return true;

		const bool bQueue = AILinearTaskThreadManager::ShouldQueue3DTask();
		if (apCallerRef->IsActor()) {
			Actor* pActor = static_cast<Actor*>(apCallerRef);
			if (pActor->GetCurrentAIProcess()) {
				// Creatures can't refresh their models in vanilla, so we have to handle them ourselves.
				if (pActor->IsCreature()) {
					RequestModelUpdate(apCallerRef, uiFlags, bQueue);
				}
				else {
					pActor->GetCurrentAIProcess()->Set3DUpdateFlag(uiFlags);
					if (!bQueue)
						pActor->GetCurrentAIProcess()->Update3DModel(pActor);


					const uint32_t uiCustomFlags = uiFlags & uiAddedFlags;
					if (uiCustomFlags)
						RequestModelUpdate(apCallerRef, uiCustomFlags, bQueue);
				}
			}
		}
		else {
			RequestModelUpdate(apCallerRef, uiFlags, bQueue);
		}

		arResult.dVal = bQueue ? 2 : 1;
	}
	return true;
}

bool Cmd_GetRecipeCategoryFlags_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESRecipeCategory* pCategory = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCategory) && pCategory && IS_TYPE(pCategory, TESRecipeCategory)) {
		arResult.dVal = pCategory->ucFlags;
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetRecipeCategoryFlags >> %.f", arResult);
	}
	return true;
}

bool Cmd_RemapLand_Execute(COMMAND_ARGS) {
	arResult.Reset();
	FormID uiLandID = 0;
	TESWorldSpace* pWorld = nullptr;
	int32_t iGridX = INT32_MAX, iGridY = INT32_MAX;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiLandID, &pWorld, &iGridX, &iGridY)) {
		bool bValidCoord;
		if (pWorld) {
			const int32_t iWorldMinX = int32_t(pWorld->kMinCoords.x) >> 12;
			const int32_t iWorldMinY = int32_t(pWorld->kMinCoords.y) >> 12;

			const int32_t iWorldMaxX = int32_t(pWorld->kMaxCoords.x) >> 12;
			const int32_t iWorldMaxY = int32_t(pWorld->kMaxCoords.y) >> 12;
			bValidCoord = iGridX <= iWorldMaxX && iGridY <= iWorldMaxY && iGridX >= iWorldMinX && iGridY >= iWorldMinY;
		}
		else {
			constexpr int32_t iMax =  32767;
			constexpr int32_t iMin = -32768;
			bValidCoord = iGridX <= iMax && iGridY <= iMax && iGridX >= iMin && iGridY >= iMin;
		}

		if (pWorld && !bValidCoord) {
			if (Script::GetConsoleOuput())
				Interface::PrintLine("RemapLand >> You must provide valid cell coordinates");
			return true;
		}

		TESForm* pFoundForm = TESForm::GetFormByNumericID(uiLandID);
		bool bFoundLand = false;
		if (pFoundForm) {
			if (pFoundForm->GetFormType() == FORM_TYPE::TESObjectLAND) {
				bFoundLand = true;
			}
			else {
				if (Script::GetConsoleOuput())
					Interface::PrintLine("RemapLand >> Found form is not to a TESObjectLAND!");
				return true;
			}
		}

		LandRemapping::RemapLand(uiLandID, pWorld, iGridX, iGridY);

		if (bFoundLand) {
			TESObjectLAND* pLand = static_cast<TESObjectLAND*>(pFoundForm);
			if (pLand->IsLoaded()) {
				QueuedTask kTask;
				kTask.kItems[0].ui = uiLandID;
				kTask.pFunction = QUEUED_TASK{
					TESObjectLAND * pLand = static_cast<TESObjectLAND*>(TESForm::GetFormByNumericID(arTask.kItems[0].ui));
					if (pLand)
						LandRemapping::ReloadModel(pLand, true);
				};
				TaskQueue::QueueTask(kTask);
			}
		}

		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetItemEffectString_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;

	ExtractArgsEx(EXTRACT_ARGS_EX, &pForm);

	if (!pForm) {
		if (!apCallerRef) 
			return true;
		pForm = apCallerRef->GetObjectReference();
	}

	if (!pForm)
		return true;

	char cEffects[512] = {};

	switch (pForm->GetFormType()) {
		// Item mod
		case FORM_TYPE::TESObjectIMOD:
		{
			const TESObjectIMOD* pItemMod = static_cast<TESObjectIMOD*>(pForm);
			const char* pModDescription = pItemMod->GetDescription(pForm, 'CSED');
			if (pModDescription)
				strcpy_s(cEffects, sizeof(cEffects), pModDescription);
		}
		break;

		// Ingestible
		case FORM_TYPE::AlchemyItem:
		{
			const AlchemyItem* pAlchItem = static_cast<AlchemyItem*>(pForm);
			pAlchItem->GetEffectsString(cEffects, sizeof(cEffects));
		}
		break;

		// Ammo
		case FORM_TYPE::TESAmmo:
		{
			const TESAmmo* pAmmo = static_cast<TESAmmo*>(pForm);
			pAmmo->GetEffectNames(cEffects, sizeof(cEffects));
		}
		break;

		// Weapon & Armor
		default:
		{
			const EnchantmentItem* pItem = TESEnchantableForm::GetFormEnchanting(pForm);
			if (pItem)
				pItem->GetEffectsString(cEffects, sizeof(cEffects));
		}
	}

	g_strInterface->Assign(PASS_COMMAND_ARGS, cEffects);

	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetItemEffectString >> %s", cEffects);

	return true;
}


bool Cmd_ApplyModelTextureSwap_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESBoundObject* pBaseForm = nullptr;
	TESObjectREFR* pReference = nullptr;
	char cObjectName[MAX_PATH] = {};
	BOOL bFirstPerson = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBaseForm, &cObjectName, &pReference, &bFirstPerson) && pBaseForm) {
		NiAVObject* pScene = GetReferenceScene(apCallerRef, bFirstPerson);
		if (cObjectName[0])
			pScene = BSUtilities::GetObjectByName(pScene, cObjectName);

		if (pScene) {
			if (!pReference)
				pReference = apCallerRef;

			TESModel* pModel = ModelLoader::GetSingleton()->GetModelForBoundObject(pBaseForm, pReference);
			if (pModel) {
				TESModelTextureSwap* pTexSwap = pModel->GetAsModelMaterialSwap();
				if (pTexSwap) {
					pTexSwap->SwapTextures(pScene);
					arResult.dVal = 1;
				}
			}

			if (pBaseForm->GetHasSpecificTextures()) {
				CdeclCall(0x4B7660, pScene); // SwapPlatformLanguageTextures
				arResult.dVal = 1;
			}
		}
	}
	return true;
}

enum class IKType : int32_t {
	NONE = -1,
	LOOK = 0,
	FOOT = 1,
	GRAB = 2,
	COUNT,
};

bool Cmd_SetIKState_Execute(COMMAND_ARGS) {
	IKType eType = IKType::NONE;
	BOOL bToggle = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &eType, &bToggle) && InRange(eType) && apCallerRef->IsActor()) {
		const Actor* pActor = static_cast<Actor*>(apCallerRef);
		bhkRagdollController* pCtrl = pActor->pRagdollController;
		if (pCtrl) {
			switch (eType) {
				case IKType::LOOK:
					pCtrl->SetLookIKEnable(bToggle);
					break;
				case IKType::FOOT:
					pCtrl->SetFootIKEnable(bToggle);
					break;
				case IKType::GRAB:
					pCtrl->SetGrabIKEnable(bToggle);
					break;
				default:
					__assume(0);
					break;
			}
		}
	}
	return true;
}

SPEC_NOINLINE bool Cmd_GetIKState_Eval(COMMAND_ARGS_EVAL) {
	arResult.dVal = -1.0;
	const IKType eType = aParam1.As<IKType>();
	if (InRange(eType) && apCallerRef->IsActor()) {
		const Actor* pActor = static_cast<Actor*>(apCallerRef);
		bhkRagdollController* pCtrl = pActor->pRagdollController;
		if (pCtrl) {
			switch (eType) {
				case IKType::LOOK:
					arResult.dVal = pCtrl->GetLookIKEnable();
					break;
				case IKType::FOOT:
					arResult.dVal = pCtrl->GetFootIKEnable();
					break;
				case IKType::GRAB:
					arResult.dVal = pCtrl->GetGrabIKEnable();
					break;
				default:
					__assume(0);
					break;
			}
		}
	}
	return true;
}

bool Cmd_GetIKState_Execute(COMMAND_ARGS) {
	IKType eType = IKType::NONE;
	ExtractArgsEx(EXTRACT_ARGS_EX, &eType);
	return Cmd_GetIKState_Eval(apCallerRef, reinterpret_cast<void*>(eType), nullptr, arResult);
}

SPEC_NOINLINE bool Cmd_IsCarryable_Eval(COMMAND_ARGS_EVAL) {
	TESForm* pForm = aParam1.As<TESForm*>();
	pForm = pForm ? pForm : apCallerRef;
	if (!pForm)
		pForm = CdeclCall<TESForm*>(0x6008F0); // TESIdleManager::GetUsedItem

	arResult.dVal = TESContainer::ContainerCanHoldForm(pForm);
	return true;
}

bool Cmd_IsCarryable_Execute(COMMAND_ARGS) {
	TESForm* pForm = nullptr;
	ExtractArgsEx(EXTRACT_ARGS_EX, &pForm);
	Cmd_IsCarryable_Eval(apCallerRef, pForm, nullptr, arResult);

	if (Script::GetConsoleOuput())
		Interface::PrintLine("IsCarryable >> %f", arResult);

	return true;
}

bool Cmd_PickIdleEx_Execute(COMMAND_ARGS) {
	if (!apCallerRef->IsActor())
		return true;
	
	Actor* pUser = static_cast<Actor*>(apCallerRef);
	if (!pUser->GetCurrentAIProcess())
		return true;

	TESObjectREFR* pTargetRef = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pTargetRef) && pTargetRef && pTargetRef->GetObjectReference()) {
		LowProcess* pAIProcess = static_cast<LowProcess*>(pUser->GetCurrentAIProcess());
		const TESObjectREFR* pOrgTarget = pAIProcess->pTarget;
		pAIProcess->pTarget = pTargetRef;
		arResult.dVal = pAIProcess->FindSpecialIdletoPlay(pUser, pTargetRef->GetObjectReference(), pTargetRef);
		pAIProcess->pTarget = pOrgTarget;
	}

	return true;
}

SPEC_INLINE bool Cmd_GetUsedItemHeight_Eval(COMMAND_ARGS_EVAL) {
	arResult.dVal = AnimActivationHeight::GetHeight();
	return true;
}

bool Cmd_GetUsedItemHeight_Execute(COMMAND_ARGS) {
	Cmd_GetUsedItemHeight_Eval(apCallerRef, nullptr, nullptr, arResult);
	return true;
}

bool Cmd_ClearAltTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm;
	int32_t iIndex = -2;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &iIndex) && pForm) {
		TESModelTextureSwap* pModel = DYNAMIC_CAST(pForm, TESForm, TESModelTextureSwap);
		if (!pModel)
			return true;

		if (iIndex == -1) {
			pModel->ClearTexSwapList();
			arResult.dVal = 1;
			return true;
		}
		else {
			pModel->RemoveTexSwap(iIndex);
			arResult.dVal = 1;
			return true;
		}
	}
	return true;
}

bool Cmd_SetAltTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	BGSTextureSet* pTextureSet = nullptr;
	int32_t iIndex = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &iIndex, &pTextureSet) && pForm && pTextureSet && IS_TYPE(pTextureSet, BGSTextureSet)) {
		TESModelTextureSwap* pModel = DYNAMIC_CAST(pForm, TESForm, TESModelTextureSwap);
		if (!pModel)
			return true;

		TEX_SWAP* pSwap = pModel->GetTexSwap(iIndex);
		if (pSwap) {
			pSwap->pTextureSet = pTextureSet;
			arResult.dVal = 1;
		}
		else {
			pModel->AddTexSwap("", iIndex, pTextureSet);
			arResult.dVal = 1;
		}
	}
	return true;
}

bool Cmd_GetAltTextures_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm) && pForm) {
		TESModelTextureSwap* pModel = DYNAMIC_CAST(pForm, TESForm, TESModelTextureSwap);
		if (pModel) {
			auto pIter = pModel->GetTexSwapList();
			while (pIter && !pIter->IsEmpty()) {
				TEX_SWAP* pEntry = pIter->GetItem();
				pIter = pIter->GetNext();
				if (pEntry && pEntry->pTextureSet) {
					g_arrInterface->AppendElement(pArray, NVSEArrayElement(pEntry->pTextureSet));
				}
			}
		}
	}
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}

namespace {

	static bool __fastcall HasScopedWeapon(Character* apCharacter) {
		ItemChange* pItem = apCharacter->GetCurrentAIProcess()->GetCurrentWeapon();
		if (pItem) {
			TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(pItem->pObject);
			return pWeapon && pWeapon->GetHasScope() && (!pWeapon->GetHasModScope() || pItem->HasModEffectActive(WEAPON_MOD_EFFECT_TYPE::IRON_SITES));
		}
		return false;
	}

	static SPEC_NOINLINE void __fastcall ReloadWeaponScope(Character* apCharacter, BipedAnim* apBiped) {
		TESObjectWEAP* pWeapon = apBiped->kObjects[BIPED_OBJECT::WEAPON].pWeapon;
		if (pWeapon && HasScopedWeapon(apCharacter)) {
			const bool bScopeVisible = HUDMainMenu::GetSingleton()->bScopeVisible;
			Interface::InitGunScope(pWeapon->GetScopeModel());
			Interface::SetGunScopeVisible(bScopeVisible);
		}
	}

	static SPEC_NOINLINE BipedAnim* __fastcall CanReloadBipedModels(TESObjectREFR* apReference) {
		constexpr uint32_t uiDisallowedFlags = TESForm::FormFlags::STILL_LOADING | TESForm::FormFlags::DELETED | TESForm::FormFlags::DISABLED;
		if (apReference->uiFormFlags.Get(uiDisallowedFlags) || !apReference->IsCharacter())
			return nullptr;

		Character* pChar = static_cast<Character*>(apReference);
		const BaseProcess* pProcess = pChar->GetCurrentAIProcess();
		if (!pProcess || pProcess->GetProcessLevel() != PROCESS_TYPE::HIGH)
			return nullptr;

		if (!pChar->Get3DVerySimple())
			return nullptr;

		return pChar->GetBiped();
	}

	static void __fastcall ReloadBipedModels(Character* apCharacter, int32_t aiTargetObject) {
		if (aiTargetObject >= BIPED_OBJECT::COUNT)
			return;

		BipedAnim* pBiped = CanReloadBipedModels(apCharacter);
		if (!pBiped)
			return;

		Bitfield32 uiValidParts = 0xFFFFFFBF;
		if (aiTargetObject >= 0)
			uiValidParts = (1u << aiTargetObject) & 0xFFFFFFBF;

		const bool bReloadWeapon = uiValidParts.GetAndClearBit(BIPED_OBJECT::WEAPON);
		const bool bPlayer = apCharacter == PlayerCharacter::GetSingleton();

		BGSLoadGameSubBuffer kSavedAnim1st;
		BGSLoadGameSubBuffer kSavedAnim3rd;

		NiFixedString strIronSightNodeName;

		if (bPlayer) {
			PlayerCharacter* pPlayer = static_cast<PlayerCharacter*>(apCharacter);

			if (pPlayer->GetIronSights() && pPlayer->pIronSightNode)
				strIronSightNodeName = pPlayer->pIronSightNode->GetName();

			Animation* pAnim1st = pPlayer->GetAnimation(true);
			Animation* pAnim3rd = pPlayer->GetAnimation(false);

			SaveAnimation(kSavedAnim1st, apCharacter, pAnim1st);
			SaveAnimation(kSavedAnim3rd, apCharacter, pAnim3rd);
	
			BipedAnim* pBiped1st = pPlayer->GetBiped(true);
			BipedAnim* pBiped3rd = pPlayer->GetBiped(false);
			for (uint32_t i = 0; i < BIPED_OBJECT::COUNT; i++) {
				if (uiValidParts.GetBit(i)) {
					pBiped1st->RemovePart(BIPED_OBJECT(i), true);
					pBiped3rd->RemovePart(BIPED_OBJECT(i), true);
				}
			}

			if (bReloadWeapon) {
				pBiped1st->RemoveBipedWeapon();
				pBiped3rd->RemoveBipedWeapon();
			}
		}
		else {
			Animation* pAnim = apCharacter->GetAnimation();

			SaveAnimation(kSavedAnim3rd, apCharacter, pAnim);

			for (uint32_t i = 0; i < BIPED_OBJECT::COUNT; i++) {
				if (uiValidParts.GetBit(i)) {
					pBiped->RemovePart(BIPED_OBJECT(i), true);
				}
			}

			if (bReloadWeapon)
				pBiped->RemoveBipedWeapon();
		}

		apCharacter->ReplaceModel();

		if (bPlayer) {
			if (bReloadWeapon)
				ReloadWeaponScope(apCharacter, pBiped);

			PlayerCharacter* pPlayer = static_cast<PlayerCharacter*>(apCharacter);

			if (strIronSightNodeName)
				pPlayer->pIronSightNode = static_cast<NiNode*>(pPlayer->Get3D(true)->GetObjectByName(strIronSightNodeName));

			Animation* pAnim1st = pPlayer->GetAnimation(true);
			Animation* pAnim3rd = pPlayer->GetAnimation(false);

			if (!bReloadWeapon) {
				pAnim1st->ReloadTargets(true);
				pAnim3rd->ReloadTargets(false);
			}

			LoadAnimation(kSavedAnim1st, apCharacter, pAnim1st);
			LoadAnimation(kSavedAnim3rd, apCharacter, pAnim3rd);
		}
		else {
			Animation* pAnim = apCharacter->GetAnimation();

			if (!bReloadWeapon) {
				pAnim->ReloadTargets(false);
			}

			LoadAnimation(kSavedAnim3rd, apCharacter, pAnim);
		}

		BSShaderManager::GetShadowSceneNode(0)->AddObject(apCharacter->Get3D());
	}
}

static void __fastcall RequestBipedModelUpdate(Character* apCharacter, int32_t aiTargetObject, bool abQueue) {
	if (abQueue) {
		JGExtraData* pExtraData = JGExtraData::GetOrCreate(apCharacter);
		pExtraData->IncRefCount();

		QueuedTask kTask;
		kTask.kItems[0].p = pExtraData;
		kTask.kItems[1].i = aiTargetObject;
		kTask.pFunction = QUEUED_TASK{
			JGExtraData* pData = reinterpret_cast<JGExtraData*>(arTask.kItems[0].p);
			Character* pChar = pData->GetOwner<Character>();
			if (pChar) {
				int32_t iTargetObject = arTask.kItems[1].i;
				ReloadBipedModels(pChar, iTargetObject);
			}
			pData->DecRefCount();
		};
		TaskQueue::QueueTask(kTask);
	}
	else {
		ReloadBipedModels(apCharacter, aiTargetObject);
	}
}

bool Cmd_ReloadEquippedModelsAlt_Execute(COMMAND_ARGS) {
	arResult.Reset();
	if (!CanReloadBipedModels(apCallerRef))
		return true;

	int32_t iTargetObject = BIPED_OBJECT::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &iTargetObject) && iTargetObject < BIPED_OBJECT::COUNT) {
		const bool bPipBoyReload = iTargetObject == BIPED_OBJECT::PIPBOY && apCallerRef == PlayerCharacter::GetSingleton();
		if (bPipBoyReload) {
			FOPipboyManager* pPipBoy = Interface::GetPipboy();
			if (pPipBoy)
				pPipBoy->SetPipBoyManagerReset(true);
		}
		else {
			Character* pChar = static_cast<Character*>(apCallerRef);
			const bool bQueue = AILinearTaskThreadManager::ShouldQueue3DTask();
			RequestBipedModelUpdate(pChar, iTargetObject, bQueue);
			arResult.dVal = bQueue ? 2 : 1;
		}
	}
	return true;
}

bool Cmd_GetExternalEmittanceSource_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm)) {
		if (!pForm)
			pForm = apCallerRef;

		if (!pForm)
			return true;

		TESForm* pSource = nullptr;
		if (pForm->IsReference()) {
			pSource = static_cast<TESObjectREFR*>(pForm)->GetEmittanceSource();
		}
		else if (pForm->IsBoundObject()) {
			pSource = ExternalEmittanceOnBases::GetExternalEmittanceSource(static_cast<TESBoundObject*>(pForm));
		}

		if (pSource)
			arResult.SetForm(pSource);
	}

	return true;
}

void __fastcall SetEmittanceSourceForRef(TESObjectREFR* apRef, TESForm* apSource) {
	if (!apRef)
		return;
	
	TESForm* pExistingSource = apRef->GetEmittanceSource();
	if (pExistingSource == apSource)
		return;

	TESObjectCELL* pCell = apRef->GetSaveParentCell();
	if (pCell) {
		pCell->CellRefLockEnter();

		if (pExistingSource)
			pCell->RemoveEmittanceRef(apRef);
	}

	apRef->SetEmittanceSource(apSource);

	if (pCell) {
		if (apSource)
			pCell->AddEmittanceRef(apRef);
		else
			pCell->RemoveEmittanceRef(apRef);

		pCell->CellRefLockLeave();
	}
}

bool Cmd_SetExternalEmittanceSource_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	TESForm* pSource = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &pSource) && pForm) {
		if (pSource) {
			if (pSource->GetFormType() != FORM_TYPE::TESRegion && pSource->GetFormType() != FORM_TYPE::TESObjectLIGH)
				return true;
		}

		if (pForm->IsReference()) {
			TESObjectREFR* pReference = static_cast<TESObjectREFR*>(pForm);
			if (AILinearTaskThreadManager::GetRunningThreads()) {
				JGExtraData* pExtraData = JGExtraData::GetOrCreate(pReference);
				pExtraData->IncRefCount();

				QueuedTask kTask;
				kTask.kItems[0].p = pExtraData;
				kTask.kItems[1].p = pSource;
				kTask.pFunction = QUEUED_TASK{
					JGExtraData* pData = reinterpret_cast<JGExtraData*>(arTask.kItems[0].p);
					TESForm* pSource = reinterpret_cast<TESForm*>(arTask.kItems[1].p);
					TESObjectREFR* pRef = pData->GetOwner<TESObjectREFR>();
					SetEmittanceSourceForRef(pRef, pSource);
					pData->DecRefCount();
				};
				TaskQueue::QueueTask(kTask);
			}
			else {
				SetEmittanceSourceForRef(pReference, pSource);
			}
		}
		else if (pForm->IsBoundObject()) {
			ExternalEmittanceOnBases::SetExternalEmittanceSource(static_cast<TESBoundObject*>(pForm), pSource);
		}
		else {
			return true;
		}

		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetProjectileMuzzleFlashLight_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSProjectile* pProjectile = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pProjectile) && pProjectile && IS_TYPE(pProjectile, BGSProjectile) && pProjectile->GetMuzzleFlashLight()) {
		arResult.SetForm(pProjectile->GetMuzzleFlashLight());
	}
	return true;
}

bool Cmd_SetProjectileMuzzleFlashLight_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSProjectile* pProjectile = nullptr;
	TESObjectLIGH* pLight = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pProjectile, &pLight) && pProjectile && IS_TYPE(pProjectile, BGSProjectile)) {
		if (pLight && !IS_TYPE(pLight, TESObjectLIGH))
			return true;

		pProjectile->SetMuzzleFlashLight(pLight);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetReputationTitle_Execute(COMMAND_ARGS) {
	arResult.Reset();
	const char* pTitle = "";
	TESReputation* pReputation = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation) && pReputation && IS_TYPE(pReputation, TESReputation)) {
		pTitle = pReputation->GetReputationTitle();

		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetReputationTitle >> \"%s\": \"%s\"", pReputation->GetFullName(), pTitle);
	}
	g_strInterface->Assign(PASS_COMMAND_ARGS, pTitle);
	return true;
}

bool Cmd_GetReputationIcon_Execute(COMMAND_ARGS) {
	arResult.Reset();
	const char* pIcon = "";
	TESReputation* pReputation = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation) && pReputation && IS_TYPE(pReputation, TESReputation)) {
		pIcon = pReputation->GetReputationIcon();

		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetReputationIcon >> \"%s\": \"%s\"", pReputation->GetFullName(), pIcon);
	}
	g_strInterface->Assign(PASS_COMMAND_ARGS, pIcon);
	return true;
}

enum class ReputationIconType : int32_t {
	NONE	= -1,
	MAIN	= 0,
	MESSAGE = 1,
	COUNT
};

bool Cmd_GetReputationFormIcon_Execute(COMMAND_ARGS) {
	arResult.Reset();
	const char* pIcon = "";
	TESReputation* pReputation = nullptr;
	ReputationIconType eIconType = ReputationIconType::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation, &eIconType) && pReputation && IS_TYPE(pReputation, TESReputation) && InRange(eIconType)) {
		if (eIconType == ReputationIconType::MAIN)
			pIcon = pReputation->GetReputationMainIcon();
		else if (eIconType == ReputationIconType::MESSAGE)
			pIcon = pReputation->GetMessageIconTextureName();
	
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetReputationFormIcon >> \"%s\": \"%s\"", pReputation->GetFullName(), pIcon);
	}
	g_strInterface->Assign(PASS_COMMAND_ARGS, pIcon);
	return true;
}

bool Cmd_SetReputationFormIcon_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESReputation* pReputation = nullptr;
	ReputationIconType eIconType = ReputationIconType::NONE;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation, &eIconType, &cPath) && pReputation && IS_TYPE(pReputation, TESReputation) && InRange(eIconType)) {
		if (eIconType == ReputationIconType::MAIN)
			pReputation->SetReputationMainIcon(cPath);
		else if (eIconType == ReputationIconType::MESSAGE)
			pReputation->SetMessageIconTextureName(cPath);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetAddonNodeIndex_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSAddonNode* pAddonNode = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pAddonNode) && pAddonNode && IS_TYPE(pAddonNode, BGSAddonNode)) {
		arResult.dVal = pAddonNode->GetIndex();
	}
	return true;
}

bool Cmd_GetAddonNodeSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSAddonNode* pAddonNode = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pAddonNode) && pAddonNode && IS_ID(pAddonNode, BGSAddonNode)) {
		const TESSound* pSound = pAddonNode->GetSound();
		if (pSound)
			arResult.SetForm(pSound);
	}
	return true;
}

bool Cmd_SetAddonNodeSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BGSAddonNode* pAddonNode = nullptr;
	TESSound* pNewSound = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pAddonNode, &pNewSound) && pAddonNode && IS_ID(pAddonNode, BGSAddonNode)) {
		if (!pNewSound || (pNewSound && IS_ID(pNewSound, TESSound))) {
			pAddonNode->SetSound(pNewSound);
			arResult.dVal = 1;
		}
	}
	return true;
}