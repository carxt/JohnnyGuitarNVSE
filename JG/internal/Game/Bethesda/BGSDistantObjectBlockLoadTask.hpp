#pragma once

#include "QueuedFileEntry.hpp"
#include "BSMultiBoundNode.hpp"
#include "Gamebryo/NiGeometry.hpp"

class BGSDistantObjectBlock;
class TESWorldSpace;

NiSmartPointer(BGSDistantObjectBlockLoadTask);

class ALIGN8 BGSDistantObjectBlockLoadTask : public QueuedFileEntry {
public:
	bool					bFinishedQueuing;
	int32_t					iCellX;
	int32_t					iCellY;
	uint32_t				uiLODLevel;
	BGSDistantObjectBlock*	pBlock;
	TESWorldSpace*			pWorldSpace;
	NiGeometryPtr			spMesh;
	BSMultiBoundNodePtr		spNode;
	bool					bCanceled;
	bool					bIsStinger;

	static BGSDistantObjectBlockLoadTask* Create(BGSDistantObjectBlock* apParent, TESWorldSpace* apWorld, int32_t aiX, int32_t aiY, uint32_t auiLODLevel, bool abIsApocalypse, bool abIsHigh, bool abIsStinger = false);
};

ASSERT_SIZE(BGSDistantObjectBlockLoadTask, 0x58)