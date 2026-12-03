#include "fn_book.h"
#include "Bethesda/TESObjectBOOK.hpp"
#include "Bethesda/Interface.hpp"
#include "JG/ScriptUtils.hpp"

SCRIPT_FN_EXECUTE(GetBookFlags) {
	arResult.Reset();
	TESObjectBOOK* pBook = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook) && pBook && IS_FORM_TYPE(pBook, TESObjectBOOK)) {
		arResult.dVal = pBook->kData.ucFlags;
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetBookFlags >> %.f", arResult);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetBookFlags) {
	arResult.Reset();
	uint32_t uiFlags = 0;
	TESObjectBOOK* pBook = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook, &uiFlags) && pBook && IS_FORM_TYPE(pBook, TESObjectBOOK)) {
		pBook->kData.ucFlags = uiFlags;
		arResult.dVal = 1;
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetBookSkill) {
	arResult.Reset();
	TESObjectBOOK* pBook = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook) && pBook && IS_FORM_TYPE(pBook, TESObjectBOOK)) {
		arResult.dVal = pBook->GetTeaches();
		if (Script::GetConsoleOuput()) 
			Interface::PrintLine("GetBookSkill >> %.f", arResult);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetBookSkill) {
	arResult.Reset();
	TESObjectBOOK* pBook = nullptr;
	ActorValue::Index eActorValue = ActorValue::Index::NONE;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pBook, &eActorValue) && pBook && IS_FORM_TYPE(pBook, TESObjectBOOK) && ScriptUtils::InRange(eActorValue)) {
		pBook->SetTeaches(eActorValue);
		arResult.dVal = 1;
	}
	return true;
}