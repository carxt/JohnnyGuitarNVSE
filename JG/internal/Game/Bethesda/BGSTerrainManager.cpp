#include "BGSTerrainManager.hpp"

// GAME - 0x6FD8E0
BGSTerrainManager* BGSTerrainManager::GetActive() {
#ifdef GAME
	return *reinterpret_cast<BGSTerrainManager**>(0x11D8670);
#else
	return *reinterpret_cast<BGSTerrainManager**>(0xF0FA58);
#endif
}

// GAME - 0x454B70
bool BGSTerrainManager::HasRootNode() const {
	return pRootNode != nullptr;
}

NiNode* BGSTerrainManager::GetWaterLODNode() const {
	return spWaterLODNode;
}

NiNode* BGSTerrainManager::GetLODRoot() const {
	return spLODRoot;
}

uint32_t BGSTerrainManager::GetBlockLevel() const {
	return uiLODLevel;
}

NiNode* BGSTerrainManager::GetRootLandLODNode() {
#ifdef GAME
	return *reinterpret_cast<NiNodePtr*>(0x11D86A8);
#else
	return *reinterpret_cast<NiNodePtr*>(0xF0FA84);
#endif
}

NiNode* BGSTerrainManager::GetRootObjectLODNode() {
#ifdef GAME
	return *reinterpret_cast<NiNodePtr*>(0x11D8690);
#else
	return *reinterpret_cast<NiNodePtr*>(0xF0FA70);
#endif
}

NiNode* BGSTerrainManager::GetRootTreeLODNode() {
#ifdef GAME
	return *reinterpret_cast<NiNodePtr*>(0x11D86BC);
#else
	return *reinterpret_cast<NiNodePtr*>(0xF0FA94);
#endif
}

#ifdef GAME
// GAME - 0x6FCA90
void BGSTerrainManager::Update(NiPoint3& arViewPos, uint32_t aeUpdateType) {
	ThisCall(0x6FCA90, this, &arViewPos, aeUpdateType);
}

// GAME - 0x6FD080
void BGSTerrainManager::UpdateMultiBoundVisibility(NiCamera* apCamera) {
	ThisCall(0x6FD080, this, apCamera);
}

// GAME - 0x6FD130
void BGSTerrainManager::ResetMultiBounds() const {
	ThisCall(0x6FD130, this);
}

// GAME - 0x6FCEF0
BGSDistantTreeBlock* BGSTerrainManager::GetTreeBlockForPoint(const NiPoint3& arPos) {
	return ThisCall<BGSDistantTreeBlock*>(0x6FCEF0, this, &arPos);
}

// GAME - 0x6FCFA0
void BGSTerrainManager::HideTree(TESObjectREFR* apRef, bool abQueue) {
	ThisCall(0x6FCFA0, this, apRef, abQueue);
}
#endif