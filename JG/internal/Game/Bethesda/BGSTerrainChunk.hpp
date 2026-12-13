#pragma once

#include "BSMultiBoundNode.hpp"
#include "BSSimpleList.hpp"
#include "BSShaderPPLightingProperty.hpp"
#include "Gamebryo/NiGeometry.hpp"

class BGSTerrainNode;
class TESObjectREFR;
class BGSTerrainChunkLoadTask;

class BGSTerrainChunk {
public:
	BGSTerrainNode*							pNode;
	NiGeometryPtr							spMesh;
	NiGeometryPtr							spWaterMesh;
	NiGeometryPtr							spWaterReflectMesh;
	BSMultiBoundNodePtr						spNode;
	BSMultiBoundNodePtr						spWaterNode;
	BSMultiBoundNodePtr						spWaterReflectNode;
	TESObjectREFR*							pWaterRef;
	TESObjectREFR*							pWaterReflectRef;
	NiPointer<BGSTerrainChunkLoadTask>		spLoadTask;
	bool									bDoneLoading;
	bool									bAttached;
	bool									bPrepared;
	NiPointer<BSShaderPPLightingProperty>	spShaderProperty;

	static constexpr AddressPtr<int32_t, 0x11D85EC> iChunkCount;

	void RemoveFromTerrainChunksList();

	void RemoveWaterFromSystem(bool abForce);
};

ASSERT_SIZE(BGSTerrainChunk, 0x30);