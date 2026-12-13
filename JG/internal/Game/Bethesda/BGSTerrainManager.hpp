#pragma once

#include "BGSTerrainNode.hpp"
#include "BSSimpleArray.hpp"
#include "Gamebryo/NiNode.hpp"

class TESWorldSpace;
class TESObjectREFR;

class BGSTerrainManager {
public:
	TESWorldSpace*					pWorld;
	BGSTerrainNode*					pRootNode;
	NiNodePtr						spLODRoot;
	NiNodePtr						spWaterLODNode;
	BGSTerrainNode::Coordinate		uiCoordNW;
	BGSTerrainNode::Coordinate		uiCoordSE;
	uint32_t						uiMaxLevel;
	uint32_t						uiMinLevel;
	uint32_t						uiRootLevel;
	uint32_t						uiLODLevel;
	bool							bNeedsImmediateUpdate;
	bool							bHasLOD;
	BSSimpleArray<TESObjectREFR*>	kTreeRefs;

	static BGSTerrainManager* GetActive();

	bool HasRootNode() const;

	NiNode* GetWaterLODNode() const;
	NiNode* GetLODRoot() const;
	uint32_t GetBlockLevel() const;

	static NiNode* GetRootLandLODNode();
	static NiNode* GetRootObjectLODNode();
	static NiNode* GetRootTreeLODNode();

#ifdef GAME
	void Update(NiPoint3& arViewPos, uint32_t aeUpdateType);
	void UpdateMultiBoundVisibility(NiCamera* apCamera);
	void ResetMultiBounds() const;

	BGSDistantTreeBlock* GetTreeBlockForPoint(const NiPoint3& arPos);
	void HideTree(TESObjectREFR* apRef, bool abQueue);
#endif
};

ASSERT_SIZE(BGSTerrainManager, 0x3C);