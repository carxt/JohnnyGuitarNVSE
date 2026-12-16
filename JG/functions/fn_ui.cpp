#include "fn_ui.h"
#include "decoding.h"
#include "GameUI.h"

#include "Bethesda/FileFinder.hpp"
#include "Bethesda/ExtraMapMarker.hpp"
#include "Bethesda/ItemChange.hpp"
#include "Bethesda/PlayerCharacter.hpp"

#include "JG/Features/ExtraMarkerIcons.hpp"
#include "JG/Features/ExtraMiscStats.hpp"
#include "JG/Features/ExtraReputationIcons.hpp"
#include "JG/Features/FilteredBarberMenu.hpp"
#include "JG/ScriptUtils.hpp"

#include "NVSE/InventoryRef.hpp"

#include "Shared/Utils/StackObject.hpp"
#include "Shared/BSMemory/BSMemoryUtils.hpp"

#include <vector>

extern InventoryRef* (*InventoryRefGetForID)(FormID refID);

SCRIPT_FN_EXECUTE(DumpQuestObjectiveList) { //Does not update Tweaks.
	if (PlayerCharacter::GetSingleton()) {
		auto pIter = PlayerCharacter::GetSingleton()->kQuestObjectives.GetHead();
		while (pIter && !pIter->IsEmpty()) {
			BGSQuestObjective* pObjective = pIter->GetItem();
			pIter = pIter->GetNext();
			if (pObjective)
				Interface::PrintLine("objective %s from quest %s", pObjective->GetDisplayText(), pObjective->GetOwner()->GetEditorName());
		}
	}

	return true;
}

template<typename T>
using ScrapVector = std::vector<T, BSScrapAllocator<T>>;

SCRIPT_FN_EXECUTE(PushUIQuestToTop) {
	TESQuest* pQuest = nullptr;
	arResult.Reset();
	if (!ExtractArgsEx(EXTRACT_ARGS_EX, &pQuest) || !PlayerCharacter::GetSingleton())
		return true;

	auto& kList = PlayerCharacter::GetSingleton()->kQuestObjectives;
	if (kList.IsEmpty())
		return true;

	ScrapVector<BGSQuestObjective*> kMatching;
	ScrapVector<BGSQuestObjective*> kOthers;

	auto node = kList.GetHead();
	while (node && !node->IsEmpty()) {
		if (node->GetItem()) {
			if (node->GetItem()->GetOwner() == pQuest)
				kMatching.push_back(node->GetItem());
			else
				kOthers.push_back(node->GetItem());
		}
		node = node->GetNext();
	}

	if (kMatching.empty())
		return true;

	node = kList.GetHead();
	while (node->GetNext()) {
		auto next = node->GetNext();
		node->SetNext(next->GetNext());
		BSMemory::free(next);
	}

	node->SetItem(kMatching[0]);
	for (size_t i = 1; i < kMatching.size(); i++)
		kList.AddTail(kMatching[i]);
	for (auto obj : kOthers)
		kList.AddTail(obj);

	MapMenu* pMapMenu = MapMenu::GetSingleton();
	if (pMapMenu) {
		pMapMenu->questList.RemoveAll();
		pMapMenu->questList.usNextIndex = 0;
	}

	arResult.dVal = 1;
	return true;
}

SCRIPT_FN_EXECUTE(ShowBarberMenuEx) {
	arResult.Reset();
	uint32_t uiFlags = 0;
	BGSListForm* pFormList = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiFlags, &pFormList)) {
		if (pFormList && !IS_FORM_TYPE(pFormList, BGSListForm))
			pFormList = nullptr;

		FilteredBarberMenu::ShowMenu(uiFlags, pFormList);
		arResult.dVal = 1;
	}
	return true;
}

SCRIPT_FN_EXECUTE(InitExtraMiscStat) {
	arResult.Reset();
	char cName[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cName)) {
		arResult.dVal = ExtraMiscStats::InitStat(cName);
	}
	return true;
}

SCRIPT_FN_EXECUTE(ModExtraMiscStat) {
	arResult.Reset();
	char cName[MAX_PATH] = {};
	int32_t iModValue = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cName, &iModValue)) {
		arResult.dVal = ExtraMiscStats::ModStat(cName, iModValue);
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetExtraMiscStat) {
	arResult.Reset();
	char cName[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cName)) {
		const int32_t iResult = ExtraMiscStats::GetStat(cName);
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetExtraMiscStat \"%s\": %i", cName, iResult);

		arResult.dVal = iResult;
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetCustomReputationChangeIcon) {
	arResult.Reset();
	TESReputation* pReputation = nullptr;
	int32_t iTier = 0;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation, &iTier, &cPath) && pReputation && IS_FORM_TYPE(pReputation, TESReputation) && iTier >= 1 && iTier <= 4) {
		const ExtraReputationIcons::Tier eTier = static_cast<ExtraReputationIcons::Tier>(iTier - 1);
		assert(ScriptUtils::InRange(eTier));
		ExtraReputationIcons::Set(pReputation, eTier, cPath);
		arResult.dVal = 1;
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetCustomReputationChangeIcon) {
	arResult.Reset();
	TESReputation* pReputation = nullptr;
	int32_t iTier = 0;
	const char* pIcon = "";
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation, &iTier) && pReputation && IS_FORM_TYPE(pReputation, TESReputation) && ((iTier == -1) || (iTier >= 1 && iTier <= 4))) {
		const char* pCustomIcon = nullptr;
		if (iTier == -1)
			// Current icon
			pCustomIcon = ExtraReputationIcons::Get(pReputation);
		else {
			const ExtraReputationIcons::Tier eTier = static_cast<ExtraReputationIcons::Tier>(iTier - 1);
			assert(ScriptUtils::InRange(eTier));
			pCustomIcon = ExtraReputationIcons::Get(pReputation, eTier);
		}

		if (pCustomIcon)
			pIcon = pCustomIcon;
	
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetCustomReputationChangeIcon \"%s\": \"%s\"", pReputation->GetFullName(), pIcon);
	}
	g_strInterface->Assign(PASS_COMMAND_ARGS, pIcon);
	return true;
}

SCRIPT_FN_EXECUTE(GetSystemColorAlt) {
	arResult.Reset();
	ScriptVar* rOut, * gOut, * bOut;
	uint32_t type;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &type, &rOut, &gOut, &bOut) && type > 0 && type <= 5) {
		SystemColorManager* colorMgr = SystemColorManager::GetSingleton();
		uint32_t color = (colorMgr->GetColor(type) >> 0x8);
		bOut->data = color & 0xFF;
		gOut->data = (color >> 8) & 0xFF;
		rOut->data = (color >> 16) & 0xFF;
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetSystemColor %d >> %d %d %d", type, rOut->data, gOut->data, bOut->data);
	}
	return true;
}
SCRIPT_FN_EXECUTE(GetSystemColor) {
	uint32_t type;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &type) && type > 0 && type <= 5) {
		SystemColorManager* colorMgr = SystemColorManager::GetSingleton();
		uint32_t color = (colorMgr->GetColor(type) >> 0x8);
		arResult.dVal = color;
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetSystemColor %d >> 0x%X", type, color);
	}
	return true;
};

SCRIPT_FN_EXECUTE(QueueObjectiveText) {
	char text[MAX_PATH] = {};
	uint32_t isCompleted, allowDisplayMultiple;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &text, &isCompleted, &allowDisplayMultiple)) {
		CdeclCall(0x77A5B0, text, isCompleted, allowDisplayMultiple == 0);
		arResult.dVal = 1;
	}
	return true;
};

SCRIPT_FN_EXECUTE(QueueCinematicText) {
	enum {
		kPriorityAppend = 0,
		kPriorityPrepend,
		kPriorityClearQueueShowNow,
	};
	enum {
		kJustifyLeft = 0,
		kJustifyCenter,
		kJustifyRight
	};

	char title[MAX_PATH], subtitle[MAX_PATH], soundEdid[MAX_PATH] = {};
	*soundEdid = '\0';
	uint32_t queuePriority = kPriorityAppend;
	uint32_t justification = kJustifyLeft;
	int titleFont = -1, subTitleFont = -1;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &title, &subtitle, &soundEdid, &queuePriority, &justification, &titleFont, &subTitleFont)) {
		if (justification > kJustifyRight) justification = kJustifyRight;

		if (queuePriority == kPriorityClearQueueShowNow) CdeclCall(0x77F500); // HUDMainMenu::HideQuestLocationText

		CdeclCall(0x76B960, title, subtitle, queuePriority == kPriorityAppend, justification, titleFont, subTitleFont, soundEdid); // QuestUpdateManager::SetCustomQuestText
		arResult.dVal = 1;
	}
	return true;
};

SCRIPT_FN_EXECUTE(SetBipedIconPathAlt) {
	BOOL bFemale = FALSE;
	TESForm* pForm = nullptr;
	char cPath[MAX_PATH] = {};
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cPath, &bFemale, &pForm) && pForm) {
		TESBipedModelForm* pBipedModel = TESBipedModelForm::GetFormAsBipedModel(pForm);
		if (pBipedModel) {
			const SEX eSex = bFemale ? SEX::FEMALE : SEX::MALE;
			pBipedModel->SetIcon(eSex, cPath);
			arResult.dVal = 1;
		}
	}

	return true;
}

SCRIPT_FN_EXECUTE(GetCustomMapMarker) {
	arResult.Reset();
	TESObjectREFR* markerRef = ThisCall<TESObjectREFR*>(0x77A400, PlayerCharacter::GetSingleton());
	if (markerRef) {
		arResult.SetForm(markerRef);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetWorldSpaceMapTexture) {
	arResult.Reset();
	TESWorldSpace* pWorldSpace = nullptr;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWorldSpace, &cPath) && pWorldSpace && IS_FORM_TYPE(pWorldSpace, TESWorldSpace)) {
		pWorldSpace->SetTextureName(cPath);
		arResult.dVal = 1;
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetWorldSpaceMapTexture) {
	arResult.Reset();
	TESWorldSpace* pWorldSpace = nullptr;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWorldSpace) && pWorldSpace && IS_FORM_TYPE(pWorldSpace, TESWorldSpace) && pWorldSpace->GetTextureNameLength()) {
		strcpy_s(cPath, pWorldSpace->GetTextureName());
		g_strInterface->Assign(PASS_COMMAND_ARGS, cPath);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetWorldSpaceMapTexture >> %s", cPath);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetCustomMapMarkerIcon) {
	TESObjectREFR* form;
	char iconPath[MAX_PATH] = {};
	if (!ExtractArgsEx(EXTRACT_ARGS_EX, &form, &iconPath) || !form || (!IS_FORM_TYPE(form, BGSListForm) && (!form->IsReference() || !form->IsMapMarker() || !form->GetExtra()->HasExtra<ExtraMapMarker>())))
		return true;
	if (IS_FORM_TYPE(form, BGSListForm)) {
		BSSimpleList<TESForm*>* pIter = ((BGSListForm*)form)->GetFormList();
		while (pIter && !pIter->IsEmpty()) {
			TESObjectREFR* ref = (TESObjectREFR*)pIter->GetItem();
			pIter = pIter->GetNext();

			if (ref && ref->IsReference() && ref->IsMapMarker() && ref->GetExtra()->HasExtra<ExtraMapMarker>()) {
				ExtraMarkerIcons::SetMapMarkerIcon(ref, iconPath);
			}
		}
	}
	else {
		ExtraMarkerIcons::SetMapMarkerIcon(form, iconPath);
	}
	if (Script::GetConsoleOuput())
		Interface::PrintLine("SetCustomMapMarkerIcon >> %u, %s", form->GetFormID(), iconPath);
	return true;
}

SCRIPT_FN_EXECUTE(GetCustomMapMarkerIcon) {
	if (!apCallerRef || (!apCallerRef->IsReference() || !apCallerRef->IsMapMarker()))
		return true;

	ExtraMapMarker* mapMarkerExtra = apCallerRef->GetExtra()->GetExtraData<ExtraMapMarker>();
	if (!mapMarkerExtra || !mapMarkerExtra->pData)
		return true;

	const char* resStr = ExtraMarkerIcons::GetMapMarker(apCallerRef, mapMarkerExtra->pData->usType);
	g_strInterface->Assign(PASS_COMMAND_ARGS, resStr);
	if (Script::GetConsoleOuput())
		Interface::PrintLine("GetCustomMapMarkerIcon >> %s", resStr);
	return true;
}

SCRIPT_FN_EXECUTE(GetSleepWaitMenuState) {
	arResult.Reset();
	SleepWaitMenu* swMenu = SleepWaitMenu::Get();
	if (!swMenu) return true;
	arResult.dVal = DWORD(swMenu->isRest) + 1;
	if (Script::GetConsoleOuput()) Interface::PrintLine("GetSleepWaitMenuState >> %.f", arResult);
	return true;
}

SCRIPT_FN_EXECUTE(SetHUDVisibilityOverride) {
	uint32_t visFlags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &visFlags)) {
		HUDMainMenu* hud = HUDMainMenu::GetSingleton();
		if (hud) {
			hud->visibilityOverrides = visFlags;
			CdeclCall(0x771700, HUDMainMenu::kHUDState_RECALCULATE);
			arResult.dVal = 1;
		}
	}

	return true;
}

SCRIPT_FN_EXECUTE(GetHUDVisibilityOverride) {
	arResult.Reset();
	HUDMainMenu* hud = HUDMainMenu::GetSingleton();
	if (hud) {
		arResult.dVal = hud->visibilityOverrides;
	}
	return true;
}

// To be hooked by RTM
SPEC_NOINLINE SCRIPT_FN_CONDITION(IsMenuPaused) {
	arResult.dVal = 1.0;
	uint32_t uiMenuID = aParam1.As<uint32_t>();
	if (uiMenuID == 0)
		arResult.dVal = InterfaceManager::GetSingleton()->currentMode != 1;
	return true;
}

SCRIPT_FN_EXECUTE(IsMenuPaused) {
	arResult.dVal = 1;
	uint32_t uiMenuID = 0;
	ExtractArgsEx(EXTRACT_ARGS_EX, &uiMenuID);
	return SCRIPT_FN_CONDITION_NAME(IsMenuPaused)(apCallerRef, uiMenuID, nullptr, arResult);
}

float CalculateRepairedHealth(ItemChange* target, ItemChange* repairItem) {
	if (!target || !repairItem) return 0.0f;
	float targetHealth = target->GetItemHealth(true);
	float repairItemHealth = repairItem->GetItemHealth(true);
	int repairSkill = PlayerCharacter::GetSingleton()->GetActorValueI(ActorValue::Index::REPAIR);
	int outParam = -1;
	double dResult = CdeclCall<double>(0x648090, repairSkill, targetHealth, repairItemHealth, &outParam);
	return (float)(dResult / 100.0);
}

SCRIPT_FN_EXECUTE(UpdateRepairMenu) {
	arResult.Reset();
	RepairMenu* rm = *(RepairMenu**)0x11DA75C;
	if (!rm) return true;
	ItemChange* target = *(ItemChange**)0x11DA760;
	if (!target) return true;
	auto iter = rm->repairItems.GetHead();
	if (!iter) return true;
	do {
		auto listItem = iter->GetItem();
		if (listItem && listItem->pTile && listItem->tData) {
			float repairedHealth = CalculateRepairedHealth(target, listItem->tData);
			listItem->pTile->SetFloat(TILE_TRAIT::USER0, repairedHealth);
		}
	} while ((iter = iter->GetNext()));
	arResult.dVal = 1;
	return true;
}


SCRIPT_FN_EXECUTE(SetWeaponScopeUIModel) {
	TESForm* pScopeForm = nullptr;
	char cScopePath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &cScopePath, &pScopeForm)) {
		if (pScopeForm && pScopeForm->GetFormType() == FORM_TYPE::TESObjectWEAP) {
			TESModel* pModel = static_cast<TESObjectWEAP*>(pScopeForm)->GetScopeModel();
			Interface::InitGunScope(pModel);

		}
		else if (cScopePath[0] && FileFinder::Locate(cScopePath, nullptr, FileFinder::LookInFlags::SKIP_NONE, ARCHIVE_TYPE::MESHES)) {
			StackObject<TESModel, 0x488F50, 0x489070> kScopeModel;
			kScopeModel->SetModel(cScopePath);
			Interface::InitGunScope(kScopeModel.GetPtr());
			arResult.dVal = 1;
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(ToggleWeaponScopeUIModel) {
	BOOL bVisible = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &bVisible)) {
		Interface::SetGunScopeVisible(bVisible);
		arResult.dVal = 1;
	}
	return true;
}

SCRIPT_FN_EXECUTE(ClearWeaponScopeUIModel) {
	Interface::SetGunScopeVisible(false);
	Interface::ClearGunScope();
	return true;
}


SCRIPT_FN_EXECUTE(GetMenuItemListIndex) {
	arResult.dVal = -1;

	if (!InterfaceManager::GetSingleton())
		return true;

	BOOL bRightSide = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &bRightSide)) {
		// Find listbox
		const ListBox<ItemChange*>* pListBox = nullptr;
		switch (Interface::GetTopMenuID()) {
			case Interface::MenuID::MainFour:
			{
				if (Menu::IsMenuVisible(Interface::MenuID::PipboyRepair))
					pListBox = &RepairMenu::GetSingleton()->repairItems;
				else if (Menu::IsMenuVisible(Interface::MenuID::Inventory))
					pListBox = &InventoryMenu::GetSingleton()->itemList;
				break;
			}
			case Interface::MenuID::Container:
			{
				const ContainerMenu* pMenu = ContainerMenu::GetSingleton();
				pListBox = bRightSide ? &pMenu->rightItems : &pMenu->leftItems;
				break;
			}
			case Interface::MenuID::Barter:
			{
				const BarterMenu* pMenu = BarterMenu::GetSingleton();
				pListBox = bRightSide ? &pMenu->rightItems : &pMenu->leftItems;
				break;
			}
			case Interface::MenuID::VendorRepair:
				pListBox = &RepairServicesMenu::GetSingleton()->itemList;
				break;
			default:
				return true;
		}

		if (!pListBox)
			return true;

		InventoryRef* pInvRef = InventoryRefGetForID(apCallerRef->GetFormID());
		if (!pInvRef)
			return true;

		for (auto pIter = pListBox->GetHead(); pIter && !pIter->IsEmpty(); pIter = pIter->GetNext()) {
			auto pItem = pIter->GetItem();

			if (pItem && pItem->pTile && pItem->tData) {
				const ItemChange* pItemChange = pItem->tData;

				if (pItemChange->pObject != pInvRef->pForm)
					continue;

				bool bMatched = false;

				// Does extra data match
				if (pInvRef->pExtraDataList) {
					if (pItemChange->pExtraLists && pItemChange->pExtraLists->IsInList(pInvRef->pExtraDataList))
						bMatched = true;
				}

				// No extra data
				else if (!pItemChange->pExtraLists || pItemChange->pExtraLists->IsEmpty())
					bMatched = true;

				// Find matching tile index
				if (!bMatched)
					continue;

				const Tile* pEntryTile = pItem->pTile;
				const Tile* pParent = pEntryTile->GetParent();
				if (!pParent) [[unlikely]]
					continue;

				auto kIter = pParent->kChildren.GetHeadPos();
				uint32_t uiIndex = 0;
				while (kIter) {
					Tile* pChild = pParent->kChildren.GetNext(kIter);
					if (pChild == pEntryTile) {
						arResult.dVal = uiIndex;
						if (Script::GetConsoleOuput())
							Interface::PrintLine("GetMenuItemListIndex >> %d", uiIndex);
						return true;
					}
					++uiIndex;
				}
			}
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(SelectMenuItemListIndex) {
	arResult.Reset();

	if (!InterfaceManager::GetSingleton())
		return true;

	uint32_t uiTileIndex = 0;
	BOOL bRightSide = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiTileIndex, &bRightSide)) {
		// Find listbox
		ListBox<ItemChange*>* pListBox = nullptr;
		switch (Interface::GetTopMenuID())
		{
			case Interface::MenuID::MainFour:
				{
					if (Menu::IsMenuVisible(Interface::MenuID::PipboyRepair))
						pListBox = &RepairMenu::GetSingleton()->repairItems;
					else if (Menu::IsMenuVisible(Interface::MenuID::Inventory))
						pListBox = &InventoryMenu::GetSingleton()->itemList;
					break;
				}
			case Interface::MenuID::Container:
			{
				ContainerMenu* pMenu = ContainerMenu::GetSingleton();
				pListBox = bRightSide ? &pMenu->rightItems : &pMenu->leftItems;
				break;
			}
			case Interface::MenuID::Barter:
			{
				BarterMenu* pMenu = BarterMenu::GetSingleton();
				pListBox = bRightSide ? &pMenu->rightItems : &pMenu->leftItems;
				break;
			}
			case Interface::MenuID::VendorRepair:
				pListBox = &RepairServicesMenu::GetSingleton()->itemList;
				break;
			default:
				return true;
		}

		if (!pListBox)
			return true;

		// Select tile
		if (uiTileIndex < pListBox->usNextIndex) {
			Tile* tile = pListBox->GetTileAt(uiTileIndex, true);
			pListBox->Highlight(tile);
			pListBox->ScrollToHighlight();
			arResult.dVal = 1;
		}
	}
	return true;
}