#pragma once

class NiUpdateData {
public:
	explicit constexpr NiUpdateData(float afTime = 0.f, bool abUpdateControllers = false, bool abParallelUpdate = false) noexcept
		: fTime(afTime), bUpdateControllers(abUpdateControllers), bParallelUpdate(abParallelUpdate), 
		bFoundParticles(false), bFoundMorphController(false), bSceneGraphChange(false) {}

	float	fTime;
	bool	bUpdateControllers;
	bool	bParallelUpdate;
	bool	bFoundParticles;
	bool	bFoundMorphController;
	bool	bSceneGraphChange;
};

ASSERT_SIZE(NiUpdateData, 0xC);