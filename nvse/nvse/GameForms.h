#pragma once

#include "Utilities.h"
#include "GameTypes.h"
#include "internal/netimmerse.h"
#include "internal/havok.h"

// Form components
#include "Bethesda/BGSAmmoForm.hpp"
#include "Bethesda/BGSBipedModelList.hpp"
#include "Bethesda/BGSBodyPart.hpp"
#include "Bethesda/BGSClipRoundsForm.hpp"
#include "Bethesda/BGSDestructibleObjectForm.hpp"
#include "Bethesda/BGSEquipType.hpp"
#include "Bethesda/BGSIdleCollection.hpp"
#include "Bethesda/BGSPickupPutdownSounds.hpp"
#include "Bethesda/BGSPreloadable.hpp"
#include "Bethesda/BGSRepairItemList.hpp"
#include "Bethesda/BGSTextureModel.hpp"
#include "Bethesda/BGSTouchSpellForm.hpp"
#include "Bethesda/TESActorBaseData.hpp"
#include "Bethesda/TESAIForm.hpp"
#include "Bethesda/TESAnimation.hpp"
#include "Bethesda/TESAttackDamageForm.hpp"
#include "Bethesda/TESAttributes.hpp"
#include "Bethesda/TESBipedModelForm.hpp"
#include "Bethesda/TESContainer.hpp"
#include "Bethesda/TESDescription.hpp"
#include "Bethesda/TESEnchantableForm.hpp"
#include "Bethesda/TESFullName.hpp"
#include "Bethesda/TESHealthForm.hpp"
#include "Bethesda/TESIcon.hpp"
#include "Bethesda/TESImageSpaceModifiableForm.hpp"
#include "Bethesda/TESLeveledList.hpp"
#include "Bethesda/TESModelAnim.hpp"
#include "Bethesda/TESModelList.hpp"
#include "Bethesda/TESModelRDT.hpp"
#include "Bethesda/TESModelTextureSwap.hpp"
#include "Bethesda/TESRaceForm.hpp"
#include "Bethesda/TESReactionForm.hpp"
#include "Bethesda/TESScriptableForm.hpp"
#include "Bethesda/TESSoundFile.hpp"
#include "Bethesda/TESSpellList.hpp"
#include "Bethesda/TESTexture1024.hpp"
#include "Bethesda/TESValueForm.hpp"
#include "Bethesda/TESWeightForm.hpp"

// Other form components, that are not BaseFormComponent
#include "Bethesda/ActorValueOwner.hpp"
#include "Bethesda/BGSOpenCloseForm.hpp"
#include "Bethesda/BGSPerkEntry.hpp"
#include "Bethesda/BGSQuestObjective.hpp"
#include "Bethesda/CachedValuesOwner.hpp"
#include "Bethesda/ImpactSwap.hpp"
#include "Bethesda/MagicItem.hpp"
#include "Bethesda/TESCondition.hpp"
#include "Bethesda/TESPatrolPackageData.hpp"
#include "Bethesda/TESRegionDataGrass.hpp"
#include "Bethesda/TESRegionDataLandscape.hpp"
#include "Bethesda/TESRegionDataMap.hpp"
#include "Bethesda/TESRegionDataSound.hpp"
#include "Bethesda/TESRegionDataWeather.hpp"
#include "Bethesda/TESRegionList.hpp"
#include "Obsidian/TESRegionDataImposter.hpp"

// Forms themselves
#include "Bethesda/ActorValueInfo.hpp"
#include "Bethesda/AlchemyItem.hpp"
#include "Bethesda/BGSAcousticSpace.hpp"
#include "Bethesda/BGSAddonNode.hpp"
#include "Bethesda/BGSBodyPartData.hpp"
#include "Bethesda/BGSCameraPath.hpp"
#include "Bethesda/BGSCameraShot.hpp"
#include "Bethesda/BGSDebris.hpp"
#include "Bethesda/BGSDefaultObjectManager.hpp"
#include "Bethesda/BGSEncounterZone.hpp"
#include "Bethesda/BGSExplosion.hpp"
#include "Bethesda/BGSHeadPart.hpp"
#include "Bethesda/BGSIdleMarker.hpp"
#include "Bethesda/BGSImpactData.hpp"
#include "Bethesda/BGSImpactDataSet.hpp"
#include "Bethesda/BGSLightingTemplate.hpp"
#include "Bethesda/BGSListForm.hpp"
#include "Bethesda/BGSMenuIcon.hpp"
#include "Bethesda/BGSMessage.hpp"
#include "Bethesda/BGSMovableStatic.hpp"
#include "Bethesda/BGSMusicType.hpp"
#include "Bethesda/BGSNote.hpp"
#include "Bethesda/BGSPerk.hpp"
#include "Bethesda/BGSPlaceableWater.hpp"
#include "Bethesda/BGSProjectile.hpp"
#include "Bethesda/BGSRadiationStage.hpp"
#include "Bethesda/BGSRagdoll.hpp"
#include "Bethesda/BGSStaticCollection.hpp"
#include "Bethesda/BGSTalkingActivator.hpp"
#include "Bethesda/BGSTerminal.hpp"
#include "Bethesda/BGSTextureSet.hpp"
#include "Bethesda/BGSVoiceType.hpp"
#include "Bethesda/EffectSetting.hpp"
#include "Bethesda/EnchantmentItem.hpp"
#include "Bethesda/MagicItemForm.hpp"
#include "Bethesda/Script.hpp"
#include "Bethesda/SpellItem.hpp"
#include "Bethesda/TESAmmo.hpp"
#include "Bethesda/TESClass.hpp"
#include "Bethesda/TESClimate.hpp"
#include "Bethesda/TESCombatStyle.hpp"
#include "Bethesda/TESCreature.hpp"
#include "Bethesda/TESEffectShader.hpp"
#include "Bethesda/TESEyes.hpp"
#include "Bethesda/TESFaction.hpp"
#include "Bethesda/TESFurniture.hpp"
#include "Bethesda/TESGlobal.hpp"
#include "Bethesda/TESGrass.hpp"
#include "Bethesda/TESHair.hpp"
#include "Bethesda/TESIdleForm.hpp"
#include "Bethesda/TESImageSpace.hpp"
#include "Bethesda/TESKey.hpp"
#include "Bethesda/TESLandTexture.hpp"
#include "Bethesda/TESLevCharacter.hpp"
#include "Bethesda/TESLevCreature.hpp"
#include "Bethesda/TESLevItem.hpp"
#include "Bethesda/TESLoadScreen.hpp"
#include "Bethesda/TESNPC.hpp"
#include "Bethesda/TESObjectACTI.hpp"
#include "Bethesda/TESObjectANIO.hpp"
#include "Bethesda/TESObjectARMA.hpp"
#include "Bethesda/TESObjectBOOK.hpp"
#include "Bethesda/TESObjectCELL.hpp"
#include "Bethesda/TESObjectCONT.hpp"
#include "Bethesda/TESObjectDOOR.hpp"
#include "Bethesda/TESObjectLAND.hpp"
#include "Bethesda/TESObjectLIGH.hpp"
#include "Bethesda/TESObjectMISC.hpp"
#include "Bethesda/TESObjectSTAT.hpp"
#include "Bethesda/TESObjectWEAP.hpp"
#include "Bethesda/TESPackage.hpp"
#include "Bethesda/TESQuest.hpp"
#include "Bethesda/TESRace.hpp"
#include "Bethesda/TESRegion.hpp"
#include "Bethesda/TESSkill.hpp"
#include "Bethesda/TESSound.hpp"
#include "Bethesda/TESTopic.hpp"
#include "Bethesda/TESTopicInfo.hpp"
#include "Bethesda/TESWaterForm.hpp"
#include "Bethesda/TESWeather.hpp"
#include "Bethesda/TESWorldSpace.hpp"
#include "Obsidian/BGSDehydrationStage.hpp"
#include "Obsidian/BGSHungerStage.hpp"
#include "Obsidian/BGSSleepDeprevationStage.hpp"
#include "Obsidian/MediaLocationController.hpp"
#include "Obsidian/MediaSet.hpp"
#include "Obsidian/TESAmmoEffect.hpp"
#include "Obsidian/TESCaravanCard.hpp"
#include "Obsidian/TESCaravanDeck.hpp"
#include "Obsidian/TESCaravanMoney.hpp"
#include "Obsidian/TESCasino.hpp"
#include "Obsidian/TESCasinoChips.hpp"
#include "Obsidian/TESChallenge.hpp"
#include "Obsidian/TESLoadScreenType.hpp"
#include "Obsidian/TESObjectIMOD.hpp"
#include "Obsidian/TESRecipe.hpp"
#include "Obsidian/TESRecipeCategory.hpp"
#include "Obsidian/TESReputation.hpp"

class PathingLocation;
class PathingCoverLocation;
struct UnreachableLocation;
struct UnreachableCoverLocation;
class CombatProcedure;
class CombatAction;
class CombatGoal;
class TESModelTextureSwap;
class TESRegion;
class BGSSaveFormBuffer;
class BGSLoadGameBuffer;

class CellMopp : public NiRefObject {
public:
	NiTObjectArray<NiPointer<bhkRigidBody>> kRigidBodies;

	void Kill() {
		ThisCall(0x621E60, this);
	}
};

class ScriptVariable {
public:
	uint32_t			idx;		// 00
	uint32_t			pad04;		// 04
	double			data;		// 08
	uint8_t			type;		// 10
	uint8_t			pad11[3];	// 11
	uint32_t			unk14;		// 14
	BSString		name;		// 18
};

#ifdef GAME
// 68
struct CombatTarget
{
	Actor* target;
	uint32_t unk04[25];
};

// 14
struct CombatAlly
{
	Actor* ally;
	uint32_t unk04[4];
};

// 28
struct CombatActors
{
	uint32_t unk00[2]; // 00
	BSSimpleArray<CombatTarget> targets; // 08
	BSSimpleArray<CombatAlly> allies; // 18
};
// 188
class CombatController : public TESPackage
{
public:
	CombatController();
	~CombatController();

	struct Unk09C
	{
		uint32_t unk000[4]; // 000
		TESObjectWEAP* weapon1; // 010
		TESObjectWEAP* weapon2; // 014
		TESObjectWEAP* weapon3; // 018
		TESObjectWEAP* weapon4; // 01C
		uint32_t unk020; // 020
		BSSimpleArray<TESObjectWEAP> arr024; // 024
		uint32_t unk034[36]; // 034
		void* ptr0C4; // 0C4
		uint32_t unk0C8[17]; // 0C8
		BSSimpleArray<PathingCoverLocation*> arr10C; // 10C
		uint32_t unk11C[11]; // 11C
		BSSimpleArray<PathingCoverLocation*> arr148; // 148
		uint32_t unk158[3]; // 158
		BSSimpleArray<UnreachableCoverLocation*> arr164; // 164
		BSSimpleArray<UnreachableLocation*> arr174; // 174
		uint32_t unk184[15]; // 184
		Actor* actor1C0; // 1C0
		CombatController* cmbtCtrl; // 1C4
		uint32_t unk1C8[22]; // 1C8
	};

	CombatActors* combatActors; // 080
	CombatProcedure* combatProcedure1; // 084
	CombatProcedure* combatProcedure2; // 088
	BSSimpleArray<CombatProcedure*> combatProcedures; // 08C
	Unk09C* struct09C; // 09C
	void* ptr0A0; // 0A0
	uint32_t unk0A4; // 0A4
	CombatAction* combatAction; // 0A8
	CombatGoal* combatGoal; // 0AC
	uint32_t unk0B0; // 0B0
	float flt0B4[2]; // 0B4
	Actor* packageOwner; // 0BC
	Actor* packageTarget; // 0C0
	uint32_t unk0C4[2]; // 0C4
	float flt0CC; // 0CC
	float flt0D0; // 0D0
	uint8_t byte0D4; // 0D4
	uint8_t byte0D5; // 0D5
	uint8_t pad0D6[2]; // 0D6
	float flt0D8; // 0D8
	float flt0DC; // 0DC
	float flt0E0; // 0E0
	uint32_t unk0E4[3]; // 0E4
	TESObjectWEAP* weapon; // 0F0
	TESCombatStyle* combatStyle; // 0F4
	uint32_t unk0F8[11]; // 0F8
	uint8_t byte124; // 124
	bool stopCombat; // 125
	uint8_t byte126; // 126
	uint8_t byte127; // 127
	uint32_t unk128[8]; // 128
	float flt148; // 148
	uint32_t unk14C[15]; // 14C
};
static_assert(sizeof(CombatController) == 0x188);
#endif

extern TESForm* __fastcall GetTESForm(const TESForm* apForm);