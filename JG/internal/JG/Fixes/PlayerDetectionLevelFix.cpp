#include "PlayerDetectionLevelFix.hpp"
#include "shared/SafeWrite/SafeWrite.hpp"

namespace PlayerDetectionLevelFix {

	// Beth refactored detection in FO3 (it's from Oblivion), and during removing stuff, they removed a bit too much
	// Meaning... player is always considered as "lost" by other actors
	// Thus calling "IsActorDetected" or "GetDetectionLevel" cmds on player will result in failure
	// (Does anything even use that?)

	static SPEC_NAKED void DetectionFix_Asm() {
		static constexpr uint32_t uiReturnAddr = 0x8E45CD;
		__asm {
			mov     dword ptr[ebp - 0x40], 0	// DETECTION_LEVEL::LOST

			// iDetectionLevel <= 0 (but not DETECTION_LEVEL! duh. It's the score from the formula)
			cmp		dword ptr[ebp - 0xC], 0
			jle		SKIP

			mov     dword ptr[ebp - 0x40], 3	// DETECTION_LEVEL::SEEN

			SKIP:
			jmp		uiReturnAddr
		}
	}

	void Install() {
		HookUtils::WriteRelJump(0x8E45C6, DetectionFix_Asm);
	}

}