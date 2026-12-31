#include "JohnnyLoaders.hpp"

#include "Bethesda/AutoMemContext.hpp"

#include "events/LambdaVariableContext.h"
#include "events/JohnnyEvents.hpp"


#include "JG/JohnnyCommands.hpp"
#include "JG/JohnnyExtraData.hpp"
#include "JG/JohnnyFixes.hpp"
#include "JG/JohnnyGameSettings.hpp"
#include "JG/JohnnyMessageHandler.hpp"
#include "JG/JohnnyPatches.hpp"
#include "JG/JohnnyPluginData.hpp"
#include "JG/TaskQueue.hpp"
#include "JG/Features/ThreadLocalMemPoolToggle.hpp"
#include "JG/Features/FixedStringsRework.hpp"
#ifdef GAME
#include "JG/Features/CameraOverlay.hpp"
#include "JG/Features/EditorIDRestoration.hpp"
#include "JG/Features/LODSwapping.hpp"
#include "JG/Features/LeveledReferences.hpp"
#include "JG/JohnnySerialization.hpp"
#include "JG/ScriptUtils.hpp"
#endif

#include "JIP/JIPFixes.hpp"

#include "shared/Utils/DebugLog.hpp"
#include "shared/SafeWrite/SafeWrite.hpp"
#include "shared/BSMemory/BSAllocators.hpp"
#include <JIP/JIPKeywords.hpp>

#pragma region Data

#ifdef GAME
_InventoryReferenceGetForRefID InventoryRefGetForID;
_InventoryReferenceCreateEntry InventoryRefCreateEntry;

_CaptureLambdaVars CaptureLambdaVars;
_UncaptureLambdaVars UncaptureLambdaVars;

bool (*ExtractArgsEx)(COMMAND_ARGS_EX, ...);

NVSEArrayVarInterface* g_arrInterface = nullptr;
NVSEScriptInterface* g_scriptInterface = nullptr;
#endif
NVSEStringVarInterface* g_strInterface = nullptr;
NVSEMessagingInterface* g_msgInterface = nullptr;
NVSECommandTableInterface* g_cmdTableInterface = nullptr;
NVSEDataInterface* g_dataInterface = nullptr;
uint32_t g_pluginHandle = 0;

#pragma endregion

namespace HelperHooks {
#ifdef EDITOR
	// Detour for MessageHandler::Init - it's the first function called in GECK's WinMain, after CLI arguments have been read
	// Runs after GECK Extender
	static HookUtils::CallDetour kGECKWinMainDetour;
	static void __cdecl OnGECKMain(bool a1, bool a2, bool a3, bool a4, void* a5) {
		JohnnyLoaders::OnWinMain();
		CdeclCall(kGECKWinMainDetour, a1, a2, a3, a4, a5);
	}
#endif

	// Detour for MemoryManager's global initializer
	// Runs after GECK's NVSE and Extender, but before game's
	static HookUtils::Detour kMemoryManagerInitDetour;
	static void __cdecl AllocatorInit() {
		CdeclCall(kMemoryManagerInitDetour);
		JohnnyLoaders::OnAllocatorInit();
	}
}

namespace JohnnyLoaders {

	// The call order is different between game and GECK and drives me insane
	// 
	// Game:
	// 1) NVSEPlugin_PreLoad
	// 2) NVHR
	// 3) CRT
	//		- AllocatorInit
	// 4) NVSE
	// 5) NVSEPlugin_Query
	//		- PostQueryPlugins
	// 6) NVSEPlugin_Load
	//		- PostLoad
	//		- PostPostLoad
	// 7) WinMain
	//		- DeferredInit
	// 
	// GECK:
	// 1) NVSE
	// 2) NVSEPlugin_Query
	//		- PostQueryPlugins
	// 3) NVSEPlugin_Load
	//		- PostLoad
	//		- PostPostLoad
	// 4) CRT
	//		- AllocatorInit
	// 5) WinMain

	static bool bQueryCompleted = false;

#ifdef GAME
	void OnNVSEPreload() {
		HelperHooks::kMemoryManagerInitDetour.SafeWrite32(0xFDF4C4, HelperHooks::AllocatorInit);
	}
#endif

	void OnAllocatorInit() {
		BSMemory::initialize();
		BSScrapMemory::initialize();

		// Running here to make use of static heap
#ifdef GAME
		// Not doing GECK here due to its late CRT; I'd have to reshuffle a bunch of JG's own code just for that
		FixedStringsRework::InitPreLoadHooks();

		EDIDRestoration::InitPreLoadHooks();
#endif
	}

	void OnNVSEQuery(const NVSEInterface* apNVSE) {
		if (!bQueryCompleted && apNVSE) {
			bQueryCompleted = true;

			TaskQueue::Initialize();

			JohnnyPatches::ReadINI();

#ifdef EDITOR
			FixedStringsRework::InitPreLoadHooks();
#endif
		}
	}

	void OnPostQueryPlugins() {
	}

	void OnNVSELoad(const NVSEInterface* apNVSE) {
		g_pluginHandle = apNVSE->GetPluginHandle();
		g_msgInterface = static_cast<NVSEMessagingInterface*>(apNVSE->QueryInterface(kInterface_Messaging));
		g_msgInterface->RegisterListener(g_pluginHandle, "NVSE", JohnnyMessageHandler::Handler);

		g_cmdTableInterface = static_cast<NVSECommandTableInterface*>(apNVSE->QueryInterface(kInterface_CommandTable));
		g_dataInterface = static_cast<NVSEDataInterface*>(apNVSE->QueryInterface(kInterface_Data));

#ifdef GAME
		g_scriptInterface = static_cast<NVSEScriptInterface*>(apNVSE->QueryInterface(kInterface_Script));
		g_arrInterface = static_cast<NVSEArrayVarInterface*>(apNVSE->QueryInterface(kInterface_ArrayVar));
		g_strInterface = static_cast<NVSEStringVarInterface*>(apNVSE->QueryInterface(kInterface_StringVar));

		InventoryRefGetForID = static_cast<_InventoryReferenceGetForRefID>(g_dataInterface->GetFunc(NVSEDataInterface::kNVSEData_InventoryReferenceGetForRefID));
		InventoryRefCreateEntry = static_cast<_InventoryReferenceCreateEntry>(g_dataInterface->GetFunc(NVSEDataInterface::kNVSEData_InventoryReferenceCreateEntry));
		CaptureLambdaVars = static_cast<_CaptureLambdaVars>(g_dataInterface->GetFunc(NVSEDataInterface::kNVSEData_LambdaSaveVariableList));
		UncaptureLambdaVars = static_cast<_UncaptureLambdaVars>(g_dataInterface->GetFunc(NVSEDataInterface::kNVSEData_LambdaUnsaveVariableList));
		ExtractArgsEx = g_scriptInterface->ExtractArgsEx;

		JohnnySerialization::Init(apNVSE);
#else
		HelperHooks::kMemoryManagerInitDetour.SafeWrite32(0xD23758, HelperHooks::AllocatorInit);
		HelperHooks::kGECKWinMainDetour.ReplaceCall(0x445AE1, HelperHooks::OnGECKMain);
#endif

		JohnnyCommands::Init(apNVSE);

		if (JohnnyPatches::bFixJIP) {
			JIPFixes::InitData();
			JIPFixes::InitLoadHooks();
			FixedStringsRework::InitJIPHooks();
#ifdef GAME
			LeveledReferences::InitJIPHooks();
#endif
		}

		JohnnyExtraData::Init(g_dataInterface);
	}

	void OnPostLoad() {
		if (JohnnyPatches::bFixJIP) {
			JIPFixes::InitHooks();
		}
	}

	void OnPostPostLoad() {
		if (JohnnyPatches::bFixJIP) {
			JIPFixes::InitCommandHooks();
#ifdef GAME
			LODSwapping::InitJIPHooks();
#endif
		}
		JIPKeywords::InitCommandHooks();
		JohnnyPatches::PostPostLoadInit();
#ifdef GAME
		ScriptUtils::InitData();
#endif
	}

	void OnWinMain() {
		JohnnyFixes::Init();
		JohnnyPatches::Init();
		JohnnyGameSettings::Init();
#ifdef GAME
		JohnnyEvents::Init();
#endif
	}

#ifdef GAME
	void OnDeferredInit() {
		if (JohnnyPatches::bFixJIP)
			JIPFixes::InitDeferredHooks();

		JohnnyPatches::DeferredInit();
		CameraOverlay::Init();
	}
#endif

}