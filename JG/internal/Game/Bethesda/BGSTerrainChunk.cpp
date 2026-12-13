#include "BGSTerrainChunk.hpp"

// GAME - 0x6FA6A0
void BGSTerrainChunk::RemoveFromTerrainChunksList() {
	ThisCall(0x6FA6A0, this);
}

// GAME - 0x6FB3D0
void BGSTerrainChunk::RemoveWaterFromSystem(bool abForce) {
	ThisCall(0x6FB3D0, this, abForce);
}
