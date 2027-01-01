#include "JGKeywords.hpp"
#include "Keywords/JGKeywordsLoader.hpp"
#include "Keywords/JGKeywordsEngine.hpp"
#include "JG/ExtraData/JGKeywordsData.hpp"

#include "Bethesda/TESObjectREFR.hpp"

void JGKeywords::Install() {
	JGKeywordForm::InitHooks();

	JGKeywordsLoader::InitHooks();

	JGKeywordsEngine::InitHooks();
}

SPEC_NOINLINE JGKeywordsData* __fastcall JGKeywords::CreateUniqueData(TESForm* apForm, NiPointer<JGKeywordsData>& arOldData) {
	if (JGKeywordsData::Remove(apForm, arOldData)) {
		JGKeywordsData* pNewData = arOldData->CreateCopy();
		if (JGKeywordsData::Add(apForm, pNewData))
			return pNewData;
	}
	return nullptr;
}

static bool __fastcall HasKeywordT(const TESForm* apForm, auto aKeyword) {
	NiPointer spData = JGKeywordsData::Get(apForm);
	return spData && spData->HasKeyword(aKeyword);
}

SPEC_NOINLINE JGKeywordsData* __fastcall JGKeywords::AddKeyword(TESForm* apForm, JGKeyword* apKeyword) {
	if (!apForm || !apKeyword)
		return nullptr;

	NiPointer spData = JGKeywordsData::GetOrCreate(apForm);
	if (spData && spData->IsShared() && !spData->HasKeyword(apKeyword))
		spData = CreateUniqueData(apForm, spData);

	if (spData && spData->AddKeyword(apKeyword)) {
		apKeyword->AddForm(apForm);
		return spData;
	}

	return nullptr;
}

JGKeywordsData* __fastcall JGKeywords::AddKeyword(TESForm* apForm, const NiFixedString& arKeyword) {
	return AddKeyword(apForm, JGKeyword::Get(arKeyword));
}

SPEC_NOINLINE bool __fastcall JGKeywords::RemoveKeyword(TESForm* apForm, JGKeyword* apKeyword) {
	if (!apForm || !apKeyword)
		return false;

	NiPointer spData = JGKeywordsData::Get(apForm);
	if (spData) {
		if (spData->IsShared() && spData->HasKeyword(apKeyword)) {
			if (spData->GetKeywordCount() > 1) {
				spData = CreateUniqueData(apForm, spData);
			}
			else if (JGKeywordsData::Remove(apForm, spData)) {
				apKeyword->RemoveForm(apForm);
				return true;
			}
		}
		
		if (spData && spData->RemoveKeyword(apKeyword)) {
			apKeyword->RemoveForm(apForm);
			NiPointer spArray = spData->GetKeywords();
			if (spArray && !spArray->GetCount())
				std::ignore = JGKeywordsData::Remove(apForm, spData);
			return true;
		}
	}
	return false;
}

bool __fastcall JGKeywords::RemoveKeyword(TESForm* apForm, const NiFixedString& arKeyword) {
	return RemoveKeyword(apForm, JGKeyword::Get(arKeyword));
}

bool __fastcall JGKeywords::HasKeyword(const TESForm* apForm, const JGKeyword* apKeyword) {
	return HasKeywordT(apForm, apKeyword);
}

bool __fastcall JGKeywords::HasKeyword(const TESForm* apForm, const NiFixedString& arKeyword) {
	return HasKeywordT(apForm, arKeyword);
}

bool __fastcall JGKeywords::HasKeyword(const TESForm* apForm, const char* apKeyword) {
	return HasKeywordT(apForm, apKeyword);
}

TESForm* __fastcall JGKeywords::GetBaseForm(const TESForm* apForm, bool abAllowRefs) {
	if (!abAllowRefs && apForm->IsReference()) {
		const TESObjectREFR* pRef = static_cast<const TESObjectREFR*>(apForm);
		TESBoundObject* pBase = pRef->GetObjectReference();
		if (pBase && IS_FORM_TYPE(pBase, BGSPlaceableWater))
			return pBase->GetWaterType();
		return pRef->GetOriginalObjectReference();
	}
	return const_cast<TESForm*>(apForm);
}

EXTERN_DLL_EXPORT bool __stdcall JGAddKeyword(TESForm* apForm, const char* apKeyword) {
	return JGKeywords::AddKeyword(apForm, JGKeyword::CreateString(apKeyword)) != nullptr;
}

EXTERN_DLL_EXPORT bool __stdcall JGRemoveKeyword(TESForm* apForm, const char* apKeyword) {
	return JGKeywords::RemoveKeyword(apForm, JGKeyword::CreateString(apKeyword));
}

EXTERN_DLL_EXPORT bool __stdcall JGHasKeyword(const TESForm* apForm, const char* apKeyword) {
	return JGKeywords::HasKeyword(apForm, apKeyword);
}