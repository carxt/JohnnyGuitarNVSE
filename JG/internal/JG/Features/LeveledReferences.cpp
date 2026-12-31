#include "LeveledReferences.hpp"

#include "Bethesda/TESObjectREFR.hpp"
#include "Bethesda/TESLevItem.hpp"
#ifdef GAME
#include "Bethesda/TESContainer.hpp"
#include "Bethesda/TESHealthForm.hpp"
#include "Bethesda/BGSLoadFormBuffer.hpp"
#include "Bethesda/BGSSaveFormBuffer.hpp"
#include "Bethesda/ExtraStartingPosition.hpp"
#include "Bethesda/BGSSaveLoadGame.hpp"

#include "JIP/JIPUtils.hpp"
#include "JG/JohnnySerialization.hpp"

#include <unordered_map>
#else
#include "Bethesda/DialogExtraSubWindow.hpp"
#include "Bethesda/TESComboBox.hpp"
#include "Bethesda/TESTextBox.hpp"

#include <winuser.h>
#endif

#include "JG/JohnnyExtraData.hpp"

#include <shared/Utils/StackObject.hpp>
#include <shared/SafeWrite/SafeWrite.hpp>

extern HMODULE hSelfInstance;

namespace LeveledReferences {
	
	// Backport from CE

#ifdef GAME
	using FormIDMap = std::unordered_map<FormID, FormID>;
	FormIDMap* pSwappedBaseforms = nullptr;

	static SPEC_NOINLINE void CreateFormIDMap() {
		if (!pSwappedBaseforms)
			pSwappedBaseforms = new FormIDMap();
	}
#endif

	constexpr uint16_t JG_XILB_TAB = 30;
	// Unique value I obtained by mashing the keyboard
	constexpr uint16_t JG_XILB_WINDOW = 6436;
	// Keeping the same chunk ID for the sake of sanity of others
	constexpr uint32_t JG_XILB_CHUNK = 'BILX';

	static HookUtils::CallDetour kCopyRefDetour;
	static HookUtils::CallDetour kCompareRefDetour;
	static HookUtils::CallDetour kSaveRefDetour;
	static HookUtils::CallDetour kInitExtraDataDetour;
#ifdef GAME
	static HookUtils::CallDetour kLoadGameDetour;
#else
	static HookUtils::CallDetour kTabToDialogIDDetour;
	static HookUtils::CallDetour kCreateTabWindowDetour;
#endif
	struct Hooks {
		void CopyReference(TESObjectREFR* apRef) {
			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			ThisCall(kCopyRefDetour, this, apRef);
			NiPointer spLevItemBase = JGLeveledItemBase::Get(apRef);
			if (spLevItemBase && spLevItemBase->GetItem())
				std::ignore = JGLeveledItemBase::Add(pThis, spLevItemBase);
			else
				std::ignore = JGLeveledItemBase::Remove(pThis);
		}

		bool CompareReference(TESObjectREFR* apRef) {
			// Beth returns true on difference 👍 (holy shit an emoji ??????????)
			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			bool bResult = ThisCall<bool>(kCompareRefDetour, this, apRef);
			if (bResult)
				return true;

			JGLeveledItemBase* pA = JGLeveledItemBase::Get(apRef);
			JGLeveledItemBase* pB = JGLeveledItemBase::Get(pThis);
			if (pA && pB)
				return pA->GetItem() != pA->GetItem();
			else
				return (pA - pB) != 0;
		}

		void SaveFileData() {
			const TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			if (!pThis->GetDeleted()) {
				JGLeveledItemBase* pLevItemBase = JGLeveledItemBase::Get(pThis);
				if (pLevItemBase && pLevItemBase->GetItem())
					TESForm::AddChunk(JG_XILB_CHUNK, pLevItemBase->GetItem()->GetFormID());
			}
			ThisCall(kSaveRefDetour, this);
		}

		void __fastcall LoadFileData(TESFile* apFile) {
			FormID uiFormID = 0;
			apFile->GetChunkData(uiFormID);

			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			JGLeveledItemBase* pLevItemBase = JGLeveledItemBase::GetOrCreate(pThis);
			pLevItemBase->SetItem(reinterpret_cast<TESLevItem*>(uiFormID));
		}

		void InitData(TESObjectREFR* apRef) {
			ThisCall(kInitExtraDataDetour, this, apRef);
			JGLeveledItemBase* pLevItemBase = JGLeveledItemBase::Get(apRef);
			if (pLevItemBase) {
				const TESFile* pFile = apRef->GetFile(-1);
				FormID uiFormID = reinterpret_cast<uint32_t>(pLevItemBase->GetItem());
				TESForm::AddCompileIndex(uiFormID, pFile);
				TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
				if (pForm && pForm->IsBoundObject() && IS_FORM_TYPE(pForm, TESLevItem)) {
					pLevItemBase->SetItem(reinterpret_cast<TESLevItem*>(pForm));
				}
				else {
					pLevItemBase->SetItem(nullptr);
					std::ignore = JGLeveledItemBase::Remove(apRef);
				}
			}
		}

#ifdef GAME
		void LoadGame(BGSLoadFormBuffer* apBuffer) {
			ThisCall(kLoadGameDetour, this, apBuffer);
			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			TESBoundObject* pSavedBase = nullptr;
			if (pSwappedBaseforms) {
				auto it = pSwappedBaseforms->find(pThis->GetFormID());
				if (it != pSwappedBaseforms->end()) {
					TESForm* pForm = TESForm::GetFormByNumericID(it->second);
					if (pForm && pForm->IsBoundObject())
						pSavedBase = static_cast<TESBoundObject*>(pForm);
				}
			}

			if (pSavedBase && pSavedBase != pThis->GetObjectReference()) {
				pThis->Set3D(nullptr, true);
				pThis->SetObjectReference(pSavedBase);
			}
		}

		bool InitLeveledItemRef(bool abReset) {
			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			JGLeveledItemBase* pLevItemBase = JGLeveledItemBase::Get(pThis);
			if (!pLevItemBase || !pLevItemBase->GetItem())
				return false;

			if (abReset && !pThis->GetRespawn())
				return false;

			StackObject<TESContainer, 0x481610, 0x481680> kItems;
			pLevItemBase->GetItem()->CalculateCurrentFormListForRef(pThis, &kItems.Get());
			auto pList = kItems->GetObjectList();
			if (pList && pList->GetItem()) {
				ContainerObject* pContObject = pList->GetItem();
				TESBoundObject* pNewBase = pContObject->pObject;
				if (pNewBase == pThis->GetObjectReference())
					return false;

				pThis->SetObjectReference(pNewBase);

				if (BGSSaveLoadGame::GetSingleton()->ShouldAddChanges(pThis, false)) {
					pThis->AddChange(0x80); // Flag's unused, setting it just so the ref has change data
					CreateFormIDMap();
					pSwappedBaseforms->insert_or_assign(pThis->GetFormID(), pNewBase->GetFormID());
				}

				if (pContObject->pItemExtra && !pContObject->pItemExtra->IsDefault())
					pContObject->pItemExtra->AddToExtraDataList(pThis->GetExtra(), TESHealthForm::GetFormAsHealthForm(pNewBase));

				pThis->GetExtra()->RemoveScript();
				pThis->InitScript();
				return true;
			}
			return false;
		}

		void ResetRef() {
			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			if (!pThis->GetRefPersists() && InitLeveledItemRef(true)) {
				pThis->SetDelete(false);
				ExtraStartingPosition* pStartingPos = pThis->GetExtraData<ExtraStartingPosition>();
				if (pStartingPos) {
					pThis->GetExtra()->RemoveSavedAnimation();
					pThis->GetExtra()->RemoveSavedHavokData();
					pThis->SetLocationOnReference(pStartingPos->kPos);
					pThis->SetAngleOnReference(pStartingPos->kRot);
					pThis->Update3DPosition();
				}
			}
		}
#else
		static uint32_t __cdecl TabToDialogID(int8_t acTab) {
			if (acTab == JG_XILB_TAB)
				return JG_XILB_WINDOW;
			return CdeclCall<uint32_t>(kTabToDialogIDDetour, acTab);
		}

		static bool __cdecl CreateTabWindow(uint16_t ausWindowID, SubWindow* apWindow) {
			if (apWindow && ausWindowID == JG_XILB_WINDOW)
				apWindow->hInstance = hSelfInstance;

			return CdeclCall<bool>(kCreateTabWindowDetour, ausWindowID, apWindow);
		}

		static bool __fastcall LeveledListFilter(TESForm* apForm, uint32_t aeType) {
			TESLevItem* pItem = static_cast<TESLevItem*>(apForm);
			auto pIter = pItem->GetLeveledList();
			if (pIter->IsEmpty())
				return false;

			bool bResult = true;
			while (pIter && bResult) {
				LeveledObject* pObject = pIter->GetItem();
				if (pObject && pObject->pForm) {
					FORM_TYPE eType = pObject->pForm->GetFormType();
					if (eType != aeType)
						bResult = false;
					else if (eType == FORM_TYPE::TESLevItem)
						bResult = LeveledListFilter(pObject->pForm, aeType);
				}
				pIter = pIter->GetNext();
			}
			return bResult;
		}

		static bool __cdecl LeveledItemFilter(TESForm* apForm, void* apData) {
			if (apForm && IS_FORM_TYPE(apForm, TESLevItem))
				return LeveledListFilter(apForm, reinterpret_cast<uint32_t>(apData));
			return false;
		}

		struct TextFilterData {
			uint8_t ucFormType = 0;
			char	cText[MAX_PATH] = {};
		};

		static bool __cdecl LeveledItemTextFilter(TESForm* apForm, void* apData) {
			if (apForm && IS_FORM_TYPE(apForm, TESLevItem)) {
				TextFilterData* pFilter = reinterpret_cast<TextFilterData*>(apData);
				if (pFilter->cText[0]) {
					const char* pEDID = apForm->GetFormEditorID();
					if (!CdeclCall<uint32_t>(0x8A15B0, pEDID, &pFilter->cText))
						return false;
				}
				return LeveledListFilter(apForm, pFilter->ucFormType);
			}
			return false;
		}

		void SetupLeveledItemBaseTab(HWND ahDlg) {
			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			HWND hList = GetDlgItem(ahDlg, 5471);
			FORM_TYPE eFormType = pThis->GetObjectReference()->GetFormType();
			TESComboBox::GatherForms(hList, FORM_TYPE::TESLevItem, true, true, LeveledItemFilter, reinterpret_cast<void*>(eFormType));

			JGLeveledItemBase* pLevItemBase = JGLeveledItemBase::Get(pThis);
			TESLevItem* pITem = pLevItemBase ? pLevItemBase->pItem : nullptr;
			TESComboBox::SetSelectedItemByData(hList, pITem);
		}

		bool HandleLeveledItemBaseTab(HWND ahDlg, uint32_t unnamedParam2, uint32_t unnamedParam3, uint32_t unnamedParam4, uint32_t& a6) {
			TESObjectREFR* pThis = reinterpret_cast<TESObjectREFR*>(this);
			if (unnamedParam2 == WM_COMMAND) {
				if (LOWORD(unnamedParam3) == 2581) {
					if (HIWORD(unnamedParam3) == 768) {
						HWND hList = GetDlgItem(ahDlg, 5471);
						TextFilterData kFilterData;
						kFilterData.ucFormType = pThis->GetObjectReference()->GetFormType();
						TESTextBox::GetFilterText(ahDlg, 2581, kFilterData.cText, sizeof(kFilterData.cText));
						void* pSelectedData = TESComboBox::GetSelectedItemData(hList);
						TESComboBox::GatherForms(hList, FORM_TYPE::TESLevItem, true, true, LeveledItemTextFilter, &kFilterData);
						TESComboBox::SetSelectedItemByData(hList, pSelectedData);
					}
				}
				else if (LOWORD(unnamedParam3) == 5471 && HIWORD(unnamedParam3) == 1) {
					HWND v7 = GetDlgItem(ahDlg, 5471);
					void* pData = TESComboBox::GetSelectedItemData(v7);
					if (pData) {
						JGLeveledItemBase* pLevItemBase = JGLeveledItemBase::GetOrCreate(pThis);
						pLevItemBase->pItem = static_cast<TESLevItem*>(pData);
					}
					else {
						std::ignore = JGLeveledItemBase::Remove(pThis);
					}
					a6 = 0;
					return true;
				}
			}
			return false;
		}
#endif
	};

	void SPEC_NAKED LoadData_Asm() {
		enum { XILB = JG_XILB_CHUNK };
#ifdef GAME
		static constexpr uint32_t uiReturnAddr = 0x55B099;
		static constexpr uint32_t uiNextReturnAddr = 0x55B889;
#else
		static constexpr uint32_t uiReturnAddr = 0x64F9D4;
		static constexpr uint32_t uiNextReturnAddr = 0x64FB3F;
#endif
		__asm {
#ifdef GAME
			mov     edx, [ebp - 0x30]
			mov		[ebp - 0x7C], edx

			cmp     edx, XILB
			jz		LOAD_XILB

			jmp		uiReturnAddr

			LOAD_XILB:
			mov     ecx, [ebp - 0x78]
			mov		edx, [ebp + 8]
			call	Hooks::LoadFileData
			jmp		uiNextReturnAddr
#else
			cmp		eax, XILB
			jz		LOAD_XILB

			cmp     eax, 0x4D494358
			jmp		uiReturnAddr

			LOAD_XILB:
			mov     ecx, edi
			mov		edx, [ebp + 8]
			call	Hooks::LoadFileData
			jmp		uiNextReturnAddr
#endif
		}
	}

#ifdef GAME
	void SPEC_NAKED InitLeveledItemRef_Asm() {
		__asm {
			cmp     dword ptr[ebp - 0x70], 0x29
			jle		TRY_LEV_ITEM

			cmp     dword ptr[ebp - 0x70], 0x2B
			jle		RESET_ACTOR

			jmp		TRY_LEV_ITEM

			TRY_LEV_ITEM:
			mov		ecx, [ebp - 0x20]
			push	0
			call	Hooks::InitLeveledItemRef
			mov		eax, 0x54DF90
			jmp		eax

			RESET_ACTOR:
			mov		eax, 0x54E027
			jmp		eax
		}
	}

	static HookUtils::JumpDetour kResetRefDetour;
	void SPEC_NAKED ResetRef_Asm() {
		__asm {
			mov     ecx, [ebp - 0x2C]
			call	Hooks::ResetRef

			mov     ecx, [ebp - 0x2C]
			mov		eax, dword ptr [kResetRefDetour]
			jmp		eax
		}
	}
#else
	static void SPEC_NAKED AddTab_Asm() {
		static constexpr uint32_t uiSetupPlaceableWaterAddr = 0x65AD7A;
		static constexpr uint32_t uiContinueAddr = 0x65ADAF;
		__asm {
			mov		[esp + 0x10], cl

			cmp     cl, 0x23 // BGSPlaceableWater
			jz		SETUP_PLACEABLE_WATER

			push	ecx
			call	TESContainer::ContainerCanHoldType
			add		esp, 0x4

			test	al, al
			jz		EXIT

			push    30
			push    0xD5E3C4 // "Leveled Item"
			push    edi
			push    ebx
			mov		eax, 0x41A9D0 // InsertTabControlItem
			call	eax
			add     esp, 0x10

			inc		edi

			EXIT:
			mov     eax, [ebp + 0x34]
			mov		cl, [esp + 0x10]
			jmp		uiContinueAddr
			
			SETUP_PLACEABLE_WATER:
			jmp		uiSetupPlaceableWaterAddr
		}
	}

	static void SPEC_NAKED SetupTab_Asm() {
		static constexpr uint32_t uiExitAddr = 0x659026;
		static constexpr uint32_t uiContinueAddr = 0x659175;
		__asm {
			movsx   eax, byte ptr[esp + 0x24]
			add     esp, 0xC

			cmp		eax, 30
			jz		SETUP_DATA

			jmp		uiExitAddr

			SETUP_DATA:
			push    esi
			mov     ecx, edi
			call	Hooks::SetupLeveledItemBaseTab
			jmp		uiContinueAddr
		}
	}

	static void SPEC_NAKED HandleTab_Asm() {
		static constexpr uint32_t uiExitAddr = 0x6592C8;
		static constexpr uint32_t uiContinueAddr = 0x659578;
		__asm {
			add		esp, 0x8

			movsx   eax, al

			cmp		eax, 30
			jz		SETUP_DATA

			jmp		uiExitAddr

			SETUP_DATA:
			mov     ecx, [esp + 0x14]
			mov     edx, [esp + 0x160]
			push    ecx
			push    ebx
			push    ebp
			push    edx
			push    esi
			mov     ecx, edi
			call	Hooks::HandleLeveledItemBaseTab
			jmp		uiContinueAddr
		}
	}
#endif

	void Install() {
#ifdef GAME
		HookUtils::WriteRelJump(0x55B08F, LoadData_Asm); // File load
		kSaveRefDetour.ReplaceCall(0x55AF87, &Hooks::SaveFileData); // File save
		kInitExtraDataDetour.ReplaceCall(0x55D9C6, &Hooks::InitData); // FormID resolve

		kCopyRefDetour.ReplaceCall(0x55C47E, &Hooks::CopyReference); // Ref copy
		kCompareRefDetour.ReplaceCall(0x55D26B, &Hooks::CompareReference); // Ref compare

		kLoadGameDetour.ReplaceCall(0x5623E0, &Hooks::LoadGame); // Save load

		HookUtils::WriteRelJump(0x54DFDD, InitLeveledItemRef_Asm); // Initial reset
		kResetRefDetour.WriteRelJump(0x54E4ED, ResetRef_Asm); // Expired reset
#else
		HookUtils::WriteRelJump(0x64F9CF, LoadData_Asm); // File load
		kSaveRefDetour.ReplaceCall(0x641F45, &Hooks::SaveFileData); // File save
		kInitExtraDataDetour.ReplaceCall(0x65A081, &Hooks::InitData); // FormID resolve

		kCopyRefDetour.ReplaceCall(0x657C0B, &Hooks::CopyReference); // Ref copy
		kCompareRefDetour.ReplaceCall(0x63D6CF, &Hooks::CompareReference); // Ref compare

		HookUtils::WriteRelJump(0x65AD71, AddTab_Asm); // Editor tab insertion
		HookUtils::WriteRelJump(0x65901E, SetupTab_Asm); // Editor tab creation
		HookUtils::WriteRelJump(0x6592C2, HandleTab_Asm); // Editor tab update

		kTabToDialogIDDetour.ReplaceCall(0x658FFD, &Hooks::TabToDialogID);
		kCreateTabWindowDetour.ReplaceCall(0x659006, &Hooks::CreateTabWindow);
#endif
	}

#ifdef GAME
	void InitJIPHooks() {
		if (JIPUtils::IsValid()) {
			HookUtils::PatchMemoryNopRange(JIPUtils::GetAddress(0x10012878), JIPUtils::GetAddress(0x10012887));
			HookUtils::WriteRelJump(0x54E4ED, JIPUtils::GetAddress(0x1000E610));
		}
	}

	void Reset() {
		if (pSwappedBaseforms)
			pSwappedBaseforms->clear();
	}

	bool HasDataToSave() {
		return pSwappedBaseforms && !pSwappedBaseforms->empty();
	}

	void SerializeData(WriteFunc writeFunc) {
		if (!pSwappedBaseforms)
			return;

		uint32_t uiCount = pSwappedBaseforms->size();
		if (!uiCount) [[unlikely]]
			return;

		writeFunc(&uiCount, sizeof(uiCount));

		for (auto& it : *pSwappedBaseforms) {
			writeFunc(&it, sizeof(it));
		}
	}

	void DeserializeData(ReadFunc readFunc) {
		if (pSwappedBaseforms)
			pSwappedBaseforms->clear();

		uint32_t uiCount = 0;
		readFunc(&uiCount, sizeof(uiCount));

		if (!uiCount) [[unlikely]]
			return;

		CreateFormIDMap();

		for (uint32_t i = 0; i < uiCount; ++i) {
			using namespace JohnnySerialization;
			std::pair<FormID, FormID> kData;
			readFunc(&kData, sizeof(kData));
			if (_ResolveFormID(kData.first, &kData.first) && _ResolveFormID(kData.second, &kData.second))
				pSwappedBaseforms->insert(kData);
		}
	}

	void OnFormLoad(TESForm* apForm) {
		if (!apForm->IsReference())
			return;
	}

	void OnFormUnload(TESForm* apForm) {
		if (!apForm->IsReference())
			return;
	}
#endif

}