#include "NiFrustumPlanes.hpp"

// GAME - 0x45C620
NiFrustumPlanes::NiFrustumPlanes() : m_uiActivePlanes(ActivePlanes::ALL) {}

NiFrustumPlanes::NiFrustumPlanes(const NiCamera& arCamera) : m_uiActivePlanes(ActivePlanes::ALL) {
	Set(arCamera);
}

NiFrustumPlanes::NiFrustumPlanes(const NiFrustum& arFrustum, const NiTransform& arTransform) : m_uiActivePlanes(ActivePlanes::ALL) {
	Set(arFrustum, arTransform);
}

// GAME - 0xA74E10
// GECK - 0x82CE10
void NiFrustumPlanes::Set(const NiFrustum& arFrustum, const NiTransform& arTransform) {
#ifdef GAME
	ThisCall(0xA74E10, this, &arFrustum, &arTransform);
#else
	ThisCall(0x82CE10, this, &arFrustum, &arTransform);
#endif
}

// GAME - 0xA755D0
// GECK - 0x82D5D0
void NiFrustumPlanes::Set(const NiCamera& arCamera) {
#ifdef GAME
	ThisCall(0xA755D0, this, &arCamera);
#else
	ThisCall(0x82D5D0, this, &arCamera);
#endif
}

// GAME - 0x4B4CF0
const NiPlane& NiFrustumPlanes::GetPlane(ActivePlanes aePlane) const {
	return m_akCullingPlanes[aePlane];
}

void NiFrustumPlanes::SetPlane(ActivePlanes aePlane, const NiPlane& arPlane) {
	m_akCullingPlanes[aePlane] = arPlane;
}

bool NiFrustumPlanes::IsPlaneActive(ActivePlanes aePlane) const {
	return m_uiActivePlanes.GetBit(aePlane);
}

bool NiFrustumPlanes::IsAnyPlaneActive() const {
	return m_uiActivePlanes != 0;
}

bool NiFrustumPlanes::AreAllPlanesActive() const {
	return m_uiActivePlanes == ActivePlanes::ALL;
}

void NiFrustumPlanes::EnablePlane(ActivePlanes aePlane) {
	m_uiActivePlanes.SetBit(aePlane);
}

void NiFrustumPlanes::DisablePlane(ActivePlanes aePlane) {
	m_uiActivePlanes.ClearBit(aePlane);
}

uint32_t NiFrustumPlanes::GetActivePlaneState() const {
	return m_uiActivePlanes;
}

void NiFrustumPlanes::SetActivePlaneState(uint32_t auiState) {
	m_uiActivePlanes = auiState;
}
