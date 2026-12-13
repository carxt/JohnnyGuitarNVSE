#include "BGSDistantObjectBlockLoadTask.hpp"

BGSDistantObjectBlockLoadTask* BGSDistantObjectBlockLoadTask::Create(BGSDistantObjectBlock* apParent, TESWorldSpace* apWorld, int32_t aiX, int32_t aiY, uint32_t auiLODLevel, bool abIsApocalypse, bool abIsHigh, bool abIsStinger) {
	return BSMemory::create<BGSDistantObjectBlockLoadTask, 0x6F6D10>(apParent, apWorld, aiX, aiY, auiLODLevel, abIsApocalypse, abIsHigh, abIsStinger);
}