#pragma once

#include "Gamebryo/NiPoint3.hpp"
#include "Gamebryo/NiPoint2.hpp"
#include "Gamebryo/NiSmartPointer.hpp"

class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
class NiNode;

class BGSTerrainNode {
public:
	union Coordinate {
		uint32_t xy;
		struct {
			int16_t x;
			int16_t y;
		};
	};

	BGSTerrainManager*		pManager;
	uint32_t				uiLODLevel;
	Coordinate				uiBaseCellCoords;
	bool					bHasGeometry;
	bool					bChildrenLoaded;
	BGSTerrainChunk*		pTerrainChunk;
	BGSDistantObjectBlock*	pObjectBlock;
	BGSDistantTreeBlock*	pTreeBlock;
	NiNode*					pSceneNode;
	BGSTerrainNode*			pChildren[4];
	BGSTerrainNode*			pParent;
	NiPoint3				kCenter;
	float					fCornerRadius;
	float					fSplitDistance;
	float					fStartMorphDistance;
	float					fEndMorphDistance;
	uint32_t				uiTerrainFadeTimer;
	bool					bTexFading;
	uint32_t				uiParentPosition;
	bool					bPersistentNode;
	bool					bSplitNode;

	uint32_t GetLODLevel() const;

	int16_t GetCellX() const;
	int16_t GetCellY() const;

	BGSTerrainChunk* GetTerrainChunk() const;
	BGSDistantObjectBlock* GetObjectBlock() const;
	BGSDistantTreeBlock* GetTreeBlock() const;

#ifdef GAME
	float DistToSquare(NiPoint2 akCenter, float afWidth, NiPoint2 akPoint);

	bool ShouldLoadBlock(const NiPoint3& arPosition);
	bool ShouldLoadBlockLowPriority(const NiPoint3& arPosition);

	bool IsPlayerInRange() const;

	void UpdateBlocks(NiPoint3& apPlayerPos, bool abIsBlocks);
	void UpdateBlockVisibility(bool abShow = false);

	BGSDistantTreeBlock* GetTreeBlockForPoint(const NiPoint3& arPos);
#endif
};

ASSERT_SIZE(BGSTerrainNode, 0x60);