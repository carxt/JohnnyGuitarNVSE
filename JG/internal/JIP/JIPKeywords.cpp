#include "JIPKeywords.hpp"
#include "JIPUtils.hpp"
#include "JG/Features/JGKeywords.hpp"

#include "Bethesda/TESObjectREFR.hpp"

#include "JG/JohnnyExtraData.hpp"

#include "utility.h"
#include "functions/fn_common.h"
#include "internal/CommandOpcodes.h"

#include <Shared/SafeWrite/SafeWrite.hpp>
#include <Shared/BSMemory/BSScrapContainers.hpp>
#include <Shared/Utils/DebugLog.hpp>

extern NVSECommandTableInterface* g_cmdTableInterface;

namespace JIPKeywords {

	namespace {
#ifdef GAME
		static uint32_t __fastcall AddKeyword(TESForm* apForm, const NiFixedString& arKeyword) {
			TESForm* pTargetForm = JGKeywords::GetBaseForm(apForm);
			if (pTargetForm) {
				JGKeyword* pKeyword = JGKeyword::GetOrCreate(arKeyword);
				if (!pKeyword->HasForm(pTargetForm) && JGKeywords::AddKeyword(pTargetForm, pKeyword))
					return 1;
			}
			return 0;
		}

		SCRIPT_FN_EXECUTE(AssignKeyword) {
			arResult.Reset();
			TESForm* pForm = nullptr;
			char cKeyword[256] = {};
			uint32_t uiResult = false;
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &cKeyword) && pForm && cKeyword[0]) {
				NiFixedString strKeyword(JGKeyword::CreateString(cKeyword));
				if (pForm->GetFormType() == FORM_TYPE::BGSListForm) {
					BGSListForm* pListForm = static_cast<BGSListForm*>(pForm);
					pListForm->kList.ForEach([&](BSSimpleList<TESForm*>* apItem) {
						if (apItem->GetItem())
							uiResult |= AddKeyword(apItem->GetItem(), strKeyword);
						return false;
					});
				}
				else {
					uiResult = AddKeyword(pForm, strKeyword);
				}
			}
			arResult.dVal = uiResult;
			return true;
		}

		SCRIPT_FN_EXECUTE(HasKeyword) {
			arResult.Reset();
			TESForm* pForm = nullptr;
			char cKeyword[256] = {};
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &pForm, &cKeyword) && pForm && cKeyword[0]) {
				NiPointer spED = JGKeywordsData::Get(JGKeywords::GetBaseForm(pForm));
				if (spED) {
					NiFixedString strKeyword(JGKeyword::CreateString(cKeyword));
					arResult.dVal = spED->HasKeyword(strKeyword);
				}
			}
			return true;
		}

		SCRIPT_FN_CONDITION(HasKeywordCond) {
			arResult.Reset();
			if (!apCallerRef)
				return true;

			NiPointer spED = JGKeywordsData::Get(JGKeywords::GetBaseForm(apCallerRef));
			if (!spED)
				return true;

			if (!spED->spKeywords || spED->spKeywords->IsEmpty())
				return true;

			const JGKeyword* pKeyword = JGKeywordForm::GetKeyword(aParam2.As<TESForm*>());
			if (pKeyword)
				arResult.dVal = spED->HasKeyword(pKeyword);
			else
				arResult.dVal = spED->HasKeyword(aParam1.As<uint32_t>());

			return true;
		}

		SCRIPT_FN_EXECUTE(GetKeywordForms) {
			arResult.Reset();
			char cKeyword[256] = {};
			NVSEArrayVar* pArray = nullptr;
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &cKeyword) && cKeyword[0]) {
				NiFixedString strKeyword(JGKeyword::CreateString(cKeyword));

				const JGKeyword* pKW = JGKeyword::Get(strKeyword);
				if (pKW && pKW->GetFormCount()) {
					const uint32_t uiCount = pKW->GetFormCount();

					BSScrap::buffer<NVSEArrayElement> kElems(uiCount);
					for (uint32_t i = 0; i < uiCount; ++i) {
						kElems[i] = const_cast<TESForm*>(pKW->spForms->At(i));
					}

					pArray = g_arrInterface->CreateArray(kElems.data(), uiCount, apScript);
				}
			}
			if (!pArray)
				pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
			g_arrInterface->AssignCommandResult(pArray, arResult);
			return true;
		}
#endif
	}

	void InitCommandHooks() {
#ifdef GAME
		{
			CommandInfo* pInfo = const_cast<CommandInfo*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kAssignKeyword));
			if (pInfo) {
				pInfo->pfnExecute = Cmd_AssignKeyword_Execute;
			}
		}
		{
			CommandInfo* pInfo = const_cast<CommandInfo*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kHasKeyword));
			if (pInfo) {
				pInfo->pfnExecute = Cmd_HasKeyword_Execute;
			}
		}
		{
			CommandInfo* pInfo = const_cast<CommandInfo*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kGetKeywordForms));
			if (pInfo) {
				pInfo->pfnExecute = Cmd_GetKeywordForms_Execute;
			}
		}
#endif
		{
			CommandInfo* pInfo = const_cast<CommandInfo*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kHasKeywordCond));
			if (pInfo) {
#ifdef GAME
				pInfo->pfnCondition = SCRIPT_FN_CONDITION_NAME(HasKeywordCond);
#endif
				pInfo->usParamCount = 2;
				pInfo->pParams = kParams_OneInt_OneOptionalForm;
			}
		}
	}

}