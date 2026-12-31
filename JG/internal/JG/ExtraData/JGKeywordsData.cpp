#include "JGKeywordsData.hpp"
#include "JG/Features/Keywords/JGKeywordForm.hpp"

#include "Gamebryo/NiFixedString.hpp"

#include "JIP/JIPUtils.hpp"

STACK_FRAME_OPT_ENABLE

JGKeywordsData::JGKeywordsData() : NVSE::FormExtraData() { 
    InterlockedIncrement(&uiGlobalCount); 
}

JGKeywordsData::~JGKeywordsData() { 
    InterlockedDecrement(&uiGlobalCount); 
}

bool JGKeywordsData::OnRemoval(TESForm* apForm, uint32_t aeRemovalReason) {
    switch (aeRemovalReason) {
        case RemovalReason::kFormDeletion:
        case RemovalReason::kTrashedReference:
        case RemovalReason::kManualRequest:
            if (apForm)
                InterlockedDecrement(&uiUsers);
            break;
        default:
            break;
    }
    return true;
}

bool __fastcall JGKeywordsData::OnAdd(TESForm* apForm) {
    if (apForm)
        InterlockedIncrement(&uiUsers);
    return true;
}

uint32_t __fastcall JGKeywordsData::GetKeywordCount() const {
    return spKeywords ? spKeywords->GetCount() : 0;
}

SPEC_NOINLINE bool __fastcall JGKeywordsData::HasKeyword(const JGKeyword* apKeyword) const {
    if (!apKeyword)
        return false;

    NiPointer spKW = GetKeywords();
    if (!spKW)
        return false;

    return spKW->Find(const_cast<JGKeyword*>(apKeyword));
}

SPEC_NOINLINE bool __fastcall JGKeywordsData::HasKeyword(const NiFixedString& arKeyword) const {
    if (!arKeyword)
        return false;

    NiPointer spKW = GetKeywords();
    if (!spKW)
        return false;

    return spKW->ForEach([&](const JGKeyword* apEntry) {
        return apEntry->strKeyword == arKeyword;
    });
}

SPEC_NOINLINE bool __fastcall JGKeywordsData::HasKeyword(const char* apKeyword) const {
    if (!apKeyword || !apKeyword[0])
        return false;

    NiPointer spKW = GetKeywords();
    if (!spKW)
        return false;

    const NiFixedString strKeyword(apKeyword);
    return spKW->ForEach([&](const JGKeyword* apEntry) {
        if (apEntry->strKeyword == strKeyword)
            return true;

        if (apEntry->strKeyword.GetLength() == strKeyword.GetLength())
            return _stricmp(apEntry->strKeyword, strKeyword) == 0;

        return false;
    });
}

SPEC_NOINLINE bool __fastcall JGKeywordsData::HasKeyword(uint32_t auiKeywordHash) const {
    if (!auiKeywordHash)
        return false;

    NiPointer spKW = GetKeywords();
    if (!spKW)
        return false;

    return spKW->ForEach([&](const JGKeyword* apEntry) {
        return apEntry->GetHash() == auiKeywordHash;
    });
}

bool JGKeywordsData::IsShared() const {
    return uiUsers > 1;
}

JGKeywordArray* JGKeywordsData::GetKeywords() const {
    return spKeywords;
}

JGKeywordArray* JGKeywordsData::CreateArray() {
    return new JGKeywordArray();
}

JGKeywordArray* JGKeywordsData::CreateUniqueArray() {
    return spKeywords ? spKeywords->CreateCopy() : CreateArray();
}

JGKeywordsData* JGKeywordsData::CreateCopy() {
    JGKeywordsData* pNew = JGKeywordsData::Create();
    pNew->spKeywords = spKeywords->CreateCopy();
    return pNew;
}

SPEC_NOINLINE bool __fastcall JGKeywordsData::AddKeyword(JGKeyword* apKeyword) {
    if (!apKeyword)
        return false;

    if (!spKeywords)
        spKeywords = CreateArray();
    else if (spKeywords->IsShared() && !spKeywords->Find(apKeyword))
        spKeywords = CreateUniqueArray();

    return spKeywords->Add(apKeyword) >= JGKeywordArray::Result::SUCCESS;
}

SPEC_NOINLINE bool __fastcall JGKeywordsData::RemoveKeyword(JGKeyword* apKeyword) {
    if (!apKeyword)
        return false;

    if (!spKeywords)
        return false;
    else if (spKeywords->IsShared() && spKeywords->Find(apKeyword))
        spKeywords = CreateUniqueArray();

    return spKeywords->Remove(apKeyword) >= JGKeywordArray::Result::SUCCESS;
}

STACK_FRAME_OPT_RESET