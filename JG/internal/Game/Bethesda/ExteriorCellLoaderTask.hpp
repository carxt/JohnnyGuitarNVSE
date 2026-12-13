#pragma once

#include "IOTask.hpp"

class ExteriorCellLoader;
class TESWorldSpace;
class TESObjectCELL;

struct CellLoadData {
	int32_t			iX;
	int32_t			iY;
	TESWorldSpace*	pWorld;
	TESObjectCELL*	pCell;
	bool			bLoaded;
};

class ExteriorCellLoaderTask : public IOTask {
public:
	ExteriorCellLoader* pLoader;
	CellLoadData*		pCellData;
};

ASSERT_SIZE(ExteriorCellLoaderTask, 0x20);