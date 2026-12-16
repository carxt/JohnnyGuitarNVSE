#pragma once

namespace ExtraMiscStats {
	
	void Reset();
	void Install();
	void Update();

	bool __fastcall InitStat(const char* apName);
	bool __fastcall ModStat(const char* apName, int32_t aiMod);
	int32_t __fastcall GetStat(const char* apName);

	// Serialization interface
	using WriteFunc = bool (*)(const void*, uint32_t);
	using ReadFunc = uint32_t(*)(void*, uint32_t);
	bool HasDataToSave();
	void SerializeData(WriteFunc writeFunc);
	void DeserializeData(ReadFunc readFunc);
}