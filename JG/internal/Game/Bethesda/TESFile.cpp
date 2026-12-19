#include "TESFile.hpp"

// GAME - 0x4739B0
// GECK - 0x4E2E40
TESFile* TESFile::GetThreadSafeFile() {
#ifdef GAME
	return ThisCall<TESFile*>(0x4739B0, this);
#else
	return ThisCall<TESFile*>(0x4E2E40, this);
#endif
}

// GAME - 0x473C70
// GECK - 0x4DEA80
TESFile* TESFile::GetThreadSafeParent() const {
#ifdef GAME
	return ThisCall<TESFile*>(0x473C70, this);
#else
	return ThisCall<TESFile*>(0x4DEA80, this);
#endif
}

// GAME - 0x471C20
// GECK - 0x4DE370
bool TESFile::IsMaster() const {
	return uiFlags.bMaster;
}

// GAME - 0x401680
bool TESFile::GetEndian() const {
	return bMustEndianConvert;
}

// GAME - 0x472890
// GECK - 0x4E0470
bool TESFile::GetChunkData(void* apData, uint32_t auiMaxSize) {
#ifdef GAME
	return ThisCall<bool>(0x472890, this, apData, auiMaxSize);
#else
	return ThisCall<bool>(0x4E0470, this, apData, auiMaxSize);
#endif
}