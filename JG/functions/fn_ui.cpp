#include "fn_ui.h"
#include "decoding.h"
#include "GameUI.h"

#include "Bethesda/FileFinder.hpp"
#include "Bethesda/ExtraMapMarker.hpp"
#include "Bethesda/ItemChange.hpp"
#include "Bethesda/PlayerCharacter.hpp"

#include "JG/ExtraMarkerIcons.hpp"
#include "JG/ExtraMiscStats.hpp"
#include "JG/ExtraReputationIcons.hpp"
#include "JG/FilteredBarberMenu.hpp"
#include "JG/ScriptUtils.hpp"

#include "NVSE/InventoryRef.hpp"

#include "Shared/Utils/StackObject.hpp"
#include "Shared/BSMemory/BSMemoryUtils.hpp"

#include <vector>

extern InventoryRef* (*InventoryRefGetForID)(FormID refID);

bool Cmd_DumpQuestObjectiveList_Execute(COMMAND_ARGS) { //Does not update Tweaks.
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

bool Cmd_PushUIQuestToTop_Execute(COMMAND_ARGS) {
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

bool Cmd_ShowBarberMenuEx_Execute(COMMAND_ARGS) {
	arResult.Reset();
	uint32_t uiFlags = 0;
	BGSListForm* pFormList = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &uiFlags, &pFormList)) {
		if (pFormList && !IS_ID(pFormList, BGSListForm))
			pFormList = nullptr;

		FilteredBarberMenu::ShowMenu(uiFlags, pFormList);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_InitExtraMiscStat_Execute(COMMAND_ARGS) {
	char name[MAX_PATH] = {};
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &name)) {
		arResult.dVal = ExtraMiscStats::InitStat(name);
	}
	return true;
}

bool Cmd_ModExtraMiscStat_Execute(COMMAND_ARGS) {
	char name[MAX_PATH] = {};
	int mod;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &name, &mod)) {
		arResult.dVal = ExtraMiscStats::ModStat(name, mod);
	}
	return true;
}

bool Cmd_GetExtraMiscStat_Execute(COMMAND_ARGS) {
	char name[MAX_PATH] = {};
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &name)) {
		arResult.dVal = ExtraMiscStats::GetStat(name);
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetExtraMiscStat \"%s\": %.f", name, arResult);
	}
	return true;
}

bool Cmd_SetCustomReputationChangeIcon_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESReputation* pReputation = nullptr;
	int32_t iTier = 0;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation, &iTier, &cPath) && pReputation && IS_TYPE(pReputation, TESReputation) && iTier >= 1 && iTier <= 4) {
		const ExtraReputationIcons::Tier eTier = static_cast<ExtraReputationIcons::Tier>(iTier - 1);
		assert(ScriptUtils::InRange(eTier));
		ExtraReputationIcons::Set(pReputation, eTier, cPath);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetCustomReputationChangeIcon_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESReputation* pReputation = nullptr;
	int32_t iTier = 0;
	const char* pIcon = "";
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pReputation, &iTier) && pReputation && IS_TYPE(pReputation, TESReputation) && ((iTier == -1) || (iTier >= 1 && iTier <= 4))) {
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

bool Cmd_GetSystemColorAlt_Execute(COMMAND_ARGS) {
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
bool Cmd_GetSystemColor_Execute(COMMAND_ARGS) {
	uint32_t type;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &type) && type > 0 && type <= 5) {
		SystemColorManager* colorMgr = SystemColorManager::GetSingleton();
		uint32_t color = (colorMgr->GetColor(type) >> 0x8);
		arResult.dVal = color;
		if (Script::GetConsoleOuput()) Interface::PrintLine("GetSystemColor %d >> 0x%X", type, color);
	}
	return true;
};

bool Cmd_QueueObjectiveText_Execute(COMMAND_ARGS) {
	char text[MAX_PATH] = {};
	uint32_t isCompleted, allowDisplayMultiple;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &text, &isCompleted, &allowDisplayMultiple)) {
		CdeclCall(0x77A5B0, text, isCompleted, allowDisplayMultiple == 0);
		arResult.dVal = 1;
	}
	return true;
};

bool Cmd_QueueCinematicText_Execute(COMMAND_ARGS) {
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

bool Cmd_SetBipedIconPathAlt_Execute(COMMAND_ARGS) {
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

bool Cmd_GetCustomMapMarker_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectREFR* markerRef = ThisCall<TESObjectREFR*>(0x77A400, PlayerCharacter::GetSingleton());
	if (markerRef) {
		arResult.SetForm(markerRef);
	}
	return true;
}

bool Cmd_SetWorldSpaceMapTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESWorldSpace* pWorldSpace = nullptr;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWorldSpace, &cPath) && pWorldSpace && IS_TYPE(pWorldSpace, TESWorldSpace)) {
		pWorldSpace->SetTextureName(cPath);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetWorldSpaceMapTexture_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESWorldSpace* pWorldSpace = nullptr;
	char cPath[MAX_PATH] = {};
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pWorldSpace) && pWorldSpace && IS_TYPE(pWorldSpace, TESWorldSpace) && pWorldSpace->GetTextureNameLength()) {
		strcpy_s(cPath, pWorldSpace->GetTextureName());
		g_strInterface->Assign(PASS_COMMAND_ARGS, cPath);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetWorldSpaceMapTexture >> %s", cPath);
	}
	return true;
}

bool Cmd_SetCustomMapMarkerIcon_Execute(COMMAND_ARGS) {
	TESObjectREFR* form;
	char iconPath[MAX_PATH] = {};
	if (!ExtractArgsEx(EXTRACT_ARGS_EX, &form, &iconPath) || !form || (!IS_TYPE(form, BGSListForm) && (!form->IsReference() || !form->IsMapMarker() || !form->GetExtra()->HasExtra<ExtraMapMarker>())))
		return true;
	if (IS_TYPE(form, BGSListForm)) {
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

bool Cmd_GetCustomMapMarkerIcon_Execute(COMMAND_ARGS) {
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

bool Cmd_GetSleepWaitMenuState_Execute(COMMAND_ARGS) {
	arResult.Reset();
	SleepWaitMenu* swMenu = SleepWaitMenu::Get();
	if (!swMenu) return true;
	arResult.dVal = DWORD(swMenu->isRest) + 1;
	if (Script::GetConsoleOuput()) Interface::PrintLine("GetSleepWaitMenuState >> %.f", arResult);
	return true;
}

bool Cmd_SetHUDVisibilityOverride_Execute(COMMAND_ARGS) {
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

bool Cmd_GetHUDVisibilityOverride_Execute(COMMAND_ARGS) {
	arResult.Reset();
	HUDMainMenu* hud = HUDMainMenu::GetSingleton();
	if (hud) {
		arResult.dVal = hud->visibilityOverrides;
	}
	return true;
}

// To be hooked by RTM
SPEC_NOINLINE bool Cmd_IsMenuPaused_Eval(COMMAND_ARGS_EVAL) {
	arResult.dVal = 1.0;
	uint32_t uiMenuID = aParam1.As<uint32_t>();
	if (uiMenuID == 0)
		arResult.dVal = InterfaceManager::GetSingleton()->currentMode != 1;
	return true;
}

bool Cmd_IsMenuPaused_Execute(COMMAND_ARGS) {
	arResult.dVal = 1;
	uint32_t uiMenuID = 0;
	ExtractArgsEx(EXTRACT_ARGS_EX, &uiMenuID);
	return Cmd_IsMenuPaused_Eval(apCallerRef, reinterpret_cast<void*>(uiMenuID), nullptr, arResult);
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

bool Cmd_UpdateRepairMenu_Execute(COMMAND_ARGS) {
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


bool Cmd_SetWeaponScopeUIModel_Execute(COMMAND_ARGS) {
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

bool Cmd_ToggleWeaponScopeUIModel_Execute(COMMAND_ARGS) {
	BOOL bVisible = FALSE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &bVisible)) {
		Interface::SetGunScopeVisible(bVisible);
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_ClearWeaponScopeUIModel_Execute(COMMAND_ARGS) {
	Interface::SetGunScopeVisible(false);
	Interface::ClearGunScope();
	return true;
}


bool Cmd_GetMenuItemListIndex_Execute(COMMAND_ARGS) {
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

bool Cmd_SelectMenuItemListIndex_Execute(COMMAND_ARGS) {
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