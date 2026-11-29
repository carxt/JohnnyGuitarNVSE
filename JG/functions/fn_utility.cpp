#include "fn_utility.h"
#include <decoding.h>
#include <GameUI.h>
#include <misc/misc.h>

#include "Bethesda/BSCustomSplatterExtraData.hpp"
#include "Bethesda/BSShaderBloodSplatterProperty.hpp"
#include "Bethesda/BSShaderManager.hpp"
#include "Bethesda/BSUtilities.hpp"
#include "Bethesda/ScreenCustomSplatter.hpp"
#include "Bethesda/Sky.hpp"
#include "Bethesda/Animation.hpp"
#include "Bethesda/PlayerCharacter.hpp"
#include "Bethesda/TES.hpp"
#include "Bethesda/Controls.hpp"

#include "JG/CameraOverride.hpp"
#include "JG/DisabledLevelUp.hpp"
#include "JG/ExtraReputationIcons.hpp"
#include "JG/ExtraUISounds.hpp"
#include "JG/JohnnyPatches.hpp"
#include "JG/JohnnyRadios.hpp"
#include "JG/ScriptUtils.hpp"
#include "JIP/JIPUtils.hpp"

#include "Shared/BSMemory/BSMemoryUtils.hpp"

#include <random>

extern DWORD dwGameStartTimestamp;

SPEC_INLINE bool Cmd_GameGetSecondsPassed_Eval(COMMAND_ARGS_EVAL) {
	arResult.dVal = ThisCall<float>(0x07013E0, (void*)0x11F6394);
	return true;
}

bool Cmd_GameGetSecondsPassed_Execute(COMMAND_ARGS) {
	Cmd_GameGetSecondsPassed_Eval(apCallerRef, 0, 0, arResult);
	if (Script::GetConsoleOuput())
		Interface::PrintLine("GameGetSecondsPassed >> %0.2f", arResult);
	return true;
}

bool Cmd_NullNoArgs_Execute(COMMAND_ARGS) {
	arResult.Reset();
	return true;
}

bool Cmd_NullArgs_Execute(COMMAND_ARGS) {
	arResult.Reset();
	return true;
}

bool Cmd_GetAllGameRadios_Execute(COMMAND_ARGS) {
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
	auto pIter = BGSTalkingActivator::kAllRadioStations->GetHead();
	for (; pIter && !pIter->IsEmpty(); pIter = pIter->GetNext()) {
		TESObjectREFR* pRef = pIter->GetItem();
		if (pRef)
			g_arrInterface->AppendElement(pArray, NVSEArrayElement(pRef));
	}
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}


bool Cmd_GetAvailableRadios_Execute(COMMAND_ARGS) {
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
	BSSimpleList<TESObjectREFR*> kRadios;
	BGSTalkingActivator::GetRadioStationsInRangeOfRef(apCallerRef, &kRadios, nullptr);
	for (auto pIter = kRadios.GetHead(); pIter && !pIter->IsEmpty(); pIter = pIter->GetNext()) {
		TESObjectREFR* pRef = pIter->GetItem();
		if (pRef && CdeclCall<bool>(0x79BE30, pRef) && JohnnyRadios::IsAvailable(pRef->GetFormID()))
			g_arrInterface->AppendElement(pArray, NVSEArrayElement(pRef));
	}
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}

bool Cmd_RollCredits_Execute(COMMAND_ARGS) {
	arResult.Reset();
	CdeclCall<bool>(0x75F2A0);
	return true;
}

bool Cmd_DumpIconMap_Execute(COMMAND_ARGS) {
	ExtraReputationIcons::Dump();
	return true;
}

bool Cmd_UpdateCrosshairPrompt_Execute(COMMAND_ARGS) {
	arResult.Reset();
	HUDMainMenu::RefreshInfoForRef();
	return true;
}

enum EType {
	kSetting_Bool = 0,
	kSetting_c,
	kSetting_h,
	kSetting_Integer,
	kSetting_Unsigned,
	kSetting_Float,
	kSetting_String,
	kSetting_r,
	kSetting_a,
	kSetting_Other
};

bool Cmd_RefreshIdle_Execute(COMMAND_ARGS) {
	arResult.Reset();
	if (!apCallerRef->IsActor())
		return true;

	Actor* pActor = static_cast<Actor*>(apCallerRef);
	BaseProcess* pAIProcess = pActor->GetCurrentAIProcess();
	if (!pAIProcess)
		return true;

	BOOL bStopAnim = FALSE;
	ExtractArgsEx(EXTRACT_ARGS_EX, &bStopAnim);
	if (pAIProcess->GetCurrentProcessIdle()) {
		pAIProcess->ClearPostAnimationActions();
		pAIProcess->SetCurrentProcessIdle(nullptr);
		if (bStopAnim > 0) {
			Animation* pAnim = pActor->GetAnimation();
			if (pAnim)
				pAnim->SpecialIdleFree(true, true);
		}
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_IsDLLLoaded_Execute(COMMAND_ARGS) {
	arResult.Reset();
	int checkOutsideOfGameFolder = 0;
	char dllName[MAX_PATH] = {};
	char dllPath[MAX_PATH] = {};
	char fnvPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &dllName, &checkOutsideOfGameFolder)) {
		strncat_s(dllName, ".dll", 4);
		HMODULE module = GetModuleHandle(dllName);
		if (module) {
			if (!checkOutsideOfGameFolder) {
				GetModuleFileNameA(module, dllPath, MAX_PATH);
				GetModuleFileNameA(nullptr, fnvPath, MAX_PATH);
				fnvPath[strlen(fnvPath) - 13] = '\0';
				if (strstr(dllPath, fnvPath) != nullptr) arResult.dVal = 1;
			}
			else {
				arResult.dVal = 1;
			}
		}
		if (Script::GetConsoleOuput()) Interface::PrintLine("IsDLLLoaded \"%s\" >> %.f", dllName, arResult);
	}
	return true;
}

bool Cmd_ar_IsFormInList_Execute(COMMAND_ARGS) {
	arResult.Reset();
	uint32_t uiArrayID = 0;
	BOOL bFullMatch = FALSE;
	const BGSListForm* pFormList = nullptr;
	if (!ExtractArgsEx(EXTRACT_ARGS_EX, &uiArrayID, &pFormList, &bFullMatch)) [[unlikely]]
		return true;

	if (!pFormList || !IS_TYPE(pFormList, BGSListForm)) [[unlikely]]
		return true;

	NVSEArrayVar* pArray = g_arrInterface->LookupArrayByID(uiArrayID);
	if (!pArray) [[unlikely]]
		return true;

	const uint32_t uiArraySize = g_arrInterface->GetArraySize(pArray);

	BSScrapBuffer<NVSEArrayElement> kElements(uiArraySize);
	g_arrInterface->GetElements(pArray, kElements.get(), nullptr);

	const BSSimpleList<TESForm*>* pIter = pFormList->GetFormList();
	__assume(pIter != nullptr);

	if (bFullMatch) {
		uint32_t uiFoundItems = 0;
		for (uint32_t i = 0; i < uiArraySize; i++) {
			TESForm* pForm = kElements[i].GetTESForm();
			if (!pForm) [[unlikely]]
				return true;

			if (pIter->Find(pForm))
				++uiFoundItems;
		}
		arResult.dVal = uiFoundItems == uiArraySize;
	}
	else {
		for (uint32_t i = 0; i < uiArraySize; i++) {
			TESForm* pForm = kElements[i].GetTESForm();
			if (!pForm) [[unlikely]]
				continue;

			if (pIter->Find(pForm)) {
				arResult.dVal = 1;
				return true;
			}
		}
	}

	return true;
}

bool Cmd_SetUIUpdateSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESSound* pSound = nullptr;
	uint32_t uiType = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pSound, &uiType) && pSound && IS_TYPE(pSound, TESSound) && uiType >= 1 && uiType <= 4) {
		ExtraUISounds::SetQuestSound(pSound, QuestUpdateManager::UpdateType(uiType - 1));
		arResult.dVal = 1;
	}
	return true;
}

struct cmp_str {
public:
	cmp_str(bool s_) : s(s_) {};
	bool operator()(char const* a, char const* b) const {
		return s ? std::strcmp(a, b) > 0 : std::strcmp(a, b) < 0;
	}
private:
	bool s;
};

bool Cmd_ar_SortEditor_Execute(COMMAND_ARGS) {
	arResult.Reset();
	uint32_t arrID;
	uint32_t isReverse = 0;
	if (!ExtractArgsEx(EXTRACT_ARGS_EX, &arrID, &isReverse)) return true;
	NVSEArrayVar* inArr = g_arrInterface->LookupArrayByID(arrID);
	if (!inArr) return true;
	NVSEArrayVar* outArr = g_arrInterface->CreateArray(nullptr, 0, apScript);
	uint32_t size = g_arrInterface->GetArraySize(inArr);
	BSScrapBuffer<NVSEArrayElement> elements(size);
	g_arrInterface->GetElements(inArr, elements.get(), nullptr);
	std::map<const char*, TESForm*, cmp_str> smap(cmp_str(isReverse > 0));
	for (uint32_t i = 0; i < size; i++) {
		if (elements[i].GetTESForm() == nullptr) return true;
		smap.insert(std::pair<const char*, TESForm*>(elements[i].GetTESForm()->GetFormEditorID(), elements[i].GetTESForm()));
	}
	for (std::map<const char*, TESForm*>::iterator it = smap.begin(); it != smap.end(); ++it) {
		g_arrInterface->AppendElement(outArr, NVSEArrayElement(it->second));
	}

	g_arrInterface->AssignCommandResult(outArr, arResult);
	return true;
}

SPEC_NOINLINE bool Cmd_GetSequenceAnimGroup_Eval(COMMAND_ARGS_EVAL) {
	arResult.dVal = -1;
	const ANIM_GROUP_SECTION eSequence = static_cast<ANIM_GROUP_SECTION>(aParam1.As<uint32_t>());
	if (apCallerRef && eSequence < ANIM_GROUP_SECTION::COUNT) {
		const Animation* pAnim = apCallerRef->GetAnimation();
		if (pAnim && pAnim->GetCurrentSequence(eSequence)) {
			arResult.dVal = AnimGroup_View(pAnim->usGroups[eSequence]).GetType();
		}
	}
	return true;
}

bool Cmd_GetSequenceAnimGroup_Execute(COMMAND_ARGS) {
	uint32_t uiSequence = UINT32_MAX;
	ExtractArgsEx(EXTRACT_ARGS_EX, &uiSequence);
	return Cmd_GetSequenceAnimGroup_Eval(apCallerRef, reinterpret_cast<void*>(uiSequence), nullptr, arResult);
}

bool Cmd_GetFormOverrideIndex_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESForm* pForm = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm) && pForm) {
		TESFile* pFile = pForm->GetFile(-1);
		if (pFile)
			arResult.dVal = pFile->ucCompileIndex;
		else
			arResult.dVal = 0xFF;

		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetFormOverrideIndex >> %.f", arResult);
	}
	return true;
}

SPEC_NOINLINE bool Cmd_GetPipBoyMode_Eval(COMMAND_ARGS_EVAL) {
	arResult.Reset();
	if (InterfaceManager::GetSingleton())
		arResult.dVal = InterfaceManager::GetSingleton()->pipBoyMode;
	return true;
}

bool Cmd_GetPipBoyMode_Execute(COMMAND_ARGS) {
	Cmd_GetPipBoyMode_Eval(nullptr, nullptr, nullptr, arResult);
	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetPipBoyMode >> %.2f", arResult);
	return true;
}

bool Cmd_GetLinearVelocity_Execute(COMMAND_ARGS) {
	char X_outS[VAR_NAME_SIZE] = {}, Y_outS[VAR_NAME_SIZE] = {}, Z_outS[VAR_NAME_SIZE] = {};
	char nodeName[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &nodeName, &X_outS, &Y_outS, &Z_outS)) {
		NiAVObject* pObject = BSUtilities::GetObjectByName(apCallerRef->Get3DVerySimple(), nodeName);
		if (!pObject)
			return true;

		if (!pObject->m_spCollisionObject || !pObject->m_spCollisionObject->IsBhkNiCollisionObject())
			return true;

		bhkNiCollisionObject* pColObj = static_cast<bhkNiCollisionObject*>(pObject->m_spCollisionObject.m_pObject);
		if (!pColObj->worldObj || !pColObj->worldObj->refObject)
			return true;

		uint32_t eMotionType = static_cast<bhkRigidBody*>(pColObj->worldObj)->GetMotionType();
		if (!bhkRigidBody::IsMotionTypeDynamic(eMotionType))
			return true;

		hkpRigidBody* rigidBody = static_cast<hkpRigidBody*>(pColObj->worldObj->refObject);
		if (rigidBody) {
			NiPoint4 linVelocity = rigidBody->motion.linVelocity;
			setVarByName(PASS_VARARGS, X_outS, linVelocity.x);
			setVarByName(PASS_VARARGS, Y_outS, linVelocity.y);
			setVarByName(PASS_VARARGS, Z_outS, linVelocity.z);
		}
	}
	return true;
}

bool Cmd_GetDefaultHeapSize_Execute(COMMAND_ARGS) {
	const uint32_t uiHeapSize = *(reinterpret_cast<uint32_t*>(0x866E9F + 1));
	arResult.dVal = uiHeapSize / 1024.f / 1024.f;
	if (Script::GetConsoleOuput())
		Interface::PrintLine("DefaultHeapInitialAllocMB >> `%f", arResult);
	return true;
}

bool Cmd_EditorIDToFormID_Execute(COMMAND_ARGS) {
	arResult.Reset();
	char cEDID[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cEDID) && cEDID[0]) {
		const TESForm* pForm = TESForm::GetFormByEditorID(cEDID);
		if (pForm)
			arResult.SetForm(pForm);

		if (Script::GetConsoleOuput())
			Interface::PrintLine("EditorIDToFormID >> 0x%08X", arResult);
	}
	return true;
}

bool Cmd_RefAddr_Execute(COMMAND_ARGS) {
	TESForm* pForm = nullptr;
	if (apCallerRef) 
		Interface::PrintLine("0x%08X", apCallerRef);
	else if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm) && pForm) 
		Interface::PrintLine("0x%08X", pForm);
	return true;
}

bool Cmd_RefAddrxData_Execute(COMMAND_ARGS) {
	uint32_t eType;
	if (apCallerRef && ExtractArgsEx(EXTRACT_ARGS_EX, &eType)) {
		if (eType < EXTRA_DATA_TYPE::COUNT) {
			BSExtraData* pData = apCallerRef->GetExtra()->GetExtraData(eType);
			if (pData) {
				Interface::PrintLine("0x%08X", pData);
				return true;
			}
		}
		Interface::PrintLine("Not found");
	}
	return true;
}

bool Cmd_AsmBreak_Execute(COMMAND_ARGS) {
	__asm int 3
	return true;
}

SPEC_NOINLINE bool Cmd_GetTimePlayed_Eval(COMMAND_ARGS_EVAL) {
	const uint32_t uiType = aParam1.As<uint32_t>();
	const DWORD dwTickCount = GetTickCount();
	const double dTimePlayed = dwTickCount - dwGameStartTimestamp;
	switch (uiType) {
	case 0:
		arResult.dVal = dTimePlayed;
		break;
	case 1:
		arResult.dVal = dTimePlayed / 1000;
		break;
	case 2:
		arResult.dVal = dTimePlayed / 60000;
		break;
	default:
		arResult.Reset();
		break;
	}
	return true;
}

bool Cmd_GetTimePlayed_Execute(COMMAND_ARGS) {
	uint32_t uiType = 0;
	ExtractArgsEx(EXTRACT_ARGS_EX, &uiType);
	Cmd_GetTimePlayed_Eval(nullptr, reinterpret_cast<void*>(uiType), nullptr, arResult);
	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetTimePlayed >> %f", arResult);
	return true;
}


SPEC_NOINLINE bool Cmd_GetJohnnyPatch_Eval(COMMAND_ARGS_EVAL) {
	const uint32_t uiPatch = aParam1.As<uint32_t>();
	bool bEnabled = false;
	switch (uiPatch) {
		case 1:
			bEnabled = true; // EditorIDs
			break;
		case 3:
			bEnabled = JohnnyPatches::bFixFleeing;
			break;
		case 4:
			bEnabled = JohnnyPatches::bFixItemStacks;
			break;
		case 5:
			bEnabled = JohnnyPatches::bFixNPCShootingAngle;
			break;
		case 6:
			bEnabled = JohnnyPatches::bNoMuzzleFlashCooldown;
			break;
		case 7:
			bEnabled = JohnnyPatches::bResetVanityCam;
			break;
		case 8:
			bEnabled = JohnnyPatches::bFixJIP && JIPUtils::IsValid();
			break;
		default:
			break;
	}
	arResult.dVal = bEnabled;
	return true;
}

bool Cmd_GetJohnnyPatch_Execute(COMMAND_ARGS) {
	arResult.Reset();
	uint32_t uiPatch = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiPatch)) {
		Cmd_GetJohnnyPatch_Eval(nullptr, reinterpret_cast<void*>(uiPatch), nullptr, arResult);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetJohnnyPatch %d >> %d", uiPatch, arResult);
	}
	return true;
}

bool Cmd_GetEditorID_Execute(COMMAND_ARGS) {
	TESForm* pForm = nullptr;
	const char* pEDID = "";
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm)) {
		if (!pForm)
			pForm = apCallerRef;
		
		if (pForm)
			pEDID = pForm->GetFormEditorID();
		
		g_strInterface->Assign(PASS_COMMAND_ARGS, pEDID);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetEditorID >> %s", pEDID);
	}
	return true;
}

bool Cmd_ExitGameAlt_Execute(COMMAND_ARGS) {
	CdeclCall(0x703DA0);
	CdeclCall(0x7D0A70);
	return true;
}

bool Cmd_SetOptionalBone_Execute(COMMAND_ARGS) {
	arResult.Reset();
	BIPED_BONE eBone = BIPED_BONE::NONE;
	char cObjectName[MAX_PATH] = {};
	if (apCallerRef->IsCharacter() && ExtractArgsEx(EXTRACT_ARGS_EX, eBone, &cObjectName) && ScriptUtils::InRange(eBone)) {
		auto ChangeBone = [eBone, &cObjectName, &arResult](BipedAnim* apAnim) {
			if (apAnim && apAnim->pRoot && apAnim->pRoot->IsNode()) {
				NiAVObject* pObject = BSUtilities::GetObjectByName(apAnim->pRoot, cObjectName);
				if (pObject && pObject->IsNode()) {
					apAnim->kBones[eBone].pParent = static_cast<NiNode*>(pObject);
					arResult.dVal = 1;
				}
			}
		};
		
		ChangeBone(static_cast<Character*>(apCallerRef)->pBipedAnim);
		if (apCallerRef == PlayerCharacter::GetSingleton()) {
			ChangeBone(static_cast<PlayerCharacter*>(apCallerRef)->p1stPersonBipedAnim);
		}
	}
	return true;
}

bool Cmd_GetOptionalBone_Execute(COMMAND_ARGS) {
	BIPED_BONE eBone = BIPED_BONE::NONE;
	if (apCallerRef->IsCharacter() && ExtractArgsEx(EXTRACT_ARGS_EX, &eBone) && ScriptUtils::InRange(eBone)) {
		const BipedAnim* pAnim = static_cast<Character*>(apCallerRef)->pBipedAnim;
		const NiNode* pBone = pAnim ? pAnim->GetParentBone(eBone) : nullptr;
		if (pBone) {
			g_strInterface->Assign(PASS_COMMAND_ARGS, pBone->GetName());
			if (Script::GetConsoleOuput())
				Interface::PrintLine("GetOptionalBone >> %s", pBone->GetName().c_str());
		}
	}
	return true;
}


static void __fastcall ActivateSplatter(uint32_t auiCount, float afDuration, float afSizeMult, float afOpacityMult, NiTexture* apAlphaTex, NiTexture* apColorTex, NiTexture* apFlareTex) {
	if (!ScreenCustomSplatter::bEnabled || auiCount == 0)
		return;

	NiNode* pNewNode = ScreenCustomSplatter::CreateGeometry(auiCount, afSizeMult, afOpacityMult);
	ScreenCustomSplatter::uiCount += auiCount;

	BSSplatterData kSplatterData{};
	kSplatterData.fAge = 0.f;
	kSplatterData.fDuration = afDuration;
	kSplatterData.fAlpha = 1.f;
	kSplatterData.uiCount = auiCount;

	BSCustomSplatterExtraData* pExtraData = BSCustomSplatterExtraData::Create(kSplatterData);
	pNewNode->AddExtraData(pExtraData);

	NiTriShape* pShape = static_cast<NiTriShape*>(pNewNode->GetAt(0));
	BSShaderBloodSplatterProperty* pShaderProp = pShape->GetShadeProperty<BSShaderBloodSplatterProperty>();

	if (apAlphaTex)
		pShaderProp->SetTexture(0, apAlphaTex);

	if (apColorTex)
		pShaderProp->SetTexture(1, apColorTex);

	if (BSShaderManager::bHDR && apFlareTex) {
		NiTriShape* pHDRShape = static_cast<NiTriShape*>(pNewNode->GetAt(1));
		pShaderProp = pHDRShape->GetShadeProperty<BSShaderBloodSplatterProperty>();
		pShaderProp->SetTexture(0, apFlareTex);
	}

	ScreenCustomSplatter::GetCurrentRoot()->AttachChild(pNewNode, true);
	BSShaderBloodSplatterProperty::SetFadeSourceRecurse(pNewNode, &pExtraData->kData.fAlpha);
	NiUpdateData kUpdateData = NiUpdateData();
	ScreenCustomSplatter::GetCurrentRoot()->Update(kUpdateData);
};

bool Cmd_TriggerScreenSplatterEx_Execute(COMMAND_ARGS) {
	uint32_t uiCount = 0;
	uint32_t uiNoFade = 0;
	float fDuration = 0.f;
	float fSizeMult = 0.f;
	float fOpacityMult = 0.f;

	char cTexturePath0[MAX_PATH] = {};
	char cTexturePath1[MAX_PATH] = {};
	char cTexturePath2[MAX_PATH] = {};

	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiCount, &fDuration, &fSizeMult, &fOpacityMult, &cTexturePath0, &cTexturePath1, &cTexturePath2, &uiNoFade)) {
		NiPointer<NiTexture> spAlphaTex = nullptr;
		NiPointer<NiTexture> spColorTex = nullptr;
		NiPointer<NiTexture> spFlareTex = nullptr;

		TES* pTES = TES::GetSingleton();
		pTES->CreateTextureImage(cTexturePath0, spAlphaTex, false, false);
		pTES->CreateTextureImage(cTexturePath1, spColorTex, false, false);
		pTES->CreateTextureImage(cTexturePath2, spFlareTex, false, false);
		ScreenCustomSplatter::bSecondsForFade = uiNoFade;

		ActivateSplatter(uiCount, fDuration, fSizeMult, fOpacityMult, spAlphaTex, spColorTex, spFlareTex);
		arResult.dVal = 1;
		return true;
	}
	arResult.Reset();
	return false;
}

bool Cmd_SetViewmodelClipDistance_Execute(COMMAND_ARGS) {
	float fDistance = 0.f;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &fDistance)) {
		JohnnyPatches::fViewmodelNearDistance = fDistance;
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetViewmodelClipDistance_Execute(COMMAND_ARGS) {
	arResult.dVal = JohnnyPatches::fViewmodelNearDistance;
	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetViewmodelClipDistance >> %.3f", arResult);
	return true;
}

bool Cmd_SetCameraTranslate_Execute(COMMAND_ARGS) {
	BOOL bOverride = FALSE;
	NiPoint3 kNewPos;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &bOverride, &kNewPos.x, &kNewPos.y, &kNewPos.z))
		CameraOverride::OverridePos(bOverride > 0, kNewPos);
	return true;
}

bool Cmd_SetCameraRotate_Execute(COMMAND_ARGS) {
	CameraOverride::CameraRotationType eRotType = CameraOverride::CameraRotationType::ROTATE_NONE;
	BOOL bOverride = FALSE;
	float fAngle = 0.f;
	const TESObjectREFR* pRef = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &bOverride, &eRotType, &fAngle, &pRef))
		CameraOverride::OverrideRot(bOverride > 0, eRotType, fAngle, pRef);
	return true;
}

bool Cmd_ar_Shuffle_Execute(COMMAND_ARGS) {
	uint32_t uiArrayID;
	NVSEArrayVar* pOutArray = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiArrayID)) [[likely]] {
		NVSEArrayVar* pInArray = g_arrInterface->LookupArrayByID(uiArrayID);
		if (!pInArray) [[unlikely]]
			goto EXIT;

		if (g_arrInterface->GetContainerType(pInArray) != NVSEArrayVarInterface::kArrType_Array) [[unlikely]]
			goto EXIT;

		const uint32_t uiArraySize = g_arrInterface->GetArraySize(pInArray);
		if (uiArraySize < 1) [[unlikely]]
			goto EXIT;

		std::random_device kRandom;
		BSScrapBuffer<std::mt19937> kGenerator(1); // 5000 BYTES??? Using ScrapHeap, screw the stack
		new (kGenerator.get()) std::mt19937(kRandom());

		BSScrapBuffer<NVSEArrayElement> kArrayElements(uiArraySize);
		g_arrInterface->GetElements(pInArray, kArrayElements.get(), nullptr);
		for (int32_t iCounter = (uiArraySize - 1); iCounter >= 1; iCounter--) {
			std::uniform_int_distribution<> kDistrib(1, iCounter);
			const int32_t iPicker = kDistrib(*kGenerator.get());
			if (iPicker < iCounter) {
				NVSEArrayElement kTemp = std::move(kArrayElements[iPicker]);
				kArrayElements[iPicker] = std::move(kArrayElements[iCounter]);
				kArrayElements[iCounter] = std::move(kTemp);
			}
		}

		pOutArray = g_arrInterface->CreateArray(kArrayElements.get(), uiArraySize, apScript);
	}

EXIT:
	if (!pOutArray) [[unlikely]]
		pOutArray = g_arrInterface->CreateArray(nullptr, 0, apScript);

	g_arrInterface->AssignCommandResult(pOutArray, arResult);
	return true;
}

bool Cmd_GetCurrentSkyColor_Execute(COMMAND_ARGS) {
	arResult.Reset();
	ScriptVar* pRed = nullptr;
	ScriptVar* pGreen = nullptr;
	ScriptVar* pBlue = nullptr;
	uint32_t eColorType;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &eColorType, &pRed, &pGreen, &pBlue) && eColorType >= Sky::SkyColor::SKY_UPPER && eColorType < Sky::SkyColor::COUNT) {
		ASSUME_ASSERT(pRed && pGreen && pBlue);
		const Sky* pSky = Sky::GetSingleton();
		const NiColor& rColor = pSky->kColors[eColorType];
		pRed->data = rColor.r;
		pGreen->data = rColor.g;
		pBlue->data = rColor.b;
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetCurrentSkyColor %d >> %f %f %f", eColorType, rColor.r, rColor.g, rColor.b);
		arResult.dVal = 1;
	}
	return true;
}

static void __fastcall StopAnimLoop(Animation* apAnimation, ANIM_GROUP_SECTION aeGroup) {
	if (aeGroup == ANIM_GROUP_SECTION::NONE) {
		for (uint32_t i = 0; i < ANIM_GROUP_SECTION::COUNT; ++i) {
			apAnimation->iLoopCounts[i] = 0;
		}
	}
	else {
		apAnimation->iLoopCounts[aeGroup] = 0;
	}
}

bool Cmd_StopIdleLoop_Execute(COMMAND_ARGS) {
	ANIM_GROUP_SECTION eGroup = ANIM_GROUP_SECTION::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &eGroup)) {
		if (eGroup != ANIM_GROUP_SECTION::NONE && !ScriptUtils::InRange(eGroup))
			return true;

		if (apCallerRef == PlayerCharacter::GetSingleton()) {
			PlayerCharacter* pPlayer = static_cast<PlayerCharacter*>(apCallerRef);
			Animation* pAnimation = pPlayer->GetAnimation(true);
			if (pAnimation) {
				StopAnimLoop(pAnimation, eGroup);
				arResult.dVal = 1;
			}
			pAnimation = pPlayer->GetAnimation(false);
			if (pAnimation) {
				StopAnimLoop(pAnimation, eGroup);
				arResult.dVal = 1;
			}
		}
		else {
			Animation* pAnimation = apCallerRef->GetAnimation();
			if (pAnimation) {
				StopAnimLoop(pAnimation, eGroup);
				arResult.dVal = 1;
			}
		}

	}
	return true;
}

bool Cmd_GetControllerStickRaw_Execute(COMMAND_ARGS) {
	arResult.Reset();
	uint32_t uiStick = 0;
	uint32_t eAxis = Controls::JoystickAxis::NONE;
	BOOL bRawInt = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiStick, &eAxis, &bRawInt)) {
		uint32_t uiJoystick = 0;
		switch (uiStick) {
			case 0: // Left
				eAxis += Controls::JoystickAxis::L_THUMB_X;
				break;
			case 1: // Right
				eAxis += Controls::JoystickAxis::R_THUMB_X;
				break;
			default: // Joysticks
				uiJoystick = uiStick - 2;
				eAxis += Controls::JoystickAxis::MOV_X;
				break;
		}

		if (uiJoystick >= 8) [[unlikely]]
			return true;

		const int32_t iValue = Controls::GetSingleton()->GetJoystickAxis(uiJoystick, static_cast<Controls::JoystickAxis>(eAxis));
		if (!iValue) [[unlikely]]
			return true;

		if (bRawInt || eAxis < Controls::JoystickAxis::L_THUMB_X) {
			arResult.dVal = iValue;
		}
		else {
			// -32768 to 32767
			constexpr double CTRL_MAX = 32767.0;
			constexpr double CTRL_MIN = 32768.0;

			const double dDiv = iValue > 0 ? CTRL_MAX : CTRL_MIN;
			arResult.dVal = iValue / dDiv;
		}
	}
	return true;
}