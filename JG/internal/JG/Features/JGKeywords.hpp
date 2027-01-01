#pragma once

#include "Keywords/JGKeywordForm.hpp"

class JGKeywordsData;

class JGKeywords {
public:
	static void Install();

	static JGKeywordsData* __fastcall AddKeyword(TESForm* apForm, JGKeyword* apKeyword);
	static JGKeywordsData* __fastcall AddKeyword(TESForm* apForm, const NiFixedString& arKeyword);

	static bool __fastcall RemoveKeyword(TESForm* apForm, JGKeyword* apKeyword);
	static bool __fastcall RemoveKeyword(TESForm* apForm, const NiFixedString& arKeyword);

	static bool __fastcall HasKeyword(const TESForm* apForm, const JGKeyword* apKeyword);
	static bool __fastcall HasKeyword(const TESForm* apForm, const NiFixedString& arKeyword);
	static bool __fastcall HasKeyword(const TESForm* apForm, const char* apKeyword);

	static TESForm* __fastcall GetBaseForm(const TESForm* apForm, bool abAllowRefs = false);

private:
	static JGKeywordsData* __fastcall CreateUniqueData(TESForm* apForm, NiPointer<JGKeywordsData>& arOldData);
};