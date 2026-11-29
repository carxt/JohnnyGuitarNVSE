#include "fn_av.h"
#include "Bethesda/Actor.hpp"
#include "Bethesda/Interface.hpp"

inline pfnScriptExecute_t Cmd_GetAV		= reinterpret_cast<pfnScriptExecute_t>(0x5BD8A0);
inline pfnScriptExecute_t Cmd_SetAV		= reinterpret_cast<pfnScriptExecute_t>(0x5BDCD0);
inline pfnScriptExecute_t Cmd_ForceAV	= reinterpret_cast<pfnScriptExecute_t>(0x5BE190);
inline pfnScriptExecute_t Cmd_ModAV		= reinterpret_cast<pfnScriptExecute_t>(0x5BDE40);
inline pfnScriptExecute_t Cmd_DamageAV	= reinterpret_cast<pfnScriptExecute_t>(0x5BDF20);
inline pfnScriptExecute_t Cmd_RestoreAV	= reinterpret_cast<pfnScriptExecute_t>(0x5BE080);
inline pfnScriptExecute_t Cmd_GetBaseAV	= reinterpret_cast<pfnScriptExecute_t>(0x5BE6E0);

SCRIPT_FN_CONDITION(GetThresholdedActorValue) {
	arResult.Reset();
	if (apCallerRef && apCallerRef->IsActor()) {
		const ActorValue::Index eActorValue = aParam1.As<ActorValue::Index>();
		arResult.dVal = static_cast<Actor*>(apCallerRef)->GetClampedActorValueF(eActorValue);
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetThresholdedActorValue) {
	arResult.Reset();
	ActorValue::Index eActorValue = ActorValue::Index::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &eActorValue) && apCallerRef->IsActor()) {
		SCRIPT_FN_CONDITION_NAME(GetThresholdedActorValue)(apCallerRef, eActorValue, nullptr, arResult);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetThresholdAV %s >> %.2f", ActorValue::GetActorValueName(eActorValue), arResult);
	}
	return true;
}

STACK_FRAME_OPT_ENABLE
SCRIPT_FN_EXECUTE(GetActorValueAlt) {
	return Cmd_GetAV(PASS_COMMAND_ARGS);
}

SCRIPT_FN_EXECUTE(SetActorValueAlt) {
	return Cmd_SetAV(PASS_COMMAND_ARGS);
}

SCRIPT_FN_EXECUTE(ForceActorValueAlt) {
	return Cmd_ForceAV(PASS_COMMAND_ARGS);
}

SCRIPT_FN_EXECUTE(DamageActorValueAlt) {
	return Cmd_DamageAV(PASS_COMMAND_ARGS);
}

SCRIPT_FN_EXECUTE(RestoreActorValueAlt) {
	return Cmd_RestoreAV(PASS_COMMAND_ARGS);
}

SCRIPT_FN_EXECUTE(GetBaseActorValueAlt) {
	return Cmd_GetBaseAV(PASS_COMMAND_ARGS);
}

SCRIPT_FN_EXECUTE(ModActorValueAlt) {
	return Cmd_ModAV(PASS_COMMAND_ARGS);
}
STACK_FRAME_OPT_RESET