#pragma once

#include <string_view>

class NiFixedString;
class TESForm;

namespace EDIDRestoration {

	void InitPreLoadHooks();
	void InitHooks();
	void PrintErrors();

	namespace Map {

		extern PSRWLOCK __fastcall GetLock() noexcept;
		extern void __fastcall Set(const NiFixedString& arEDID, TESForm* apForm) noexcept;
		extern bool __fastcall Remove(const NiFixedString& arEDID) noexcept;
		extern TESForm* __fastcall Get(const std::string_view& arEDID) noexcept;

	}

}