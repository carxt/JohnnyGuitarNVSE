#pragma once

#include "BSMultiBoundNode.hpp"
#include "Gamebryo/NiGeometry.hpp"

class BGSTerrainNode;
class TESWorldSpace;
class BGSDistantObjectBlockLoadTask;

class BGSDistantObjectBlock {
public:
	BGSTerrainNode*								pTerrainNode;
	NiGeometryPtr								spMesh;
	BSMultiBoundNodePtr							spNode;
	NiGeometryPtr								spOldMesh;
	BSMultiBoundNodePtr							spNodeStinger;
	BSMultiBoundNodePtr							spNodeStingerOld;
	NiPointer<BGSDistantObjectBlockLoadTask>	spLoadTask;
	NiPointer<BGSDistantObjectBlockLoadTask>	spLoadTaskStinger;
	bool										bDoneLoading;
	bool										bAttached;
	bool										bPrepared;
	bool										bHighPriority;
	bool										bDetachFlag;
	int32_t										iDetachCount;

	NiGeometry* GetMesh(bool abStinger) const;

	BGSTerrainNode*	GetTerrainNode() const;

	BSMultiBoundNode* GetNode(bool abStinger) const;
	
	bool GetHighPriority() const;
};

ASSERT_SIZE(BGSDistantObjectBlock, 0x2C);