#include "ZeroAllocFixes.hpp"

#include "shared/SafeWrite/SafeWrite.hpp"

namespace ZeroAllocFixes {

	// What it says on the tin
	// Some funcs allocate 0-sized arrays due to lack of checks
	// MemoryManager has min size of 8 bytes, so those requests turn into wasted allocs

	SPEC_NAKED void TESTextureList__LoadFromBuffer_Asm() {
		static constexpr uint32_t uiReturnAddr = 0x4896BF;
		static constexpr uint32_t uiExitAddr = 0x489858;
		__asm {
			mov     al, [ebp + 0xC]
			mov		[edx], al
			test	al, al
			jz		EXIT

			jmp		uiReturnAddr

			EXIT:
			jmp		uiExitAddr
		}
	}

	SPEC_NAKED void TESTextureList__Copy_Asm() {
		static constexpr uint32_t uiReturnAddr = 0x489A0E;
		static constexpr uint32_t uiExitAddr = 0x489A56;
		__asm {
			mov     dl, [ecx]
			mov		[eax], dl
			test	dl, dl
			jz		EXIT

			jmp		uiReturnAddr

			EXIT:
			jmp		uiExitAddr
		}
	}

	SPEC_NAKED void TESTextureListArray__Load_Asm() {
#ifdef GAME
		static constexpr uint32_t uiReturnAddr = 0x48A174;
		static constexpr uint32_t uiExitAddr = 0x48A293;
		__asm {
			mov     edx, [ebp - 0x40]
			mov     eax, [edx]
			test	eax, eax
			jz		EXIT

			jmp		uiReturnAddr

			EXIT:
			jmp		uiExitAddr
		}
#else
		static constexpr uint32_t uiReturnAddr = 0x504629;
		static constexpr uint32_t uiExitAddr = 0x5046E6;
		__asm {
			mov     eax, [edx]
			test	eax, eax
			jz		EXIT

			xor		ecx, ecx
			mov     esi, 4
			jmp		uiReturnAddr

			EXIT:
			jmp		uiExitAddr
		}
#endif
	}

	void Install() {
#ifdef GAME
		HookUtils::WriteRelJump(0x4896BA, TESTextureList__LoadFromBuffer_Asm);
		HookUtils::WriteRelJump(0x489A07, TESTextureList__Copy_Asm);
		HookUtils::WriteRelJump(0x48A16F, TESTextureListArray__Load_Asm);

		// BGSLoadGameBuffer::Load
		// mov     eax, ecx
		// test    eax, eax
		// jz +41
		HookUtils::SafeWriteBuf(0x8647A2, "\x89\xC8\x85\xC0\x74\x41");
#else
		HookUtils::WriteRelJump(0x504620, TESTextureListArray__Load_Asm);
#endif
	}

}