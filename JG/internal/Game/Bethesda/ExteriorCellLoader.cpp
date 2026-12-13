#include "ExteriorCellLoader.hpp"

ExteriorCellLoader* ExteriorCellLoader::GetSingleton() {
#ifdef GAME
	return *reinterpret_cast<ExteriorCellLoader**>(0x11C9618);
#else
	return *reinterpret_cast<ExteriorCellLoader**>(0xEDCDEC);
#endif
}

// GAME - 0x5285A0
uint32_t ExteriorCellLoader::QueuedCellCount() const {
#ifdef GAME
	return ThisCall<uint32_t>(0x5285A0, this);
#else
	return kQueuedCells.GetCount();
#endif
}

#ifdef GAME
// GAME - 0x528620
void ExteriorCellLoader::LoadCellData(CellLoadData* apData) {
	ThisCall(0x528620, this, apData);
}

// GAME - 0x5283C0
void ExteriorCellLoader::QueueCellLoad(TESWorldSpace* apWorld, int32_t aiCellX, int32_t aiCellY) {
	ThisCall(0x5283C0, this, apWorld, aiCellX, aiCellY);
}

// GAME - 0x528080
bool ExteriorCellLoader::CellIsQueued(int16_t asCellX, int16_t asCellY) {
	return ThisCall<bool>(0x528080, this, asCellX, asCellY);
}

// GAME - 0x528560
void ExteriorCellLoader::RemoveCell(int16_t asCellX, int16_t asCellY) {
	ThisCall(0x528560, this, asCellX, asCellY);
}

// GAME - 0x528110
void ExteriorCellLoader::PostProcessCompletedTasks() {
	ThisCall(0x528110, this);
}

// GAME - 0x5282D0
void ExteriorCellLoader::WaitForTasks() {
	ThisCall(0x5282D0, this);
}

// GAME - 0x5281F0
uint32_t ExteriorCellLoader::TryCancelTasks() {
	return ThisCall<uint32_t>(0x5281F0, this);
}

// GAME - 0x528540
void ExteriorCellLoader::CancelAllCellLoads() {
	ThisCall(0x528540, this);
}

// GAME - 0x5287B0
void ExteriorCellLoader::AttachLoadedCell(TESObjectCELL* apCell) {
	ThisCall(0x5287B0, this, apCell);
}
#endif