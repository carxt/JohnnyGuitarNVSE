#include "NiBound.hpp"

// GAME - 0xA7F3F0
// GECK - 0x821410
void NiBound::Merge(const NiBound* apBound) noexcept {
#ifdef GAME
	ThisCall(0xA7F3F0, this, apBound);
#else
	ThisCall(0x821410, this, apBound);
#endif
}

// GAME - 0xA7EE30
// GECK - 0x820E50
void NiBound::ComputeFromData(uint32_t auiVertexCount, const NiPoint3* apVertexArray) noexcept {
#ifdef GAME
	ThisCall(0xA7EE30, this, auiVertexCount, apVertexArray);
#else
	ThisCall(0x820E50, this, auiVertexCount, apVertexArray);
#endif
}

// GAME - 0xA7FEA0
// GECK - 0x830B20
void NiBound::Update(const NiTransform& arTransform) noexcept {
#ifdef GAME
	ThisCall(0xA7FEA0, this, &arTransform);
#else
	ThisCall(0x830B20, this, &arTransform);
#endif
}

// GAME - 0xA7FDD0
// GECK - 0x830AE7
void NiBound::Update(const NiBound& arBound, const NiTransform& arTransform) noexcept {
#ifdef GAME
	ThisCall(0xA7FDD0, this, &arBound, &arTransform);
#else
	ThisCall(0x830AE7, this, &arBound, &arTransform);
#endif
}