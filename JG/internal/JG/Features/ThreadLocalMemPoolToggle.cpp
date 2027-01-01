#include "ThreadLocalMemPoolToggle.hpp"

#include <shared/SafeWrite/SafeWrite.hpp>

namespace ThreadLocalMemPoolToggle {

	static thread_local bool bAllowMemPools = true;

	static SPEC_NAKED void CanUsePools_asm() {
#ifdef GAME
		static constexpr uint32_t uiReturnAddr = 0xAA3ED9;
		static constexpr uint32_t uiSkipAddr = 0xAA3F39;
#else
		static constexpr uint32_t uiReturnAddr = 0x854139;
		static constexpr uint32_t uiSkipAddr = 0x854199;
#endif
		__asm {
			movzx   ecx, byte ptr[eax + 0x129]
			test    ecx, ecx
			jz		SKIP_POOLS

			call	JGGetAllowMemPools
			test	al, al
			jz		SKIP_POOLS

			jmp		uiReturnAddr

			SKIP_POOLS:
			jmp		uiSkipAddr
		}
	}

	void InitPreLoadHooks() {
#ifdef GAME
		HookUtils::WriteRelJump(0xAA3ECE, CanUsePools_asm);
#else
		HookUtils::WriteRelJump(0x85412E, CanUsePools_asm);
#endif
	}

}

STACK_FRAME_OPT_ENABLE

EXTERN_DLL_EXPORT bool __stdcall JGGetAllowMemPools() {
	return ThreadLocalMemPoolToggle::bAllowMemPools;
}

EXTERN_DLL_EXPORT bool __stdcall JGSetAllowMemPools(bool abVal) {
	const bool bOrg = ThreadLocalMemPoolToggle::bAllowMemPools;
	ThreadLocalMemPoolToggle::bAllowMemPools = abVal;
	return bOrg;
}

STACK_FRAME_OPT_RESET