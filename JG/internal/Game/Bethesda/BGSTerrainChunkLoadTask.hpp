#pragma once

#include "QueuedFileEntry.hpp"
#include "BSMultiBoundNode.hpp"
#include "Gamebryo/NiGeometry.hpp"

class BGSTerrainChunk;
class TESWorldSpace;

class ALIGN8 BGSTerrainChunkLoadTask : public QueuedFileEntry {
public:
	bool				bFinishedQueuing;
	int32_t				iCellX;
	int32_t				iCellY;
	uint32_t			uiLODLevel;
	BGSTerrainChunk*	pChunk;
	TESWorldSpace*		pWorldSpace;
	NiGeometryPtr		spMesh;
	NiGeometryPtr		spWaterMesh;
	NiGeometryPtr		spWaterReflectMesh;
	BSMultiBoundNodePtr	spNode;
	bool				bCanceled;

	[[nodiscard]] static BGSTerrainChunkLoadTask* Create(BGSTerrainChunk* apParent, TESWorldSpace* apWorld, int32_t aiX, int32_t aiY, uint32_t auiLODLevel);
};

ASSERT_SIZE(BGSTerrainChunkLoadTask, 0x60);
