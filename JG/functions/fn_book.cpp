#include "fn_book.h"
#include "Bethesda/TESObjectBOOK.hpp"
#include "Bethesda/Interface.hpp"
#include "JG/ScriptUtils.hpp"

bool Cmd_GetBookFlags_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectBOOK* pBook = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook) && pBook && IS_ID(pBook, TESObjectBOOK)) {
		arResult.dVal = pBook->kData.ucFlags;
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetBookFlags >> %.f", arResult);
	}
	return true;
}

bool Cmd_SetBookFlags_Execute(COMMAND_ARGS) {
	arResult.Reset();
	uint32_t uiFlags = 0;
	TESObjectBOOK* pBook = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook, &uiFlags) && pBook && IS_ID(pBook, TESObjectBOOK)) {
		pBook->kData.ucFlags = uiFlags;
		arResult.dVal = 1;
	}
	return true;
}

bool Cmd_GetBookSkill_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectBOOK* pBook = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook) && pBook && IS_ID(pBook, TESObjectBOOK)) {
		arResult.dVal = pBook->GetTeaches();
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetBookSkill >> %.f", arResult);
	}
	return true;
}

bool Cmd_SetBookSkill_Execute(COMMAND_ARGS) {
	arResult.Reset();
	TESObjectBOOK* pBook = nullptr;
	ActorValue::Index eActorValue = ActorValue::Index::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook, &eActorValue) && pBook && IS_ID(pBook, TESObjectBOOK) && ScriptUtils::InRange(eActorValue)) {
		pBook->SetTeaches(eActorValue);
		arResult.dVal = 1;
	}
	return true;
}