#include "MapMarkerCleanup.hpp"
#include <GameUI.h>

#include <shared/SafeWrite/SafeWrite.hpp>

namespace MapMarkerCleanup {

	// Game leaves a dangling pointer to the map marker tile, so yea, that obv causes issues
	// Esp with JIP's GetMenuTargetRef

	STACK_FRAME_OPT_ENABLE

	static HookUtils::CallDetour kDeleteChildrenDetour;
	struct Hook {
		void DeleteChildren() {
			MapMenu::GetSingleton()->mapMarker = nullptr;
			ThisCall(kDeleteChildrenDetour, this);
		}
	};

	void Install() {
		kDeleteChildrenDetour.ReplaceCall(0x7A1511, &Hook::DeleteChildren);
	}

	STACK_FRAME_OPT_RESET

}
