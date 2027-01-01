#include "JGKeywordForm.hpp"
#include "JG/Features/JGKeywords.hpp"

#include <Shared/SafeWrite/SafeWrite.hpp>
#include <Shared/Utils/DebugLog.hpp>
#include <Shared/BSMemory/BSScrapContainers.hpp>

JGKeyword* JGKeywordForm::GetKeyword() const {
	return reinterpret_cast<JGKeyword* const&>(ucFlags);
}

void JGKeywordForm::SetKeyword(JGKeyword* apKeyword) {
	reinterpret_cast<JGKeyword*&>(ucFlags) = apKeyword;
	if (!GetTemporary()) {
		apKeyword->pKeywordForm = this;
#ifdef EDITOR
		AddUsers();
#endif
	}
}

void JGKeywordForm::Initialize() {
	uiFormFlags.Set<FormFlags::IS_KEYWORD>();

	const uint32_t uiNameLength = GetFullNameLength();
	if (!uiNameLength) {
		_MESSAGE("Keyword Form %08X, EDID: \"%s\" has no name!", GetFormID(), GetFormEditorID());
		SetKeyword(nullptr);
		return;
	}

	JGKeyword* pKeyword = JGKeyword::GetOrCreate(GetFullName());
	SetKeyword(pKeyword);
	_MESSAGE("Keyword Form %08X, EDID: \"%s\", Name: \"%s\"", GetFormID(), GetFormEditorID(), GetFullName());

	SetInitialized(true);
}

#ifdef EDITOR
void JGKeywordForm::AddUsers() {
	JGKeyword* pKeyword = JGKeyword::Get(GetFullName());
	if (pKeyword && pKeyword->pKeywordForm) {
		if (pKeyword->spForms) {
			for (auto it : pKeyword->kFormToFileMap) {
				TESForm* pForm = const_cast<TESForm*>(it.first);
				AddUser(pForm);
				pForm->AddUser(pKeyword->pKeywordForm);
			}
		}
	}
}

void JGKeywordForm::RemoveUsers() {
	JGKeyword* pKeyword = JGKeyword::Get(GetFullName());
	if (pKeyword && pKeyword->pKeywordForm && pKeyword->pKeywordForm->GetFormID() == GetFormID()) {
		if (pKeyword->spForms) {
			BSScrap::vector<const TESForm*> kForms;
			kForms.reserve(pKeyword->kFormToFileMap.size());
			for (auto it : pKeyword->kFormToFileMap) {
				if (it.second == JGKeyword::strActiveFile) {
					kForms.push_back(it.first);
				}
			}

			for (const TESForm* pForm : kForms) {
				JGKeywords::RemoveKeyword(const_cast<TESForm*>(pForm), pKeyword);
			}
		}
		
		if (!pKeyword->GetFormCount() && !pKeyword->GetUnloadedFormCount())
			JGKeyword::Destroy(pKeyword);
	}
}
#endif

bool JGKeywordForm::GetIsKeyword(const TESForm* apForm) {
	return apForm->uiFormFlags.Get<TESForm::FormFlags::IS_KEYWORD>() && apForm->GetFormType() == FORM_TYPE::TESRecipeCategory;
}

bool JGKeywordForm::SetIsKeyword(TESRecipeCategory* apForm, bool abVal, bool abRemoveUsers) {
	if (abVal) {
		if (!apForm->uiFormFlags.GetAndSet<TESForm::FormFlags::IS_KEYWORD>()) {
			apForm->ucFlags.Clear();
			static_cast<JGKeywordForm*>(apForm)->Initialize();
			return false;
		}
	}
#ifdef EDITOR
	else if (apForm->uiFormFlags.GetAndClear<TESForm::FormFlags::IS_KEYWORD>()) {
		if (abRemoveUsers)
			static_cast<JGKeywordForm*>(apForm)->RemoveUsers();
		apForm->ucFlags.Clear();
		return true;
	}
#endif
	return false;
}

JGKeywordForm* __fastcall JGKeywordForm::GetAsKeyword(const TESForm* apForm) {
	if (apForm && GetIsKeyword(apForm)) {
		return static_cast<JGKeywordForm*>(const_cast<TESForm*>(apForm));
	}
	return nullptr;
}

JGKeyword* __fastcall JGKeywordForm::GetKeyword(const TESForm* apForm) {
	JGKeywordForm* pForm = GetAsKeyword(apForm);
	return pForm ? pForm->GetKeyword() : nullptr;
}

#pragma region Hooks

static HookUtils::CallDetour kCopyFormDetour;
static HookUtils::CallDetour kCompareFormDetour;
static HookUtils::CallDetour kSaveFormDetour;

void JGKeywordForm::_InitItem() {
	if (uiFormFlags.IsClear<FormFlags::IS_KEYWORD>())
		return;

	Initialize();
}

void JGKeywordForm::_CopyForm(TESForm* apOther) {
	ThisCall(kCopyFormDetour, this, apOther);
	SetKeyword(static_cast<JGKeywordForm*>(apOther)->GetKeyword());
}

bool JGKeywordForm::_CompareForm(TESForm* apOther) {
	bool bDiffers = ThisCall<bool>(kCompareFormDetour, this, apOther);
	if (!bDiffers) {
		uint32_t uiOurFlags = uiFormFlags.Get(TESForm::FormFlags::IS_KEYWORD);
		uint32_t uiOtherFlags = apOther->uiFormFlags.Get(TESForm::FormFlags::IS_KEYWORD);
		bDiffers |= bool(uiOurFlags ^ uiOtherFlags);
	}
	return bDiffers;
}

void JGKeywordForm::_SaveData(void* apData, uint32_t auiSize) {
	uint8_t ucEmpty = 0;
	if (JGKeywordForm::GetAsKeyword(this))
		apData = &ucEmpty;

	ThisCall(kSaveFormDetour, this, apData, auiSize);
}

#ifdef EDITOR
static HookUtils::VirtFuncDetour kCloseDialogFullNameDetour;
void JGKeywordForm::_CloseDialog_FullName(HWND ahWindow) {
	ThisCall(kCloseDialogFullNameDetour, this, ahWindow);

	if (uiFormFlags.Get<FormFlags::IS_KEYWORD>()) {
		JGKeywordForm* pThis = static_cast<JGKeywordForm*>(reinterpret_cast<TESFullName*>(this));
		JGKeyword* pKeyword = pThis->GetKeyword();
		if (pKeyword) {
			pKeyword->strKeyword = pThis->GetFullName();
		}
		else if (pThis->GetFullNameLength()) {
			pKeyword = JGKeyword::GetOrCreate(pThis->GetFullName());
			pThis->SetKeyword(pKeyword);
		}
		else {
			assert(false);
		}
	}
}
#endif

void JGKeywordForm::InitHooks() {
#ifdef GAME
	HookUtils::ReplaceVirtualFunc(0x1036A64, &JGKeywordForm::_InitItem);
	
	HookUtils::SafeWrite8(0x5A7B2E + 1, 4); // Copy flags as DWORD
	
	HookUtils::SafeWrite8(0x5A7B90 + 1, 4); // Compare flags as DWORD
	kCompareFormDetour.ReplaceCall(0x5A7BB9, &JGKeywordForm::_CompareForm);

	kSaveFormDetour.ReplaceCall(0x5A7ACD, &JGKeywordForm::_SaveData);
#else

	HookUtils::ReplaceVirtualFunc(0xD5E624, &JGKeywordForm::_InitItem);

	// Init TESRecipeCategory flags field to 0 (as DWORD)
	HookUtils::SafeWriteBuf(0x5C1782, "\x89\x4E\x38\x90");

	// Copy flags as DWORD
	HookUtils::SafeWrite8(0x5BF1F3, 0x8B);
	HookUtils::SafeWrite8(0x5BF1F9, 0x89);
	kCopyFormDetour.ReplaceCall(0x5BF1FC, &JGKeywordForm::_CopyForm);

	// Compare flags as DWORD
	HookUtils::SafeWrite8(0x5BF232, 0x8B);
	HookUtils::SafeWrite8(0x5BF235, 0x3B);
	kCompareFormDetour.ReplaceCall(0x5BF23D, &JGKeywordForm::_CompareForm);

	kSaveFormDetour.ReplaceCall(0x5BF1B8, &JGKeywordForm::_SaveData);

	kCloseDialogFullNameDetour.ReplaceVirtualFunc(0xD5E5B0, &JGKeywordForm::_CloseDialog_FullName);
#endif
}

#pragma endregion