#include "fn_mediaset.h"
#include "Bethesda/PlayerCharacter.hpp"
#include "Bethesda/ExtraRadius.hpp"
#include "Bethesda/Interface.hpp"
#include "Obsidian/AudioMarkerInfo.hpp"

bool Cmd_GetAcousticSpace_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectCELL* pCell = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCell) && pCell && IS_TYPE(pCell, TESObjectCELL)) {
		BGSAcousticSpace* pAcousticSpace = pCell->GetAcousticSpace();
		if (pAcousticSpace)
			arResult.SetForm(pAcousticSpace);

		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetAcousticSpace  >> 0x%08X", arResult.uiFormID);
	}
	return true;
}

bool Cmd_SetAcousticSpace_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectCELL* pCell = nullptr;
	BGSAcousticSpace* pAcousticSpace = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pCell, pAcousticSpace) && pCell) {
		if (!IS_TYPE(pCell, TESObjectCELL)) [[unlikely]] {
			if (Script::GetConsoleOuput())
				Interface::PrintLine("SetAcousticSpace >> Passed an invalid cell");
			return true;
		}

		if (pAcousticSpace && !IS_TYPE(pAcousticSpace, BGSAcousticSpace)) [[unlikely]] {
			if (Script::GetConsoleOuput())
				Interface::PrintLine("SetAcousticSpace >> Passed an invalid acoustic space");
			return true;
		}

		pCell->SetAcousticSpace(pAcousticSpace);
	}
	return true;
}

SPEC_NOINLINE bool Cmd_AudioMarkerGetCurrent_Eval(COMMAND_ARGS_EVAL) {
	arResult.Reset();
	if (PlayerCharacter::GetSingleton() && PlayerCharacter::GetSingleton()->pCurrMusicMarker) {
		if (TESObjectREFR* pMarkerRef = PlayerCharacter::GetSingleton()->pCurrMusicMarker->pReference)
			arResult.SetForm(pMarkerRef);
	}
	return true;
}

bool Cmd_AudioMarkerGetCurrent_Execute(COMMAND_ARGS) {
	return Cmd_AudioMarkerGetCurrent_Eval(apCallerRef, nullptr, nullptr, arResult);
}

SPEC_NOINLINE bool Cmd_AudioMarkerGetController_Eval(COMMAND_ARGS_EVAL) {
	arResult.Reset();
	if (apCallerRef) {
		AudioMarkerData* pMarkerData = apCallerRef->GetAudioMarkerData();
		if (pMarkerData) {
			FormID uiCtrlFormID = pMarkerData->uiMediaLocationController;
			TESForm* pFoundForm = TESForm::GetFormByNumericID(uiCtrlFormID);
			if (pFoundForm->GetFormType() == FORM_TYPE::MediaLocationController)
				arResult.SetForm(pFoundForm);
		}
	}
	return true;
}

bool Cmd_AudioMarkerGetController_Execute(COMMAND_ARGS) {
	Cmd_AudioMarkerGetController_Eval(apCallerRef, nullptr, nullptr, arResult);
	if (apCallerRef && Script::GetConsoleOuput()) {
		if (arResult)
			Interface::PrintLine("AudioMarkerGetController >> 0x%08X", arResult.uiFormID);
		else
			Interface::PrintLine("Calling reference is not an AudioMarker");
	}
	return true;
}


bool Cmd_AudioMarkerSetController_Execute(COMMAND_ARGS) {
	MediaLocationController* pController;
	if (apCallerRef && ExtractArgsEx(EXTRACT_ARGS_EX, &pController) && pController && IS_TYPE(pController, MediaLocationController)) {
		AudioMarkerData* pMarkerData = apCallerRef->GetAudioMarkerData();
		if (pMarkerData) {
			pMarkerData->uiMediaLocationController = pController->GetFormID();
			if (Script::GetConsoleOuput())
				Interface::PrintLine("AudioMarkerSetController >> 0x%08X, %s", pController->GetFormID(), pController->GetFormEditorID());

		}
		else if (Script::GetConsoleOuput()) {
			Interface::PrintLine("Calling reference is not an AudioMarker");
		}
	}
	return true;
}


bool Cmd_AudioMarkerSetProperty_Execute(COMMAND_ARGS) {
	DWORD uiTrait;
	float fValue;
	enum kAMType {
		kRadius,
		kLayer2,
		kLayer3,
		kFlags
	};
	if (apCallerRef && ExtractArgsEx(EXTRACT_ARGS_EX, &uiTrait, &fValue)) {
		AudioMarkerData* pMarkerData = apCallerRef->GetAudioMarkerData();
		if (pMarkerData) {
			switch (uiTrait) {
				case kRadius:
					apCallerRef->GetExtra()->SetRadius(fValue);
					break;
				case kLayer2:
					pMarkerData->fSecondLayerPercent = fValue;
					break;
				case kLayer3:
					pMarkerData->fThirdLayerPercent = fValue;
					break;
				case kFlags:
					pMarkerData->bUseController = bool(fValue);
					break;
			}
			if (Script::GetConsoleOuput())
				Interface::PrintLine("AudioMarkerSetProperty >> %s, %d, %.2f", apCallerRef->GetFormEditorID(), uiTrait, fValue);
		}
		else if (Script::GetConsoleOuput()) {
			Interface::PrintLine("Calling reference is not an AudioMarker");
		}
	}
	return true;
}

bool Cmd_AudioMarkerGetProperty_Execute(COMMAND_ARGS) {
	DWORD type;
	enum kAMType {
		kRadius,
		kLayer2,
		kLayer3,
		kFlags
	};
	if (apCallerRef && ExtractArgsEx(EXTRACT_ARGS_EX, &type)) {
		AudioMarkerData* pMarkerData = apCallerRef->GetAudioMarkerData();
		if (pMarkerData) {
			switch (type) {
				case kRadius:
					arResult.dVal = apCallerRef->GetExtra()->GetRadius();
					break;
				case kLayer2:
					arResult.dVal = pMarkerData->fSecondLayerPercent;
					break;
				case kLayer3:
					arResult.dVal = pMarkerData->fThirdLayerPercent;
					break;
				case kFlags:
					arResult.dVal = pMarkerData->bUseController;
					break;
	
			}
			if (Script::GetConsoleOuput())
				Interface::PrintLine("AudioMarkerGetProperty >> %s, %d, %.2f", apCallerRef->GetFormEditorID(), type, arResult);
		}
		else if (Script::GetConsoleOuput()) {
			Interface::PrintLine("Calling reference is not an AudioMarker");
		}
	}
	return true;
}

bool Cmd_GetMediaSetTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	MediaSet* pMediaSet = nullptr;
	int32_t iTrait = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMediaSet, &iTrait) && pMediaSet && IS_TYPE(pMediaSet, MediaSet)) {
		switch (iTrait) {
		case 0:
			arResult.dVal = pMediaSet->GetType();
			break;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			arResult.dVal = pMediaSet->kLayers[iTrait - 1].fAttenuation;
			break;
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			arResult.dVal = pMediaSet->kLayers[iTrait - 7].fPercent;
			break;
		case 13:
			arResult.dVal = pMediaSet->ucEnableFlags;
			break;
		case 14:
			arResult.dVal = pMediaSet->fWaitTime;
			break;
		case 15:
			arResult.dVal = pMediaSet->fLoopFadeOut;
			break;
		case 16:
			arResult.dVal = pMediaSet->fRecoveryTime;
			break;
		case 17:
			arResult.dVal = pMediaSet->fNightTimeMax;
			break;
		}

		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetMediaSetTraitNumeric %d >> %.2f", iTrait, arResult);
	}
	return true;
}

bool Cmd_SetMediaSetTraitNumeric_Execute(COMMAND_ARGS) {
	arResult.Reset();
	MediaSet* pMediaSet = nullptr;
	int32_t iTrait = -1;
	float fValue = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMediaSet, &iTrait, &fValue) && pMediaSet && IS_TYPE(pMediaSet, MediaSet)) {
		arResult.dVal = 1;
		switch (iTrait) {
		case 0:
			pMediaSet->SetType(MediaSet::Type(fValue));
			break;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			pMediaSet->kLayers[iTrait - 1].fAttenuation = fValue;
			break;
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			pMediaSet->kLayers[iTrait - 7].fPercent = fValue;
			break;
		case 13:
			pMediaSet->ucEnableFlags = fValue;
			break;
		case 14:
			pMediaSet->fWaitTime = fValue;
			break;
		case 15:
			pMediaSet->fLoopFadeOut = fValue;
			break;
		case 16:
			pMediaSet->fRecoveryTime = fValue;
			break;
		case 17:
			pMediaSet->fNightTimeMax = fValue;
			break;
		default:
			arResult.Reset();
			break;
		}
	}
	return true;
}

bool Cmd_GetMediaSetTraitSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	MediaSet* pMediaSet = nullptr;
	int32_t iSoundType = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMediaSet, &iSoundType) && pMediaSet && IS_TYPE(pMediaSet, MediaSet)) {
		TESSound* pSound = nullptr;
		switch (iSoundType) {
		case 0:
			pSound = pMediaSet->GetSoundA();
			break;
		case 1:
			pSound = pMediaSet->GetSoundB();
			break;
		}

		if (pSound)
			arResult.SetForm(pSound);
	}
	return true;
}

bool Cmd_SetMediaSetTraitSound_Execute(COMMAND_ARGS) {
	arResult.Reset();
	MediaSet* pMediaSet = nullptr;
	TESSound* pSound = nullptr;
	int32_t iSoundType = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMediaSet, &iSoundType, &pSound) && pMediaSet && IS_TYPE(pMediaSet, MediaSet)) {
		if (pSound && !IS_TYPE(pSound, TESSound))
			return true;

		switch (iSoundType) {
		case 0:
			pMediaSet->SetSoundA(pSound);
			arResult.dVal = 1;
			break;
		case 1:
			pMediaSet->SetSoundB(pSound);
			arResult.dVal = 1;
			break;
		}
	}
	return true;
}

bool Cmd_GetMediaSetTraitString_Execute(COMMAND_ARGS) {
	arResult.Reset();
	MediaSet* pMediaSet = nullptr;
	uint32_t uiLayer = UINT_MAX;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMediaSet, &uiLayer) && pMediaSet && IS_TYPE(pMediaSet, MediaSet)) {
		if (uiLayer < 6) {
			const char* pName = pMediaSet->kLayers[uiLayer].strName.c_str();
			g_strInterface->Assign(PASS_COMMAND_ARGS, pName);
			if (Script::GetConsoleOuput())
				Interface::PrintLine("GetMediaSetTraitString %d >> %s", uiLayer, pName);
		}
	}
	return true;
}

bool Cmd_SetMediaSetTraitString_Execute(COMMAND_ARGS) {
	arResult.Reset();
	MediaSet* pMediaSet = nullptr;
	uint32_t uiLayer = UINT_MAX;
	char cName[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pMediaSet, &uiLayer, &cName) && pMediaSet && IS_TYPE(pMediaSet, MediaSet)) {
		if (uiLayer < 6) {
			pMediaSet->kLayers[uiLayer].strName.Set(cName);
			arResult.dVal = 1;
		}
	}
	return true;
}