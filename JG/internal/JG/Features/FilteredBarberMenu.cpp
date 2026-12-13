#include "FilteredBarberMenu.hpp"
#include "Bethesda/PlayerCharacter.hpp"
#include "Bethesda/BGSListForm.hpp"
#include "Bethesda/TESNPC.hpp"
#include "Bethesda/BGSHeadPart.hpp"
#include "Bethesda/TESHair.hpp"
#include "Bethesda/Interface.hpp"

#include "JG/JGSetList.hpp"

#include "Shared/SafeWrite/SafeWrite.hpp"

namespace FilteredBarberMenu {

	STACK_FRAME_OPT_ENABLE

	static JGSetList<FormID>* pHairStyles = nullptr;
	static JGSetList<FormID>* pBeards = nullptr;

	namespace Hooks {

		static SPEC_NOINLINE bool __fastcall IsPartPlayable(TESForm* apForm, uintptr_t auiAddress, JGSetList<FormID>* apList) {
			bool bPlayable = ThisCall<bool>(auiAddress, apForm);
			if (bPlayable && apList)
				bPlayable = apList->Find(apForm->GetFormID());
			return bPlayable;
		}

		template<uint32_t uiAddress, JGSetList<FormID>*& pList>
		class IsPartPlayableHook {
			static inline HookUtils::CallDetour kDetour;

			bool Hook() {
				return IsPartPlayable(reinterpret_cast<TESForm*>(this), kDetour, pList);
			}

		public:
			IsPartPlayableHook() {
				kDetour.ReplaceCall(uiAddress, &IsPartPlayableHook::Hook);
			}
		};

		HookUtils::CallDetour kRaceSexMenuDestructorDetour;
		static void __fastcall ReleaseModelsAndLists(TESRace* apRace) {
			ThisCall(kRaceSexMenuDestructorDetour, apRace);
			Reset();
		}

		static void Init() {
			kRaceSexMenuDestructorDetour.ReplaceCall(0x7AC5BE, ReleaseModelsAndLists);
			IsPartPlayableHook<0x7AD35C, pBeards>();
			IsPartPlayableHook<0x7AF35B, pHairStyles>();
			IsPartPlayableHook<0x7B1D4A, pHairStyles>();
		}

	}

	void Install() {
		Hooks::Init();
	}

	SPEC_NOINLINE void Reset() {
		delete pHairStyles;
		pHairStyles = nullptr;

		delete pBeards;
		pBeards = nullptr;
	}

	SPEC_NOINLINE static void __fastcall ApplyFormFilter(JGSetList<FormID>* apList, const TESForm* apForm) {
		if (apList->bIsWhiteList)
			apList->Add(apForm->GetFormID());
		else
			apList->Remove(apForm->GetFormID());
	}

	SPEC_NOINLINE static void __fastcall InitFormFilter(JGSetList<FormID>*& apList, bool abWhiteList) {
		if (!apList)
			apList = new JGSetList<FormID>(abWhiteList);
		else
			apList->bIsWhiteList = abWhiteList;
	}

	static void __fastcall InitCustomFilter(const BGSListForm* apFilterList) {
		auto pIter = apFilterList->GetFormList();
		while (pIter && !pIter->IsEmpty()) {
			const TESForm* pForm = pIter->GetItem();
			pIter = pIter->GetNext();

			if (!pForm) [[unlikely]]
				continue;

			if (IS_FORM_TYPE(pForm, TESHair))
				pHairStyles->Add(pForm->GetFormID());
			else if (IS_FORM_TYPE(pForm, BGSHeadPart))
				pBeards->Add(pForm->GetFormID());
		};
	}

	SPEC_NOINLINE void __fastcall ShowMenu(Bitfield32 auiFlags, const BGSListForm* apFilterList) {
		const TESNPC* pPlayerBase = reinterpret_cast<TESNPC*>(PlayerCharacter::GetSingleton()->GetActorBase());

		InitFormFilter(pHairStyles, auiFlags.Get<Flags::WHITELIST_HAIR>());
		InitFormFilter(pBeards, auiFlags.Get<Flags::WHITELIST_BEARD>());

		if (apFilterList)
			InitCustomFilter(apFilterList);

		ApplyFormFilter(pHairStyles, pPlayerBase->GetHair());

		auto pIter = pPlayerBase->GetHeadPartList();
		while (pIter && !pIter->IsEmpty()) {
			const BGSHeadPart* pPart = pIter->GetItem();
			pIter = pIter->GetNext();
			if (pPart) [[likely]]
				ApplyFormFilter(pBeards, pPart);
		}

		Interface::CreateRaceSexMenu(2);
	}

	STACK_FRAME_OPT_RESET

}