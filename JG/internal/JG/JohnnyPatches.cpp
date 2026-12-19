#include "JohnnyPatches.hpp"
#ifdef GAME
#include "decoding.h"
#include "GameUI.h"

#include "Features/AddItemMessages.hpp"
#include "Features/BarterFilter.hpp"
#include "Features/CameraOverlay.hpp"
#include "Features/CameraOverride.hpp"
#include "Features/CustomCameraShake.hpp"
#include "Features/DialogueResponseOverride.hpp"
#include "Features/DisabledArrowKeys.hpp"
#include "Features/DisabledLevelUp.hpp"
#include "Features/DisabledMuzzleFlashLights.hpp"
#include "Features/DisabledSaves.hpp"
#include "Features/EditorIDRestoration.hpp"
#include "Features/ExtraMarkerIcons.hpp"
#include "Features/ExtraMiscStats.hpp"
#include "Features/ExtraReputationIcons.hpp"
#include "Features/ExtraUISounds.hpp"
#include "Features/FormSkeletons.hpp"
#include "Features/LandRemapping.hpp"
#include "Features/MediaLocationControllerTweaks.hpp"
#include "Features/NamedSpellLights.hpp"
#include "Features/NPCAccuracy.hpp"
#include "Features/WorldToScreen.hpp"
#include "Features/MorePluginTypes.hpp"
#include "Fixes/DeathSoundFix.hpp"
#include "Fixes/RadioSkipOGGWAVPatch.hpp"

#include "Bethesda/GameSettingCollection.hpp"
#include "Bethesda/PlayerCharacter.hpp"
#include "Gamebryo/NiCamera.hpp"

#include <algorithm>
#include <unordered_set>
#endif
#include "Features/BSAUpgrade.hpp"
#include "Features/NewNiObjects.hpp"
#include "Features/LeveledReferences.hpp"

#include "Shared/SafeWrite/SafeWrite.hpp"

namespace JohnnyPatches {

	bool bFixJIP = true;
	bool bBSAUpgrade = true;
#ifdef GAME
	bool bFixFleeing = false;
	bool bFixItemStacks = false;
	bool bResetVanityCam = false;
	bool bFixNPCShootingAngle = false;
	bool bNoMuzzleFlashCooldown = false;
	bool bEnableRadioSubtitles = false;
	bool bRemoveMainMenuMusic = false;
	bool bFixDeathSounds = true;
	bool bPatchPainedPlayer = false;
	bool bDisableDeathResponses = false;
	bool bDisableDLLCompatibilityRoutines = false;
	bool bCombatMusicDisabled = false;
	bool bMultipleAddItemMessages = false;
	bool bFixOggWavRadioPlayback = false;
	bool bUseFormSkeletons = false;
	int32_t iFPSCapLoadScreen = 0;
	float fViewmodelNearDistance = 0.f;

	static HookUtils::CallDetour kPlayerInCombatDetour;
	static bool __fastcall FleeFixHook(PlayerCharacter* apPlayer, void*, bool& abUnseen) {
		return ThisCall<bool>(kPlayerInCombatDetour, apPlayer, &abUnseen) && !abUnseen;
	}

	static TESObjectREFR* __fastcall DropItemHook(PlayerCharacter* apPlayer, void*, TESForm* apItem, ExtraDataList* apExtraList, uint32_t aiCount, const NiPoint3* apPoint, const NiPoint3* apRotate) {
		if (aiCount > 10000) {
			for (aiCount; aiCount > 10000; aiCount -= 10000) {
				apPlayer->DropObject(apItem, apExtraList, 10000, apPoint, apRotate);
			}
		}
		return apPlayer->DropObject(apItem, apExtraList, aiCount, apPoint, apRotate);
	}

	static SPEC_NAKED void PatchPlayerPainHook() {
		_asm {
			mov		ecx, dword ptr[ebp - 0x180]
			cmp		ecx, dword ptr ds : [0x11DEA3C]
			jz		PLAYER

			mov		al, byte ptr ds : [0x119B4E0]
			retn

			PLAYER:
			mov		al, 0
			retn
		}
	}

	static SPEC_NAKED void DisableDeathResponsesHook() {
		__asm {
			movzx	eax, byte ptr ss : [ebp - 0x10]
			test	eax, eax
			jz		EXIT

			pop		eax
			add		eax, 0x6F
			push	eax
			mov		al, 1

			EXIT:
			ret
		}
	}

	static HookUtils::CallDetour kShouldPlayCombatMusicDetour;
	static bool __fastcall CombatMusicHook(void* apManager) {
		if (bCombatMusicDisabled) 
			return false;
		return ThisCall<bool>(kShouldPlayCombatMusicDetour, apManager);
	}


	static HookUtils::CallDetour kSetViewFrustumDetour;
	static void __fastcall SetViewmodelFrustumHook(NiCamera* apCamera, void*, NiFrustum& arViewFrustum) {
		if (fViewmodelNearDistance > 0.f) {
			NiFrustum kFrustum = arViewFrustum;
			kFrustum.m_fNear = std::max(fViewmodelNearDistance, 0.001f);

			const float fOrgRatio = apCamera->m_fMaxFarNearRatio;
			apCamera->m_fMaxFarNearRatio = kFrustum.m_fFar / kFrustum.m_fNear;
			ThisCall(kSetViewFrustumDetour, apCamera, &kFrustum);
			apCamera->m_fMaxFarNearRatio = fOrgRatio;
		}
		else {
			ThisCall(kSetViewFrustumDetour, apCamera, &arViewFrustum);
		}
	}

	static HookUtils::CallDetour kHolotapePlayDetour;
	static void __fastcall StopHolotapeSoundHook(BSSoundHandle* apHandle, void*, bool abLoop) {
		if (!bNoHolotapeStopSound)
			ThisCall(kHolotapePlayDetour, apHandle, abLoop);
		bNoHolotapeStopSound = false;
	}

	static float fVanityWheelState;
	static void ResetVanityWheel() {
		if (!bResetVanityCam) 
			return;

		if (PlayerCharacter::GetSingleton()) {
			const bool bIsInVanityMode = PlayerCharacter::bIsVanityMode | PlayerCharacter::bIsAutoVanityMode | PlayerCharacter::GetSingleton()->bTemp3rdPerson;
			if (!bIsInVanityMode) {
				float& rVanityWheel = PlayerCharacter::kVanityModePos->y;
				if (GameSettingCollection::fChaseCameraMax->Float() < rVanityWheel)
					rVanityWheel = fVanityWheelState;
				else
					fVanityWheelState = rVanityWheel;
			}
		}
	}

	void Update() {
		ResetVanityWheel();
	}
#endif

	void ReadINI() {
		char filename[MAX_PATH];
		GetModuleFileNameA(NULL, filename, MAX_PATH);
		char* lastSlash = strrchr(filename, '\\') + 1;
		uint32_t length = MAX_PATH - (lastSlash - filename);;
		strcpy_s(lastSlash, length, "Data\\nvse\\plugins\\JohnnyGuitar.ini");
		bFixJIP = GetPrivateProfileInt("MAIN", "bJIPFixes", 1, filename);
		bBSAUpgrade = GetPrivateProfileInt("MAIN", "bBSAUpgrade", 1, filename);
		if (bBSAUpgrade)
			BSAUpgrade::ReadINI(filename);
#ifdef GAME
		bFixFleeing = GetPrivateProfileInt("MAIN", "bFixFleeing", 1, filename);
		bFixItemStacks = GetPrivateProfileInt("MAIN", "bFixItemStackCount", 1, filename);
		bFixNPCShootingAngle = GetPrivateProfileInt("MAIN", "bFixNPCShootingAngle", 1, filename);
		iFPSCapLoadScreen = GetPrivateProfileInt("MAIN", "iFPSLimitLoadScreen", 0, filename);
		bNoMuzzleFlashCooldown = GetPrivateProfileInt("MAIN", "bNoMuzzleFlashCooldown", 0, filename);
		bResetVanityCam = GetPrivateProfileInt("MAIN", "bReset3rdPersonCamera", 0, filename);
		bEnableRadioSubtitles = GetPrivateProfileInt("MAIN", "bEnableRadioSubtitles", 0, filename);
		bRemoveMainMenuMusic = GetPrivateProfileInt("MAIN", "bRemoveMainMenuMusic", 0, filename);
		bFixDeathSounds = GetPrivateProfileInt("MAIN", "bFixDeathVoicelines", 1, filename);
		bPatchPainedPlayer = GetPrivateProfileInt("MAIN", "bRemovePlayerPainExpression", 0, filename);
		bMultipleAddItemMessages = GetPrivateProfileInt("MAIN", "bMultipleAddItemMessages", 0, filename);
		bUseFormSkeletons = GetPrivateProfileInt("MAIN", "bUseFormSkeletons", 0, filename);
		bFixOggWavRadioPlayback = GetPrivateProfileInt("MAIN", "bFixOggWavRadioPlayback", 1, filename);
		DeathSoundFix::iDeathSoundMaxTimer = GetPrivateProfileInt("DeathResponses", "iDeathSoundMAXTimer", 10, filename); //Hidden, don't actually expose it in the INI
		bDisableDLLCompatibilityRoutines = GetPrivateProfileInt("Misc", "bDisableDLLCompatibilityRoutines", 0, filename); //Hidden
#endif
	}

	void Init() {
#ifdef GAME
		if (bFixOggWavRadioPlayback)
			RadioSkipOGGWAVPatch::Install();

		if (bFixFleeing) 
			kPlayerInCombatDetour.ReplaceCall(0x8F5FE2, FleeFixHook);

		if (bFixItemStacks)
			HookUtils::ReplaceVirtualCall(0x780D11, DropItemHook, 8);

		if (iFPSCapLoadScreen > 0) {
			int32_t iMSInterval = floor(1000.f / iFPSCapLoadScreen);
			iMSInterval = std::clamp(iMSInterval, 1, 1000);
			HookUtils::SafeWrite32(0x78D4A4, iMSInterval);
		}

		if (bFixNPCShootingAngle) 
			HookUtils::PatchMemoryNop(0x9D13B2, 8);

		if (bNoMuzzleFlashCooldown)	
			HookUtils::PatchMemoryNop(0x9BB6A8, 2);

		if (bEnableRadioSubtitles) 
			HookUtils::SafeWrite8(0x833876, 0x84);

		// fix for death topics getting cut off
		if (bFixDeathSounds) {
			DeathSoundFix::Install();
		}

		if (bPatchPainedPlayer) {
			HookUtils::WriteRelCall(0x936394, PatchPlayerPainHook);
			HookUtils::WriteRelCall(0x936703, PatchPlayerPainHook);
		}

		if (bRemoveMainMenuMusic) 
			HookUtils::SafeWrite16(0x830109, 0x2574);

		if (bDisableDeathResponses) {
			HookUtils::SafeWrite8(0x098414C, 0x90);
			HookUtils::WriteRelCall(0x098414D, DisableDeathResponsesHook);
		}

		if (bMultipleAddItemMessages) {
			AddItemMessages::Install();
		}

		WorldToScreen::Install();

		// ToggleLevelUpMenu
		DisabledLevelUp::Install();

		DisabledMuzzleFlashLights::Install();

		DisabledArrowKeys::Install();

		// SetUIUpdateSound
		ExtraUISounds::Install();

		// DisableCombatMusic
		kShouldPlayCombatMusicDetour.ReplaceCall(0x82FC0B, CombatMusicHook);

		// ToggleDisableSaves
		DisabledSaves::Install();

		ExtraMarkerIcons::Install();

		ExtraReputationIcons::Install();

		ExtraMiscStats::Install();

		BarterFilter::Install();

		kSetViewFrustumDetour.ReplaceCall(0x8752F2, SetViewmodelFrustumHook);

		MediaLocationControllerTweaks::Install();

		CameraOverride::Install();

		CameraOverlay::Install();

		LandRemapping::Install();

		kHolotapePlayDetour.ReplaceCall(0x798BB1, StopHolotapeSoundHook);

		CustomCameraShake::Install();

		NPCAccuracy::Install();

		DialogueResponseOverride::Install();

		NamedSpellLights::Install();

		// Remove "Seek" request being restricted to music sounds
		HookUtils::WriteRelJump(0xADFA1F, 0xADFA38);
#endif
		LeveledReferences::Install();

		NewNiObjects::Install();
	}

	void PostPostLoadInit() {
#ifdef GAME
		if (bUseFormSkeletons)
			FormSkeletons::Install();

		MorePluginTypes::Install();
#endif
		if (bBSAUpgrade)
			BSAUpgrade::Install();
	}

	void DeferredInit() {
#ifdef GAME
		fVanityWheelState = GameSettingCollection::fChaseCameraMax->Float();
#endif
	}

}

#ifdef GAME
// exports
EXTERN_DLL_EXPORT bool __cdecl JGSetViewmodelClipDistance(float value) {
	JohnnyPatches::fViewmodelNearDistance = value;
	return true;
}

EXTERN_DLL_EXPORT float __cdecl JGGetViewmodelClipDistance() {
	return JohnnyPatches::fViewmodelNearDistance;
}
#endif
