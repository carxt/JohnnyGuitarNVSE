#pragma once

#include "CommandTable.h"
#include "ScriptUtils.h"

inline const ParamInfo kParams_OneInt_ThreeScriptVars[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_ScriptVariable, 0 },
	{ "Int", kParamType_ScriptVariable, 0 },
	{ "Int", kParamType_ScriptVariable, 0 },
};

inline const ParamInfo kParams_OneInt[] = {
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_TwoInts[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_TwoInts_OneOptionalInt[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneRef_OneOptionalInt[] = {
	{ "Target", kParamType_ObjectRef, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneOptionalInt[] = {
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneInt_OneOptionalInt[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneFloat[] = {
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneString[] = {
	{ "String", kParamType_String, 0 },
};

inline const ParamInfo kParams_OneOptionalString[] = {
	{ "String", kParamType_String, 1 },
};

inline const ParamInfo kParams_OneString_TwoInts[] = {
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneString_OneFloat[] = {
	{ "String", kParamType_String, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneString_OneOptionalFloat[] = {
	{ "String", kParamType_String, 0 },
	{ "Float", kParamType_Float, 1 },
};

inline const ParamInfo kParams_OneString_OneOptionalObjectRef[] = {
	{ "String", kParamType_String, 0 },
	{ "Reference", kParamType_ObjectRef, 1 },
};

inline const ParamInfo kParams_OneString_OneOptionalFloat_TwoOptionalInts[] = {
	{ "String", kParamType_String, 0 },
	{ "Float", kParamType_Float, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneString_OneOptionalFloat_ThreeOptionalInts[] = {
	{ "String", kParamType_String, 0 },
	{ "Float", kParamType_Float, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneString_OneOptionalFloat_FourOptionalInts[] = {
	{ "String", kParamType_String, 0 },
	{ "Float", kParamType_Float, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneString_OneOptionalFloat_FiveOptionalInts[] = {
	{ "String", kParamType_String, 0 },
	{ "Float", kParamType_Float, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_TwoFloats[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_TwoFloats_OneOptionalInt[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneObjectID[] = {
	{ "Item", kParamType_ObjectID, 0 },
};

inline const ParamInfo kParams_OneOptionalObjectID[] = {
	{ "Item", kParamType_ObjectID, 1 },
};

inline const ParamInfo kParams_OneInt_OneOptionalObjectID[] = {
	{ "Path Type", kParamType_Integer, 0 },
	{ "Item", kParamType_ObjectID, 1 },
};

inline const ParamInfo kParams_OneObjectID_OneInt[] = {
	{ "Item", kParamType_ObjectID, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneFloat_OneOptionalObjectID[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Item", kParamType_ObjectID, 1 },
};

inline const ParamInfo kParams_OneMagicItem_OneOptionalObjectID[] = {
	{ "Magic Item", kParamType_MagicItem, 0 },
	{ "Item", kParamType_ObjectID, 1 },
};

inline const ParamInfo kParams_OneInventoryItem_OneOptionalObjectID[] = {
	{ "Inv Item", kParamType_MagicItem, 0 },
	{ "Target Item", kParamType_ObjectID, 1 },
};

inline const ParamInfo kParams_OneFormList_OneOptionalObjectID[] = {
	{ "Form List", kParamType_FormList, 0 },
	{ "Target Item", kParamType_ObjectID, 1 },
};

inline const ParamInfo kParams_OneActorValue[] = {
	{ "Actor Value", kParamType_ActorValue, 0 },
};

#define FORMAT_STRING_PARAMS 	\
	{ "Format String", kParamType_String, 0 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }, \
	{ "Variable", kParamType_Float, 1 }

inline const ParamInfo kParams_FormatString[21] = {
	FORMAT_STRING_PARAMS
};

#define SIZEOF_FMT_STRING_PARAMS 21
#define NUM_PARAMS(paramInfoName) SIZEOF_ARRAY(paramInfoName, ParamInfo)

inline const ParamInfo kParams_OneActorRef[] = {
	{ "Actor", kParamType_Actor, 0 },
};

inline const ParamInfo kParams_OneOptionalActorRef[] = {
	{ "Actor", kParamType_Actor, 1 },
};

inline const ParamInfo kParams_Axis[] = {
	{ "Axis", kParamType_Axis, 0 },
};

inline const ParamInfo kParams_OneAxis_OneOptionalInt[] = {
	{ "Axis", kParamType_Axis, 0 },
	{ "Flag", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_FormList[] = {
	{ "Form List", kParamType_FormList, 0 },
};

inline const ParamInfo kParams_TwoStrings[] = {
	{ "String", kParamType_String, 0 },
	{ "String", kParamType_String, 0 },
};

inline const ParamInfo kParams_OneObject[] = {
	{ "Target Item", kParamType_TESObject, 0 },
};

inline const ParamInfo kParams_OneOptionalObject[] = {
	{ "Target Item", kParamType_TESObject, 1 },
};

inline const ParamInfo kParams_OneString_OneOptionalObject[] = {
	{ "String", kParamType_String, 0 },
	{ "Item", kParamType_TESObject, 1 },
};

inline const ParamInfo kParams_OneObject_OneOptionalObject[] = {
	{ "Target Item", kParamType_TESObject, 0 },
	{ "Object", kParamType_TESObject, 1 },
};

inline const ParamInfo kParams_OneInt_OneOptionalObject[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Item", kParamType_TESObject, 1 },
};

inline const ParamInfo kParams_SetEquippedFloat[] = {
	{ "Value", kParamType_Float, 0 },
	{ "Slot", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_FormList_Integer[] = {
	{ "Form List", kParamType_FormList, 0 },
	{ "Index", kParamType_Integer, 0 }
};

inline const ParamInfo kParams_OneQuest[] = {
	{ "Quest", kParamType_Quest, 0 },
};

inline const ParamInfo kParams_OneNPC[] = {
	{ "NPC", kParamType_NPC, 1 },
};

inline const ParamInfo kParams_OneOptionalObjectRef[] = {
	{ "Reference", kParamType_ObjectRef, 1 },
};

inline const ParamInfo kParams_OneInt_OneOptionalObjectRef[] = {
	{ "Flag", kParamType_Integer, 0 },
	{ "Reference", kParamType_ObjectRef, 1 },
};

inline const ParamInfo kParams_OneIndex_OneOptionalObjectRef[] = {
	{ "Index", kParamType_Integer, 0 },
	{ "Reference", kParamType_ObjectRef, 1 },
};

inline const ParamInfo kParams_OnePackage_OneIndex_OneOptionalObjectRef[] = {
	{ "Package", kParamType_AnyForm, 0 },
	{ "Index", kParamType_Integer, 0 },
	{ "Reference", kParamType_ObjectRef, 1 },
};

inline const ParamInfo kParams_OneForm_OneOptionalObjectRef[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Reference", kParamType_ObjectRef, 1 },
};

inline const ParamInfo kParams_OneForm_OneInt[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_TwoForms_OneInt[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_TwoForms_OneOptionalFloat[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Form", kParamType_AnyForm, 0 },
	{ "Float", kParamType_Float, 1 },
};

inline const ParamInfo kParams_OneForm[] = {
	{ "Form", kParamType_AnyForm, 0 },
};

inline const ParamInfo kParams_OneForm_OneFloat[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneForm_OneFloat_OneOptionalInt[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneForm_OneOptionalForm[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Form", kParamType_AnyForm, 1 },
};

inline const ParamInfo kParams_OneOptionalForm[] = {
	{ "Form", kParamType_AnyForm, 1 },
};

inline const ParamInfo kParams_EquipItem[] = {
	{ "Item", kParamType_ObjectID, 0 },
	{ "Silent", kParamType_Integer, 1 },
	{ "Lock Equip", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneFaction[] = {
	{ "Faction", kParamType_Faction, 0 },
};

inline const ParamInfo kParams_OneOptionalActorBase[] = {
	{ "Actor Base", kParamType_ActorBase, 1 },
};

inline const ParamInfo kParams_OneInt_OneOptionalActorBase[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Actor Base", kParamType_ActorBase, 1 },
};

inline const ParamInfo kParams_OneReputation[] = {
	{ "Reputation", kParamType_Reputation, 0 },
};

inline const ParamInfo kParams_GetReputationFormIcon[] = {
	{ "Reputation", kParamType_Reputation, 0 },
	{ "Icon Type", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_SetReputationFormIcon[] = {
	{ "Reputation", kParamType_Reputation, 0 },
	{ "Icon Type", kParamType_Integer, 0 },
	{ "Icon Path", kParamType_String, 0 },
};

inline const ParamInfo kParams_OneRace[] = {
	{ "Race", kParamType_Race, 0 },
};

inline const ParamInfo kParams_GenericForm[] = {
	{ "Which", kParamType_Integer, 0 },
	{ "Containing Form", kParamType_AnyForm, 0 },
	{ "Form", kParamType_AnyForm, 0 },
	{ "Index", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_GenericDeleteForm[] = {
	{ "Which", kParamType_Integer, 0 },
	{ "Containing Form", kParamType_AnyForm, 0 },
	{ "Index", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneInt_OneForm[] = {
	{ "Index", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 0 },
};

inline const ParamInfo kParams_AnyExpr[] = {
	{ "Any Expression", kNVSEParamType_BasicType, 0 },
};

inline const ParamInfo kParams_OneString_ThreeFloats[] = {
	{ "String", kParamType_String, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_FourStrings[] = {
	{ "String", kParamType_String, 0 },
	{ "X_Out", kParamType_String, 0 },
	{ "Y_Out", kParamType_String, 0 },
	{ "Z_Out", kParamType_String, 0 },
};

inline const ParamInfo kParams_TwoRefs_TwoStrings[] = {
	{ "Reference", kParamType_ObjectRef, 0 },
	{ "Reference", kParamType_ObjectRef, 0 },
	{ "String", kParamType_String, 0 },
	{ "String", kParamType_String, 0 },
};

inline const ParamInfo kParams_OneString_OneOptionalObjectID[] = {
	{ "String", kParamType_String, 0 },
	{ "ObjectID", kParamType_ObjectID, 1 },
};

inline const ParamInfo kParams_OneForm_OneString[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "String", kParamType_String, 0 },
};

inline const ParamInfo kParams_OneString_TwoOptionalInts[] = {
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_TwoOptionalInts[] = {
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_ThreeOptionalInts[] = {
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_ThreeOptionalFloats[] = {
	{ "Float", kParamType_Float, 1 },
	{ "Float", kParamType_Float, 1 },
	{ "Float", kParamType_Float, 1 },
};

inline const ParamInfo kParams_ar_SortEditor[] = {
	{ "Array", kNVSEParamType_Array, 0 },
	{ "Descending", kNVSEParamType_Number, 1 },
};

inline const ParamInfo kParams_TwoStrings_OneOptionalString_FourOptionalInts[] = {
	{ "String", kParamType_String, 0 },
	{ "String", kParamType_String, 0 },
	{ "String", kParamType_String, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneString_OneInt[] = {
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneInt_OneString[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "String", kParamType_String, 0 },
};

inline const ParamInfo kParams_OneString_OneOptionalInt[] = {
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneString_ThreeOptionalInts[] = {
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneString_TwoOptionalInts_OneOptionalFloat[] = {
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "Float", kParamType_Float, 1 },
};

inline const ParamInfo kParams_Event_OneForm[] = {
	{ "Set or Remove", kParamType_Integer, 0 },
	{ "Script", kParamType_AnyForm, 0 },
	{ "Flags", kParamType_Integer, 1 },
	{ "Form", kParamType_AnyForm, 1 }
};

inline const ParamInfo kParams_Event_TwoForms[] = {
	{ "Set or Remove", kParamType_Integer, 0 },
	{ "Script", kParamType_AnyForm, 0 },
	{ "Flags", kParamType_Integer, 1 },
	{ "Form", kParamType_AnyForm, 1 },
	{ "Form", kParamType_AnyForm, 1 }
};

inline const ParamInfo kParams_Event[] = {
	{ "Set or Remove", kParamType_Integer, 0 },
	{ "Script", kParamType_AnyForm, 0 },
	{ "Flags", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_Event_OptionalFlag[] = {
	{ "Set or Remove", kParamType_Integer, 0 },
	{ "Script", kParamType_AnyForm, 0 },
	{ "Flags", kParamType_Integer, 1 },
	{ "Optional Flags", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_Event_OneForm_OneInt[] = {
	{ "Set or Remove", kParamType_Integer, 0 },
	{ "Script", kParamType_AnyForm, 0 },
	{ "Flags", kParamType_Integer, 1 },
	{ "Form", kParamType_AnyForm, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_Event_OneInt[] = {
	{ "Set or Remove", kParamType_Integer, 0 },
	{ "Script", kParamType_AnyForm, 0 },
	{ "Flags", kParamType_Integer, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneString_OneForm_OneOptionalInt[] = {
	{ "String", kParamType_String, 0 },
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneForm_TwoInts_OneForm[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 0 }
};

inline const ParamInfo kParams_OneForm_OneInt_OneFloat[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Float", kParamType_Float, 0 }
};

inline const ParamInfo kParams_OneActorBase[] = {
	{ "Actor Base", kParamType_ActorBase, 0 },
};

inline const ParamInfo kParams_OneWorldSpace[] = {
	{ "WorldSpace", kParamType_WorldSpace, 0 },
};

inline const ParamInfo kParams_OneForm_OneInt_OneForm[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 0 }
};

inline const ParamInfo kParams_OneInt_OneForm_OneInt[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 }
};

inline const ParamInfo kParams_OneInt_OneFormList_OneInt[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Form List", kParamType_FormList, 0 },
	{ "Int", kParamType_Integer, 0 }
};

inline const ParamInfo kParams_OneForm_OneInt_OneForm_OneInt[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 }
};

inline const ParamInfo kParams_OneForm_OneInt_OneString[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "String", kParamType_String, 0 }
};

inline const ParamInfo kParams_OneOptionalFloat[] = {
	{ "Float", kParamType_Float, 1 },
};

inline const ParamInfo kParams_ThreeFloats[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_ThreeFloats_OneInt_OneOptionalFloat[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Float", kParamType_Float, 1 }
};

inline const ParamInfo kParams_FiveFloats[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneInt_OneFloat[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneForm_OneOptionalInt[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneForm_OneInt_OneOptionalInt[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneObjectID_OneOptionalInt[] = {
	{ "Item", kParamType_ObjectID, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneForm_TwoInts[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneForm_TwoInts_OneString[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "String", kParamType_String, 0 },
};

inline const ParamInfo kParams_SixFloats[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneForm_ThreeInts[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneForm_FourInts[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneForm_FourInts_TwoOptionalForms_OneOptionalInt[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 1 },
	{ "Form", kParamType_AnyForm, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_TwoForms[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Form", kParamType_AnyForm, 0 },
};

inline const ParamInfo kParams_OneString_OneInt_OneForm[] = {
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 0 },
};

inline const ParamInfo kParams_OneIMOD[] = {
	{ "ImageSpace Modifier", kParamType_ImageSpaceModifier, 0 },
};

inline const ParamInfo kParams_OneIMOD_OneInt[] = {
	{ "ImageSpace Modifier", kParamType_ImageSpaceModifier, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_TwoStrings_OneInt[] = {
	{ "String", kParamType_String, 0 },
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneActorValue_OneOptionalInt[] = {
	{ "Actor Value", kParamType_ActorValue, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_BMP[] = {
	{ "Filename", kParamType_String, 0 },
	{ "R_Out", kParamType_String, 0 },
	{ "G_Out", kParamType_String, 0 },
	{ "B_Out", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneForm_OneWeatherID_OneInt_OneOptionalGlobal[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Weather", kParamType_WeatherID, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Global", kParamType_Global, 1 }
};

inline const ParamInfo kParams_ThreeStrings_OneInt[] = {
	{ "String", kParamType_String, 0 },
	{ "String", kParamType_String, 0 },
	{ "String", kParamType_String, 0 },
	{ "Int", kParamType_Integer, 0 }
};

inline const ParamInfo kParams_OneRef_OneInt[] = {
	{ "Target", kParamType_ObjectRef, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneRef_OneForm_OneInt[] = {
	{ "Target", kParamType_ObjectRef, 0 },
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneRef[] = {
	{ "Target", kParamType_ObjectRef, 0 }
};

inline const ParamInfo kParams_OneActorBase_TwoInts_OneFloat[] = {
	{ "Target", kParamType_ActorBase, 0 },
	{ "Property Type", kParamType_Integer, 0 },
	{ "Property", kParamType_Integer, 0 },
	{ "Value", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneActorBase_TwoInts[] = {
	{ "Target", kParamType_ActorBase, 0 },
	{ "Property Type", kParamType_Integer, 0 },
	{ "Property", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_SixScriptVars[] = {
	{ "Script Var", kParamType_ScriptVariable, 0 },
	{ "Script Var", kParamType_ScriptVariable, 0 },
	{ "Script Var", kParamType_ScriptVariable, 0 },
	{ "Script Var", kParamType_ScriptVariable, 0 },
	{ "Script Var", kParamType_ScriptVariable, 0 },
	{ "Script Var", kParamType_ScriptVariable, 0 },
};

inline const ParamInfo kParams_TwoScriptVars_OneOptionalScriptVar[] = {
	{ "Script Var", kParamType_ScriptVariable, 0 },
	{ "Script Var", kParamType_ScriptVariable, 0 },
	{ "Script Var", kParamType_ScriptVariable, 1 },
};

inline const ParamInfo kParams_OneForm_OneInt_OneOptionalForm[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 1 }
};

inline const ParamInfo kParams_ThreeInts[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 0 }
};

inline const ParamInfo kParams_OneDialogRes_OneTopic_OneInt_OneOptionalInt[] = {
	{ "Dialog Response", kParamType_AnyForm, 0 },
	{ "Dialog Topic", kParamType_Topic, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneInt_OneOptionalForm[] = {
	{ "Int", kParamType_Integer, 0 },
	{ "Form", kParamType_AnyForm, 1 },
};

inline const ParamInfo kSplatterParams[] = {
	{ "Count", kParamType_Integer, 0 },
	{ "Duration", kParamType_Float, 0 },
	{ "Size Mult", kParamType_Float, 0 },
	{ "Opacity Mult", kParamType_Float, 0 },
	{ "Alpha Texture", kParamType_String, 0 },
	{ "Color Texture", kParamType_String, 0 },
	{ "Flare Texture", kParamType_String, 0 },
	{ "No Fade", kParamType_Integer, 1 }
};

inline const ParamInfo kTransformParams[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "X", kParamType_Float, 0 },
	{ "Y", kParamType_Float, 0 },
	{ "Z", kParamType_Float, 0 },
	{ "W", kParamType_Float, 0 },
	{ "Is Rotation", kParamType_Integer, 0 },
	{ "World Data", kParamType_Integer, 0 },
	{ "Update", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneForm_OneInt_OneOptionalInt_OneOptionalForm[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Integer, 0 },
	{ "Int", kParamType_Integer, 1 },
	{ "Form", kParamType_AnyForm, 1 },
};

inline const ParamInfo kParams_OneActorRef_OneInt[] = {
	{ "Actor", kParamType_Actor, 0 },
	{ "Int", kParamType_Integer, 0 },
};

inline const ParamInfo kParams_OneFloat_OneOptionalForm[] = {
	{ "Float", kParamType_Float, 0 },
	{ "Form", kParamType_AnyForm, 1 }
};

inline const ParamInfo kParams_EjectCasing[] = {
	{ "Target Node", kParamType_String, 1 },
	{ "Custom Casing Path", kParamType_String, 1 },
};

inline const ParamInfo kParams_OneCasino[] = {
	{ "Casino", kParamType_Casino, 1 },
};

inline const ParamInfo kParams_OneCasinoOneInt[] = {
	{ "Casino", kParamType_Casino, 1 },
	{ "Int", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_OneCasinoOneIntOneString[] = {
	{ "Casino", kParamType_Casino, 1 },
	{ "Int", kParamType_Integer, 1 },
	{ "String", kParamType_String, 1 },
};

inline const ParamInfo kParams_OneCasinoOneForm[] = {
	{ "Casino", kParamType_Casino, 1 },
	{ "Form", kParamType_AnyForm, 1 },
};

inline const ParamInfo kParams_OneCell[] = {
	{ "Cell", kParamType_Cell, 0 },
};

inline const ParamInfo kParams_OneCell_OneOptionalForm[] = {
	{ "Cell", kParamType_Cell, 0 },
	{ "Form", kParamType_AnyForm, 1 }
};

inline const ParamInfo kParams_OneBoolThreeFloats[] = {
	{ "Enable", kParamType_Integer, 0 },
	{ "X", kParamType_Float, 0 },
	{ "Y", kParamType_Float, 0 },
	{ "Z", kParamType_Float, 0 },
};

inline const ParamInfo kParams_OneBoolOneIntOneFloat[] = {
	{ "Enable", kParamType_Integer, 0 },
	{ "Axis/Mode", kParamType_Integer, 0 },
	{ "Angle", kParamType_Float, 0 },
	{ "Ref To Track", kParamType_ObjectRef, 1 },
};

inline const ParamInfo kParams_PathToRef[] = {
	{ "Target Reference", kParamType_AnyForm, 0 },
	{ "Target Radius", kParamType_Float, 1 },
	{ "Face Target", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_IsNiSequenceActive[] = {
	{ "Sequence Name", kParamType_String, 0 },
	{ "Block Name", kParamType_String, 1 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_StopNiSequence[] = {
	{ "Sequence Name", kParamType_String, 0 },
	{ "Ease Out Time", kParamType_Float, 1 },
	{ "Block Name", kParamType_String, 1 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_GetTopicInfo[] = {
	{ "Form", kParamType_AnyForm, 0 },
	{ "Int", kParamType_Quest, 1 },
};

inline const ParamInfo kParams_ThreeFloatsTwoOptionalFloats[] = {
	{ "X", kParamType_Float, 0 },
	{ "Y", kParamType_Float, 0 },
	{ "Z", kParamType_Float, 0 },
	{ "Target Radius", kParamType_Float, 1 },
	{ "Target Angle", kParamType_Float, 1 },
};

inline const ParamInfo kParams_SetPropertyValue[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Item", kParamType_Integer, 0 },
	{ "Value", kParamType_Integer, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_GetPropertyValue[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Item", kParamType_Integer, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_SetNiLightValue[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Item", kParamType_Integer, 0 },
	{ "Value", kParamType_Float, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_SetNiLightColor[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Item", kParamType_Integer, 0 },
	{ "Red", kParamType_Float, 0 },
	{ "Green", kParamType_Float, 0 },
	{ "Blue", kParamType_Float, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_GetNiLightColor[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Item", kParamType_Integer, 0 },
	{ "Red", kParamType_ScriptVariable, 0 },
	{ "Green", kParamType_ScriptVariable, 0 },
	{ "Blue", kParamType_ScriptVariable, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_SetSwitchNodeIndex[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Index", kParamType_Integer, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_GetSwitchNodeIndex[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_ScenegraphUpdate[] = {
	{ "Type", kParamType_Integer, 0 },
	{ "Time", kParamType_Float, 1 },
	{ "Update Controllers", kParamType_Integer, 1 },
	{ "Block Name", kParamType_String, 1 },
	{ "First Person", kParamType_Integer, 1 }
};

inline const ParamInfo kParams_GetNiBound[] = {
	{ "Block Name", kParamType_String, 1 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_ProjectionArgsLegacy[] = {
	{ "X_Out", kParamType_String, 0 },
	{ "Y_Out", kParamType_String, 0 },
	{ "Z_Out", kParamType_String, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Handle Mode", kParamType_Integer, 0 },
	{ "Object Ref", kParamType_ObjectRef, 1 }
};

inline const ParamInfo kParams_ProjectionArgs[] = {
	{ "X_Out", kParamType_ScriptVariable, 0 },
	{ "Y_Out", kParamType_ScriptVariable, 0 },
	{ "Z_Out", kParamType_ScriptVariable, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Float", kParamType_Float, 0 },
	{ "Handle Mode", kParamType_Integer, 0 },
	{ "Object Ref", kParamType_ObjectRef, 1 }
};

inline const ParamInfo kParams_CallPerRef[] = {
	{ "Script", kParamType_AnyForm, 0 },
	{ "Type Filter", kParamType_Integer, 1 },
	{ "Distance Filter", kParamType_Float, 1 },
	{ "Angle Filter", kParamType_Float, 1 },
	{ "Cell", kParamType_AnyForm, 1 }
};

inline const ParamInfo kParams_CallPerRefEx[] = {
	{ "Script", kNVSEParamType_Form, 0 },
	{ "Type Filter Array", kNVSEParamType_Array, 0 },
	{ "Distance Filter", kNVSEParamType_Number, 1 },
	{ "Angle Filter", kNVSEParamType_Number, 1 },
	{ "Cell", kNVSEParamType_Form, 1 }
};

inline const ParamInfo kParams_CallPerMobileObject[] = {
	{ "Script", kParamType_AnyForm, 0 },
	{ "Process Level", kParamType_Integer, 0 },
	{ "Type Filter", kParamType_Integer, 1 },
	{ "Distance Filter", kParamType_Float, 1 },
	{ "Angle Filter", kParamType_Float, 1 },
	{ "Space", kParamType_AnyForm, 1 }
};

inline const ParamInfo kParams_CallPerMobileObjectEx[] = {
	{ "Script", kNVSEParamType_Form, 0 },
	{ "Process Level", kNVSEParamType_Number, 0 },
	{ "Type Filter Array", kNVSEParamType_Array, 0 },
	{ "Distance Filter", kNVSEParamType_Number, 1 },
	{ "Angle Filter", kNVSEParamType_Number, 1 },
	{ "Space", kNVSEParamType_Form, 1 }
};

inline const ParamInfo kParams_OneArray[] = {
	{ "Array", kNVSEParamType_Array, 0 }
};

inline const ParamInfo kParams_SetNiPSysModifierValue[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Item", kParamType_Integer, 0 },
	{ "Value", kParamType_Float, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_GetNiPSysModifierValue[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Item", kParamType_Integer, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_SetParticleEmitterSpawnRate[] = {
	{ "Block Name", kParamType_String, 0 },
	{ "Value", kParamType_Float, 0 },
	{ "First Person", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_RemapLand[] = {
	{ "Target Land FormID", kParamType_Integer, 0 },
	{ "Source WorldSpace", kParamType_WorldSpace, 1 },
	{ "Source Cell X", kParamType_Integer, 1 },
	{ "Source Cell Y", kParamType_Integer, 1 },
};

inline const ParamInfo kParams_ApplyModelTextureSwap[] = {
	{ "Base Form", kParamType_TESObject, 0 },
	{ "Block Name", kParamType_String, 1 },
	{ "Reference", kParamType_ObjectRef, 1 },
	{ "First Person", kParamType_Integer, 1 },
};