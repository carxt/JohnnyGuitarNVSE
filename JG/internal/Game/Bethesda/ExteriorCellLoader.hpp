#pragma once

#include "LockFreeMap.hpp"
#include "ExteriorCellLoaderTask.hpp"
#include "Gamebryo/NiSmartPointer.hpp"

class TESWorldSpace;
class TESObjectCELL;

class ExteriorCellLoader {
public:
	LockFreeMap<uint32_t, NiPointer<ExteriorCellLoaderTask>> kQueuedCells;

	static ExteriorCellLoader* GetSingleton();

	uint32_t QueuedCellCount() const;

#ifdef GAME
	void LoadCellData(CellLoadData* apData);

	void QueueCellLoad(TESWorldSpace* apWorld, int32_t aiCellX, int32_t aiCellY);

	bool CellIsQueued(int16_t asCellX, int16_t asCellY);

	void RemoveCell(int16_t asCellX, int16_t asCellY);

	void PostProcessCompletedTasks();

	void WaitForTasks();

	uint32_t TryCancelTasks();

	void CancelAllCellLoads();

	void AttachLoadedCell(TESObjectCELL* apCell);
#endif
};

ASSERT_SIZE(ExteriorCellLoader, 0x40);