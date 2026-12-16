#include "CellDataLoadWarning.hpp"
#include "Bethesda/TESObjectCELL.hpp"
#include "Bethesda/TESMain.hpp"

#include "Shared/SafeWrite/SafeWrite.hpp"

namespace CellDataLoadWarning {

	static bool __fastcall PrintCellErrorMsg(const TESObjectCELL* apCell, const TESFile* apFile) {
		const char* pType = apCell->GetInterior() ? "interior" : "exterior";
		char cMessage[1024];
		our_snprintf(cMessage, sizeof(cMessage), 
					 "Failed to load %s cell %08X (\"%s\") from plugin \"%s\"\n\n"
					 "The plugin was probably saved incorrectly\n\n"
					 "Try resaving it in xEdit or GECK with latest Extender\n\n", 
					 pType, apCell->GetFormID(), apCell->GetFormEditorID(), apFile->GetName());

		ShowCursor(TRUE);
		MessageBox(nullptr, cMessage, "Cell Loading Error!", MB_OK | MB_ICONERROR | MB_SYSTEMMODAL | MB_SETFOREGROUND);
		ShowCursor(FALSE);

		return true;
	}

	template<uint32_t uiAddress>
	class Hook {
		static inline HookUtils::CallDetour kDetour;

		bool LoadTempDataFromFile(TESFile* apFile) {
			const bool bResult = ThisCall<bool>(kDetour, this, apFile);
			if (!bResult)
				return PrintCellErrorMsg(reinterpret_cast<TESObjectCELL*>(this), apFile);
			return bResult;
		}

	public:
		Hook() {
			kDetour.ReplaceCall(uiAddress, &Hook::LoadTempDataFromFile);
		}
	};

	void Install() {
		Hook<0x550438>(); // TESObjectCELL::LoadAllTempData
		Hook<0x585D26>(); // TESWorldSpace::LoadCell

		// Allow cell initialization even after a failed cell load in TESObjectCELL::LoadAllTempData
		// Fixes crashing caused by (get ready...) uninitalized data (wow).
		// How will the failed load impact the game? Who knows, but TESWorldSpace::LoadCell also does not care.
		// In fact, CE's TESObjectCELL::LoadAllTempData also stops caring. Soo...
		HookUtils::SafeWrite8(0x550386 + 2, 0xF1);

		// While I'm here, remove the arbitrary interior-cell restriction
		HookUtils::SafeWrite8(0x5503A6 + 2, 0xC4);
		HookUtils::SafeWrite8(0x5503B9 + 2, 0xB1);
	}

}