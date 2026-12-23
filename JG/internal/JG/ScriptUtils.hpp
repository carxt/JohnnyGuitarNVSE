#pragma once

#include "shared/BSMemory/BSScrapContainers.hpp"
#include <PluginAPI.h>

class NiAVObject;
class TESForm;
class TESObject;
class TESObjectREFR;
class NiDefaultAVObjectPalette;
class BGSLoadGameSubBuffer;
class Animation;

namespace ScriptUtils {

	using NVSEScrapVector = BSScrap::vector<NVSEArrayElement>;

	template<typename T>
		requires (T::NONE < T::COUNT)
	inline bool __fastcall InRange(volatile T value) {
		return value > T::NONE && value < T::COUNT;
	}

	inline bool __fastcall IsWildcard(const char* text) {
		return text[0] == '*' && text[1] == 0;
	}

	class AutoSaveFormChanges {
		bool bOrgVal;
	public:
		AutoSaveFormChanges(bool abAllow) noexcept;
		~AutoSaveFormChanges() noexcept;
	};


	SPEC_NOINLINE NiAVObject* __fastcall GetReferenceScene(TESObjectREFR* apRef, bool abFirstPerson);

	void RecurseAndAddObjectsToPalette(NiAVObject* apObject, NiDefaultAVObjectPalette* apPalette);

	void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObject, NiDefaultAVObjectPalette* apPalette);

	NiDefaultAVObjectPalette* __fastcall GetObjectPalette(const NiAVObject* apRoot);

	SPEC_NOINLINE void __fastcall RecurseAddObjectsToPalette(NiAVObject* apRoot, NiAVObject* apObject);

	SPEC_NOINLINE void __fastcall RecurseRemoveObjectsFromPalette(NiAVObject* apRoot, NiAVObject* apObject);

	SPEC_NOINLINE void __fastcall AddObjectToPalette(NiAVObject* apRoot, NiAVObject* apObject);

	SPEC_NOINLINE void __fastcall RemoveObjectFromPalette(NiAVObject* apRoot, NiAVObject* apObject);

	SPEC_NOINLINE void __fastcall SaveAnimation(BGSLoadGameSubBuffer& arBuffer, TESObjectREFR* apReference, Animation* apAnimation);

	SPEC_NOINLINE void __fastcall LoadAnimation(BGSLoadGameSubBuffer& arBuffer, TESObjectREFR* apReference, Animation* apAnimation);

	void __fastcall UpdateReference3D(TESObjectREFR* apReference);

	TESObject* __fastcall GetTESObject(const TESForm* apForm);

	SPEC_NOINLINE void __fastcall AssignArray(const NVSEScrapVector& arArray, Script* apScript, ScriptResult& arResult);

}

namespace ScriptUtils {

	void InitData();

}