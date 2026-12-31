#pragma once

#include "CommandTable.h"
#include "ScriptUtils.h"

inline const ScriptParameter kParams_OneInt_ThreeScriptVars[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
};

inline const ScriptParameter kParams_OneInt[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_TwoInts[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_TwoInts_OneOptionalInt[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneRef_OneOptionalInt[] = {
	{ "Target", SCRIPT_PARAM_TYPE::REFERENCE, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneOptionalInt[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneInt_OneOptionalInt[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneFloat[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneString[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_OneOptionalString[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 1 },
};

inline const ScriptParameter kParams_OneString_TwoInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneString_OneFloat[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneString_OneOptionalFloat[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
};

inline const ScriptParameter kParams_OneString_OneOptionalObjectRef[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
};

inline const ScriptParameter kParams_OneString_OneOptionalForm[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
};

inline const ScriptParameter kParams_OneString_OneOptionalFloat_TwoOptionalInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneString_OneOptionalFloat_ThreeOptionalInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneString_OneOptionalFloat_FourOptionalInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneString_OneOptionalFloat_FiveOptionalInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_TwoFloats[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_TwoFloats_OneOptionalInt[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneObjectID[] = {
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 0 },
};

inline const ScriptParameter kParams_OneOptionalObjectID[] = {
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 1 },
};

inline const ScriptParameter kParams_OneInt_OneOptionalObjectID[] = {
	{ "Path Type", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 1 },
};

inline const ScriptParameter kParams_OneObjectID_OneInt[] = {
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneFloat_OneOptionalObjectID[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 1 },
};

inline const ScriptParameter kParams_OneMagicItem_OneOptionalObjectID[] = {
	{ "Magic Item", SCRIPT_PARAM_TYPE::MAGIC_ITEM, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 1 },
};

inline const ScriptParameter kParams_OneInventoryItem_OneOptionalObjectID[] = {
	{ "Inv Item", SCRIPT_PARAM_TYPE::MAGIC_ITEM, 0 },
	{ "Target Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 1 },
};

inline const ScriptParameter kParams_OneFormList_OneOptionalObjectID[] = {
	{ "Form List", SCRIPT_PARAM_TYPE::FORM_LIST, 0 },
	{ "Target Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 1 },
};

inline const ScriptParameter kParams_OneActorValue[] = {
	{ "Actor Value", SCRIPT_PARAM_TYPE::ACTOR_VALUE, 0 },
};

#define FORMAT_STRING_PARAMS 	\
	{ "Format String", SCRIPT_PARAM_TYPE::STRING, 0 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }, \
	{ "Variable", SCRIPT_PARAM_TYPE::FLOAT, 1 }

inline const ScriptParameter kParams_FormatString[21] = {
	FORMAT_STRING_PARAMS
};

#define SIZEOF_FMT_STRING_PARAMS 21
#define NUM_PARAMS(paramInfoName) SIZEOF_ARRAY(paramInfoName, ScriptParameter)

inline const ScriptParameter kParams_OneActorRef[] = {
	{ "Actor", SCRIPT_PARAM_TYPE::ACTOR, 0 },
};

inline const ScriptParameter kParams_OneOptionalActorRef[] = {
	{ "Actor", SCRIPT_PARAM_TYPE::ACTOR, 1 },
};

inline const ScriptParameter kParams_Axis[] = {
	{ "Axis", SCRIPT_PARAM_TYPE::AXIS, 0 },
};

inline const ScriptParameter kParams_OneAxis_OneOptionalInt[] = {
	{ "Axis", SCRIPT_PARAM_TYPE::AXIS, 0 },
	{ "Flag", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_FormList[] = {
	{ "Form List", SCRIPT_PARAM_TYPE::FORM_LIST, 0 },
};

inline const ScriptParameter kParams_TwoStrings[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_OneObject[] = {
	{ "Target Item", SCRIPT_PARAM_TYPE::TESOBJECT, 0 },
};

inline const ScriptParameter kParams_OneOptionalObject[] = {
	{ "Target Item", SCRIPT_PARAM_TYPE::TESOBJECT, 1 },
};

inline const ScriptParameter kParams_OneString_OneOptionalObject[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::TESOBJECT, 1 },
};

inline const ScriptParameter kParams_OneObject_OneOptionalObject[] = {
	{ "Target Item", SCRIPT_PARAM_TYPE::TESOBJECT, 0 },
	{ "Object", SCRIPT_PARAM_TYPE::TESOBJECT, 1 },
};

inline const ScriptParameter kParams_OneInt_OneOptionalObject[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::TESOBJECT, 1 },
};

inline const ScriptParameter kParams_SetEquippedFloat[] = {
	{ "Value", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Slot", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_FormList_Integer[] = {
	{ "Form List", SCRIPT_PARAM_TYPE::FORM_LIST, 0 },
	{ "Index", SCRIPT_PARAM_TYPE::INTEGER, 0 }
};

inline const ScriptParameter kParams_OneQuest[] = {
	{ "Quest", SCRIPT_PARAM_TYPE::QUEST, 0 },
};

inline const ScriptParameter kParams_OneNPC[] = {
	{ "NPC", SCRIPT_PARAM_TYPE::NPC, 1 },
};

inline const ScriptParameter kParams_OneOptionalObjectRef[] = {
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
};

inline const ScriptParameter kParams_OneInt_OneOptionalObjectRef[] = {
	{ "Flag", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
};

inline const ScriptParameter kParams_OneIndex_OneOptionalObjectRef[] = {
	{ "Index", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
};

inline const ScriptParameter kParams_OnePackage_OneIndex_OneOptionalObjectRef[] = {
	{ "Package", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Index", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
};

inline const ScriptParameter kParams_OneForm_OneOptionalObjectRef[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
};

inline const ScriptParameter kParams_OneForm_OneInt[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_TwoForms_OneInt[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_TwoForms_OneOptionalFloat[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
};

inline const ScriptParameter kParams_OneForm[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
};

inline const ScriptParameter kParams_OneForm_OneFloat[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneForm_OneFloat_OneOptionalInt[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneForm_OneOptionalForm[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
};

inline const ScriptParameter kParams_OneOptionalForm[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
};

inline const ScriptParameter kParams_EquipItem[] = {
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 0 },
	{ "Silent", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Lock Equip", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneFaction[] = {
	{ "Faction", SCRIPT_PARAM_TYPE::FACTION, 0 },
};

inline const ScriptParameter kParams_OneOptionalActorBase[] = {
	{ "Actor Base", SCRIPT_PARAM_TYPE::ACTOR_BASE, 1 },
};

inline const ScriptParameter kParams_OneInt_OneOptionalActorBase[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Actor Base", SCRIPT_PARAM_TYPE::ACTOR_BASE, 1 },
};

inline const ScriptParameter kParams_OneReputation[] = {
	{ "Reputation", SCRIPT_PARAM_TYPE::REPUTATION, 0 },
};

inline const ScriptParameter kParams_GetReputationFormIcon[] = {
	{ "Reputation", SCRIPT_PARAM_TYPE::REPUTATION, 0 },
	{ "Icon Type", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_SetReputationFormIcon[] = {
	{ "Reputation", SCRIPT_PARAM_TYPE::REPUTATION, 0 },
	{ "Icon Type", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Icon Path", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_OneRace[] = {
	{ "Race", SCRIPT_PARAM_TYPE::RACE, 0 },
};

inline const ScriptParameter kParams_GenericForm[] = {
	{ "Which", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Containing Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Index", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_GenericDeleteForm[] = {
	{ "Which", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Containing Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Index", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneInt_OneForm[] = {
	{ "Index", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
};

inline const ScriptParameter kParams_AnyExpr[] = {
	{ "Any Expression", kNVSEParamType_BasicType, 0 },
};

inline const ScriptParameter kParams_OneString_ThreeFloats[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_FourStrings[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "X_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Y_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Z_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_TwoRefs_TwoStrings[] = {
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_OneString_OneOptionalObjectID[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "ObjectID", SCRIPT_PARAM_TYPE::INV_OBJECT, 1 },
};

inline const ScriptParameter kParams_OneForm_OneString[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_OneString_TwoOptionalInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_TwoOptionalInts[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_ThreeOptionalInts[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_ThreeOptionalFloats[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
};

inline const ScriptParameter kParams_ar_SortEditor[] = {
	{ "Array", kNVSEParamType_Array, 0 },
	{ "Descending", kNVSEParamType_Number, 1 },
};

inline const ScriptParameter kParams_TwoStrings_OneOptionalString_FourOptionalInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneString_OneInt[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneInt_OneString[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_OneString_OneOptionalInt[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneString_ThreeOptionalInts[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneString_TwoOptionalInts_OneOptionalFloat[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
};

inline const ScriptParameter kParams_Event_OneForm[] = {
	{ "Set or Remove", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Flags", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 }
};

inline const ScriptParameter kParams_Event_TwoForms[] = {
	{ "Set or Remove", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Flags", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 }
};

inline const ScriptParameter kParams_Event[] = {
	{ "Set or Remove", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Flags", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_Event_OptionalFlag[] = {
	{ "Set or Remove", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Flags", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Optional Flags", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_Event_OneForm_OneInt[] = {
	{ "Set or Remove", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Flags", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_Event_OneInt[] = {
	{ "Set or Remove", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Flags", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneString_OneForm_OneOptionalInt[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneForm_TwoInts_OneForm[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 }
};

inline const ScriptParameter kParams_OneForm_OneInt_OneFloat[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 }
};

inline const ScriptParameter kParams_OneActorBase[] = {
	{ "Actor Base", SCRIPT_PARAM_TYPE::ACTOR_BASE, 0 },
};

inline const ScriptParameter kParams_OneWorldSpace[] = {
	{ "WorldSpace", SCRIPT_PARAM_TYPE::WORLDSPACE, 0 },
};

inline const ScriptParameter kParams_OneForm_OneInt_OneForm[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 }
};

inline const ScriptParameter kParams_OneInt_OneForm_OneInt[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 }
};

inline const ScriptParameter kParams_OneInt_OneFormList_OneInt[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form List", SCRIPT_PARAM_TYPE::FORM_LIST, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 }
};

inline const ScriptParameter kParams_OneForm_OneInt_OneForm_OneInt[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 }
};

inline const ScriptParameter kParams_OneForm_OneInt_OneString[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 }
};

inline const ScriptParameter kParams_OneOptionalFloat[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 },
};

inline const ScriptParameter kParams_ThreeFloats[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_ThreeFloats_OneInt_OneOptionalFloat[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 1 }
};

inline const ScriptParameter kParams_FiveFloats[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneInt_OneFloat[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneForm_OneOptionalInt[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneForm_OneInt_OneOptionalInt[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneObjectID_OneOptionalInt[] = {
	{ "Item", SCRIPT_PARAM_TYPE::INV_OBJECT, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneForm_TwoInts[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneForm_TwoInts_OneString[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
};

inline const ScriptParameter kParams_SixFloats[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneForm_ThreeInts[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneForm_FourInts[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneForm_FourInts_TwoOptionalForms_OneOptionalInt[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_TwoForms[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
};

inline const ScriptParameter kParams_OneString_OneInt_OneForm[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
};

inline const ScriptParameter kParams_OneIMOD[] = {
	{ "ImageSpace Modifier", SCRIPT_PARAM_TYPE::IMAGESPACE_MODIFIER, 0 },
};

inline const ScriptParameter kParams_OneIMOD_OneInt[] = {
	{ "ImageSpace Modifier", SCRIPT_PARAM_TYPE::IMAGESPACE_MODIFIER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_TwoStrings_OneInt[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneActorValue_OneOptionalInt[] = {
	{ "Actor Value", SCRIPT_PARAM_TYPE::ACTOR_VALUE, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_BMP[] = {
	{ "Filename", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "R_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "G_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "B_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneForm_OneWeatherID_OneInt_OneOptionalGlobal[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Weather", SCRIPT_PARAM_TYPE::WEATHER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Global", SCRIPT_PARAM_TYPE::GLOBAL, 1 }
};

inline const ScriptParameter kParams_ThreeStrings_OneInt[] = {
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 }
};

inline const ScriptParameter kParams_OneRef_OneInt[] = {
	{ "Target", SCRIPT_PARAM_TYPE::REFERENCE, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneRef_OneForm_OneInt[] = {
	{ "Target", SCRIPT_PARAM_TYPE::REFERENCE, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneRef[] = {
	{ "Target", SCRIPT_PARAM_TYPE::REFERENCE, 0 }
};

inline const ScriptParameter kParams_OneActorBase_TwoInts_OneFloat[] = {
	{ "Target", SCRIPT_PARAM_TYPE::ACTOR_BASE, 0 },
	{ "Property Type", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Property", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Value", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneActorBase_TwoInts[] = {
	{ "Target", SCRIPT_PARAM_TYPE::ACTOR_BASE, 0 },
	{ "Property Type", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Property", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_SixScriptVars[] = {
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
};

inline const ScriptParameter kParams_TwoScriptVars_OneOptionalScriptVar[] = {
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Script Var", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 1 },
};

inline const ScriptParameter kParams_OneForm_OneInt_OneOptionalForm[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 }
};

inline const ScriptParameter kParams_ThreeInts[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 }
};

inline const ScriptParameter kParams_OneDialogRes_OneTopic_OneInt_OneOptionalInt[] = {
	{ "Dialog Response", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Dialog Topic", SCRIPT_PARAM_TYPE::TOPIC, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneInt_OneOptionalForm[] = {
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
};

inline const ScriptParameter kSplatterParams[] = {
	{ "Count", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Duration", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Size Mult", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Opacity Mult", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Alpha Texture", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Color Texture", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Flare Texture", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "No Fade", SCRIPT_PARAM_TYPE::INTEGER, 1 }
};

inline const ScriptParameter kTransformParams[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "X", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Y", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Z", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "W", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Is Rotation", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "World Data", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Update", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneForm_OneInt_OneOptionalInt_OneOptionalForm[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
};

inline const ScriptParameter kParams_OneActorRef_OneInt[] = {
	{ "Actor", SCRIPT_PARAM_TYPE::ACTOR, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};

inline const ScriptParameter kParams_OneFloat_OneOptionalForm[] = {
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 }
};

inline const ScriptParameter kParams_EjectCasing[] = {
	{ "Target Node", SCRIPT_PARAM_TYPE::STRING, 1 },
	{ "Custom Casing Path", SCRIPT_PARAM_TYPE::STRING, 1 },
};

inline const ScriptParameter kParams_OneCasino[] = {
	{ "Casino", SCRIPT_PARAM_TYPE::CASINO, 1 },
};

inline const ScriptParameter kParams_OneCasinoOneInt[] = {
	{ "Casino", SCRIPT_PARAM_TYPE::CASINO, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_OneCasinoOneIntOneString[] = {
	{ "Casino", SCRIPT_PARAM_TYPE::CASINO, 1 },
	{ "Int", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "String", SCRIPT_PARAM_TYPE::STRING, 1 },
};

inline const ScriptParameter kParams_OneCasinoOneForm[] = {
	{ "Casino", SCRIPT_PARAM_TYPE::CASINO, 1 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 },
};

inline const ScriptParameter kParams_OneInteriorCell[] = {
	{ "Interior Cell", SCRIPT_PARAM_TYPE::INTERIOR_CELL, 0 },
};

inline const ScriptParameter kParams_OneInteriorCell_OneOptionalForm[] = {
	{ "Interior Cell", SCRIPT_PARAM_TYPE::INTERIOR_CELL, 0 },
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 1 }
};

inline const ScriptParameter kParams_OneBoolThreeFloats[] = {
	{ "Enable", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "X", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Y", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Z", SCRIPT_PARAM_TYPE::FLOAT, 0 },
};

inline const ScriptParameter kParams_OneBoolOneIntOneFloat[] = {
	{ "Enable", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Axis/Mode", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Angle", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Ref To Track", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
};

inline const ScriptParameter kParams_PathToRef[] = {
	{ "Target Reference", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Target Radius", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Face Target", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_IsNiSequenceActive[] = {
	{ "Sequence Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 1 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_StopNiSequence[] = {
	{ "Sequence Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Ease Out Time", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 1 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_GetTopicInfo[] = {
	{ "Form", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Int", SCRIPT_PARAM_TYPE::QUEST, 1 },
};

inline const ScriptParameter kParams_ThreeFloatsTwoOptionalFloats[] = {
	{ "X", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Y", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Z", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Target Radius", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Target Angle", SCRIPT_PARAM_TYPE::FLOAT, 1 },
};

inline const ScriptParameter kParams_SetPropertyValue[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Value", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_GetPropertyValue[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_SetNiLightValue[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Value", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_SetNiLightColor[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Red", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Green", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Blue", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_GetNiLightColor[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Red", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Green", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Blue", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_SetSwitchNodeIndex[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Index", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_GetSwitchNodeIndex[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_ScenegraphUpdate[] = {
	{ "Type", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Time", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Update Controllers", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 1 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 }
};

inline const ScriptParameter kParams_GetNiBound[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 1 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_ProjectionArgsLegacy[] = {
	{ "X_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Y_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Z_Out", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Handle Mode", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 }
};

inline const ScriptParameter kParams_ProjectionArgs[] = {
	{ "X_Out", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Y_Out", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Z_Out", SCRIPT_PARAM_TYPE::SCRIPT_VARIABLE, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Float", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "Handle Mode", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 }
};

inline const ScriptParameter kParams_CallPerRef[] = {
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Type Filter", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Distance Filter", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Angle Filter", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Cell", SCRIPT_PARAM_TYPE::ANY_FORM, 1 }
};

inline const ScriptParameter kParams_CallPerRefEx[] = {
	{ "Script", kNVSEParamType_Form, 0 },
	{ "Type Filter Array", kNVSEParamType_Array, 0 },
	{ "Distance Filter", kNVSEParamType_Number, 1 },
	{ "Angle Filter", kNVSEParamType_Number, 1 },
	{ "Cell", kNVSEParamType_Form, 1 }
};

inline const ScriptParameter kParams_CallPerMobileObject[] = {
	{ "Script", SCRIPT_PARAM_TYPE::ANY_FORM, 0 },
	{ "Process Level", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Type Filter", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Distance Filter", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Angle Filter", SCRIPT_PARAM_TYPE::FLOAT, 1 },
	{ "Space", SCRIPT_PARAM_TYPE::ANY_FORM, 1 }
};

inline const ScriptParameter kParams_CallPerMobileObjectEx[] = {
	{ "Script", kNVSEParamType_Form, 0 },
	{ "Process Level", kNVSEParamType_Number, 0 },
	{ "Type Filter Array", kNVSEParamType_Array, 0 },
	{ "Distance Filter", kNVSEParamType_Number, 1 },
	{ "Angle Filter", kNVSEParamType_Number, 1 },
	{ "Space", kNVSEParamType_Form, 1 }
};

inline const ScriptParameter kParams_OneArray[] = {
	{ "Array", kNVSEParamType_Array, 0 }
};

inline const ScriptParameter kParams_SetNiPSysModifierValue[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Value", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_GetNiPSysModifierValue[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Item", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_SetParticleEmitterSpawnRate[] = {
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 0 },
	{ "Value", SCRIPT_PARAM_TYPE::FLOAT, 0 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_RemapLand[] = {
	{ "Target Land FormID", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Source WorldSpace", SCRIPT_PARAM_TYPE::WORLDSPACE, 1 },
	{ "Source Cell X", SCRIPT_PARAM_TYPE::INTEGER, 1 },
	{ "Source Cell Y", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_ApplyModelTextureSwap[] = {
	{ "Base Form", SCRIPT_PARAM_TYPE::TESOBJECT, 0 },
	{ "Block Name", SCRIPT_PARAM_TYPE::STRING, 1 },
	{ "Reference", SCRIPT_PARAM_TYPE::REFERENCE, 1 },
	{ "First Person", SCRIPT_PARAM_TYPE::INTEGER, 1 },
};

inline const ScriptParameter kParams_SwapLandscapeLOD[] = {
	{ "WorldSpace", SCRIPT_PARAM_TYPE::WORLDSPACE, 0 },
	{ "Cell X", SCRIPT_PARAM_TYPE::INTEGER, 0 },
	{ "Cell Y", SCRIPT_PARAM_TYPE::INTEGER, 0 },
};