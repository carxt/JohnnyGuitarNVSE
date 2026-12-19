#include "ExtraMarkerIcons.hpp"
#include "Bethesda/TESObjectREFR.hpp"
#include <GameUI.h>

#include "JG/JohnnyExtraData.hpp"

#include "Shared/SafeWrite/SafeWrite.hpp"

namespace ExtraMarkerIcons {

	void __fastcall SetMapMarkerIcon(TESObjectREFR* apRef, const char* apIconPath) {
		JGExtraMapMarkerIcon* pExtra = JGExtraMapMarkerIcon::GetOrCreate(apRef);
		if (pExtra) [[likely]] {
			char cPath[MAX_PATH];
			strcpy_s(cPath, apIconPath);
			_strlwr_s(cPath);
			pExtra->SetIconPath(cPath);
		}
	}

	const char* __fastcall GetMapMarkerIcon(const TESObjectREFR* apRef, uint16_t ausMarkerType) {
		const JGExtraMapMarkerIcon* pExtra = JGExtraMapMarkerIcon::Get(apRef);
		if (pExtra)
			return pExtra->GetIconPath();
		
		return MapMenu::GetMapMarkerIcon(ausMarkerType);
	}

	static SPEC_NAKED void GetMapMarkerHook() {
		static constexpr uint32_t uiReturnAddr = 0x79D337;
		__asm {
			mov		edx, eax
			mov		ecx, [ebp - 0x24]
			call	GetMapMarkerIcon
			jmp		uiReturnAddr
		}
	}

	void Install() {
		HookUtils::WriteRelJump(0x79D330, GetMapMarkerHook);
	}
}