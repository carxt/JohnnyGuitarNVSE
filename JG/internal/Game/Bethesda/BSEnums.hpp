#pragma once

#pragma region Forms

using FormID	= uint32_t;
using RefID		= uint32_t;

struct _FormType {
	enum Type : uint32_t {
		NONE = 0,
		TES4,
		Group,
		GameSetting,
		BGSTextureSet,
		BGSMenuIcon,
		TESGlobal,
		TESClass,
		TESFaction,
		BGSHeadPart,
		TESHair,
		TESEyes,
		TESRace,
		TESSound,
		BGSAcousticSpace,
		TESSkill,
		EffectSetting,
		Script,
		TESLandTexture,
		EnchantmentItem,
		SpellItem,
		TESObjectACTI,
		BGSTalkingActivator,
		BGSTerminal,
		TESObjectARMO,
		TESObjectBOOK,
		TESObjectCLOT,
		TESObjectCONT,
		TESObjectDOOR,
		IngredientItem,
		TESObjectLIGH,
		TESObjectMISC,
		TESObjectSTAT,
		BGSStaticCollection,
		BGSMovableStatic,
		BGSPlaceableWater,
		TESGrass,
		TESObjectTREE,
		TESFlora,
		TESFurniture,
		TESObjectWEAP,
		TESAmmo,
		TESNPC,
		TESCreature,
		TESLevCreature,
		TESLevCharacter,
		TESKey,
		AlchemyItem,
		BGSIdleMarker,
		BGSNote,
		BGSConstructibleObject,
		BGSProjectile,
		TESLevItem,
		TESWeather,
		TESClimate,
		TESRegion,
		NavMeshInfoMap,
		TESObjectCELL,
		TESObjectREFR,
		Character,
		Creature,
		MissileProjectile,
		GrenadeProjectile,
		BeamProjectile,
		FlameProjectile,
		TESWorldSpace,
		TESObjectLAND,
		NavMesh,
		TLOD,
		TESTopic,
		TESTopicInfo,
		TESQuest,
		TESIdleForm,
		TESPackage,
		TESCombatStyle,
		TESLoadScreen,
		TESLevSpell,
		TESObjectANIO,
		TESWaterForm,
		TESEffectShader,
		TOFT,
		BGSExplosion,
		BGSDebris,
		TESImageSpace,
		TESImageSpaceModifier,
		BGSListForm,
		BGSPerk,
		BGSBodyPartData,
		BGSAddonNode,
		ActorValueInfo,
		BGSRadiationStage,
		BGSCameraShot,
		BGSCameraPath,
		BGSVoiceType,
		BGSImpactData,
		BGSImpactDataSet,
		TESObjectARMA,
		BGSEncounterZone,
		BGSMessage,
		BGSRagdoll,
		BGSDefaultObjectManager,
		BGSLightingTemplate,
		BGSMusicType,
		TESObjectIMOD,
		TESReputation,
		ContinuousBeamProjectile,
		TESRecipe,
		TESRecipeCategory,
		TESCasinoChips,
		TESCasino,
		TESLoadScreenType,
		MediaSet,
		MediaLocationController,
		TESChallenge,
		TESAmmoEffect,
		TESCaravanCard,
		TESCaravanMoney,
		TESCaravanDeck,
		BGSDehydrationStage,
		BGSHungerStage,
		BGSSleepDeprevationStage,
		COUNT
	};
};
using FORM_TYPE = _FormType::Type;

#define TESFORM_TYPE(data) static constexpr FORM_TYPE _TYPE = FORM_TYPE::data

#pragma endregion

#pragma region ExtraData

struct _ExtraDataType {
	enum Type : uint8_t {
		NONE							= 0,
		ExtraHavok						= 1, // No copy
		ExtraCell3D						= 2, // No copy
		ExtraCellWaterType				= 3,
		ExtraRegionList					= 4, // No copy
		ExtraSeenData					= 5,
		ExtraEditorID					= 6,
		ExtraCellMusicType				= 7,
		ExtraCellClimate				= 8,
		ExtraProcessMiddleLow			= 9,
		ExtraCellCanopyShadowMask		= 10, // No copy
		ExtraDetachTime					= 11, 
		ExtraPersistentCell				= 12,
		ExtraScript						= 13,
		ExtraAction						= 14,
		ExtraStartingPosition			= 15, // No copy
		ExtraAnim						= 16, // No copy
		ExtraBiped						= 17, // GECK only, no copy
		ExtraUsedMarkers				= 18,
		ExtraDistantData				= 19,
		ExtraRagDollData				= 20,
		ExtraContainerChanges			= 21, // No copy
		ExtraWorn						= 22,
		ExtraWornLeft					= 23,
		ExtraPackageStartLocation		= 24,
		ExtraPackage					= 25,
		ExtraTresPassPackage			= 26,
		ExtraRunOncePacks				= 27,
		ExtraReferencePointer			= 28,
		ExtraFollower					= 29,
		ExtraLevCreaModifier			= 30,
		ExtraGhost						= 31,
		ExtraOriginalReference			= 32,
		ExtraOwnership					= 33,
		ExtraGlobal						= 34,
		ExtraRank						= 35,
		ExtraCount						= 36,
		ExtraHealth						= 37,
		ExtraUses						= 38,
		ExtraTimeLeft					= 39,
		ExtraCharge						= 40,
		ExtraLight						= 41, // No copy
		ExtraLock						= 42,
		ExtraTeleport					= 43,
		ExtraMapMarker					= 44,
		ExtraAnimSave					= 45,
		ExtraLeveledCreature			= 46,
		ExtraLeveledItem				= 47,
		ExtraScale						= 48,
		ExtraSeed						= 49,
		NonActorMagicCaster				= 50,
		NonActorMagicTarget				= 51,
		ExtraMasterFileCell				= 52, // GECK only, no copy
		ExtraPlayerCrimeList			= 53,
		//								  54,
		ExtraEnableStateParent			= 55,
		ExtraEnableStateChildren		= 56,
		ExtraItemDropper				= 57,
		ExtraDroppedItemList			= 58,
		ExtraRandomTeleportMarker		= 59,
		ExtraMerchantContainer			= 60,
		ExtraSavedHavokData				= 61,
		ExtraCannotWear					= 62,
		ExtraPoison						= 63,
		ExtraMagicLight					= 64, // Oblivion leftover, unused, no copy
		ExtraLastFinishedSequence		= 65,
		ExtraSavedAnimation				= 66,
		ExtraNorthRotation				= 67,
		ExtraXTarget					= 68,
		ExtraFriendHits					= 69,
		ExtraHeadingTarget				= 70,
		ExtraBoundArmor					= 71, // Oblivion leftover, unused
		ExtraRefractionProperty			= 72,
		ExtraStartingWorldOrCell		= 73,
		ExtraHotkey						= 74,
		ExtraEditorRef3DData			= 75, // GECK only, no copy
		ExtraEditorRefMoveData			= 76, // GECK only
		ExtraInfoGeneralTopic			= 77,
		ExtraHasNoRumors				= 78,
		ExtraSound						= 79,
		ExtraTerminalState				= 80,
		ExtraLinkedRef					= 81,
		ExtraLinkedRefChildren			= 82, // No copy
		ExtraActivateRef				= 83,
		ExtraActivateRefChildren		= 84, // No copy
		ExtraTalkingActor				= 85, // No copy
		ExtraObjectHealth				= 86,
		ExtraDecalRefs					= 87,
		ExtraDecalTargets				= 88, // GECK only, no copy
		ExtraCellImageSpace				= 89,
		ExtraNavMeshPortal				= 90,
		ExtraModelSwap					= 91,
		ExtraRadius						= 92,
		ExtraRadiation					= 93,
		ExtraFactionChanges				= 94,
		ExtraDismemberedLimbs			= 95,
		ExtraActorCause					= 96,
		ExtraMultiBound					= 97,
		ExtraMultiBoundData				= 98,
		ExtraMultiBoundRef				= 99,
		ExtraCellEnviroType				= 100, // Oblivion leftover, unused
		ExtraReflectedRefs				= 101,
		ExtraReflectorRefs				= 102,
		ExtraEmittanceSource			= 103,
		ExtraRadioData					= 104,
		ExtraCombatStyle				= 105,
		ExtraLinkColorPair				= 106, // GECK only
		ExtraPrimitive					= 107,
		ExtraOpenCloseActivateRef		= 108,
		ExtraAnimNoteReceiver			= 109,
		ExtraAmmo						= 110,
		ExtraPatrolRefData				= 111,
		ExtraPackageData				= 112,
		ExtraOcclusionPlane				= 113,
		ExtraCollisionData				= 114,
		ExtraSayTopicInfoOnceADay		= 115,
		ExtraEncounterZone				= 116,
		ExtraSayToTopicInfo				= 117,
		ExtraOcclusionPlaneRefData		= 118,
		ExtraPortalRefData				= 119,
		ExtraPortal						= 120,
		ExtraRoom						= 121,
		ExtraHealthPerc					= 122,
		ExtraRoomRefData				= 123,
		ExtraGuardedRefData				= 124,
		ExtraCreatureAwakeSound			= 125,
		ExtraWaterZoneMap				= 126,
		//								  127,
		ExtraIgnoredBySandbox			= 128,
		ExtraCellAcousticSpace			= 129,
		ExtraReservedMarkers			= 130,
		ExtraWeaponIdleSound			= 131,
		ExtraWaterLightRefs				= 132,
		ExtraLitWaterRefs				= 133,
		ExtraWeaponAttackSound			= 134,
		ExtraActivateLoopSound			= 135,
		ExtraPatrolRefInUseData			= 136,
		ExtraAshPileRef					= 137,
		ExtraCreatureMovementSound		= 138,
		ExtraFollowerSwimBreadcrumbs	= 139,
		ExtraCellImpactSwap				= 140,
		ExtraWeaponModFlags				= 141,
		ExtraModdingItem				= 142,
		ExtraSecuritronFace				= 143,
		ExtraAudioMarker				= 144,
		ExtraAudioBuoyMarker			= 145,
		ExtraSpecialRenderFlags			= 146,
		COUNT,

		// GECK-specific extra data for windows
#ifdef EDITOR
		DialogExtraParam				= 0,
		DialogExtraLocalCopy			= 1,
		DialogExtraColorControl			= 2,
		DialogExtraSubWindow			= 4,
		DialogExtraCurrCondItem			= 5,
		DialogExtraWorkingData			= 6,
		DialogExtraFactionData			= 7,
		DialogExtraPopupMenu			= 8,
		DialogExtraRefSelectControl		= 9,
		DialogExtraReactionData			= 11,
		DialogExtraPreviewControl		= 12,
		DialogExtraFreeformFaceControl	= 13,
		DialogExtraDialogData			= 14,
		DialogExtraNotifyInfo			= 15,
		DialogExtraQuestStageData		= 16,
		DialogExtraTimer				= 17,
		DialogExtraQuestFilter			= 18,
		DialogExtraRects				= 19,
#endif
	};
};
using EXTRA_DATA_TYPE = _ExtraDataType::Type;

#define BSEXTRA_TYPE(data) static constexpr EXTRA_DATA_TYPE _TYPE = EXTRA_DATA_TYPE::data;

#pragma endregion

#pragma region AI

struct _ProcessType {
	enum Type {
		INVALID			= -1,
		HIGH			= 0,
		MIDDLE_HIGH		= 1,
		MIDDLE_LOW		= 2,
		LOW				= 3,
		COUNT,
	};
};
using PROCESS_TYPE = _ProcessType::Type;
using PROCESS_LEVEL = _ProcessType::Type;

struct _Confidence {
	enum Type : uint8_t {
		COWARDLY	= 0,
		CAUTIOUS	= 1,
		AVERAGE		= 2,
		BRAVE		= 3,
		FOOLHARDY	= 4,
		COUNT,
	};
};
using CONFIDENCE = _Confidence::Type;

struct _SitSleepState {
	enum State : uint32_t {
		NORMAL					= 0,
		LOAD_SIT_IDLE			= 1,
		WANT_TO_SIT				= 2,
		WAITING_FOR_SIT_ANIM	= 3,
		SITTING					= 4,
		WANT_TO_STAND			= 5,
		LOADING_SLEEP_IDLE		= 6,
		WANT_TO_SLEEP			= 7,
		WAITING_FOR_SLEEP_ANIM	= 8,
		SLEEPING				= 9,
		WANT_TO_WAKE			= 10,
	};
};
using SIT_SLEEP_STATE = _SitSleepState::State;

struct _LifeState {
	enum State {
		ALIVE			= 0,
		DYING			= 1,
		DEAD			= 2,
		UNCONSCIOUS		= 3,
		REANIMATE		= 4,
		RESTRAINED		= 5,
		ESSENTIAL_DOWN	= 6,
	};
};
using ACTOR_LIFE_STATE = _LifeState::State;

struct _CriticalStage {
	enum Stage {
		NONE				= 0,
		GOO_START			= 1,
		GOO_END				= 2,
		DISINTEGRATE_START	= 3,
		DISINTEGRATE_END	= 4,
		COUNT				= 5,
	};
};
using ACTOR_CRITICAL_STAGE = _CriticalStage::Stage;

struct _FightReaction {
	enum Type : uint32_t {
		NEUTRAL	= 0,
		ENEMY	= 1,
		ALLY	= 2,
		FRIEND	= 3,
		COUNT,
	};
};
using FIGHT_REACTION = _FightReaction::Type;

struct _SkillSpecialization {
	enum Type {
		NONE	= -1,
		COMBAT	= 0,
		MAGIC	= 1,
		STEALTH	= 2,
		COUNT
	};
};
using SKILL_SPECIALIZATION = _SkillSpecialization::Type;

struct ALIGN4 _ServiceFlags {
	enum Flags : uint32_t {
		WEAPONS		= 1u << 0,
		ARMOR		= 1u << 1,
		ALCOHOL		= 1u << 2,
		BOOKS		= 1u << 3,
		FOOD		= 1u << 4,
		CHEMS		= 1u << 5,
		STIMPAKS	= 1u << 6,
		LIGHTS		= 1u << 7,
		APPARATUS	= 1u << 8,

		MISC		= 1u << 10,
		SPELLS		= 1u << 11,
		MAGIC_ITEMS	= 1u << 12,
		POTIONS		= 1u << 13,
		TRAINING	= 1u << 14,

		RECHARGE	= 1u << 16,
		REPAIR		= 1u << 17,
	};

	bool bWeapons		: 1;
	bool bArmor			: 1;
	bool bAlcohol		: 1;
	bool bBooks			: 1;
	bool bFood			: 1;
	bool bChems			: 1;
	bool bStimpaks		: 1;
	bool bLights		: 1;
	bool bApparatus		: 1;
	bool 				: 1;
	bool bMisc			: 1;
	bool bSpells		: 1;
	bool bMagicItems	: 1;
	bool bPotions		: 1;
	bool bTraining		: 1;
	bool 				: 1;
	bool bRecharge		: 1;
	bool bRepair		: 1;
};
using SERVICE_FLAGS = _ServiceFlags::Flags;

#pragma endregion

#pragma region Packages

struct _PackageLocationType {
	enum Type {
		NONE				= -1,
		REFERENCE			= 0,
		CELL				= 1,
		CURRENT_LOCATION	= 2,
		EDITOR_LOCATION		= 3,
		OBJECT				= 4,
		TYPE				= 5,
		LINKED_REFERENCE	= 6,
		COUNT,
	};
};
using PACKAGE_LOCATION_TYPE = _PackageLocationType::Type;

struct _PackageTargetType {
	enum Type {
		NONE			= -1,
		REFERENCE		= 0,
		OBJECT			= 1,
		TYPE			= 2,
		LINKEDREF		= 3,
	};
};
using PACKAGE_TARGET_TYPE = _PackageTargetType::Type;

struct _PackageObjectType {
	enum Type {
		NONE = 0,
		ACTIVATOR,
		ARMOR,
		BOOK,
		CLOTHING_OLD,
		CONTAINER,
		DOOR,
		INGREDIENT,
		LIGHT,
		MISC,
		FLORA,
		FURNITURE,
		WEAPON,
		AMMO,
		NPC,
		CREATURE,
		KEY,
		ALCHEMY,
		FOOD,
		CLOTHING,
		WEAR,
		WEAPON_RANGED,
		WEAPON_MELEE,
		WEAPON_NONE,
		SPELL,
		SPELL_RANGED,
		SPELL_TOUCH,
		SPELL_SELF,
		ACTOR,
		COUNT,
	};
};
using PACKAGE_OBJECT_TYPE = _PackageObjectType::Type;

struct _PackageType {
	enum Type {
		NONE						= -1,
		EXPLORE						= 0,
		FOLLOW						= 1,
		ESCORT						= 2,
		EAT							= 3,
		SLEEP						= 4,
		WANDER						= 5,
		TRAVEL						= 6,
		ACCOMPANY					= 7,
		USE_ITEM_AT					= 8,
		AMBUSH						= 9,
		FLEE_NON_COMBAT				= 10,
		CAST_MAGIC					= 11,
		SANDBOX						= 12,
		PATROL						= 13,
		GUARD						= 14,
		DIALOGUE					= 15,
		USE_WEAPON					= 16,
		FIND						= 17,
		COMBAT						= 18,
		COMBAT_LOW					= 19,
		ACTIVATE					= 20,
		ALARM						= 21,
		FLEE						= 22,
		TRESPASS					= 23,
		SPECTATOR					= 24,
		REACT_TO_DEAD				= 25,
		GET_UP						= 26,
		DO_NOTHING					= 27,
		IN_GAME_DIALOGUE			= 28,
		SURFACE						= 29,
		SEARCH_FOR_ATTACKER			= 30,
		AVOID_RADIATION				= 31,
		REACT_TO_DESTROYED_OBJECT	= 32,
		REACT_TO_GRENADE_OR_MINE	= 33,
		STEAL_WARNING				= 34,
		PICKPOCKET_WARNING			= 35,
		MOVEMENT_BLOCKED			= 36,
		SANDMAN						= 37,
		CANNIBAL					= 38,
		BACKUP						= 39,
		COUNT,
	};
};
using PACKAGE_TYPE = _PackageType::Type;

struct _PackageProcedureType {
	enum Type {
		NONE					= -1,
		EXPLORE_TRAVEL			= 0,
		EXPLORE_WANDER			= 1,
		EXPLORE_ACTIVATE		= 2,
		EXPLORE_ACQUIRE			= 3,
		SLEEP					= 4,
		EAT						= 5,
		FOLLOW_WITH_ESCORT		= 6,
		AMBUSH_FOLLOW			= 7,
		ESCORT_ACTOR			= 8,
		ESCORT_OBJECT			= 9,
		DIALOGUE				= 10,
		ALARM					= 11,
		COMBAT					= 12,
		ACTIVATE				= 13,
		GREET					= 14,
		OBSERVE_COMBAT			= 15,
		OBSERVE_DIALOGUE		= 16,
		GREET_DEAD				= 17,
		PURSUE_COMBAT			= 18,
		FLEE					= 19,
		TRESPASS				= 20,
		GET_UP					= 21,
		EXPLORE_NPC				= 22,
		MOUNT					= 23,
		DISMOUNT				= 24,
		DO_NOTHING				= 25,
		EXPLORE_ACQUIRE_GENERIC	= 26,
		ACCOMPANY				= 27,
		USEITEMAT				= 28,
		VAMPIRE_FEED			= 29,
		AMBUSH					= 30,
		SURFACE					= 31,
		FLEE_NON_COMBAT			= 32,
		SEARCH					= 33,
		CLEAR_MOUNT_POSITION	= 34,
		SUMMON_CREATURE_DEFEND	= 35,
		AVOID_RADIATION			= 36,
		SANDBOX					= 37,
		PATROL					= 38,
		BUMP_REACTION			= 39,
		GRENADE_MINE_REACTION	= 40,
		GUARD					= 41,
		STEAL_WARN				= 42,
		PICKPOCKET_WARN			= 43,
		USEWEAPON				= 44,
		FOLLOW_WITHOUT_ESCORT	= 45,
		MOVEMENT_BLOCKED		= 46,
		CANNIBAL				= 47,
		BACKUP					= 48,
		COUNT,
	};
};
using PACKAGE_PROCEDURE_TYPE = _PackageProcedureType::Type;

struct _Procedure {
	enum Type {
		NONE						= -1,
		TRAVEL						= 0,
		WANDER						= 1,
		ACTIVATE					= 2,
		ACQUIRE						= 3,
		SLEEP						= 4,
		EAT							= 5,
		FOLLOW						= 6,
		ESCORT						= 7,
		ALARM						= 8,
		COMBAT						= 9,
		FLEE						= 10,
		YIELD						= 11,
		DIALOGUE					= 12,
		WAIT						= 13,
		TRAVEL_TARGET				= 14,
		PURSUE						= 15,
		GREET						= 16,
		CREATE_FOLLOW				= 17,
		OBSERVE_COMBAT				= 18,
		OBSERVE_DIALOGUE			= 19,
		GREET_DEAD					= 20,
		WARN						= 21,
		GET_UP						= 22,
		MOUNT_HORSE					= 23,
		DISMOUNT_HORSE				= 24,
		DO_NOTHING					= 25,
		NOTIFY						= 26,
		ACCOMPANY					= 27,
		USE_ITEM_AT					= 28,
		FEED						= 29,
		AMBUSH_WAIT					= 30,
		SURFACE						= 31,
		WAIT_FOR_SPELL				= 32,
		CHOOSE_CAST					= 33,
		FLEE_NON_COMBAT				= 34,
		REMOVE_WORN_ITEMS			= 35,
		SEARCH						= 36,
		CLEAR_MOUNT_POSITION		= 37,
		SUMMON_CREATURE_DEFEND		= 38,
		AVOID_RADIATION				= 39,
		UNEQUIP_ARMOR				= 40,
		TAKE_BACK_ITEM				= 41,
		SANDBOX						= 42,
		USE_IDLE_MARKER				= 43,
		PATROL						= 44,
		EXPLOSION_REACTION			= 45,
		GRENADE_MINE_PICKUP_THROW	= 46,
		GUARD						= 47,
		ALERT_SEARCH				= 48,
		DIALOGUE_ACTIVATE			= 49,
		USE_WEAPON					= 50,
		MOVEMENT_BLOCKED			= 51,
		CANNIBAL_FEED				= 52,
		BACK_UP						= 53,
		DONE						= 54,
		COUNT						= 54
	};
};
using PROCEDURE = _Procedure::Type;

struct _CrimeType {
	enum Type {
		NONE		= -1,
		STEAL		= 0,
		PICKPOCKET	= 1,
		TRESPASS	= 2,
		ATTACK		= 3,
		MURDER		= 4,
		COUNT,
	};
};
using CRIME_TYPE = _CrimeType::Type;

#pragma endregion

#pragma region Animations

struct _AnimationAction {
	enum Action {
		NONE = -1,
		EQUIP_WEAPON,
		UNEQUIP_WEAPON,
		ATTACK,
		ATTACK_EJECT,
		ATTACK_FOLLOW_THROUGH,
		ATTACK_THROW,
		ATTACK_THROW_ATTACH,
		BLOCK,
		RECOIL,
		RELOAD,
		STAGGER,
		DODGE,
		LOWER_BODY_ANIM,
		SPECIAL_IDLE,
		SCRIPT_ANIMATION,
		RELOAD_LOOP_START,
		RELOAD_LOOP_END,
		RELOAD_LOOP,
		COUNT,
	};
};
using ANIMATION_ACTION = _AnimationAction::Action;

struct _AnimationState {
	enum State {
		NO_ANIM				= -1,
		NONE				= 0,
		PLAYING				= 1,
		GRABBING			= 2,
		FINISHING_PLAYING	= 3,
	};
};
using ANIMATION_STATE = _AnimationState::State;

struct _AnimGroupMove {
	enum Move : uint16_t {
		NONE	= 0,
		WALK	= 0,
		SNEAK	= 1,
		SWIM	= 2,
		FLY		= 3,
		COUNT,
	};
};
using ANIM_GROUP_MOVE = _AnimGroupMove::Move;

struct _AnimGroupWeapon {
	enum Weapon : uint16_t {
		NONE					= 0,
		HAND_TO_HAND			= 1,
		ONE_HAND_MELEE			= 2,
		TWO_HAND_MELEE			= 3,
		ONE_HAND_PISTOL			= 4,
		TWO_HAND_RIFLE			= 5,
		TWO_HAND_AUTOMATIC		= 6,
		TWO_HAND_HANDLE			= 7,
		TWO_HAND_LAUNCHER		= 8,
		ONE_HAND_GRENADE		= 9,
		ONE_HAND_MINE			= 10,
		ONE_HAND_LUNCHBOX_MINE	= 11,
		COUNT,
	};
};
using ANIM_GROUP_WEAPON = _AnimGroupWeapon::Weapon;

struct _AnimGroup {
	enum Group  {
		NONE = -1,

		IDLE = 0,
		DYNAMIC_IDLE,
		SPECIAL_IDLE,

		MOVE_FORWARD,
		MOVE_BACK,
		MOVE_LEFT,
		MOVE_RIGHT,
		FAST_FORWARD,
		FAST_BACK,
		FAST_LEFT,
		FAST_RIGHT,
		DODGE_FORWARD,
		DODGE_BACK,
		DODGE_LEFT,
		DODGE_RIGHT,
		TURN_LEFT,
		TURN_RIGHT,
		
		_MOVEMENT_START = MOVE_FORWARD,
		_MOVEMENT_END = TURN_RIGHT,

		AIM,
		AIM_UP,
		AIM_DOWN,
		AIM_IS,
		AIM_IS_UP,
		AIM_IS_DOWN,

		_AIM_START	= AIM,
		_AIM_END	= AIM_IS_DOWN,

		HOLSTER,
		EQUIP,
		UNEQUIP,
		ATTACK_LEFT,
		ATTACK_LEFT_UP,
		ATTACK_LEFT_DOWN,
		ATTACK_LEFT_IS,
		ATTACK_LEFT_IS_UP,
		ATTACK_LEFT_IS_DOWN,
		ATTACK_RIGHT,
		ATTACK_RIGHT_UP,
		ATTACK_RIGHT_DOWN,
		ATTACK_RIGHT_IS,
		ATTACK_RIGHT_IS_UP,
		ATTACK_RIGHT_IS_DOWN,
		ATTACK_3,
		ATTACK_3_UP,
		ATTACK_3_DOWN,
		ATTACK_3_IS,
		ATTACK_3_IS_UP,
		ATTACK_3_IS_DOWN,
		ATTACK_4,
		ATTACK_4_UP,
		ATTACK_4_DOWN,
		ATTACK_4_IS,
		ATTACK_4_IS_UP,
		ATTACK_4_IS_DOWN,
		ATTACK_5,
		ATTACK_5_UP,
		ATTACK_5_DOWN,
		ATTACK_5_IS,
		ATTACK_5_IS_UP,
		ATTACK_5_IS_DOWN,
		ATTACK_6,
		ATTACK_6_UP,
		ATTACK_6_DOWN,
		ATTACK_6_IS,
		ATTACK_6_IS_UP,
		ATTACK_6_IS_DOWN,
		ATTACK_7,
		ATTACK_7_UP,
		ATTACK_7_DOWN,
		ATTACK_7_IS,
		ATTACK_7_IS_UP,
		ATTACK_7_IS_DOWN,
		ATTACK_8,
		ATTACK_8_UP,
		ATTACK_8_DOWN,
		ATTACK_8_IS,
		ATTACK_8_IS_UP,
		ATTACK_8_IS_DOWN,
		ATTACK_LOOP,
		ATTACK_LOOP_UP,
		ATTACK_LOOP_DOWN,
		ATTACK_LOOP_IS,
		ATTACK_LOOP_IS_UP,
		ATTACK_LOOP_IS_DOWN,
		ATTACK_SPIN,
		ATTACK_SPIN_UP,
		ATTACK_SPIN_DOWN,
		ATTACK_SPIN_IS,
		ATTACK_SPIN_IS_UP,
		ATTACK_SPIN_IS_DOWN,
		ATTACK_SPIN_2,
		ATTACK_SPIN_2_UP,
		ATTACK_SPIN_2_DOWN,
		ATTACK_SPIN_2_IS,
		ATTACK_SPIN_2_IS_UP,
		ATTACK_SPIN_2_IS_DOWN,
		ATTACK_POWER,
		ATTACK_FORWARD_POWER,
		ATTACK_BACK_POWER,
		ATTACK_LEFT_POWER,
		ATTACK_RIGHT_POWER,
		ATTACK_CUSTOM_1_POWER,
		ATTACK_CUSTOM_2_POWER,
		ATTACK_CUSTOM_3_POWER,
		ATTACK_CUSTOM_4_POWER,
		ATTACK_CUSTOM_5_POWER,
		PLACE_MINE,
		PLACE_MINE_UP,
		PLACE_MINE_DOWN,
		PLACE_MINE_IS,
		PLACE_MINE_IS_UP,
		PLACE_MINE_IS_DOWN,
		PLACE_MINE_2,
		PLACE_MINE_2_UP,
		PLACE_MINE_2_DOWN,
		PLACE_MINE_2_IS,
		PLACE_MINE_2_IS_UP,
		PLACE_MINE_2_IS_DOWN,
		ATTACK_THROW,
		ATTACK_THROW_UP,
		ATTACK_THROW_DOWN,
		ATTACK_THROW_IS,
		ATTACK_THROW_IS_UP,
		ATTACK_THROW_IS_DOWN,
		ATTACK_THROW_2,
		ATTACK_THROW_2_UP,
		ATTACK_THROW_2_DOWN,
		ATTACK_THROW_2_IS,
		ATTACK_THROW_2_IS_UP,
		ATTACK_THROW_2_IS_DOWN,
		ATTACK_THROW_3,
		ATTACK_THROW_3_UP,
		ATTACK_THROW_3_DOWN,
		ATTACK_THROW_3_IS,
		ATTACK_THROW_3_IS_UP,
		ATTACK_THROW_3_IS_DOWN,
		ATTACK_THROW_4,
		ATTACK_THROW_4_UP,
		ATTACK_THROW_4_DOWN,
		ATTACK_THROW_4_IS,
		ATTACK_THROW_4_IS_UP,
		ATTACK_THROW_4_IS_DOWN,
		ATTACK_THROW_5,
		ATTACK_THROW_5_UP,
		ATTACK_THROW_5_DOWN,
		ATTACK_THROW_5_IS,
		ATTACK_THROW_5_IS_UP,
		ATTACK_THROW_5_IS_DOWN,
		ATTACK_9,
		ATTACK_9_UP,
		ATTACK_9_DOWN,
		ATTACK_9_IS,
		ATTACK_9_IS_UP,
		ATTACK_9_IS_DOWN,
		ATTACK_THROW_6,
		ATTACK_THROW_6_UP,
		ATTACK_THROW_6_DOWN,
		ATTACK_THROW_6_IS,
		ATTACK_THROW_6_IS_UP,
		ATTACK_THROW_6_IS_DOWN,
		ATTACK_THROW_7,
		ATTACK_THROW_7_UP,
		ATTACK_THROW_7_DOWN,
		ATTACK_THROW_7_IS,
		ATTACK_THROW_7_IS_UP,
		ATTACK_THROW_7_IS_DOWN,
		ATTACK_THROW_8,
		ATTACK_THROW_8_UP,
		ATTACK_THROW_8_DOWN,
		ATTACK_THROW_8_IS,
		ATTACK_THROW_8_IS_UP,
		ATTACK_THROW_8_IS_DOWN,
		COUNTER_ATTACK,

		_WEAPONS_START	= EQUIP,
		_WEAPONS_END	= COUNTER_ATTACK,

		STOMP,
		BLOCK_IDLE,
		BLOCK_HIT,
		RECOIL,

		RELOAD_W_START,
		RELOAD_X_START,
		RELOAD_Y_START,
		RELOAD_Z_START,
		RELOAD_A,
		RELOAD_B,
		RELOAD_C,
		RELOAD_D,
		RELOAD_E,
		RELOAD_F,
		RELOAD_G,
		RELOAD_H,
		RELOAD_I,
		RELOAD_J,
		RELOAD_K,
		RELOAD_L,
		RELOAD_M,
		RELOAD_N,
		RELOAD_O,
		RELOAD_P,
		RELOAD_Q,
		RELOAD_R,
		RELOAD_S,
		RELOAD_W,
		RELOAD_X,
		RELOAD_Y,
		RELOAD_Z,

		_RELOAD_START			= RELOAD_A,
		_LOOPING_RELOAD_START	= RELOAD_W,
		_RELOAD_END				= RELOAD_Z,

		JAM_A,
		JAM_B,
		JAM_C,
		JAM_D,
		JAM_E,
		JAM_F,
		JAM_G,
		JAM_H,
		JAM_I,
		JAM_J,
		JAM_K,
		JAM_L,
		JAM_M,
		JAM_N,
		JAM_O,
		JAM_P,
		JAM_Q,
		JAM_R,
		JAM_S,
		JAM_W,
		JAM_X,
		JAM_Y,
		JAM_Z,

		_WEAPON_JAM_START	= JAM_A,
		_WEAPON_JAM_END		= JAM_Z,

		STAGGER,
		DEATH,
		TALKING,
		PIPBOY,
		
		JUMP_START,
		JUMP_LOOP,
		JUMP_LAND,

		HAND_GRIP_1,
		HAND_GRIP_2,
		HAND_GRIP_3,
		HAND_GRIP_4,
		HAND_GRIP_5,
		HAND_GRIP_6,
		
		JUMP_LOOP_FORWARD,
		JUMP_LOOP_BACKWARD,
		JUMP_LOOP_LEFT,
		JUMP_LOOP_RIGHT,
		
		PIPBOY_CHILD,
		
		JUMP_LAND_FORWARD,
		JUMP_LAND_BACKWARD,
		JUMP_LAND_LEFT,
		JUMP_LAND_RIGHT,

		COUNT,
	};
};
using ANIM_GROUP_TYPE = _AnimGroup::Group;

struct _AnimGroupAction {
	enum Action {
		NONE					= -1,
		COUNT					= 5,

		START					= 0,
		STOP					= 1,

		LOOP_START				= 0,
		LOOP_STOP				= 1,

		SPECIAL_IDLE_START		= 0,
		SPECIAL_IDLE_LOOP_START	= 1,
		SPECIAL_IDLE_LOOP_STOP	= 2,
		SPECIAL_IDLE_STOP		= 3,

		LOOPING_RELOAD_START	= 0,
		LOOPING_RELOAD_LOOP		= 1,
		LOOPING_RELOAD_STOP		= 2,

		ATTACK_START			= 0,
		ATTACK_HIT				= 1,
		ATTACK_EJECT			= 2,
		ATTACK_POWER_STOP		= 2,
		ATTACK_SWITCH			= 3,
		ATTACK_STOP				= 4,

		ATTACK_MINE_START		= 0,
		ATTACK_MINE_RELEASE		= 1,
		ATTACK_MINE_ATTACH		= 2,
		ATTACK_MINE_STOP		= 3,

		ATTACK_SPIN_START		= 0,
		ATTACK_SPIN_FIRE		= 1,
		ATTACK_SPIN_LOOP		= 2,
		ATTACK_SPIN_STOP		= 3,

		ATTACK_THROW_START		= 0,
		ATTACK_THROW_HOLD		= 1,
		ATTACK_THROW_RELEASE	= 2,
		ATTACK_THROW_ATTACH		= 3,
		ATTACK_THROW_STOP		= 4,

		BLOCK_START				= 0,
		BLOCK_ATTACK			= 1,
		BLOCK_STOP				= 2,

		EQUIP_START				= 0,
		EQUIP_ATTACH			= 1,
		EQUIP_STOP				= 2,

		UNEQUIP_START			= 0,
		UNEQUIP_DETACH			= 1,
		UNEQUIP_STOP			= 2,

		CAST_START				= 0,
		CAST_HIT				= 1,
		CAST_STOP				= 2,
	};
};
using ANIM_GROUP_ACTION = _AnimGroupAction::Action;

struct _AnimationGroupActionType {
	enum Type : uint32_t {
		START_STOP,
		LOOP,
		SPECIAL_IDLE,
		EQUIP,
		UNEQUIP,
		ATTACK,
		ATTACK_POWER,
		ATTACK_THROW,
		ATTACK_THROW_ATTACH,
		ATTACK_SPIN,
		COUNT
	};
};
using ANIM_GROUP_ACTION_TYPE = _AnimationGroupActionType::Type;

struct _AnimationGroupSection {
	enum Section : int32_t {
		NONE			= -1,
		IDLE			= 0,
		MOVEMENT		= 1,
		LEFT_ARM		= 2,
		TALKING			= 3,
		WEAPON			= 4,
		WEAPON_UP		= 5,
		WEAPON_DOWN		= 6,
		SPECIAL_IDLE	= 7,
		COUNT			= 8,
		WHOLE_BODY		= 20,
		UPPER_BODY		= 21,
		TOTAL_COUNT,
		SKIP_ALL_BUT_SPECIAL_IDLE = 23,
	};
};
using ANIM_GROUP_SECTION = _AnimationGroupSection::Section;

struct _AnimationActionFlags {
	enum Action : uint32_t {
		NORMAL			= 0,
		IMMEDIATE_START = 1,
		IMMEDIATE_LOOP	= 2,
	};
};
using ANIM_ACTION_FLAGS = _AnimationActionFlags::Action;

struct _AnimationIdleState {
	enum State : uint32_t {
		NONE			= 0,
		QUEUED			= 1,
		LOADED			= 2,
		PLAYING			= 3,
		DONE_PLAYING	= 4,
	};
};
using ANIM_IDLE_STATE = _AnimationIdleState::State;

struct _AnimationIdlePlayType {
	enum Type : uint32_t {
		REPLACE			= 0,
		QUEUE			= 1,
		AUTO			= 2,
		AUTO_EXCLUSIVE	= 3,
	};
};
using ANIM_IDLE_PLAY_TYPE = _AnimationIdlePlayType::Type;

struct _AttackAnimation {
	enum Animation {
		DEFAULT				= 255,
		ATTACK_3			= 38,
		ATTACK_4			= 44,
		ATTACK_5			= 50,
		ATTACK_6			= 56,
		ATTACK_7			= 62,
		ATTACK_8			= 68,
		ATTACK_9			= 144,
		ATTACK_LEFT			= 26,
		ATTACK_LOOP			= 74,
		ATTACK_RIGHT		= 32,
		ATTACK_SPIN			= 80,
		ATTACK_SPIN_2		= 86,
		ATTACK_THROW		= 114,
		ATTACK_THROW_2		= 120,
		ATTACK_THROW_3		= 126,
		ATTACK_THROW_4		= 132,
		ATTACK_THROW_5		= 138,
		ATTACK_THROW_6		= 150,
		ATTACK_THROW_7		= 156,
		ATTACK_THROW_8		= 162,
		PLACE_MINE			= 102,
		PLACE_MINE_2		= 108,
		COUNT				= 23,
	};
};
using ATTACK_ANIMATION = _AttackAnimation::Animation;

#pragma endregion

#pragma region Weapons

struct _WeaponType {
	enum Type {
		HAND_TO_HAND_MELEE		= 0,
		ONE_HAND_MELEE			= 1,
		TWO_HAND_MELEE			= 2,
		ONE_HAND_PISTOL			= 3,
		ONE_HAND_PISTOL_ENERGY	= 4,
		TWO_HAND_RIFLE			= 5,
		TWO_HAND_AUTOMATIC		= 6,
		TWO_HAND_RIFLE_ENERGY	= 7,
		TWO_HAND_HANDLE			= 8,
		TWO_HAND_LAUNCHER		= 9,
		ONE_HAND_GRENADE		= 10,
		ONE_HAND_MINE			= 11,
		ONE_HAND_LUNCHBOX_MINE	= 12,
		ONE_HAND_THROWN			= 13,
		COUNT,
	};
};
using WEAPON_TYPE = _WeaponType::Type;

struct _WeaponSound {
	enum Sound {
		ATTACK					= 0,
		ATTACK_DISTANT			= 1,
		ATTACK_2D				= 2,
		ATTACK_LOOP				= 3,
		ATTACK_FAIL				= 4,
		MELEE_BLOCK				= 5,
		IDLE					= 6,
		EQUIP					= 7,
		UNEQUIP					= 8,
		ATTACK_MODDED			= 9,
		ATTACK_MODDED_DISTANT	= 10,
		ATTACK_MODDED_2D		= 11,
		COUNT,
	};
};
using WEAPON_SOUND = _WeaponSound::Sound;

struct _WeaponRumblePattern {
	enum Pattern {
		CONSTANT = 0,
		SQUARE,
		TRIANGLE,
		SAWTOOTH
	};
};
using WEAPON_RUMBLE_PATTERN = _WeaponRumblePattern::Pattern;

struct _WeaponHitBehavior {
	enum Behavior {
		NORMAL					= 0,
		DISMEMBER_ONLY			= 1,
		EXPLODE_ONLY			= 2,
		NO_DISMEMBER_OR_EXPLODE	= 3,
	};
};
using WEAPON_HIT_BEHAVIOR = _WeaponHitBehavior::Behavior;

struct _WeaponModEffectType {
	enum Type : uint32_t {
		NONE					= 0,
		INCREASE_WEAPON_DAMAGE	= 1,
		INCREASE_CLIP_SIZE		= 2,
		DECREASE_SPREAD			= 3,
		DECREASE_WEIGHT			= 4,
		AMMO_REGEN_SHOT			= 5,
		AMMO_REGEN_SECONDS		= 6,
		EQUIP_SPEED				= 7,
		FIRE_SPEED				= 8,
		PROJECTILE_SPEED		= 9,
		MAX_HEALTH				= 10,
		SILENCE					= 11,
		SPLIT_BEAM				= 12,
		VATS_BONUS				= 13,
		IRON_SITES				= 14,
		VATS_SPECIAL_ATTACK		= 15,
		SILENCER				= 16,
		COUNT,
	};
};
using WEAPON_MOD_EFFECT_TYPE = _WeaponModEffectType::Type;

#pragma endregion

#pragma region Combat

struct _CombatLowState {
	enum State : uint32_t {
		NONE			= 0,
		ATTACKING		= 1,
		PURSUING		= 2,
		INVESTIGATING	= 3,
		SEARCHING		= 4,
		FLEEING			= 5,
		COUNT			= 6,
	};
};
using COMBAT_LOW_STATE = _CombatLowState::State;

enum COMBAT_VARIABLE : uint32_t {
	TARGET_LOCATION				= 0,
	NEAR_TARGET_LOCATION		= 1,
	COVER_LOCATION				= 2,
	DODGE_LOCATION				= 3,
	FLANK_LOCATION				= 4,
	FALLBACK_LOCATION			= 5,
	ADVANCE_LOCATION			= 6,
	DESTINATION_LOCATION		= 7,
	GUARD_LOCATION				= 8,
	CLUSTER_LOCATION			= 9,
	HIDE_LOCATION				= 10,
	GRENADE_LOCATION			= 11,
	FLEE_LOCATION				= 12,
	LOS_LOCATION				= 13,
	SAFE_LOCATION				= 14,
	INVESTIGATE_LOCATION		= 15,
	COMBAT_AREA_LOCATION		= 16,
	COMBAT_LOCATION_COUNT		= 17,

	COMBAT_ITEM_RESTORE			= 17,
	COMBAT_ITEM_BUFF			= 18,
	COMBAT_ITEM_TARGET_OBJECT	= 19,
	COMBAT_ITEM_AMMO			= 20,
	COMBAT_ITEM_WEAPON			= 21,
	COMBAT_ITEM_END				= 22,
	COMBAT_ITEM_COUNT			= 5,

	COMBAT_ITEM_START			= COMBAT_ITEM_RESTORE,
	COMBAT_ITEM_USABLE_END		= COMBAT_ITEM_TARGET_OBJECT,
	COMBAT_ITEM_USABLE_COUNT	= 2,

	TOTAL_COMBAT_LOCATION_COUNT	= 22,

	SPECIFIED_VARIABLE_START	= 0xFFFF0016,
	ACTIVATE_COMBAT_ITEM		= 0xFFFF0016,
	USE_COMBAT_ITEM				= 0xFFFF0017,
	EQUIPPED_WEAPON_TYPE		= 0xFFFF0018,
	SPECIFIED_VARIABLE_END		= 0xFFFF0019,
	SPECIFIED_VARIABLE_COUNT	= 3,
	COMBAT_VARIABLE_COUNT		= 25,

	ANY_LOCATION				= 0xFFFFFFFF,
	ANY_COMBAT_ITEM				= 0xFFFFFFFF,
	ANY_WEAPON_TYPE				= 0xFFFFFFFF,
	ANY_VALUE					= 0xFFFFFFFF,
};

struct _CombatMoveMode {
	enum Mode : uint32_t {
		WALK		= 0,
		FAST_WALK	= 1,
		SNEAK		= 2,
		RUN			= 3,
		SLOW_RUN	= 4,
		COUNT		= 5,
	};
};
using COMBAT_MOVE_MODE = _CombatMoveMode::Mode;

enum COMBAT_LOCATION_FLAGS : uint32_t {
	COMBAT_LOCATION_USE_EVADE	= 1,
	COMBAT_LOCATION_HARD_RADIUS = 2,
};

struct _CombatWorldState {
	enum State {
		TARGET_DEAD						= 0,
		AT_LOCATION						= 1, // -> COMBAT_LOCATION_TYPE
		NOT_AT_LOCATION					= 2, // -> COMBAT_LOCATION_TYPE
		TARGET_LOST						= 3,
		TARGET_DETECTED					= 4,
		TARGET_360_LOS					= 5,
		TARGET_BLOCKED					= 6,
		TARGET_SPACE_DIFFERENT			= 7,
		EXPLOSIVE_PROJECTILE_BLOCKED	= 8,
		TARGET_FLUSHED					= 9,
		WEAPON_DRAWN					= 10, // -> COMBAT_WEAPON_TYPE
		WEAPON_TYPE_EQUIPPED			= 11, // -> COMBAT_WEAPON_TYPE
		HAS_WEAPON_TYPE					= 12, // -> COMBAT_WEAPON_TYPE
		HAS_COMBAT_ITEM					= 13, // -> COMBAT_LOCATION_TYPE
		THREATENED						= 14,
		WANTS_TO_FLEE					= 15,
		USED_COMBAT_ITEM				= 16,
		HIDING							= 17,
		EXECUTION_FLAGS					= 18, // -> COMBAT_PERMISSIONS
		GROUP_STRATEGY_ASSIGNMENT		= 19,
		COUNT,
	};
};
using COMBAT_WORLD_STATE = _CombatWorldState::State;

enum COMBAT_EXECUTION_FLAGS : uint32_t {
	COMBAT_PERMISSION_USE_COVER				= 0,
	COMBAT_PERMISSION_CAN_USE_COVER			= 1,
	COMBAT_PERMISSION_LOW_COUNT				= 2,

	COMBAT_PERMISSION_AVOID_THREATS			= 8,
	COMBAT_PERMISSION_HIGH_START			= COMBAT_PERMISSION_AVOID_THREATS,
	COMBAT_PERMISSION_HIGH_END				= 9,
	COMBAT_PERMISSION_HIGH_COUNT			= 1,

	COMBAT_EXECUTION_FLAG_GROUP_SEARCHING	= 16,
	COMBAT_EXECUTION_FLAG_CAN_MOVE			= 17,
	COMBAT_EXECUTION_FLAG_CAN_MELEE_TARGET	= 18,
	COMBAT_EXECUTION_FLAG_START				= COMBAT_EXECUTION_FLAG_GROUP_SEARCHING,
	COMBAT_EXECUTION_FLAG_COUNT				= 19,
};

struct _CombatItemType {
	enum Type {
		RESTORE,
		BUFF,
		COUNT,
	};
};
using COMBAT_ITEM_TYPE = _CombatItemType::Type;

struct _LocationTargetType {
	enum Type : uint8_t {
		DESTINATION,
		GUARD,
		CLUSTER,
		COMBAT_AREA,
	};
};
using LOCATION_TARGET_TYPE = _LocationTargetType::Type;

struct _CombatProcedureType {
	enum Type {
		ATTACK_RANGED		= 0,
		ATTACK_MELEE		= 1,
		ATTACK_GRENADE		= 2,
		ATTACK_LOW			= 3,
		EVADE				= 4,
		SWITCH_WEAPON		= 5,
		MOVE				= 6,
		BE_IN_COVER			= 7,
		ACTIVATE_OBJECT		= 8,
		HIDE_FROM_TARGET	= 9,
		SEARCH				= 10,
		USE_COMBAT_ITEM		= 11,
		ENGAGE_TARGET		= 12,
	};
};
using COMBAT_PROCEDURE_TYPE = _CombatProcedureType::Type;

struct _CombatActionType {
	enum Type {
		ATTACK_RANGED_EXPLOSIVE,
		ATTACK_RANGED_EXPLOSIVE_COVER,
		ATTACK_RANGED,
		ATTACK_RANGED_COVER,
		ATTACK_GRENADE,
		ATTACK_GRENADE_FLUSH_TARGET,
		ATTACK_GRENADE_COVER,
		ATTACK_MELEE,
		ATTACK_HAND_TO_HAND,
		MOVE,
		MOVE_SWITCH_TO_MELEE,
		MOVE_ATTACK_RANGED,
		MOVE_ATTACK_EXPLOSIVE,
		MOVE_ATTACK_GRENADE,
		DRAW_WEAPON,
		SWITCH_WEAPON,
		AVOID_THREAT,
		SEARCH,
		INVESTIGATE,
		DODGE,
		IGNORE_BLOCKED_TARGET,
		FLEE,
		ACTIVATE_COMBAT_ITEM,
		USE_COMBAT_ITEM,
		ACQUIRE_LOS,
		HIDE,
		APPROACH_TARGET,
	};
};
using COMBAT_ACTION_TYPE = _CombatActionType::Type;

struct _CombatGroupStrategy {
	enum Type {
		FALLBACK	= 0,
		ADVANCE		= 1,
		FLANK		= 2,
		AMBUSH		= 3,
		COUNT,
	};
};
using COMBAT_GROUP_STRATEGY = _CombatGroupStrategy::Type;

struct _CombatWeaponType {
	enum Type {
		RANGED_EXPLOSIVE	= 0,
		RANGED				= 1,
		MELEE				= 2,
		GRENADE				= 3,
		MINE				= 4,
		THROWN				= 5,
		NONE				= 6,
		INVALID				= 7,

		COUNT = NONE,
	};
};
using COMBAT_WEAPON_TYPE = _CombatWeaponType::Type;

#pragma endregion

#pragma region Sex

// Sex
struct _Sex {
	enum Sex : int32_t {
		NONE	= -1,
		MALE	= 0,
		FEMALE	= 1,
		COUNT
	};
};
using SEX = _Sex::Sex;

#pragma endregion

#pragma region Dialogue

struct _DialogueType {
	enum Type {
		TOPIC			= 0,
		CONVERSATION	= 1,
		COMBAT			= 2,
		PERSUASION		= 3,
		DETECTION		= 4,
		SERVICE			= 5,
		MISCELLANEOUS	= 6,
		RADIO			= 7,
		COUNT,
	};
};
using DIALOGUE_TYPE = _DialogueType::Type;

struct _DialogueSpeaker {
	enum Type : uint32_t {
		TARGET	= 0,
		SELF	= 1,
		EITHER	= 2,
		COUNT,
	};
};
using DIALOGUE_SPEAKER = _DialogueSpeaker::Type;

struct _DialogueEmotion {
	enum Emotion {
		NEUTRAL		= 0,
		ANGER		= 1,
		DISGUST		= 2,
		FEAR		= 3,
		SAD			= 4,
		HAPPY		= 5,
		SURPRISE	= 6,
		PAINED		= 7,
		COUNT
	};
};
using DIALOGUE_EMOTION = _DialogueEmotion::Emotion;

struct _DialogueScriptType {
	enum Type : uint32_t {
		BEGIN = 0,
		END = 1,
		COUNT,
	};
};
using DIALOGUE_SCRIPT_TYPE = _DialogueScriptType::Type;

struct _DialogueDummyState {
	enum State : uint32_t {
		NONE		= 0,
		DUMMY		= 1,
		EITHER		= 2,
		NON_DUMMY	= 3,
		COUNT
	};
};
using DIALOGUE_DUMMY_STATE = _DialogueDummyState::State;

#pragma endregion

struct _FactionRelation {
	enum Type : uint32_t {
		ENEMY	= 0,
		NEUTRAL	= 1,
		ALLY	= 2,
		FRIEND	= 3,
	};
};
using FACTION_RELATION = _FactionRelation::Type;

struct _ActorSegmentInView {
	enum Type : uint32_t {
		BOTTOM	= 0,
		MIDDLE	= 1,
		TOP		= 2,
		NONE	= 3,
	};
};
using ACTOR_SEGMENT_IN_VIEW = _ActorSegmentInView::Type;

struct _HavokMaterialType {
	enum Type : uint32_t {
		NONE				= UINT32_MAX,
		STONE				= 0,
		CLOTH				= 1,
		DIRT				= 2,
		GLASS				= 3,
		GRASS				= 4,
		METAL				= 5,
		ORGANIC				= 6,
		SKIN				= 7,
		WATER				= 8,
		WOOD				= 9,
		HEAVY_STONE			= 10,
		HEAVY_METAL			= 11,
		HEAVY_WOOD			= 12,
		CHAIN				= 13,
		SNOW				= 14,
		ELEVATOR			= 15,
		HOLLOW_METAL		= 16,
		SHEET_METAL			= 17,
		SAND				= 18,
		BROKEN_CONCRETE		= 19,
		VEHICLE_BODY		= 20,
		VEHICLE_PART_SOLID	= 21,
		VEHICLE_PART_HOLLOW	= 22,
		BARREL				= 23,
		BOTTLE				= 24,
		SODACAN				= 25,
		PISTOL				= 26,
		RIFLE				= 27,
		SHOPPING_CART		= 28,
		LUNCHBOX			= 29,
		BABY_RATTLE			= 30,
		RUBBER_BALL			= 31,
		CHAIN_LINK			= 32,
		TILE				= 33,
		CARPET				= 34,
		TUMBLEWEED			= 35,
		COUNT,
	
		FLAG_PLATFORM		= 0x20, // FO3 only
		FLAG_STAIRS			= 0x40,
	
		MATERIAL_MASK		= 0x1F,
	};
};
using HK_MATERIAL_TYPE = _HavokMaterialType::Type;

struct _ImpactMaterialType {
	enum Type : uint32_t {
		NONE			= UINT32_MAX,
		STONE			= 0,
		DIRT			= 1,
		GRASS			= 2,
		GLASS			= 3,
		METAL			= 4,
		WOOD			= 5,
		ORGANIC			= 6,
		CLOTH			= 7,
		WATER			= 8,
		HOLLOW_METAL	= 9,
		ORGANIC_BUG		= 10,
		ORGANIC_GLOW	= 11,
		COUNT,
	};
};
using IMPACT_MATERIAL_TYPE = _ImpactMaterialType::Type;

enum SoundMessageType : uint32_t {
	SM_PLAY						= 0x1,
	SM_UNPAUSE					= 0x2,
	SM_PAUSE					= 0x3,
	SM_STOP						= 0x4,
	SM_PLAY_AFTER				= 0x5,
	//							  0x6
	SM_MUTE						= 0x7,
	SM_UNMUTE					= 0x8,
	SM_FADE_OUT_TARGET			= 0x9, // What's the difference?
	SM_FADE_OUT					= 0xA, // What's the difference? Used by Fade Dialogue
	SM_FADE_IN_TARGET			= 0xB, // What's the difference?
	SM_FADE_IN					= 0xC, // What's the difference? Used by Fade Dialogue
	SM_FADE_DIALOGUE			= 0xD,
	SM_VOLUME_CHANGED			= 0xE,
	SM_SET_VOLUME				= 0x10,
	//							  0x11
	//							  0x12
	SM_SET_FREQUENCY			= 0x13,
	SM_SET_FREQUENCY_VARIANCE	= 0x14,
	//							  0x15
	//							  0x16
	//							  0x17
	SM_FADE_OUT_SELECTED		= 0x18,
	SM_FADE_IN_SELECTED			= 0x19,
	SM_STOP_SELECTED			= 0x1A, // Flags stuff in pPauseEntries. Stops/mutes sounds based on given flags. Doesn't apply to music/radio. AUDIOFLAG_UNKBIT22 is muted instead of stopped.
	SM_START_SELECTED			= 0x1B, // Reverts above
	SM_STOP_SUBMERGED_1C		= 0x1C, // Similar to 1A, but checks water submersion flags
	SM_START_SUBMERGED_1D		= 0x1D, // Reverts above
	SM_SET_POS					= 0x1E,
	SM_SET_BEAM_END				= 0x1F,
	//							  0x20
	SM_SET_STATIC_ATTENUATION	= 0x21,
	SM_SET_REVERB_ATTENUATION	= 0x22,
	SM_SET_MINMAX_DISTANCE		= 0x23,
	SM_SET_ATTENUATION_CURVE	= 0x24,
	SM_PRECACHE					= 0x25,
	SM_RELEASE					= 0x26,
	SM_REGISTER_MOVING_SOUND	= 0x27,
	SM_RELEASE_MOVING_SOUNDS	= 0x28,
	SM_STOP_MOVING_SOUNDS		= 0x29, // Filtered, per ref
	SM_RELEASE_SELECTED			= 0x2A, // Filtered
	//							  0x2B
	//							  0x2C
	SM_UNUSED_2D				= 0x2D,
	//							  0x2E
	//							  0x2F
	//							  0x30
	//							  0x31
	//							  0x32
	SM_CACHE					= 0x33,
	SM_STOP_AUDIO_THREAD		= 0x34,
	SM_SUSPEND_AUDIO_THREAD		= 0x35,
	//							  0x36
	SM_UPDATE_UNDERWATER		= 0x37,
	SM_SET_LISTENER_POS			= 0x38,
	SM_UNKNOWN_39				= 0x39, // Calls ProcessDataRequest if STATE_UNK_11 and STATE_UNK_8 (ProcessDataRequest is stubbed)
	SM_SET_COMPLETION_CALLBACK	= 0x3A,
	SM_SET_PLAY_CALLBACK		= 0x3B,
	SM_UNKNOWN_3C				= 0x3C, // if STATE_UNK_8, sets unk15C and AUDIOFLAG_UNKBIT24. Used by radio
	SM_UNKNOWN_3D				= 0x3D, // Undoes above. Unused
	SM_SET_START_END			= 0x3E,
	SM_SEEK_MUSIC				= 0x3F,
	SM_SET_1ST_PERSON_SOUND		= 0x40,
	SM_SET_PRIORITY				= 0x41,
	SM_SET_SPEED				= 0x42,
};

struct _RayCastPathRequestType {
	enum Type : uint32_t {
		START	= 0,
		GOAL	= 1,
		NO_MESH = 2
	};
};
using RAYCAST_PATH_REQUEST_TYPE = _RayCastPathRequestType::Type;

struct _RayCastPathResult {
	enum Result : uint32_t {
		NONE	= 0,
		SUCCESS = 1,
		FAILED	= 2,
	};
};
using RAYCAST_PATH_RESULT = _RayCastPathResult::Result;

#pragma region Archive

struct _ArchiveTypeIndex {
	enum Index : uint32_t {
		MESHES		= 0,
		TEXTURES	= 1,
		MENUS		= 2,
		SOUNDS		= 3,
		VOICES		= 4,
		SHADERS		= 5,
		TREES		= 6,
		FONTS		= 7,
		MISC		= 8,
		COUNT		= 9,
	};
};
using ARCHIVE_TYPE_INDEX = _ArchiveTypeIndex::Index;

struct _ArchiveType {
	enum Type {
		ALL_		= UINT32_MAX,
		ALL			= UINT16_MAX,
		MESHES		= 1u << ARCHIVE_TYPE_INDEX::MESHES,
		TEXTURES	= 1u << ARCHIVE_TYPE_INDEX::TEXTURES,
		MENUS		= 1u << ARCHIVE_TYPE_INDEX::MENUS,
		SOUNDS		= 1u << ARCHIVE_TYPE_INDEX::SOUNDS,
		VOICES		= 1u << ARCHIVE_TYPE_INDEX::VOICES,
		SHADERS		= 1u << ARCHIVE_TYPE_INDEX::SHADERS,
		TREES		= 1u << ARCHIVE_TYPE_INDEX::TREES,
		FONTS		= 1u << ARCHIVE_TYPE_INDEX::FONTS,
		MISC		= 1u << ARCHIVE_TYPE_INDEX::MISC,
		COUNT		= 9,
	};
};
using ARCHIVE_TYPE = _ArchiveType::Type;

#pragma endregion

struct _BodyPartType {
	enum Type : int32_t {
		NONE = -1,
		TORSO,
		HEAD_1,
		HEAD_2,
		LEFT_ARM_1,
		LEFT_ARM_2,
		RIGHT_ARM_1,
		RIGHT_ARM_2,
		LEFT_LEG_1,
		LEFT_LEG_2,
		LEFT_LEG_3,
		RIGHT_LEG_1,
		RIGHT_LEG_2,
		RIGHT_LEG_3,
		BRAIN,
		WEAPON,
		COUNT,
	};
};
using BODY_PART_TYPE = _BodyPartType::Type;
using LIMB_TYPE = _BodyPartType::Type;

struct _DetectionLevel {
	enum Level : uint32_t {
		LOST	= 0,
		UNSEEN	= 1, // Unused; Oblivion
		NOTICED	= 2, // Unused; Oblivion
		SEEN	= 3,
		COUNT	= 4,
	};
};
using DETECTION_LEVEL = _DetectionLevel::Level;

struct _ActorType {
	enum Type {
		CREATURE	= 0,
		CHARACTER	= 1,
		PLAYER		= 2,
	};
};
using ACTOR_TYPE = _ActorType::Type;

struct _CreatureType {
	enum Type {
		ANIMAL			= 0,
		MUTATED_ANIMAL	= 1,
		MUTATED_INSECT	= 2,
		ABOMINATION		= 3,
		SUPER_MUTANT	= 4,
		FERAL_GHOUL		= 5,
		ROBOT			= 6,
		GIANT			= 7
	};
};
using CREATURE_TYPE = _CreatureType::Type;

struct _AmmoEffectType {
	enum Type : uint32_t {
		DAMAGE				= 0,
		DAMAGE_RESISTANCE	= 1,
		DAMAGE_THRESHOLD	= 2,
		SPREAD				= 3,
		CONDITION			= 4,
		FATIGUE				= 5,
		COUNT
	};
};
using AMMO_EFFECT_TYPE = _AmmoEffectType::Type;

struct _AmmoOperationType {
	enum Type : uint32_t {
		ADD			= 0,
		MULTIPLY	= 1,
		SUBTRACT	= 2,
		COUNT
	};
};
using AMMO_OPERATION_TYPE = _AmmoOperationType::Type;

struct _BipedObject {
	enum Object : int32_t {
		NONE		= -1,
		HEAD,
		HAIR,
		UPPER_BODY,
		LEFT_HAND,
		RIGHT_HAND,
		WEAPON,
		PIPBOY,
		BACKPACK,
		NECKLACE,
		HEADBAND,
		HAT,
		EYE_GLASSES,
		NOSE_RING,
		EARRINGS,
		MASK,
		CHOKER,
		MOUTH_OBJECT,
		BODY_ADDON_1,
		BODY_ADDON_2,
		BODY_ADDON_3,
		COUNT
	};
};
using BIPED_OBJECT = _BipedObject::Object;

struct _BipedBone {
	enum Bone : int32_t {
		NONE	= -1,
		HEAD	= 0,
		WEAPON	= 1,
		PIPBOY	= 2,
		SPINE	= 3,
		NECK	= 4,
		COUNT,
	};
};
using BIPED_BONE = _BipedBone::Bone;

struct _IOTaskPriority {
	enum Priority {
		CRITICAL		= 0,
		VERY_HIGH		= 1,
		HIGH			= 2,
		MID				= 3,
		LOW				= 4,
		VERY_LOW		= 5,
		COUNT			= 6,
		INVALID			= 7,

		HIGHEST			= CRITICAL,
		LOWEST			= VERY_LOW,
	};
};
using IO_TASK_PRIORITY = _IOTaskPriority::Priority;

struct _IOFileIndex {
	enum Index {
		TEXTURES	= 0,
		MESHES		= 1,
		SOUNDS		= 2,
		MISC		= 3,
		COUNT,
	};
};
using IO_FILE_INDEX = _IOFileIndex::Index;

struct _BSTaskState {
	enum State {
		PENDING			= 0,
		QUEUED			= 1,
		MOVING			= 2,
		RUNNING			= 3,
		FINISHED		= 4,
		COMPLETED		= 5,
		CANCELED		= 6,
		POST_PROCESSING	= 7,
	};
};
using BS_TASK_STATE = _BSTaskState::State;

struct _BSCullingType {
	enum Type : uint32_t {
		NORMAL						= 0, // Normal culling
		ALL_PASS					= 1, // Everything is visible, but frustum culling still applies
		ALL_FAIL					= 2, // Everything is culled
		IGNORE_MULTIBOUNDS			= 3, // Doesn't cull using multibounds, frustum still applies
		FORCE_MULTIBOUNDS_NO_UPDATE	= 4, // Culls, but doesn't save the result
	};
};
using BS_CULLING_TYPE = _BSCullingType::Type;

struct _BSCullResult {
	enum Result : uint32_t {
		UNTESTED	= 0,
		VISIBLE		= 1,
		CULLED		= 2,
		OCCLUDED	= 3,
	};
};
using BS_CULL_RESULT = _BSCullResult::Result;

struct _BSIntersectResult {
	enum Result : uint32_t {
		NONE			= 0,
		PARTIAL			= 1,
		CONTAINS_TARGET = 2
	};
};
using BS_INTERSECT_RESULT = _BSIntersectResult::Result;

struct _RegionDataType {
	enum Type {
		NONE		= 0,
		GENERAL		= 1,
		OBJECTS		= 2,
		WEATHER		= 3,
		MAP			= 4,
		LANDSCAPE	= 5,
		GRASS		= 6,
		SOUND		= 7,
		IMPOSTER	= 8,
		COUNT		= 9,
	};
};
using REGION_DATA_ID = _RegionDataType::Type;

#pragma region Conditions

struct _ConditionRunOn {
	enum RunOn : uint32_t {
		SUBJECT,
		TARGET,
		REFERENCE,
		COMBAT_TARGET,
		LINKED_REFERENCE,
		COUNT,
	};
};
using CONDITION_RUN_ON = _ConditionRunOn::RunOn;

struct _ConditionComparison {
	enum Comparison : uint32_t {
		EQUAL,
		NOT_EQUAL,
		GREATER_THAN,
		GREATER_THAN_OR_EQUAL,
		LESS_THAN,
		LESS_THAN_OR_EQUAL,
		COUNT,
	};
};
using CONDITION_COMPARISON = _ConditionComparison::Comparison;

#pragma endregion

struct _LockLevel {
	enum Level {
		VERY_EASY,
		EASY,
		AVERAGE,
		HARD,
		VERY_HARD,
		IMPOSSIBLE,
		COUNT,
	};
};
using LOCK_LEVEL = _LockLevel::Level;

struct _SoundLevel {
	enum Level {
		LOUD,
		NORMAL,
		SILENT,
		COUNT,
	};
};
using SOUND_LEVEL = _SoundLevel::Level;

struct _CreatureSoundType {
	enum Type {
		LEFT		= 0,
		RIGHT		= 1,
		BACKLEFT	= 2,
		BACKRIGHT	= 3,
		IDLE		= 4,
		AWARE		= 5,
		ATTACK		= 6,
		HIT			= 7,
		DEATH		= 8,
		WEAPON		= 9,
		MOVEMENT	= 10,
		AWAKE		= 11,
		AUX1		= 12,
		AUX2		= 13,
		AUX3		= 14,
		AUX4		= 15,
		AUX5		= 16,
		AUX6		= 17,
		AUX7		= 18,
		AUX8		= 19,
		JUMP		= 20,
		LOOP		= 21,
		COUNT		= 22
	};
};
using CREATURE_SOUND_TYPE = _CreatureSoundType::Type;

struct _CellEnvironmentType {
	enum Type {
		NONE				= 0,
		DEFAULT				= 1,
		GENERIC				= 2,
		PADDED_CELL			= 3,
		ROOM				= 4,
		BATHROOM			= 5,
		LIVING_ROOM			= 6,
		STONE_ROOM			= 7,
		AUDITORIUM			= 8,
		CONCERT_HALL		= 9,
		CAVE				= 10,
		ARENA				= 11,
		HANGAR				= 12,
		CARPETED_HALLWAY	= 13,
		HALLWAY				= 14,
		STONE_CORRIDOR		= 15,
		ALLEY				= 16,
		FOREST				= 17,
		CITY				= 18,
		MOUNTAINS			= 19,
		QUARRY				= 20,
		PLAIN				= 21,
		PARKING_LOT			= 22,
		SEWER_PIPE			= 23,
		UNDERWATER			= 24,
		SMALL_ROOM			= 25,
		MEDIUM_ROOM			= 26,
		LARGE_ROOM			= 27,
		MEDIUM_HALL			= 28,
		LARGE_HALL			= 29,
		PLATE				= 30,
		COUNT,
	};
};
using CELL_ENVIRONMENT_TYPE = _CellEnvironmentType::Type;

#pragma region Tiles

struct _TileType {
	enum Type {
		NULL_TYPE	= 0x0,
		FIRST_TYPE	= 0x385,
		RECT		= 0x385,
		IMAGE		= 0x386,
		_3D			= 0x388,
		MENU		= 0x389,
		HOTRECT		= 0x38A,
		WINDOW		= 0x38B,
		RADIAL		= 0x38C,
		LAST_TYPE	= 0x38C,
		TEMPLATE	= 0x3E7,
	};
};
using TILE_TYPE = _TileType::Type;

struct _TileTrait {
	enum Trait : int32_t {
		X					= 0xFA1,
		Y,
		VISIBLE,
		CLASS,
		CLIP_WINDOW			= 0xFA6,
		STACKING_TYPE,
		LOCUS,
		ALPHA,
		ID,
		DISABLE_FADE,
		LIST_INDEX,
		DEPTH,
		CLIPS,
		TARGET,
		HEIGHT,
		WIDTH,
		RED,
		GREEN,
		BLUE,
		TILE,
		CHILD_COUNT,
		JUSTIFY,
		ZOOM,
		FONT,
		WRAP_WIDTH,
		WRAP_LIMIT,
		WRAP_LINES,
		PAGE_NUM,
		IS_HTML,
		CROP_OFFSET_Y,
		CROP_Y = CROP_OFFSET_Y,
		CROP_OFFSET_X,
		CROP_X = CROP_OFFSET_X,
		MENU_FADE,
		EXPLORE_FADE,
		MOUSEOVER,
		STRING,
		SHIFT_CLICKED,
		CLICKED				= 0xFC7,
		CLICK_SOUND			= 0xFCB,
		FILE_NAME,
		FILE_WIDTH,
		FILE_HEIGHT,
		REPEAT_VERTICAL,
		REPEAT_HORIZONTAL,
		ANIMATION			= 0xFD2,
		LINE_COUNT			= 0xDD4,
		PAGE_COUNT,
		XDEFAULT,
		X_UP,
		X_DOWN,
		X_LEFT,
		X_RIGHT,
		X_BUTTON_A			= 0xFDD,
		X_BUTTON_B,
		X_BUTTON_X,
		X_BUTTON_Y,
		X_BUTTON_LT,
		X_BUTTON_RT,
		X_BUTTON_LB,
		X_BUTTON_RB,
		X_BUTTON_START		= 0xFE7,
		MOUSEOVER_SOUND,
		DRAGGABLE,
		DRAG_START_X,
		DRAG_START_Y,
		DRAG_OFFSET_X,
		DRAG_OFFSET_Y,
		DRAG_DELTA_X,
		DRAG_DELTA_Y,
		DRAG_X,
		DRAG_Y,
		WHEELABLE,
		WHEEL_MOVED,
		SYSTEM_COLOR,
		BRIGHTNESS,
		LINEGAP				= 0xFF7,
		RESOLUTION_CONVERTER,
		TEX_ATLAS,
		ROTATE_ANGLE,
		ROTATE_AXIS_X,
		ROTATE_AXIS_Y,

		USER0				= 0x1004,
		USER1,
		USER2,
		USER3,
		USER4,
		USER5,
		USER6,
		USER7,
		USER8,
		USER9,
		USER10,
		USER11,
		USER12,
		USER13,
		USER14,
		USER15,
		USER16,

		LAST_TRAIT			= 0x101D,
		
		MENU_LEVEL			= 0x1771,
		DELETE_ON_FADE		= 0x1772,
		MENU_THICKNESS		= 0x1773,
		NO_CLICK_PAST_DONE	= 0x1776,
		MIXED_MENU_DONE		= 0x1777,
		DOES_NOT_STACK		= 0x1778,
		MENU_VISIBLE		= 0x1779,
	};
};
using TILE_TRAIT = _TileTrait::Trait;

struct _TileValueAction {
	enum Type {
		COPY = 0x7D0,
		ADD,
		SUB,
		MUL,
		DIV,
		MIN,
		MAX,
		MOD,
		FLOOR,
		CEIL,
		ABS,
		ROUND,
		GT,
		GTE,
		EQ,
		NEQ,
		LT,
		LTE,
		AND,
		OR,
		NOT,
		ONLY_IF,
		ONLY_IF_NOT,
		REF,
		BEGIN,
		END,
	};
};
using TILE_VALUE_ACTION = _TileValueAction::Type;

#pragma endregion

struct _LODMultType {
	enum Type : uint32_t {
		NONE			= 0,
		OBJECTS			= 1,
		ITEMS			= 2,
		ACTORS			= 3,
		TREES			= 4,
		LANDSCAPE		= 5,
		DISTANT_LOD		= 6,
		ACTOR_BODY_PART	= 7,
		RENDERED_MENU	= 8,
		INVISIBLE		= 9,
		IMPOSTER		= 10,
		COUNT,
	};
};
using LOD_MULT_TYPE = _LODMultType::Type;

struct _FaceGenDataType {
	enum Type {
		GEOMETRY	= 0,
		TEXTURE		= 1,
		COUNT,
	};
};
using FaceGenDataType = _FaceGenDataType::Type;

struct _FaceGenSymmetryType {
	enum Type {
		SYMMMETRIC	= 0,
		ASYMMETRIC	= 1,
		COUNT,
	};
};
using FaceGenSymmetryType = _FaceGenSymmetryType::Type;

struct _FaceGenAttributeType {
	enum Type {
		AGE			= 0,
		GENDER		= 1,
		COUNT,
	};
};
using FaceGenAttributeType = _FaceGenAttributeType::Type;

struct _GunSkillType {
	enum Type {
		HUD		= 0,
		GUN		= 1,
		ACTOR	= 2,
		VATS	= 3,
		COUNT,
	};
};
using GUN_SKILL_TYPE = _GunSkillType::Type;

struct _KillCamType {
	enum Type {
		NONE	= 0,
		PLAYER	= 1,
		VATS	= 2,
		COUNT,
	};
};
using KILL_CAM_TYPE = _KillCamType::Type;

#pragma region Script

struct _ScriptCompilerName {
	enum Name {
		DEFAULT			= 0,
		SYSTEM_WINDOW	= 1,
		DIALOGUE		= 2,
		COUNT,
	};
};
using SCRIPT_COMPILER_NAME = _ScriptCompilerName::Name;

struct _ScriptParamType {
	enum Type : uint32_t {
		STRING						= 0,	// const char*
		INTEGER						= 1,	// int32_t
		FLOAT						= 2,	// float
		INV_OBJECT					= 3,	// TESObject, TESContainer::ContainerCanHoldType
		REFERENCE					= 4,	// TESObjectREFR
		ACTOR_VALUE					= 5,	// ActorValue::Index
		ACTOR						= 6,	// Actor
		SPELL_ITEM					= 7,	// SpellItem || TESObjectBOOK
		AXIS						= 8,	// X Y Z
		INTERIOR_CELL				= 9,	// TESObjectCELL, TESObjectCELL::GetInterior
		ANIMATION_GROUP				= 10,	// ANIM_GROUP_TYPE
		MAGIC_ITEM					= 11,	// MagicItem
		SOUND						= 12,	// TESSound
		TOPIC						= 13,	// TESTopic
		QUEST						= 14,	// TESQuest
		RACE						= 15,	// TESRace
		CLASS						= 16,	// TESClass
		FACTION						= 17,	// TESFaction
		SEX							= 18,	// SEX
		GLOBAL						= 19,	// TESGlobal
		FURNITURE_OR_FORMLIST		= 20,	// TESFurniture || BGSListForm
		TESOBJECT					= 21,	// TESObject
		VARIABLE_NAME				= 22,	// 
		QUEST_STAGE					= 23,	// int32_t
		MAP_MARKER					= 24,	// TESObjectREFR, pMapMarker
		ACTOR_BASE					= 25,	// TESActorBase
		CONTAINER					= 26,	// TESObjectREFR, TESObjectREFR::HasContainer
		WORLDSPACE					= 27,	// TESWorldSpace
		CRIME_TYPE					= 28,	// int32_t
		PACKAGE						= 29,	// TESPackage
		COMBAT_STYLE				= 30,	// TESCombatStyle
		MAGIC_EFFECT				= 31,	// EffectSetting
		FORM_TYPE					= 32,	// OBJECT_ACTIVATOR
		WEATHER						= 33,	// TESWeather
		NPC							= 34,	// TESNPC
		OWNER						= 35,	// TESNPC || TESFaction
		EFFECT_SHADER				= 36,	// TESEffectShader
		FORM_LIST					= 37,	// BGSListForm
		MENU_ICON					= 38,	// BGSMenuIcon
		PERK						= 39,	// BGSPerk
		NOTE						= 40,	// BGSNote
		MISCELLANEOUS_STAT			= 41,	//
		IMAGESPACE_MODIFIER			= 42,	// TESImageSpaceModifier
		IMAGESPACE					= 43,	// TESImageSpace
		DOUBLE						= 44,	// double
		SCRIPT_VARIABLE				= 45,	// 
		//							= 46, 
		ENCOUNTER_ZONE				= 47,	// BGSEncounterZone
		IDLE_FORM					= 48,	// TESIdleForm
		MESSAGE						= 49,	// BGSMessage
		INV_OBJ_OR_FORMLIST			= 50,	// INV_OBJECT || BGSListForm
		KARMA_ALIGNMENT				= 51,	// 
		EQUIP_TYPE					= 52,	// BGSEquipType::Type
		TESOBJECT_OR_FORMLIST		= 53,	// TESObject || BGSListForm
		SOUND_FILE					= 54,	// BGSMusicType
		CRITICAL_STAGE				= 55,	// ACTOR_CRITICAL_STAGE
		LEVELED_OR_BASE_CHAR		= 56,	// TESLevCharacter || TESNPC
		LEVELED_OR_BASE_CREATURE	= 57,	// TESLevCreature || TESCreature
		LEVELED_CHAR				= 58,	// TESLevCharacter
		LEVELED_CREATURE			= 59,	// TESLevCreature
		LEVELED_ITEM				= 60,	// TESLevItem
		ANY_FORM					= 61,	// TESForm
		REPUTATION					= 62,	// TESReputation
		CASINO						= 63,	// TESCasino
		CASINO_CHIP					= 64,	// TESCasinoChips
		CHALLENGE					= 65,	// TESChallenge
		CARAVAN_MONEY				= 66,	// TESCaravanMoney
		CARAVAN_CARD				= 67,	// TESCaravanCard
		CARAVAN_DECK				= 68,	// TESCaravanDeck
		REGION						= 69,	// TESRegion
	
		// Custom NVSE types
		STRING_VARIABLE				= 1,	// NVSE
		ARRAY						= 256,	// Only usable with compiler override; StandardCompile() will report unrecognized param type
	};
};
using SCRIPT_PARAMETER_TYPE = _ScriptParamType::Type;
using SCRIPT_PARAM_TYPE = SCRIPT_PARAMETER_TYPE;

#pragma endregion