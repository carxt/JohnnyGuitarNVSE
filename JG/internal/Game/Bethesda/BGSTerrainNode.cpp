#include "BGSTerrainNode.hpp"

int16_t BGSTerrainNode::GetCellX() const {
    return uiBaseCellCoords.x;
}

int16_t BGSTerrainNode::GetCellY() const {
    return uiBaseCellCoords.y;
}

BGSTerrainChunk* BGSTerrainNode::GetTerrainChunk() const {
    return pTerrainChunk;
}

BGSDistantObjectBlock* BGSTerrainNode::GetObjectBlock() const {
    return pObjectBlock;
}

BGSDistantTreeBlock* BGSTerrainNode::GetTreeBlock() const {
    return pTreeBlock;
}

uint32_t BGSTerrainNode::GetLODLevel() const {
    return uiLODLevel;
}

#ifdef GAME
// GAME - 0x6FE830
float BGSTerrainNode::DistToSquare(NiPoint2 akCenter, float afWidth, NiPoint2 akPoint) {
    return ThisCall<float>(0x6FE830, this, akCenter, afWidth, akPoint);
}

// GAME - 0x6FE620
bool BGSTerrainNode::ShouldLoadBlock(const NiPoint3& arPosition) {
    return ThisCall<bool>(0x6FE620, this, &arPosition);
}

// GAME - 0x6FE6D0
bool BGSTerrainNode::ShouldLoadBlockLowPriority(const NiPoint3& arPosition) {
    return ThisCall<bool>(0x6FE6D0, this, &arPosition);
}

// GAME - 0x6FEDE0
bool BGSTerrainNode::IsPlayerInRange() const {
    return ThisCall<bool>(0x6FEDE0, this);
}

// GAME - 0x6FDFC0
void BGSTerrainNode::UpdateBlocks(NiPoint3& apPlayerPos, bool abIsBlocks) {
    ThisCall(0x6FDFC0, this, apPlayerPos, abIsBlocks);
}

// GAME - 0x6FEE90
void BGSTerrainNode::UpdateBlockVisibility(bool abShow) {
    ThisCall(0x6FEE90, this, abShow);
}

// GAME - 0x6FED30
BGSDistantTreeBlock* BGSTerrainNode::GetTreeBlockForPoint(const NiPoint3& arPos) {
    return ThisCall<BGSDistantTreeBlock*>(0x6FED30, this, &arPos);
}
#endif