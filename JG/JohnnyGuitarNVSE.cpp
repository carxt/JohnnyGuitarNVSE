#include "JohnnyGuitarNVSE.h"
#include "nvse_version.h"

#include "Bethesda/AutoMemContext.hpp"

#include "events/LambdaVariableContext.h"
#include "events/JohnnyEvents.hpp"

#include "JG/ThreadLocalMemPoolToggle.hpp"
#include "JG/EditorIDRestoration.hpp"
#include "JG/FixedStringsRework.hpp"
#include "JG/JohnnyCommands.hpp"
#include "JG/JohnnyExtraData.hpp"
#include "JG/JohnnyFixes.hpp"
#include "JG/JohnnyGameSettings.hpp"
#include "JG/JohnnyMessageHandler.hpp"
#include "JG/JohnnyPatches.hpp"
#include "JG/JohnnyPluginData.hpp"
#include "JG/JohnnySerialization.hpp"
#include "JG/TaskQueue.hpp"

#include "JIP/JIPFixes.hpp"

#include "Shared/Utils/DebugLog.hpp"
#include "Shared/SafeWrite/SafeWrite.hpp"

BS_ALLOCATORS

IDebugLog	   gLog(JohnnyPluginData::JG_LOG_PATH);

#ifdef GAME
_InventoryReferenceGetForRefID InventoryRefGetForID;
_InventoryReferenceCreateEntry InventoryRefCreateEntry;

_CaptureLambdaVars CaptureLambdaVars;
_UncaptureLambdaVars UncaptureLambdaVars;

bool (*ExtractArgsEx)(COMMAND_ARGS_EX, ...);

NVSEArrayVarInterface* g_arrInterface = NULL;
NVSEScriptInterface* g_scriptInterface = NULL;
#endif
NVSEStringVarInterface* g_strInterface = NULL;
NVSEMessagingInterface* g_msgInterface = NULL;
NVSECommandTableInterface* g_cmdTableInterface = NULL;
NVSEDataInterface* g_dataInterface = NULL;
uint32_t g_pluginHandle = 0;

// Runs before MemoryManager::MemoryManager
static void PreAllocatorInit() {
}

// Runs after MemoryManager::MemoryManager
static void PostAllocatorInit() {
	ThreadLocalMemPoolToggle::InitPreLoadHooks();
	FixedStringsRework::InitPreLoadHooks();
#ifdef GAME
	EDIDRestoration::InitPreLoadHooks();
#endif
}

// Runs during NVSEPlugin_Load
static void OnNVSELoadInit(const NVSEInterface* apNVSE) {
	JohnnyPatches::ReadINI();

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
#endif

	JohnnyCommands::Init(apNVSE);

	if (JohnnyPatches::bFixJIP) {
		JIPFixes::InitData();
		JIPFixes::InitLoadHooks();
		FixedStringsRework::InitJIPHooks();
	}

	JohnnyExtraData::Init(g_dataInterface);
}

// Runs on program's WinMain
// For the game, it's on NVSEPlugin_Load itself
// For GECK, NVSEPlugin_Load works like game's NVSEPlugin_Preload, so a hook is needed to init at a similar point to the game
static void OnMainInit() {
	JohnnyFixes::Init();
	JohnnyPatches::Init();
	JohnnyGameSettings::Init();
#ifdef GAME
	JohnnyEvents::Init();
#endif
}

#ifndef GAME
// Detour MessageHandler::Init - it's the first function called in GECK's WinMain, after CLI arguments have been read
// Runs after GECK Extender
static HookUtils::CallDetour kGECKWinMainDetour;
static void __cdecl OnGECKMain(bool a1, bool a2, bool a3, bool a4, void* a5) {
	OnMainInit();
	CdeclCall(kGECKWinMainDetour, a1, a2, a3, a4, a5);
}
#endif

// Detour for MemoryManager's global initializer
// Runs before GECK Extender, and NVSE itself!
static HookUtils::Detour kMemoryManagerInitDetour;
static void __cdecl AllocatorInit() {
	PreAllocatorInit();
	CdeclCall(kMemoryManagerInitDetour);
	PostAllocatorInit();
}

#ifdef GAME
// Since Preload does not give us the NVSE version (I wonder why, Wall...)
// We need to check if ourselves, yippie
#pragma comment(lib, "Version.lib")
STACK_FRAME_OPT_ENABLE
static bool CheckNVSEVersion() {
	constexpr const char* pNVSE = "nvse_1_4.dll";
	const uint32_t uiInfoSize = GetFileVersionInfoSize(pNVSE, nullptr);
	if (uiInfoSize == 0) [[unlikely]]
		return false;

	bool bValid = false;
	void* pBuffer = BSMemory::malloc(uiInfoSize);
	if (GetFileVersionInfo(pNVSE, 0, uiInfoSize, pBuffer)) [[likely]] {
		VS_FIXEDFILEINFO* pFileInfo = nullptr;
		uint32_t uiLength = 0;
		if (VerQueryValue(pBuffer, "\\", (LPVOID*)&pFileInfo, &uiLength) && pFileInfo->dwSignature == 0xFEEF04BD) [[likely]] {
			constexpr DWORD dwRequired = PACKED_NVSE_VERSION;

			const uint32_t uiMajor = pFileInfo->dwFileVersionMS & 0xFFFF;
			const uint32_t uiMinor = (pFileInfo->dwFileVersionLS >> 16) & 0xFFFF;
			const uint32_t uiBuild = pFileInfo->dwFileVersionLS & 0xFFFF;
			const DWORD dwCurrent = MAKE_NEW_VEGAS_VERSION(uiMajor, uiMinor, uiBuild);

			bValid =  dwRequired <= dwCurrent;
		}
	}
	BSMemory::free(pBuffer);
	return bValid;
}

EXTERN_DLL_EXPORT bool NVSEPlugin_Preload() {
	if (CheckNVSEVersion()) [[likely]]
		kMemoryManagerInitDetour.SafeWrite32(0xFDF4C4, AllocatorInit);
	return true;
}
STACK_FRAME_OPT_RESET
#endif

EXTERN_DLL_EXPORT bool NVSEPlugin_Query(const NVSEInterface* apNVSE, PluginInfo* apInfo) {
	apInfo->infoVersion = PluginInfo::kInfoVersion;
	apInfo->name = JohnnyPluginData::JG_PLUGIN_NAME;
	apInfo->version = JohnnyPluginData::JG_VERSION;

#ifdef GAME
	if (apNVSE->isEditor)
		return false;

	if (apNVSE->isNogore) {
		MessageBoxA(nullptr, "German NoGore release of the game is not supported", JohnnyPluginData::JG_FULL_NAME, MB_OK | MB_ICONERROR);
		return false;
	}

	if (apNVSE->runtimeVersion < RUNTIME_VERSION_1_4_0_525) {
		_MESSAGE("Incorrect New Vegas version (got %08X need at least %08X)", apNVSE->runtimeVersion, RUNTIME_VERSION_1_4_0_525);
		return false;
	}
#else
	if (!apNVSE->isEditor)
		return false;

	if (apNVSE->editorVersion < CS_VERSION_1_4_0_518) {
		_MESSAGE("Incorrect GECK version (got %08X need at least %08X)", apNVSE->editorVersion, CS_VERSION_1_4_0_518);
		return false;
	}
#endif

	if (apNVSE->nvseVersion < PACKED_NVSE_VERSION) {
		char cBuffer[128];
		uint32_t uiMajor = 0;
		uint32_t uiMinor = 0;
		uint32_t uiBuild = 0;
		UNPACK_NEW_VEGAS_VERSION(apNVSE->nvseVersion, uiMajor, uiMinor, uiBuild);
		sprintf_s(cBuffer, "Your xNVSE version is too old!\nInstalled: %i.%i.%i\nRequired: %i.%i.%i",
			uiMajor, uiMinor, uiBuild, 
			NVSE_VERSION_INTEGER, NVSE_VERSION_INTEGER_MINOR, NVSE_VERSION_INTEGER_BETA);
		MessageBoxA(nullptr, cBuffer, JohnnyPluginData::JG_FULL_NAME, MB_OK | MB_ICONERROR);
		return false;
	}

	_MESSAGE("%s %u Loaded successfully.", JohnnyPluginData::JG_FULL_NAME, apInfo->version);

	return true;
}

EXTERN_DLL_EXPORT bool NVSEPlugin_Load(const NVSEInterface* apNVSE) {
	OnNVSELoadInit(apNVSE);
#ifdef GAME
	OnMainInit();
#else
	kMemoryManagerInitDetour.SafeWrite32(0xD23758, AllocatorInit);
	kGECKWinMainDetour.ReplaceCall(0x445AE1, OnGECKMain);
#endif
	return true;
}

STACK_FRAME_OPT_ENABLE
BOOL WINAPI DllMain(
	HANDLE  hDllHandle,
	DWORD   dwReason,
	LPVOID  lpreserved
) {
	if (dwReason == DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls((HMODULE)hDllHandle);
	return TRUE;
}
STACK_FRAME_OPT_RESET