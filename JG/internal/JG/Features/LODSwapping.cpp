#include "LODSwapping.hpp"

#include "JG/JohnnyExtraData.hpp"

#include "Bethesda/TES.hpp"
#include "Bethesda/TESWorldSpace.hpp"
#include "Bethesda/TESObjectCELL.hpp"
#include "Bethesda/BGSTerrainManager.hpp"
#include "Bethesda/BGSTerrainChunk.hpp"
#include "Bethesda/BGSDistantObjectBlock.hpp"
#include "Bethesda/BGSDistantObjectBlockLoadTask.hpp"
#include "Bethesda/BGSTerrainChunkLoadTask.hpp"
#include "Bethesda/TaskQueueInterface.hpp"
#include "Bethesda/IOManager.hpp"
#include "Bethesda/TESDataHandler.hpp"

#include "functions/fn_common.h"
#include "internal/CommandOpcodes.h"
#include "JIP/JIPUtils.hpp"

#include <shared/SafeWrite/SafeWrite.hpp>

#include <algorithm>

extern NVSECommandTableInterface* g_cmdTableInterface;

namespace LODSwapping {

	static uint32_t uiUpdateFlags = 0;

	STACK_FRAME_OPT_ENABLE

	static void __fastcall ReloadLOD(BGSTerrainNode* apNode, JGExtraLOD* apLODData, uint32_t auiFlags) {
		const uint32_t uiNodeLevel = apNode->GetLODLevel();
		const uint32_t uiGlobalLevel = apNode->pManager->GetBlockLevel();
		if (uiNodeLevel == uiGlobalLevel) {
			const Bitfield32 uiLODFlags = apLODData->ContainsCellCoords(apNode);
			if (uiLODFlags) {
				const Bitfield32 uiToUpdate = uiLODFlags.Get(auiFlags);
				if (uiToUpdate.GetBit<0>() && apNode->pTerrainChunk) {
					BGSTerrainChunk* pChunk = apNode->pTerrainChunk;
					if (pChunk->bAttached) [[likely]] {
						if (pChunk->spMesh) {
							pChunk->RemoveFromTerrainChunksList();
							--BGSTerrainChunk::iChunkCount;
							if (pChunk->spNode)
								TaskQueueInterface::GetSingleton()->QueueNodeDetach(pChunk->spNode);
							else
								TaskQueueInterface::GetSingleton()->QueueNodeDetach(pChunk->spMesh);
						}
						if (pChunk->spLoadTask) {
							IOManager::GetSingleton()->CancelTask(pChunk->spLoadTask);
						}
						pChunk->RemoveWaterFromSystem(true);
						pChunk->spLoadTask = BGSTerrainChunkLoadTask::Create(pChunk, apNode->pManager->pWorld, apNode->GetCellX(), apNode->GetCellY(), uiNodeLevel);
						pChunk->spLoadTask->QueueMe();
						pChunk->bDoneLoading = false;
						pChunk->bAttached = false;
						pChunk->bPrepared = false;
					}
				}

				if (uiToUpdate.GetBit<1>() && apNode->pObjectBlock) {
					BGSDistantObjectBlock* pBlock = apNode->pObjectBlock;
					if (pBlock->bAttached) [[likely]] {
						pBlock->spOldMesh = pBlock->spMesh;
						if (pBlock->spLoadTask) {
							IOManager::GetSingleton()->CancelTask(pBlock->spLoadTask);
						}
						pBlock->spLoadTask = BGSDistantObjectBlockLoadTask::Create(pBlock, apNode->pManager->pWorld, apNode->GetCellX(), apNode->GetCellY(), uiNodeLevel, false, pBlock->bHighPriority);
						pBlock->spLoadTask->QueueMe();
						pBlock->bDoneLoading = false;
						pBlock->bAttached = false;
						pBlock->bPrepared = false;
					}
				}
				return;
			}
		}
		
		if (uiNodeLevel > uiGlobalLevel) {
			for (uint32_t i = 0; i < 4; ++i) {
				BGSTerrainNode* pChild = apNode->pChildren[i];
				if (pChild) [[likely]]
					ReloadLOD(pChild, apLODData, auiFlags);
			}
		}
	}

	static void __fastcall UpdateLOD(const TESWorldSpace* apWorldSpace, JGExtraLOD* apLODData, uint32_t auiFlags) {
		if (!apWorldSpace) [[unlikely]]
			return;

		if (!apLODData) [[unlikely]]
			return;

		BGSTerrainManager* pMgr = apWorldSpace->GetTerrainManager();
		if (!pMgr || !pMgr->pRootNode) [[unlikely]]
			return;

		if (pMgr != BGSTerrainManager::GetActive())
			return;

		ReloadLOD(pMgr->pRootNode, apLODData, auiFlags);
	}

	bool __fastcall AddCell(TESWorldSpace* apWorld, int32_t aiX, int32_t aiY, uint32_t auiFlags) {
		NiPointer<JGExtraLOD> spLOD = JGExtraLOD::GetOrCreate(apWorld);
		if (spLOD && spLOD->AddCellCoords(aiX, aiY, auiFlags)) [[likely]] {
			if (TES::GetSingleton()->GetWorldSpace() == apWorld) [[likely]]
				uiUpdateFlags |= auiFlags;
			return true;
		}
		return false;
	}

	STACK_FRAME_OPT_RESET

	namespace Hooks {

		namespace JIP {

			static SCRIPT_FN_EXECUTE(SwapObjectLOD) {
				arResult.Reset();
				TESWorldSpace* pWorld = nullptr;
				int32_t iCellX = INT32_MAX;
				int32_t iCellY = INT32_MAX;
				if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWorld, &iCellX, &iCellY) && pWorld && IS_FORM_TYPE(pWorld, TESWorldSpace)) {
					arResult.dVal = LODSwapping::AddCell(pWorld, iCellX, iCellY, 2 | 4);
				}
				return true;
			}

			static void InitHooks() {
				ScriptFunction* pFunc = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSwapObjectLOD));
				if (pFunc)
					pFunc->pfnExecute = SCRIPT_FN_EXECUTE_NAME(SwapObjectLOD);
			}

		}

		STACK_FRAME_OPT_ENABLE

		static SPEC_NOINLINE void __fastcall BuildLODPath(char* apDest, const TESWorldSpace* apWorldSpace, uint32_t auiLevel, int16_t asX, int16_t asY, uint32_t auiFlags) {
			const char* pExtension = nullptr;
			const char* pEDID = apWorldSpace->GetFormEditorID();
			const JGExtraLOD* pLOD = JGExtraLOD::Get(apWorldSpace);
			if (pLOD && pLOD->ContainsCellCoords(asX, asY, auiLevel) & auiFlags) [[unlikely]]
				pExtension = "AltLOD.NIF";
			else [[likely]]
				pExtension = "NIF";

			const char* pBlocks = "";
			if (auiFlags & 2)
				pBlocks = "Blocks\\";

			const char* pHigh = "";
			if (auiFlags & 4)
				pHigh = "High.";

			our_snprintf(apDest, MAX_PATH, "Data\\Meshes\\Landscape\\LOD\\%s\\%s%s.Level%i.%sX%i.Y%i.%s", pEDID, pBlocks, pEDID, auiLevel, pHigh, asX, asY, pExtension);
		}

		static void __cdecl BuildLandscapeLODPath(char* apDest, const TESWorldSpace* apWorldSpace, uint32_t auiLevel, int16_t asX, int16_t asY) {
			BuildLODPath(apDest, apWorldSpace, auiLevel, asX, asY, 1);
		}

		static void __cdecl BuildObjectLODPath(char* apDest, const TESWorldSpace* apWorldSpace, uint32_t auiLevel, int16_t asX, int16_t asY) {
			BuildLODPath(apDest, apWorldSpace, auiLevel, asX, asY, 2);
		}

		static void __cdecl BuildObjectLODHighPath(char* apDest, const TESWorldSpace* apWorldSpace, uint32_t auiLevel, int16_t asX, int16_t asY) {
			BuildLODPath(apDest, apWorldSpace, auiLevel, asX, asY, 2 | 4);
		}

		STACK_FRAME_OPT_RESET

		static void Init() {
			HookUtils::WriteRelJump(0x6FAAD0, Hooks::BuildLandscapeLODPath);
			HookUtils::WriteRelJump(0x6F55F0, Hooks::BuildObjectLODPath);
			HookUtils::WriteRelJump(0x6F5640, Hooks::BuildObjectLODHighPath);
		}
	}

	void Install() {
		Hooks::Init();
	}

	void InitJIPHooks() {
		Hooks::JIP::InitHooks();
	}

	void Update() {
		if (uiUpdateFlags) {
			auto pIter = &TESDataHandler::GetSingleton()->kWorldSpaces;
			while (pIter && !pIter->IsEmpty()) {
				TESWorldSpace* pWorld = pIter->GetItem();
				if (pWorld) [[likely]] {
					NiPointer<JGExtraLOD> spLOD = JGExtraLOD::Get(pWorld);
					if (spLOD)
						UpdateLOD(pWorld, spLOD, uiUpdateFlags);
				}
				pIter = pIter->GetNext();
			}
		}
		uiUpdateFlags = 0;
	}

	void Reset() {
		auto pIter = &TESDataHandler::GetSingleton()->kWorldSpaces;
		while (pIter && !pIter->IsEmpty()) {
			TESWorldSpace* pWorld = pIter->GetItem();
			if (pWorld) [[likely]] {
				NiPointer<JGExtraLOD> spLOD = JGExtraLOD::Get(pWorld);
				if (spLOD && JGExtraLOD::Remove(pWorld)) {
					UpdateLOD(pWorld, spLOD, 2);
				}
			}
			pIter = pIter->GetNext();
		}
	}

}
