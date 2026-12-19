#pragma once

namespace LeveledReferences {

	void Install();

#ifdef GAME
	void InitJIPHooks();

	void Reset();

	using WriteFunc = bool (*)(const void*, uint32_t);
	using ReadFunc	= uint32_t(*)(void*, uint32_t);
	bool HasDataToSave();
	void SerializeData(WriteFunc writeFunc);
	void DeserializeData(ReadFunc readFunc);
#endif

}