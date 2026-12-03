#include "fn_event.h"
#include "events/EventFramework.h"
#include "events/JohnnyEvents.hpp"
#include "Bethesda/PlayerCharacter.hpp"

SCRIPT_FN_EXECUTE(SetJohnnyOnLimbGoneEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterFormInt::Data filter = { nullptr, -1 }; // you always need to make a array of pointers the size of the maximum arguments in the filter, it doesn't matter if most are empty. Framework caveat.
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.pForm, &filter.iVal) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnLimbGone(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}
SCRIPT_FN_EXECUTE(SetJohnnyOnSettingsUpdateEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnSettingsUpdate(script, setOrRemove > 0);
	}
	return true;
}
SCRIPT_FN_EXECUTE(SetJohnnyOnCrosshairEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterFormInt::Data filter = { nullptr, -1 };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.pForm, &filter.iVal) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnCrosshair(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetOnActorValueChangeEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterFormInt::Data filter = { PlayerCharacter::GetSingleton(), -1 };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.iVal) && script && IS_FORM_TYPE(script, Script) && filter.iVal < ActorValue::Index::COUNT) {
		JohnnyEvents::RegisterOnActorValueChange(script, (void**)&filter, setOrRemove > 0, flags);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetOnNPCActorValueChangeEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterFormInt::Data filter = { nullptr, -1 };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.pForm, &filter.iVal) && script && IS_FORM_TYPE(script, Script) && filter.iVal < ActorValue::Index::COUNT) {
		JohnnyEvents::RegisterOnNPCActorValueChange(script, (void**)&filter, setOrRemove > 0, flags);
	}
	return true;
}
SCRIPT_FN_EXECUTE(SetJohnnyOnRemovePerkEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnRemovePerk(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}
SCRIPT_FN_EXECUTE(SetJohnnyOnAddPerkEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnAddPerk(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}
SCRIPT_FN_EXECUTE(SetJohnnyOnChallengeCompleteEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnChallengeComplete(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}
SCRIPT_FN_EXECUTE(SetJohnnySeenDataEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnSeenDataUpdate(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}
SCRIPT_FN_EXECUTE(SetJohnnyOnDyingEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnDying(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetJohnnyOnStartQuestEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnStartQuest(script, (void**)filter, setOrRemove > 0);
	}

	return true;
}

SCRIPT_FN_EXECUTE(SetJohnnyOnStopQuestEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnStopQuest(script, (void**)filter, setOrRemove > 0);
	}

	return true;
}

SCRIPT_FN_EXECUTE(SetJohnnyOnCompleteQuestEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnCompleteQuest(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetJohnnyOnFailQuestEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnFailQuest(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetJohnnyOnRenderUpdateEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	uint32_t flags = 0;
	uint32_t optionalFlags = 0;


	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &optionalFlags) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnRender(script, setOrRemove > 0, optionalFlags);
	}

	return true;
}

SCRIPT_FN_EXECUTE(SetOnProcessLevelChangeEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterFormInt::Data filter = { nullptr, -1 }; // you always need to make a array of pointers the size of the maximum arguments in the filter, it doesn't matter if most are empty. Framework caveat.
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.pForm, &filter.iVal) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnProcessLevelChange(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}


SCRIPT_FN_EXECUTE(SetJohnnyOnRadioPostSoundAttachEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnRadioPostSoundAttach(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetJohnnyOnKeyboardControllerSelectionChangeEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterInt::Data filter{};
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.iVal) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnInputSwitch(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}




SCRIPT_FN_EXECUTE(SetJohnnyOnSleepWaitEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterInt::Data filter{};
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.iVal) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnSleepWait(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetOnTakeBackItemEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[2] = { nullptr, nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0], &filter[1]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnTakeBackItem(script, (void**)filter, setOrRemove > 0);
	}
	return true;
}


SCRIPT_FN_EXECUTE(SetOnNPCResponseEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	FilterInt::Data filter{};
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter.iVal) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnNPCResponse(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetOnGeneralSubtitleEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnGeneralSubtitle(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetOnReputationChangeEventHandler) {
	uint32_t setOrRemove = 0;
	Script* script = nullptr;
	TESForm* filter[1] = { nullptr };
	uint32_t flags = 0;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &setOrRemove, &script, &flags, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
		JohnnyEvents::RegisterOnReputationChange(script, (void**)&filter, setOrRemove > 0);
	}
	return true;
}