#include "JGKeywordsEngine.hpp"

#include "JG/Features/JGKeywords.hpp"
#include "JG/JohnnyExtraData.hpp"
#include "JGKeywordsLoader.hpp"

#include "Bethesda/BSSimpleList.hpp"
#include "Bethesda/InventoryChanges.hpp"
#include "Bethesda/ItemChange.hpp"
#include "Bethesda/PlayerCharacter.hpp"
#include "Bethesda/TESDataHandler.hpp"
#include "Obsidian/TESRecipeComponent.hpp"

#include <Shared/SafeWrite/SafeWrite.hpp>
#include <Shared/Utils/DebugLog.hpp>

namespace JGKeywordsEngine {

	namespace ListFormHooks {
		static SPEC_NOINLINE bool __fastcall IsInList(const BSSimpleList<TESForm*>* apList, uint32_t auiAddress, const TESForm* apTarget) {
			if (auiAddress != 0x5F65D0) [[unlikely]] {
				bool bResult = ThisCall<bool>(auiAddress, apList, &apTarget);
				if (bResult)
					return true;
			}

			auto pIter = apList;
			while (pIter) {
				const TESForm* pForm = pIter->GetItem();
				if (pForm == apTarget)
					return true;

				const JGKeyword* pKeyword = JGKeywordForm::GetKeyword(pForm);
				if (pKeyword && JGKeywords::HasKeyword(apTarget, pKeyword))
					return true;

				pIter = pIter->GetNext();
			}
			return false;
		}

		template<uint32_t uiAddress>
		class IsInListHook {
			static inline HookUtils::CallDetour kDetour;

			bool Hook(TESForm*& apTarget) {
				return IsInList(reinterpret_cast<BSSimpleList<TESForm*>*>(this), kDetour, apTarget);
			}

		public:
			IsInListHook() {
				kDetour.ReplaceCall(uiAddress, &IsInListHook::Hook);
			}
		};

		static void InitHooks() {
			IsInListHook<0x403703>(); // AlchemyItem::IsWater - WaterLIST
			IsInListHook<0x47BAA7>(); // BGSRepairItemList::HasRepairItem
			IsInListHook<0x4CE46E>(); // InventoryChanges::RemoveAllItems - List of items to *not* remove
			IsInListHook<0x4CECE7>(); // InventoryChanges::RemoveAllItems - List of items to *not* remove
			IsInListHook<0x594F1E>(); // Command GetVATSValue
			IsInListHook<0x594F67>(); // Command GetVATSValue
			IsInListHook<0x594FB1>(); // Command GetVATSValue
			IsInListHook<0x59E0A4>(); // Command IsCurrentFurnitureObj
			IsInListHook<0x59F8EC>(); // Command IsInList
			IsInListHook<0x59FA1C>(); // Command GetIsUsedItem
			IsInListHook<0x5A06BF>(); // Command IsWeaponInList
			IsInListHook<0x5A4038>(); // Command IsKillerObject
			IsInListHook<0x5F5A5F>(); // TESChallengeManager::UpdateChallenge
			IsInListHook<0x5F5B0A>(); // TESChallengeManager::UpdateChallenge
			IsInListHook<0x7E9483>(); // VATSMenu::Create - BannedVATSTargets
			IsInListHook<0x7E9621>(); // VATSMenu::Create - VATSBannedWeaponsList
			IsInListHook<0x89B347>(); // Actor::HitMe - BannedEffectsOnSitters
			IsInListHook<0x8BCA50>(); // Actor::CanUseWeapon - Creature's weapon list
		}
	}

	namespace RecipeMenuHooks {
		static void* __cdecl FakeDynamicCast(TESForm* apForm, int VfDelta, void* SrcType, void* TargetType, int isReference) {
			if (!apForm) [[unlikely]]
				return nullptr;

			if (apForm->IsBoundObject()) [[likely]]
				return static_cast<TESBoundObject*>(apForm);

			return JGKeywordForm::GetAsKeyword(apForm);
		}

		namespace ItemCounter {
			struct SearchData {
				TESBoundObject* pObject;
				JGKeyword*		pKeyword;
				int32_t			iItemCount;
			};

			static bool __cdecl ItemIterator(ItemChange* apChange, void* apData) {
				SearchData* pData = static_cast<SearchData*>(apData);
				if (JGKeywords::HasKeyword(apChange->GetItemObject(), pData->pKeyword)) {
					if (!pData->pObject)
						pData->pObject = apChange->GetItemObject();
					pData->iItemCount += apChange->GetCount() + apChange->GetExtraTotalCount(false);
				}
				return false;
			}
		}

		namespace ItemGatherer {
			constexpr uint32_t PREMULTIPLIED_FLAG = 0x80000000;

			struct SearchData {
				BSSimpleList<TESRecipeComponent*>*  pList;
				JGKeyword*							pKeyword;
				uint32_t							uiTotalRequiredCount;	// For all items
			};

			static bool __cdecl ItemIterator(ItemChange* apChange, void* apData) {
				SearchData* pData = static_cast<SearchData*>(apData);
				if (JGKeywords::HasKeyword(apChange->GetItemObject(), pData->pKeyword)) {
					uint32_t uiFoundCount = apChange->GetCount() + apChange->GetExtraTotalCount(false);

					TESRecipeComponent* pNewComponent = new TESRecipeComponent();
					pNewComponent->pItem = apChange->GetItemObject();
					pData->pList->AddHead(pNewComponent);

					if (uiFoundCount >= pData->uiTotalRequiredCount) {
						//_MESSAGE("	Found %i items (we're going to consume %i)", uiFoundCount, pData->uiTotalRequiredCount);

						pNewComponent->uiQuantity = pData->uiTotalRequiredCount;

						reinterpret_cast<Bitfield32&>(pNewComponent->uiQuantity).Set(PREMULTIPLIED_FLAG);
						return true;
					}
					else {
						//_MESSAGE("	Found only %i items (we need to consume %i)", uiFoundCount, pData->uiTotalRequiredCount);

						pData->uiTotalRequiredCount -= uiFoundCount;

						pNewComponent->uiQuantity = uiFoundCount;

						reinterpret_cast<Bitfield32&>(pNewComponent->uiQuantity).Set(PREMULTIPLIED_FLAG);
						return false;
					}
				}
				return false;
			}
		}

		static SPEC_NAKED void HandleItemCount_Asm() {
			static constexpr uint32_t uiReturnAddr = 0x7286EC;
			__asm {
				mov     ecx, [ebp - 0x14]	// Count from the TESRecipeComponent
				btr		ecx, 31				// Check and clear PREMULTIPLIED_FLAG
				jb		EXIT				// If it was set, skip multiplication

				imul    ecx, [ebp + 0x8]	// Multiply by the number of crafted items

				EXIT:
				jmp		uiReturnAddr
			}
		}

		static SPEC_NOINLINE ItemChange* __fastcall GetInventoryItem(TESObjectREFR* apRef, uint32_t auiAddress, TESForm* apForm, FormID auiFormID) {
			if (apForm->IsBoundObject())
				return ThisCall<ItemChange*>(auiAddress, apRef, apForm, auiFormID);

			JGKeywordForm* pKeyword = JGKeywordForm::GetAsKeyword(apForm);
			if (pKeyword) [[likely]] {
				ItemCounter::SearchData kData;
				kData.pObject = nullptr;
				kData.iItemCount = 0;
				kData.pKeyword = pKeyword->GetKeyword();

				InventoryChanges* pInvChanges = InventoryChanges::GetInventoryChanges(apRef);
				pInvChanges->IterateInventory(ItemCounter::ItemIterator, &kData, 0);

				return new ItemChange(kData.pObject, kData.iItemCount);
			}
			return nullptr;
		}

		template <uint32_t uiAddress>
		class GetMatchingItemHook {
			static inline HookUtils::CallDetour kDetour;

			ItemChange* Hook(TESForm* apForm, FormID auiFormID) {
				TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(this);
				return GetInventoryItem(pRef, kDetour, apForm, auiFormID);
			}

		public:
			GetMatchingItemHook() {
				kDetour.ReplaceCall(uiAddress, &GetMatchingItemHook::Hook);
			}
		};

		using Ingredients = BSSimpleList<TESRecipeComponent*>;
		static Ingredients kOverrideList;

		static HookUtils::CallDetour kGetIngredientsDetour;
		static Ingredients* __fastcall GetRecipeIngredients(TESRecipe* apRecipe) {
			uint8_t* pEBP = GetParentBasePtr(_AddressOfReturnAddress());
			const uint32_t uiCraftedItems = *reinterpret_cast<uint32_t*>(pEBP + 0x8);

			if (!kOverrideList.IsEmpty()) {
				auto pIter = &kOverrideList;
				while (pIter && !pIter->IsEmpty()) {
					delete pIter->GetItem();
					pIter->RemoveHead();
				}
			}

			const Ingredients* pList = ThisCall<Ingredients*>(kGetIngredientsDetour, apRecipe);

			//_MESSAGE("We are crafting %i items", uiCraftedItems);

			InventoryChanges* pInvChanges = InventoryChanges::GetInventoryChanges(PlayerCharacter::GetSingleton());

			while (pList && !pList->IsEmpty()) {
				TESRecipeComponent* pComponent = pList->GetItem();
				if (pComponent && pComponent->pItem) {
					TESForm* pForm = pComponent->pItem;
					const uint32_t uiCount = pComponent->uiQuantity;
					const uint32_t uiTotalRequired = uiCount * uiCraftedItems;

					if (JGKeywordForm* pKeyword = JGKeywordForm::GetAsKeyword(pForm)) {
						//_MESSAGE("Recipe needs %i ingredients per item, so we need %i total", uiCount, uiTotalRequired);

						ItemGatherer::SearchData kData;
						kData.pList = &kOverrideList;
						kData.uiTotalRequiredCount = uiTotalRequired;
						kData.pKeyword = pKeyword->GetKeyword();

						pInvChanges->IterateInventory(ItemGatherer::ItemIterator, &kData, 0);
					}
					else {
						TESRecipeComponent* pNewComponent = new TESRecipeComponent();
						pNewComponent->pItem = pForm;
						pNewComponent->uiQuantity = uiCount;
						kOverrideList.AddHead(pNewComponent);
					}
				}
				pList = pList->GetNext();
			}

			return &kOverrideList;
		}

		static void InitHooks() {
			// RecipeMenu::DoEnter
			HookUtils::ReplaceCall(0x727F56, FakeDynamicCast);
			GetMatchingItemHook<0x727F7D>();

			// RecipeMenu::CanMakeRecipe
			GetMatchingItemHook<0x727A66>();
			HookUtils::ReplaceCall(0x727A48, FakeDynamicCast);

			kGetIngredientsDetour.ReplaceCall(0x728534, GetRecipeIngredients);

			HookUtils::WriteRelJump(0x7286E5, HandleItemCount_Asm);
		}
	}

	void InitHooks() {
		RecipeMenuHooks::InitHooks();
		ListFormHooks::InitHooks();
	}

}