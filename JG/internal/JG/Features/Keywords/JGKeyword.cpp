#include "JGKeyword.hpp"
#include "JGKeywordForm.hpp"
#include "JIP/JIPUtils.hpp"

#include <Utilities.h>

#include <Shared/BSMemory/BSScrapContainers.hpp>

#define LOWERCASE_NAMES 1

namespace {
	char __fastcall tolower_ascii(char aChar) {
		if (aChar >= 'A' && aChar <= 'Z')
			return aChar + ' ';
		return aChar;
	}

	const char* __fastcall ToLowerInPlace(char* apBuffer) {
		char* pIter = apBuffer;
		while (pIter && *pIter != '\0') {
			*pIter = tolower_ascii(*pIter);
			++pIter;
		}
		return apBuffer;
	}

	const char* __fastcall ToLowerCopy(char* apTarget, const char* apBuffer) {
		const char* pIter = apBuffer;
		while (pIter && *pIter != '\0') {
			*apTarget++ = tolower_ascii(*pIter);
			++pIter;
		}
		*apTarget = '\0';
		return apTarget;
	}

	SPEC_NOINLINE void __fastcall RegisterKeyword(JGKeyword* apKeyword) {
		AcquireSRWLockExclusive(&JGKeyword::kAllKWLock);
		JGKeyword::kAllKeywords.insert(apKeyword);
		ReleaseSRWLockExclusive(&JGKeyword::kAllKWLock);
	}

	SPEC_NOINLINE void __fastcall UnregisterKeyword(JGKeyword* apKeyword) {
		AcquireSRWLockExclusive(&JGKeyword::kAllKWLock);
		JGKeyword::kAllKeywords.erase(apKeyword);
		ReleaseSRWLockExclusive(&JGKeyword::kAllKWLock);
	}
}

JGKeyword::JGKeyword(char* apKeyword) : strKeyword(CreateString(apKeyword)) {
	RegisterKeyword(this);
}

JGKeyword::JGKeyword(const char* apKeyword) : strKeyword(CreateString(apKeyword)) {
	RegisterKeyword(this);
}

JGKeyword::JGKeyword(const NiFixedString& arKeyword) : strKeyword(arKeyword) {
	RegisterKeyword(this);
}

JGKeyword::~JGKeyword() {
	UnregisterKeyword(this);
}

const char* JGKeyword::GetString() const {
	return strKeyword;
}

const char* JGKeyword::GetName() const {
	return pKeywordForm ? pKeywordForm->GetFullName() : strKeyword.c_str();
}

JGKeywordForm* JGKeyword::GetKeywordForm() const {
	return pKeywordForm;
}

uint32_t JGKeyword::GetHash() const {
	return JIPUtils::GetHashCI(strKeyword.c_str());
}

uint32_t JGKeyword::GetFormCount() const {
	return spForms ? spForms->GetCount() : 0;
}

#ifdef EDITOR
uint32_t JGKeyword::GetUnloadedFormCount() const {
	return spUnloadedForms ? spUnloadedForms->GetCount() : 0;
}
#endif

void __fastcall JGKeyword::AddForm(TESForm* apForm) {
	assert(apForm);

	if (!apForm)
		return;

	if (!spForms)
		spForms = new JGSmallSharedArray<const TESForm*>;

	spForms->Add(apForm);

#ifdef EDITOR
	if (pKeywordForm) {
		pKeywordForm->AddUser(apForm);
		apForm->AddUser(pKeywordForm);
	}
	kFormToFileMap[apForm] = JGKeyword::strActiveFile;
#endif
}

void __fastcall JGKeyword::RemoveForm(TESForm* apForm) {
	assert(apForm);

	if (!apForm)
		return;

	if (spForms)
		spForms->Remove(apForm);

#ifdef EDITOR
	if (pKeywordForm) {
		pKeywordForm->RemoveUser(apForm);
		apForm->RemoveUser(pKeywordForm);
	}

	kFormToFileMap.erase(apForm);
#endif
}

#ifdef EDITOR
void __fastcall JGKeyword::AddUnloadedForm(const NiFixedString& arEDID) {
	assert(arEDID);

	if (!arEDID)
		return;

	if (!spUnloadedForms)
		spUnloadedForms = new JGSmallSharedArray<NiFixedString>;
	spUnloadedForms->Add(arEDID);
}
#endif

bool __fastcall JGKeyword::HasForm(const TESForm* apForm) const {
	if (spForms)
		return spForms->Find(apForm);
	return false;
}

SPEC_NOINLINE JGKeyword* __fastcall JGKeyword::Get(char* apKeyword) {
	NiFixedString strKeyword(CreateString(apKeyword));
	return Get(strKeyword);
}

SPEC_NOINLINE JGKeyword* __fastcall JGKeyword::Get(const char* apKeyword) {
	NiFixedString strKeyword(CreateString(apKeyword));
	return Get(strKeyword);
}

SPEC_NOINLINE JGKeyword* __fastcall JGKeyword::Get(const NiFixedString& arKeyword) {
	SRWSharedLock kLock(kAllKWLock);
	auto it = std::find_if(kAllKeywords.begin(), kAllKeywords.end(), [&](const JGKeyword* apEntry) {
		return apEntry->strKeyword == arKeyword;
	});
	if (it != kAllKeywords.end())
		return const_cast<JGKeyword*>(*it);
	return nullptr;
}

SPEC_NOINLINE JGKeyword* __fastcall JGKeyword::GetOrCreate(char* apKeyword) {
	NiFixedString strKeyword(CreateString(apKeyword));
	return GetOrCreate(strKeyword);
}

SPEC_NOINLINE JGKeyword* __fastcall JGKeyword::GetOrCreate(const char* apKeyword) {
	NiFixedString strKeyword(CreateString(apKeyword));
	return GetOrCreate(strKeyword);
}

SPEC_NOINLINE JGKeyword* __fastcall JGKeyword::GetOrCreate(const NiFixedString& arKeyword) {
	JGKeyword* pKeyword = Get(arKeyword);
	if (pKeyword)
		return pKeyword;
	else
		return new JGKeyword(arKeyword);
}

SPEC_NOINLINE void __fastcall JGKeyword::Destroy(JGKeyword* apKeyword) {
	delete apKeyword;
}

SPEC_NOINLINE NiFixedString __fastcall JGKeyword::CreateString(char* apKeyword) {
#if LOWERCASE_NAMES
	return ToLowerInPlace(apKeyword);
#else
	return apKeyword;
#endif
}

SPEC_NOINLINE NiFixedString __fastcall JGKeyword::CreateString(const char* apKeyword) {
#if LOWERCASE_NAMES
	char cString[MAX_PATH];
	ToLowerCopy(cString, apKeyword);
	return cString;
#else
	return apKeyword;
#endif
}