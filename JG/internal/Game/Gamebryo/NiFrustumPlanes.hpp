#pragma once

#include "NiPlane.hpp"
#include "NiTransform.hpp"
#include "NiFrustum.hpp"

class NiCamera;

class NiFrustumPlanes {
public:
	NiFrustumPlanes();
	NiFrustumPlanes(const NiCamera& arCamera);
	NiFrustumPlanes(const NiFrustum& arFrustum, const NiTransform& arTransform);

	struct _ActivePlanes {
		enum Planes {
			NEAR_PLANE		= 0,
			FAR_PLANE		= 1,
			LEFT_PLANE		= 2,
			RIGHT_PLANE		= 3,
			TOP_PLANE		= 4,
			BOTTOM_PLANE	= 5,
			COUNT			= 6,
			ALL				= 63,
		};
	};
	using ActivePlanes = _ActivePlanes::Planes;

	NiPlane		m_akCullingPlanes[ActivePlanes::COUNT];
	Bitfield32	m_uiActivePlanes;

	void Set(const NiCamera& arCamera);
	void Set(const NiFrustum& arFrustum, const NiTransform& arTransform);

	const NiPlane& GetPlane(ActivePlanes aePlane) const;
	void SetPlane(ActivePlanes aePlane, const NiPlane& arPlane);

	bool IsPlaneActive(ActivePlanes aePlane) const;
	bool IsAnyPlaneActive() const;
	bool AreAllPlanesActive() const;

	void EnablePlane(ActivePlanes aePlane);
	void DisablePlane(ActivePlanes aePlane);

	uint32_t GetActivePlaneState() const;
	void SetActivePlaneState(uint32_t auiState);
};

ASSERT_SIZE(NiFrustumPlanes, 0x64);