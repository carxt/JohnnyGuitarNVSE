#include "JohnnyMessageHandler.hpp"
#include "JohnnyPatches.hpp"
#include "JohnnyLoaders.hpp"
#ifdef GAME
#include "CommandOpcodes.h"
#include "events/JohnnyEvents.hpp"
#include "Features/BarterFilter.hpp"
#include "Features/CameraOverlay.hpp"
#include "Features/CameraOverride.hpp"
#include "Features/CustomHUDShake.hpp"
#include "Features/DisabledArrowKeys.hpp"
#include "Features/DisabledLevelUp.hpp"
#include "Features/DisabledMuzzleFlashLights.hpp"
#include "Features/DisabledSaves.hpp"
#include "Features/EditorIDRestoration.hpp"
#include "Features/ExtraMiscStats.hpp"
#include "Features/FilteredBarberMenu.hpp"
#include "Features/LandRemapping.hpp"
#include "Features/MediaLocationControllerTweaks.hpp"
#include "Features/NPCAccuracy.hpp"
#include "Features/LeveledReferences.hpp"
#include "JohnnyFixes.hpp"
#include "JohnnyPluginData.hpp"
#include "JohnnyRadios.hpp"
#include "ScriptUtils.hpp"
#include "TaskQueue.hpp"

#include "functions/fn_gameplay.h"

#include <GameUI.h>
#include "Bethesda/PlayerCharacter.hpp"
#include "Bethesda/MenuConsole.hpp"
#endif
#include "JIP/JIPFixes.hpp"

#include "Bethesda/AutoMemContext.hpp"

DWORD dwGameStartTimestamp = 0;

// The reason we're doing functions per event is because we don't want a massive, cache destroying message handler function

static SPEC_NOINLINE void PostQueryPlugins() {
	JohnnyLoaders::OnPostQueryPlugins();
}

static SPEC_NOINLINE void PostLoad() {
	JohnnyLoaders::OnPostLoad();
}

static SPEC_NOINLINE void PostPostLoad() {
	JohnnyLoaders::OnPostPostLoad();
}

#ifdef GAME
static SPEC_NOINLINE void DeferredInit() {
	JohnnyLoaders::OnDeferredInit();

	dwGameStartTimestamp = GetTickCount();

	EDIDRestoration::PrintErrors();
	NiGlobalStringTable::RemoveUnusedStrings();

	MenuConsole::GetSingleton()->Print("JohnnyGuitar version: %.2f", JohnnyPluginData::JG_VERSION_DECIMAL);
}

static void MainGameLoop() {
	TaskQueue::ExecuteTasks();

	CameraOverlay::Update();
	CustomHUDShake::Update();
	JohnnyRadios::Update();
	JohnnyEvents::Update();
	ExtraMiscStats::Update();
	JohnnyPatches::Update();

	TaskQueue::ExecuteTasks();
}

static void __fastcall GameReset(uint32_t aeType) {
	if (aeType == NVSEMessagingInterface::kMessage_NewGame)
		CameraOverlay::ReInit();
	else
		CameraOverlay::Reset();

	DisabledMuzzleFlashLights::Reset(); //reset the muzzle hook every time
	DisabledArrowKeys::Reset();
	DisabledLevelUp::Reset();

	ThisCall(0x8C17C0, PlayerCharacter::GetSingleton()); // reevaluate reload speed modifiers
	ThisCall(0x8C1940, PlayerCharacter::GetSingleton()); // reevaluate equip speed modifiers

	RestoreDisabledPlayerControlsHUDFlags();

	DisabledSaves::Reset();
	ExtraMiscStats::Reset();
	FilteredBarberMenu::Reset();
	JohnnyRadios::Reset();
	BarterFilter::Reset();
	NPCAccuracy::Reset();
	CustomHUDShake::Reset();
	MediaLocationControllerTweaks::ResetOverride();
	JohnnyFixes::ClearPlayerFurniture(); //fix furniture crash on reload
	CameraOverride::Reset();
	JohnnyEvents::Reset();
	LandRemapping::Reset();
	LeveledReferences::Reset();

	bNoHolotapeStopSound = false;
}

static void PostLoadGame() {
	NiGlobalStringTable::RemoveUnusedStrings();
	CameraOverlay::ReInit();
}
#endif

void JohnnyMessageHandler::Handler(NVSEMessagingInterface::Message* apMessage) {
	const uint32_t eMessageType = apMessage->type;
#ifdef GAME
	// Not needed at the moment, and gets called more often than the rest - thus, skip early
	if (eMessageType >= NVSEMessagingInterface::kMessage_OnFramePresent && eMessageType <= NVSEMessagingInterface::kMessage_OnNonPersistentFormUnload) [[likely]]
		return;

	MEMORY_CONTEXT(MC_DEFAULT);

	// Obviously a hot path, so we handle it here
	if (eMessageType == NVSEMessagingInterface::kMessage_MainGameLoop) [[likely]] {
		MainGameLoop();
	}
	else {
		switch (eMessageType) {
			[[unlikely]] case NVSEMessagingInterface::kMessage_PostQueryPlugins:
				PostQueryPlugins();
				break;
			[[unlikely]] case NVSEMessagingInterface::kMessage_PostLoad:
				PostLoad();
				break;
			[[unlikely]] case NVSEMessagingInterface::kMessage_PostPostLoad:
				PostPostLoad();
				break;
			[[unlikely]] case NVSEMessagingInterface::kMessage_DeferredInit:
				DeferredInit();
				break;
			[[unlikely]] case NVSEMessagingInterface::kMessage_NewGame:
			[[unlikely]] case NVSEMessagingInterface::kMessage_PreLoadGame:
				GameReset(eMessageType);
				break;
			[[unlikely]] case NVSEMessagingInterface::kMessage_PostLoadGame:
				PostLoadGame();
				break;
			default:
				break;
		}
	}
#else
	MEMORY_CONTEXT(MC_DEFAULT);

	switch (eMessageType) {
		[[unlikely]] case NVSEMessagingInterface::kMessage_PostQueryPlugins:
			PostQueryPlugins();
			break;
		[[unlikely]] case NVSEMessagingInterface::kMessage_PostLoad:
			PostLoad();
			break;
		[[unlikely]] case NVSEMessagingInterface::kMessage_PostPostLoad:
			PostPostLoad();
			break;
		default:
			break;
	}
#endif
}