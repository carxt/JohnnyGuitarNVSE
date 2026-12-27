#include "JohnnyGuitarNVSE.h"
#include "nvse_version.h"
#include "PluginAPI.h"

#include "JG/JohnnyLoaders.hpp"
#include "JG/JohnnyPluginData.hpp"

#include "Shared/Utils/DebugLog.hpp"
#include "Shared/BSMemory/BSAllocators.hpp"
#include "Shared/SafeWrite/SafeWrite.hpp"

BS_ALLOCATORS

IDebugLog		gLog(JohnnyPluginData::JG_LOG_PATH);
HMODULE			hSelfInstance = nullptr;

STACK_FRAME_OPT_ENABLE

namespace {
	void __fastcall FillPluginInfo(PluginInfo* apInfo) {
		apInfo->infoVersion = PluginInfo::kInfoVersion;
		apInfo->name		= JohnnyPluginData::JG_PLUGIN_NAME;
		apInfo->version		= JohnnyPluginData::JG_VERSION;
	}

#ifdef GAME
	#pragma comment(lib, "Version.lib")
	bool __fastcall CheckNVSEVersion() {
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

				bValid = dwRequired <= dwCurrent;
			}
		}
		BSMemory::free(pBuffer);
		return bValid;
	}
#endif

	bool __fastcall CheckNVSEVersion(const NVSEInterface* apNVSE) {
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
		return true;
	}

	bool __fastcall CheckProgramVersion(const NVSEInterface* apNVSE) {
#ifdef GAME
		if (apNVSE->isEditor)
			return false;

		if (apNVSE->isNogore) [[unlikely]] {
			MessageBoxA(nullptr, "German NoGore release of the game is not supported", JohnnyPluginData::JG_FULL_NAME, MB_OK | MB_ICONERROR);
			return false;
		}

		if (apNVSE->runtimeVersion < RUNTIME_VERSION_1_4_0_525) [[unlikely]] {
			_MESSAGE("Incorrect New Vegas version (got %08X need at least %08X)", apNVSE->runtimeVersion, RUNTIME_VERSION_1_4_0_525);
			return false;
		}
#else
		if (!apNVSE->isEditor)
			return false;

		if (apNVSE->editorVersion < CS_VERSION_1_4_0_518) [[unlikely]] {
			_MESSAGE("Incorrect GECK version (got %08X need at least %08X)", apNVSE->editorVersion, CS_VERSION_1_4_0_518);
			return false;
		}
#endif
		return true;
	}
}

#pragma region NVSEPlugin

#ifdef GAME
EXTERN_DLL_EXPORT bool __cdecl NVSEPlugin_Preload() {
	// Since Preload does not give us the NVSE version (I wonder why, Wall...)
	// We need to check if ourselves, yippie
	if (CheckNVSEVersion()) [[likely]] {
		JohnnyLoaders::OnNVSEPreload();
	}
	return true;
}
#endif

EXTERN_DLL_EXPORT bool __cdecl NVSEPlugin_Query(const NVSEInterface* apNVSE, PluginInfo* apInfo) {
	FillPluginInfo(apInfo);

	if (!CheckProgramVersion(apNVSE))
		return false;

	if (!CheckNVSEVersion(apNVSE))
		return false;

	_MESSAGE("%s %u Loaded successfully.", JohnnyPluginData::JG_FULL_NAME, apInfo->version);

	JohnnyLoaders::OnNVSEQuery(apNVSE);

	return true;
}

EXTERN_DLL_EXPORT bool __cdecl NVSEPlugin_Load(const NVSEInterface* apNVSE) {
	JohnnyLoaders::OnNVSELoad(apNVSE);
#ifdef GAME
	JohnnyLoaders::OnWinMain();
#endif
	return true;
}

#pragma endregion

BOOL WINAPI DllMain(HANDLE hDllHandle, DWORD dwReason, LPVOID lpreserved) {
	if (dwReason == DLL_PROCESS_ATTACH) {
		hSelfInstance = static_cast<HMODULE>(hDllHandle);
		DisableThreadLibraryCalls(hSelfInstance);
	}
	return TRUE;
}

STACK_FRAME_OPT_RESET