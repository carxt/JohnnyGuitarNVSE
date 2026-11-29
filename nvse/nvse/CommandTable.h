#pragma once

#include "Bethesda/Script.hpp"

class TESObjectREFR;
class Script;
class ScriptLocals;
struct PluginInfo;

// for IsInventoryObjectType list, see GameForms.h

enum ParamType
{
	kParamType_String =					0x00,
	kParamType_Integer =				0x01,
	kParamType_Float =					0x02,
	kParamType_ObjectID =				0x03,	// GetItemCount				TESForm *, must pass IsInventoryObjectType and TESForm::Unk_3A
	kParamType_ObjectRef =				0x04,	// Activate					TESObjectREFR *, REFR-PFLA
	kParamType_ActorValue =				0x05,	// ModActorValue			uint32_t *, immediate uint16_t
	kParamType_Actor =					0x06,	// ToggleAI					TESObjectREFR *, must pass IsActor (ACHR-ACRE)
	kParamType_SpellItem =				0x07,	// AddSpell					TESForm *, must be either SpellItem or book
	kParamType_Axis =					0x08,	// Rotate					char *, immediate char, X Y Z
	kParamType_Cell =					0x09,	// GetInCell				TESObjectCELL *, must be cell
	kParamType_AnimationGroup =			0x0A,	// PlayGroup				uint32_t *, immediate uint16_t
	kParamType_MagicItem =				0x0B,	// Cast						MagicItem *
	kParamType_Sound =					0x0C,	// Sound					TESForm *, kFormType_TESSound
	kParamType_Topic =					0x0D,	// Say						TESForm *, kFormType_TESTopicog
	kParamType_Quest =					0x0E,	// ShowQuestVars			TESForm *, kFormType_TESQuest
	kParamType_Race =					0x0F,	// GetIsRace				TESForm *, kFormType_TESRace
	kParamType_Class =					0x10,	// GetIsClass				TESForm *, kFormType_TESClass
	kParamType_Faction =				0x11,	// Faction					TESForm *, kFormType_TESFaction
	kParamType_Sex =					0x12,	// GetIsSex					uint32_t *, immediate uint16_t
	kParamType_Global =					0x13,	// GetGlobalValue			TESForm *, kFormType_TESGlobal
	kParamType_Furniture =				0x14,	// IsCurrentFurnitureObj	TESForm *, kFormType_TESFurniture or kFormType_BGSListForm
	kParamType_TESObject =				0x15,	// PlaceAtMe				TESObject *, must pass TESForm::Unk_3A
	kParamType_VariableName =			0x16,	// GetQuestVariable			only works in conditionals
	kParamType_QuestStage =				0x17,	// SetStage					handled like integer
	kParamType_MapMarker =				0x18,	// ShowMap					TESObjectREFR *, see ObjectRef
	kParamType_ActorBase =				0x19,	// SetEssential				TESActorBase * (NPC / creature)
	kParamType_Container =				0x1A,	// RemoveMe					TESObjectREFR *, see ObjectRef
	kParamType_WorldSpace =				0x1B,	// CenterOnWorld			TESWorldSpace *, kFormType_TESWorldSpace
	kParamType_CrimeType =				0x1C,	// GetCrimeKnown			uint32_t *, immediate uint16_t
	kParamType_AIPackage =				0x1D,	// GetIsCurrentPackage		TESPackage *, kFormType_TESPackage
	kParamType_CombatStyle =			0x1E,	// SetCombatStyle			TESCombatStyle *, kFormType_TESCombatStyle
	kParamType_MagicEffect =			0x1F,	// HasMagicEffect			EffectSetting *
	kParamType_FormType =				0x20,	// GetIsUsedItemType		uint8_t *, immediate uint16_t
	kParamType_WeatherID =				0x21,	// GetIsCurrentWeather		TESForm *, kFormType_TESWeather
	kParamType_NPC =					0x22,	// unused					TESNPC *, kFormType_TESNPC
	kParamType_Owner =					0x23,	// IsOwner					TESForm *, kFormType_TESNPC or kFormType_TESFaction
	kParamType_EffectShader =			0x24,	// PlayMagicShaderVisuals	TESForm *, kFormType_TESEffectShader
	kParamType_FormList	=				0x25,	// IsInList					kFormType_BGSListForm
	kParamType_MenuIcon =				0x26,	// unused					kFormType_BGSMenuIcon
	kParamType_Perk =					0x27,	// Add Perk					kFormType_BGSPerk
	kParamType_Note =					0x28,	// Add Note					kFormType_BGSNote
	kParamType_MiscellaneousStat =		0x29,	// ModPCMiscStat			uint32_t *, immediate uint16_t
	kParamType_ImageSpaceModifier =		0x2A,	//							kFormType_TESImageSpaceModifier
	kParamType_ImageSpace =				0x2B,	//							kFormType_TESImageSpace
	kParamType_Double =					0x2C,	// 
	kParamType_ScriptVariable =			0x2D,	// 
	kParamType_Unhandled2E =			0x2E,	// 
	kParamType_EncounterZone =			0x2F,	//							kFormType_BGSEncounterZone
	kParamType_IdleForm =				0x30,	// 
	kParamType_Message =				0x31,	//							kFormType_BGSMessage
	kParamType_InvObjOrFormList =		0x32,	// AddItem					IsInventoryObjectType or kFormType_BGSListForm
	kParamType_Alignment =				0x33,	// GetIsAlignment			uint32_t *, immediate uint16_t
	kParamType_EquipType =				0x34,	// GetIsUsedEquipType		uint32_t *, immediate uint16_t
	kParamType_NonFormList =			0x35,	// GetIsUsedItem			TESForm::Unk_3A and not kFormType_BGSListForm
	kParamType_SoundFile =				0x36,	// PlayMusic				kFormType_BGSMusicType
	kParamType_CriticalStage =			0x37,	// SetCriticalStage			uint32_t *, immediate uint16_t

	// added for dlc (1.1)
	kParamType_LeveledOrBaseChar =		0x38,	// AddNPCToLeveledList		NPC / LeveledCharacter
	kParamType_LeveledOrBaseCreature =	0x39,	// AddCreatureToLeveledList	Creature / LeveledCreature
	kParamType_LeveledChar =			0x3A,	// AddNPCToLeveledList		kFormType_TESLevCharacter
	kParamType_LeveledCreature =		0x3B,	// AddCreatureToLeveledList	kFormType_TESLevCreature
	kParamType_LeveledItem =			0x3C,	// AddItemToLeveledList		kFormType_TESLevItem
	kParamType_AnyForm =				0x3D,	// AddFormToFormList		any form

	// new vegas
	kParamType_Reputation =				0x3E,	//							kFormType_TESReputation
	kParamType_Casino =					0x3F,	//							kFormType_TESCasino
	kParamType_CasinoChip =				0x40,	//							kFormType_TESCasinoChips
	kParamType_Challenge =				0x41,	//							kFormType_TESChallenge
	kParamType_CaravanMoney =			0x42,	//							kFormType_TESCaravanMoney
	kParamType_CaravanCard =			0x43,	//							kFormType_TESCaravanCard
	kParamType_CaravanDeck =			0x44,	//							kFormType_TESCaravanDeck
	kParamType_Region =					0x45,	//							kFormType_TESRegion

	// custom NVSE types
	kParamType_StringVar =			0x01,
	kParamType_Array =				0x100,	// only usable with compiler override; StandardCompile() will report unrecognized param type
};

enum CommandReturnType : uint8_t
{
	kRetnType_Default,
	kRetnType_Form,
	kRetnType_String,
	kRetnType_Array,
	kRetnType_ArrayIndex,
	kRetnType_Ambiguous,

	kRetnType_Max
};

#define COMMAND_ARGS_EX		const ScriptParameter *apParameters, const uint8_t* apScriptData, uint32_t& arOffset, Script* apScript, ScriptLocals* apLocals
#define PASS_COMMAND_ARGS	apParameters, apScriptData, apCallerRef, apContainerRef, apScript, apLocals, arResult, arOffset
#define PASS_CMD_ARGS_EVAL	apCallerRef, aParam1, aParam2, arResult
#define EXTRACT_ARGS_EX		apParameters, apScriptData, arOffset, apScript, apLocals
#define PASS_FMTSTR_ARGS	apParameters, apScriptData, arOffset, apScript, apLocals
#define EXTRACT_ARGS		apParameters, apScriptData, arOffset, apCallerRef, apContainerRef, apScript, apLocals

consteval uint16_t GetParamCount(nullptr_t) { return 0; }
template <uint16_t N>
consteval uint16_t GetParamCount(const ScriptParameter(&data)[N]) { return N; }

//Macro to make ScriptFunction definitions a bit less tedious

#define DEFINE_CMD_FULL(name, altName, description, refRequired, numParams, paramInfo, parser) \
	extern bool Cmd_ ## name ## _Execute(COMMAND_ARGS); \
	static const ScriptFunction (kCommandInfo_ ## name) = { \
	#name, \
	#altName, \
	0, \
	#description, \
	refRequired, \
	numParams, \
	paramInfo, \
	HANDLER(Cmd_ ## name ## _Execute), \
	parser, \
	nullptr, \
	0, \
	0 \
	};

#define DEFINE_CMD_FULL_VER(name, altName, description, refRequired, numParams, paramInfo, parser, major, minor, beta) \
	extern bool Cmd_ ## name ## _ ## major ## _ ## minor ## _ ## beta ## _Execute(COMMAND_ARGS); \
	static const ScriptFunction (kCommandInfo_ ## name ## _ ## major ## _ ## minor ## _ ## beta) = { \
	#name, \
	#altName, \
	0, \
	#description, \
	refRequired, \
	numParams, \
	paramInfo, \
	HANDLER(Cmd_ ## name ## _ ## major ## _ ## minor ## _ ## beta ## _Execute), \
	parser, \
	nullptr, \
	0, \
	0 \
	};

#define DEFINE_CMD_ALIAS(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, Cmd_Default_Parse)	

#define DEFINE_CMD_ALT_EXP(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, Cmd_Expression_Parse)	

#define DEFINE_CMD(name, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, Cmd_Default_Parse)

#define DEFINE_COMMAND_EXP(name, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_EXP(name, , description, refRequired, paramInfo)

#define DEFINE_CMD_VER_EXP(name, description, refRequired, paramInfo, major, minor, beta) \
	DEFINE_CMD_FULL_VER(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, Cmd_Expression_Parse, major, minor, beta)

#define DEFINE_COMMAND_PLUGIN(name, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, nullptr)

#define DEFINE_COMMAND_ALT_PLUGIN(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, nullptr)

#define DEFINE_COMMAND_PLUGIN_EXP(name, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, Cmd_Expression_Plugin_Parse)

#define DEFINE_COMMAND_ALT_PLUGIN_EXP(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, Cmd_Expression_Plugin_Parse)

// for commands which can be used as conditionals
#define DEFINE_CMD_ALT_COND_ANY(name, altName, description, refRequired, paramInfo, parser) \
	extern bool Cmd_ ## name ## _Execute(COMMAND_ARGS); \
	extern bool Cmd_ ## name ## _Eval(COMMAND_ARGS_EVAL); \
	static const ScriptFunction (kCommandInfo_ ## name) = { \
	#name,	\
	#altName,		\
	0,		\
	#description,	\
	refRequired,	\
	GetParamCount(paramInfo),	\
	paramInfo,	\
	HANDLER(Cmd_ ## name ## _Execute),	\
	parser,	\
	HANDLER_EVAL(Cmd_ ## name ## _Eval),	\
	0,	\
	0	\
	};

#define DEFINE_CMD_ALT_COND(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND_ANY(name, altName, description, refRequired, paramInfo, Cmd_Default_Parse)

#define DEFINE_CMD_ALT_COND_PLUGIN(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND_ANY(name, altName, description, refRequired, paramInfo, nullptr)

#define DEFINE_CMD_COND(name, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND(name, , description, refRequired, paramInfo)

#define DEFINE_CMD_COND_PLUGIN(name, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND_ANY(name, , description, refRequired, paramInfo, nullptr)


inline bool __cdecl Cmd_Default_Execute(COMMAND_ARGS) { return true; }
inline bool __cdecl Cmd_Default_Parse(COMMAND_ARGS_COMPILE) { return true; }
inline const pfnScriptCompile_t Cmd_Expression_Plugin_Parse = reinterpret_cast<pfnScriptCompile_t>(0x08000000);
inline bool __cdecl Cmd_Default_Eval(COMMAND_ARGS_EVAL) { return true; }


#ifdef GAME
#define HANDLER(x)	x
#define HANDLER_EVAL(x)	x
#else
#define HANDLER(x) reinterpret_cast<pfnScriptExecute_t>(0x5CA000)
#define HANDLER_EVAL(x)	reinterpret_cast<pfnScriptCondition_t>(0x5BB810)
#endif