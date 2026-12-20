#include "JohnnyFixes.hpp"

#include "GameForms.h"
#include "GameAPI.h"
#ifdef GAME
#include "GameUI.h"
#include "Bethesda/BSShaderManager.hpp"
#include "Bethesda/DialoguePackage.hpp"
#include "Bethesda/ItemChange.hpp"
#include "Bethesda/PlayerCharacter.hpp"
#include "Gamebryo/NiControllerSequence.hpp"

#include "Fixes/AmmoEffectListNullChecks.hpp"
#include "Fixes/AudioMonoLookupOverflowFix.hpp"
#include "Fixes/BipedAnimFixes.hpp"
#include "Fixes/CreditsMenuNullChecks.hpp"
#include "Fixes/DestructionFixes.hpp"
#include "Fixes/DisintegrationStatFix.hpp"
#include "Fixes/INISettingFixes.hpp"
#include "Fixes/NoHeadlessTalkingFix.hpp"
#include "Fixes/QuestObjectiveDisplayFix.hpp"
#include "Fixes/SkyUpdateFixes.hpp"
#include "Fixes/TESEffectShaderFixes.hpp"
#include "Fixes/XMLBufferFix.hpp"
#include "Fixes/CellDataLoadWarning.hpp"
#include "Fixes/RefDestructorFix.hpp"
#include "Fixes/GarbageCollectorTweaks.hpp"
#include "Fixes/RefPositionUpdateFix.hpp"
#include "Fixes/MapMarkerCleanup.hpp"
#include "Fixes/PlayerDetectionLevelFix.hpp"
#include "Features/EditorIDRestoration.hpp"
#endif
#include "Fixes/FileFixes.hpp"
#include "Fixes/AddonNodeMap.hpp"
#include "Fixes/ZeroAllocFixes.hpp"

#include "Shared/SafeWrite/SafeWrite.hpp"

namespace JohnnyFixes {
#ifdef GAME
	namespace WeaponStatsUseInvAmmo {
		static TESForm* __fastcall GetAmmoInInventory(TESObjectWEAP* apWeapon) {
			BGSListForm* pAmmoList = apWeapon->GetAmmoFormList();
			if (pAmmoList && !pAmmoList->IsEmpty()) {
				const InventoryChanges* pInvChanges = InventoryChanges::GetInventoryChanges(PlayerCharacter::GetSingleton());
				if (pInvChanges) {
					auto pIter = pAmmoList->GetFormList();
					while (pIter && !pIter->IsEmpty()) {
						TESForm* pForm = pIter->GetItem();
						pIter = pIter->GetNext();

						if (IS_FORM_TYPE(pForm, TESAmmo)) {
							int32_t iCount = pInvChanges->GetObjectCount(static_cast<TESAmmo*>(pForm));
							if (iCount > 0)
								return pForm;
						}
					}
				}
			}
			return nullptr;
		}

		static SPEC_NAKED void InventoryAmmoHook() {
			static constexpr uint32_t uiReturnAddr = 0x7080A8;
			__asm {
				mov		ecx, dword ptr [ebp - 0x2D4]
				call	GetAmmoInInventory
				mov		dword ptr [ebp - 0x2C8], eax
				jmp		uiReturnAddr
			}
		}

		void Install() {
			// Use available ammo in inventory instead of NULL when default ammo isn't present
			HookUtils::WriteRelJump(0x70809E, InventoryAmmoHook);
		}
	}

	static HookUtils::CallDetour kDestroyContainerMenuDetour;
	STACK_FRAME_OPT_ENABLE
	static void __fastcall OnCloseContainerHook(ContainerMenu* apMenu) {
		TESObjectREFR* pRef = apMenu->containerRef;
		if (pRef && pRef->IsActor())
			static_cast<Actor*>(pRef)->bSpeakingDone = true;
		ThisCall(kDestroyContainerMenuDetour, apMenu);
	}
	STACK_FRAME_OPT_RESET

	static SPEC_NAKED void NPCIncrementingChallengesHook() {
		static constexpr uint32_t uiReturnAddr = 0x88D0D8;
		static constexpr uint32_t uiNoIncrementAddr = 0x88D100;
		__asm {
			mov		eax, [ebp - 0x80]
			cmp		eax, dword ptr ds : [0x11DEA3C]
			jz		INCREMENT

			jmp		uiNoIncrementAddr

			INCREMENT:
			push	0
			push	0
			push	0
			push	0
			jmp		uiReturnAddr
		}
	}

	static HookUtils::CallDetour kGetFileChunkDataDetour;
	STACK_FRAME_OPT_ENABLE
	static void __fastcall TESRegionDataSoundIncidentalIDHook(TESFile* apFile, void* edx, FormID* apFormID) {
		ThisCall(kGetFileChunkDataDetour, apFile, apFormID);
		if (*apFormID)
			CdeclCall(0x485D50, apFormID, apFile);
	}
	STACK_FRAME_OPT_RESET

	static SPEC_NAKED void StimpakHotkeyHook() {
		__asm {
			xor		eax, eax
			test	ecx, ecx
			jz		EXIT
			mov		eax, dword ptr ds : [ecx + 0x8]
			EXIT:
			ret
		}
	}

	static SPEC_NAKED void SimpleDecalHook() {
		static constexpr uint32_t uiReturnAddr = 0x68D64B;
		static constexpr uint32_t uiContinueAddr = 0x68D30C;
		__asm {
			test	eax, eax
			jz EXIT
			mov		dword ptr[ebp - 0x128], eax
			mov		dword ptr[ebp - 0x130], 0
			jmp		uiContinueAddr
			EXIT:
			jmp		uiReturnAddr
		}
	}

	static SPEC_NAKED void AnimDataNullCheck() {
		__asm {
			push	0x490BD8
			mov		eax, dword ptr[ebp - 0xA4]
			test	eax, eax
			jz		EXIT
			push	dword ptr[ebp - 0xAC]
			mov		ecx, eax
			mov		eax, dword ptr[eax]
			mov		eax, dword ptr[eax + 0x9C]
			call	eax
			EXIT:
			ret
		}
	}

	static HookUtils::CallDetour kRemoveSequenceDetour;
	STACK_FRAME_OPT_ENABLE
	static void __fastcall RemoveSequenceNullCheck(NiControllerManager* apManager, void*, NiControllerSequence* apSequence, NiPointer<NiControllerSequence>& arResult) {
		if (apManager)
			ThisCall(kRemoveSequenceDetour, apManager, apSequence, &arResult);
	}
	STACK_FRAME_OPT_RESET

	static HookUtils::CallDetour kSetCellImageSpaceDetour;
	STACK_FRAME_OPT_ENABLE
	static void __fastcall SetCellImageSpaceHook(TESObjectCELL* apCell, void*, TESImageSpace* apImageSpace) {
		ThisCall(kSetCellImageSpaceDetour, apCell, apImageSpace);
		const PlayerCharacter* pPlayer = PlayerCharacter::GetSingleton();
		if (apImageSpace && pPlayer->GetParentCell() && pPlayer->GetParentCell() == apCell)
			BSShaderManager::SetImageSpaceParameters(&apImageSpace->kData);
	}
	STACK_FRAME_OPT_RESET

	void ClearPlayerFurniture() {
		BaseProcess* pAIProcess = PlayerCharacter::GetSingleton()->GetCurrentAIProcess();
		if (pAIProcess)
			pAIProcess->SetSitSleepState(PlayerCharacter::GetSingleton(), SIT_SLEEP_STATE::NORMAL, nullptr, 0x7F);
	}
#endif

	void Init() {
#ifdef GAME
		// for Runtime EDIDs
		EDIDRestoration::InitHooks();

		WeaponStatsUseInvAmmo::Install();

		// fix ammo effects list being checked for non-TESAmmo's when the Rock-It-Launcher is equipped
		AmmoEffectListNullChecks::Install();

		// fix for companions not saying the next topic after opening ContainerMenu through dialog
		kDestroyContainerMenuDetour.ReplaceCall(0x75B2FB, OnCloseContainerHook);

		// Fix for animations not working in dialog topics with sound
		HookUtils::PatchMemoryNop(0x8A56C4, 4);
		HookUtils::PatchMemoryNop(0x8A56C8, 4);

		// fix Disintegrations stat not incrementing properly
		DisintegrationStatFix::Install();

		// fix NPCs incrementing player challenges
		HookUtils::WriteRelJump(0x88D0D0, NPCIncrementingChallengesHook);

		// use correct weapon skill req penalty setting in weapon spread calculation
		HookUtils::SafeWriteBuf(0x647902 + 1, "\xC8\xEA\x1C\x01");

		// missing nullcheck in NiMultiTargetTransformController::RemoveNodeRecurse
		HookUtils::SafeWrite8(0x4F064E, 0x7A);

		INISettingFixes::Install();

		// fixes for null pointers when showing credits outside of start menu
		CreditsMenuNullChecks::Install();

		// missing nullcheck in HandleStealing
		HookUtils::SafeWriteBuf(0x8BFBC1, "\x85\xC9\x74\x36\x80\x79\x04");

		// fix for incidental sounds not working in regions
		kGetFileChunkDataDetour.ReplaceCall(0x4F49AB, TESRegionDataSoundIncidentalIDHook);

		// fix for the stimpak crash
		HookUtils::WriteRelCall(0x7DB525, StimpakHotkeyHook);

		// Fix crash caused by wrong check inside AddSequence (thanks Stewie!)
		HookUtils::SafeWrite8(0xA2F0CB, 0x3A);

		// And also fix ANOTHER crash nearby caused by ANOTHER faulty nullptr check... this removes a DebugLog, but i don't care.
		HookUtils::WriteRelJump(0x490B10, 0x490B41);

		// fix NPE in BSTempEffectSimpleDecal
		HookUtils::WriteRelJump(0x68D2EB, SimpleDecalHook);

		// Nullcheck caller's AI process in IsCurrentFurnitureRef
		HookUtils::SafeWriteBuf(0x59DF88, "\x85\xC0\x74\x18\x8B\x10\x89\xC1");

		// AnimData NPEs
		// fix NPE in AnimData freeing
		HookUtils::WriteRelJump(0x490BBB, AnimDataNullCheck);
		kRemoveSequenceDetour.ReplaceCall(0xA2EC64, RemoveSequenceNullCheck);

		SkyUpdateFixes::Install();

		// Stop game from crashing on extensions reeeeeeeeeee
		AudioMonoLookupOverflowFix::Install();

		QuestObjectiveDisplayFix::Install();

		kSetCellImageSpaceDetour.ReplaceCall(0x5B7812, SetCellImageSpaceHook);

		// Patch the game so the dialog subroutine stops if the actor's head is blown off, I'll add it as an ini setting later.
		NoHeadlessTalkingFix::Install();

		// Add a baseform nullcheck for created refs in BGSSaveLoadGame::CheckInitialData
		HookUtils::SafeWriteBuf(0x849DE6, "\x85\xC0\x74\x08\x8B\x40\x0C");

		DestructionFixes::Install();
    
		// Disable frustum culling for the viewmodel
		// Game tries to do that by setting "always draw" on the player scene, but only on the root node
		// Fixed in CE... (are you even surprised by now?)
		HookUtils::SafeWrite8(0x875065 + 1, 1);

		BipedAnimFixes::Install();

		TESEffectShaderFixes::Install();

		XMLBufferFix::Install();

		CellDataLoadWarning::Install();
    
		RefDestructorFix::Install();
    
		GarbageCollectorTweaks::Install();
    
		// Nullcheck offset data in TESWorldSpace::GetExtCellDataFromFileByEditorID	
		HookUtils::SafeWriteBuf(0x585997, "\x85\xC0\x74\xC2\x83\x38\x00\x74\xBD\x90");

		RefPositionUpdateFix::Install();

		MapMarkerCleanup::Install();

		PlayerDetectionLevelFix::Install();
#endif

		FileFixes::Install();

		AddonNodeMap::Install();
		
		ZeroAllocFixes::Install();
	}

}
