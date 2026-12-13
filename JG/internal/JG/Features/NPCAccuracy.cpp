#include "NPCAccuracy.hpp"
#include "Bethesda/ExtraFactionChanges.hpp"
#include "Bethesda/Actor.hpp"
#include "Bethesda/TESActorBase.hpp"
#include "Bethesda/TESFaction.hpp"
#include "Bethesda/TESCombatStyle.hpp"

#include "Shared/BSMemory/BSMemoryUtils.hpp"
#include "Shared/SafeWrite/SafeWrite.hpp"

#include <unordered_map>
#include <algorithm>

namespace NPCAccuracy {

	using AccuracyMultMap = std::unordered_map<FormID, float>;

	template<typename T>
	using ScrapVector = std::vector<T, BSScrapAllocator<T>>;

	struct alignas(32) AccuracyMultipliers {
		enum MultType {
			ACTOR,
			ACTOR_BASE,
			COMBAT_STYLE,
			FACTION,

			COUNT,
		};

		AccuracyMultMap kMaps[MultType::COUNT];

		AccuracyMultipliers() {
			for (uint32_t i = 0; i < MultType::COUNT; ++i) {
				kMaps[i].max_load_factor(0.75f);
			}
		}

		inline AccuracyMultMap& __fastcall GetMap(MultType aeType) {
			ASSUME_ASSERT(aeType < MultType::COUNT);
			ASSUME_ASSERT(aeType >= MultType::ACTOR);
			return kMaps[aeType];
		}

		float __fastcall GetMultiplier(FormID auiFormID, MultType aeType) {
			AccuracyMultMap& rMap = GetMap(aeType);
			auto it = rMap.find(auiFormID);
			if (it != rMap.end())
				return it->second;
			return 1.f;
		}

		inline float __fastcall GetMultiplier(const TESForm* apForm, MultType aeType) {
			return GetMultiplier(apForm->GetFormID(), aeType);
		}

		void __fastcall SetMultiplier(FormID auiFormID, MultType aeType, float afMult) {
			GetMap(aeType)[auiFormID] = afMult;
		}

		void __fastcall RemoveMultiplier(FormID auiFormID, MultType aeType) {
			GetMap(aeType).erase(auiFormID);
		}

		void __fastcall Reset() {
			GetMap(MultType::ACTOR).clear();
		}
	};

	static AccuracyMultipliers* pMultipliers = nullptr;

	static SPEC_NOINLINE ScrapVector<FormID> __fastcall GetFactionsInList(const BSSimpleList<FactionRank*>* apList) {
		ScrapVector<FormID> kFactions;
		auto pIter = apList->GetHead();
		while (pIter && !pIter->IsEmpty()) {
			const FactionRank* pRank = pIter->GetItem();
			pIter = pIter->GetNext();
			if (pRank && pRank->cRank >= 0)
				kFactions.push_back(pRank->pFaction->GetFormID());
		}
		return kFactions;
	}

	static SPEC_NOINLINE ScrapVector<FormID> __fastcall GetFactionsForActor(Actor* apActor) {
		TESActorBase* pActorBase = static_cast<TESActorBase*>(apActor->GetTemplateObjectReference());
		ScrapVector<FormID> kFactions = GetFactionsInList(pActorBase->GetFactionList());

		const ExtraFactionChanges* pFactionChanges = apActor->GetExtra()->GetExtraData<ExtraFactionChanges>();
		if (pFactionChanges && pFactionChanges->pFactionChanges) {
			ScrapVector<FormID> kAdditionalFactions = GetFactionsInList(pFactionChanges->pFactionChanges);
			kFactions.append_range(kAdditionalFactions);

			std::ranges::sort(kFactions);

			auto kNewEnd = std::ranges::unique(kFactions).begin();
			kFactions.erase(kNewEnd, kFactions.end());
		}
		return kFactions;
	}

	static SPEC_NOINLINE float __fastcall GetAdditionalWobbleMultiplier(Actor* apActor) {
		float fMultiplier = 1.f;
		fMultiplier *= pMultipliers->GetMultiplier(apActor, AccuracyMultipliers::ACTOR);
		
		const TESBoundObject* pBaseForm = apActor->GetTemplateObjectReference();
		if (pBaseForm) [[likely]]
			fMultiplier *= pMultipliers->GetMultiplier(pBaseForm, AccuracyMultipliers::ACTOR_BASE);

		const TESCombatStyle* pCombatStyle = apActor->GetCombatStyle();
		if (pCombatStyle) [[likely]]
			fMultiplier *= pMultipliers->GetMultiplier(pCombatStyle, AccuracyMultipliers::COMBAT_STYLE);

		const ScrapVector<uint32_t> kFactions = GetFactionsForActor(apActor);
		for (FormID uiFactionFormID : kFactions) {
			fMultiplier *= pMultipliers->GetMultiplier(uiFactionFormID, AccuracyMultipliers::FACTION);
		}
		return fMultiplier;
	}

	namespace Hooks {

		STACK_FRAME_OPT_ENABLE

		static HookUtils::CallDetour kGetGunSpreadDetour;
		class GetGunSkillHook {
		public:
			float Hook(uint32_t aeMode) {
				Actor* pActor = reinterpret_cast<Actor*>(this);
				float fSpread = ThisCall<float>(kGetGunSpreadDetour, pActor, aeMode);
				if (std::bit_cast<int32_t>(fSpread) && pMultipliers)
					fSpread *= GetAdditionalWobbleMultiplier(pActor);
				return fSpread;
			}
		};

		static void Init() {
			kGetGunSpreadDetour.ReplaceCall(0x524019, &GetGunSkillHook::Hook);
		}

		STACK_FRAME_OPT_RESET

	}

	void Reset() {
		if (pMultipliers)
			pMultipliers->Reset();
	}

	void __fastcall SetMultiplier(const TESForm* apForm, float afMultiplier) {
		if (!pMultipliers)
			pMultipliers = new AccuracyMultipliers;

		const FormID uiFormID = apForm->GetFormID();
		if (apForm->IsActor()) {
			return pMultipliers->SetMultiplier(uiFormID, AccuracyMultipliers::ACTOR, afMultiplier);
		}
		else {
			switch (apForm->GetFormType()) {
				case FORM_TYPE::TESNPC:
				case FORM_TYPE::TESCreature:
					return pMultipliers->SetMultiplier(uiFormID, AccuracyMultipliers::ACTOR_BASE, afMultiplier);
				case FORM_TYPE::TESCombatStyle:
					return pMultipliers->SetMultiplier(uiFormID, AccuracyMultipliers::COMBAT_STYLE, afMultiplier);
				case FORM_TYPE::TESFaction:
					return pMultipliers->SetMultiplier(uiFormID, AccuracyMultipliers::FACTION, afMultiplier);
				default:
					break;
			}
		}
	}

	float __fastcall GetMultiplier(const TESForm* apForm) {
		if (!pMultipliers)
			return 1.f;

		const FormID uiFormID = apForm->GetFormID();
		if (apForm->IsActor()) {
			return pMultipliers->GetMultiplier(uiFormID, AccuracyMultipliers::ACTOR);
		}
		else {
			switch (apForm->GetFormType()) {
				case FORM_TYPE::TESNPC:
				case FORM_TYPE::TESCreature:
					return pMultipliers->GetMultiplier(uiFormID, AccuracyMultipliers::ACTOR_BASE);
				case FORM_TYPE::TESCombatStyle:
					return pMultipliers->GetMultiplier(uiFormID, AccuracyMultipliers::COMBAT_STYLE);
				case FORM_TYPE::TESFaction:
					return pMultipliers->GetMultiplier(uiFormID, AccuracyMultipliers::FACTION);
				default:
					break;
			}
		}
		return 1.f;
	}

	void __fastcall RemoveMultiplier(const TESForm* apForm) {
		if (!pMultipliers)
			return;

		const FormID uiFormID = apForm->GetFormID();
		if (apForm->IsActor()) {
			pMultipliers->RemoveMultiplier(uiFormID, AccuracyMultipliers::ACTOR);
		}
		else {
			switch (apForm->GetFormType()) {
				case FORM_TYPE::TESNPC:
				case FORM_TYPE::TESCreature:
					return pMultipliers->RemoveMultiplier(uiFormID, AccuracyMultipliers::ACTOR_BASE);
				case FORM_TYPE::TESCombatStyle:
					return pMultipliers->RemoveMultiplier(uiFormID, AccuracyMultipliers::COMBAT_STYLE);
				case FORM_TYPE::TESFaction:
					return pMultipliers->RemoveMultiplier(uiFormID, AccuracyMultipliers::FACTION);
				default:
					break;
			}
		}
	}

	void Install() {
		Hooks::Init();
	}
};