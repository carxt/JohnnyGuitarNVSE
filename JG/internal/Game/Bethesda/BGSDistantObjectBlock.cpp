#include "BGSDistantObjectBlock.hpp"

// GAME - 0x6FE280
NiGeometry* BGSDistantObjectBlock::GetMesh(bool abStinger) const {
    if (abStinger)
        return nullptr;
    else
        return spMesh.m_pObject;
}

BGSTerrainNode* BGSDistantObjectBlock::GetTerrainNode() const {
    return pTerrainNode;
}

// GAME - 0x6F5800
BSMultiBoundNode* BGSDistantObjectBlock::GetNode(bool abStinger) const {
    if (abStinger)
        return spNodeStinger.m_pObject;
	else
		return spNode.m_pObject;
}

// GAME - 0x6F6070
bool BGSDistantObjectBlock::GetHighPriority() const {
    return bHighPriority;
}