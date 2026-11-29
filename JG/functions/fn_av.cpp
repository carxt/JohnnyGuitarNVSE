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

bool Cmd_GetThresholdedActorValue_Eval(COMMAND_ARGS_EVAL) {
	arResult.Reset();
	if (apCallerRef && apCallerRef->IsActor()) {
		const ActorValue::Index eActorValue = aParam1.As<ActorValue::Index>();
		arResult.dVal = static_cast<Actor*>(apCallerRef)->GetClampedActorValueF(eActorValue);
	}
	return true;
}

bool Cmd_GetThresholdedActorValue_Execute(COMMAND_ARGS) {
	arResult.Reset();
	ActorValue::Index eActorValue = ActorValue::Index::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &eActorValue) && apCallerRef->IsActor()) {
		Cmd_GetThresholdedActorValue_Eval(apCallerRef, eActorValue, nullptr, arResult);
		if (Script::GetConsoleOuput())
			Interface::PrintLine("GetThresholdAV %s >> %.2f", ActorValue::GetActorValueName(eActorValue), arResult);
	}
	return true;
}

STACK_FRAME_OPT_ENABLE
bool Cmd_GetActorValueAlt_Execute(COMMAND_ARGS) {
	return Cmd_GetAV(PASS_COMMAND_ARGS);
}

bool Cmd_SetActorValueAlt_Execute(COMMAND_ARGS) {
	return Cmd_SetAV(PASS_COMMAND_ARGS);
}

bool Cmd_ForceActorValueAlt_Execute(COMMAND_ARGS) {
	return Cmd_ForceAV(PASS_COMMAND_ARGS);
}

bool Cmd_DamageActorValueAlt_Execute(COMMAND_ARGS) {
	return Cmd_DamageAV(PASS_COMMAND_ARGS);
}

bool Cmd_RestoreActorValueAlt_Execute(COMMAND_ARGS) {
	return Cmd_RestoreAV(PASS_COMMAND_ARGS);
}

bool Cmd_GetBaseActorValueAlt_Execute(COMMAND_ARGS) {
	return Cmd_GetBaseAV(PASS_COMMAND_ARGS);
}

bool Cmd_ModActorValueAlt_Execute(COMMAND_ARGS) {
	return Cmd_ModAV(PASS_COMMAND_ARGS);
}
STACK_FRAME_OPT_RESET