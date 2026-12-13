#include "BGSTerrainChunkLoadTask.hpp"

BGSTerrainChunkLoadTask* BGSTerrainChunkLoadTask::Create(BGSTerrainChunk* apParent, TESWorldSpace* apWorld, int32_t aiX, int32_t aiY, uint32_t auiLODLevel) {
    return BSMemory::create<BGSTerrainChunkLoadTask, 0x6FB980>(apParent, apWorld, aiX, aiY, auiLODLevel);
}