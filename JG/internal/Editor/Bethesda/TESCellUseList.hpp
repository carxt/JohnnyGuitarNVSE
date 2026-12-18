#pragma once

#include "Bethesda/BSSimpleList.hpp"

class TESCellUse;
class TESObjectCELL;

class TESCellUseList {
public:
	BSSimpleList<TESCellUse*> kUseList;
};

ASSERT_SIZE(TESCellUseList, 0x8);

class TESCellUse {
public:
	TESObjectCELL*	pCell;
	uint32_t		uiUses;
};

ASSERT_SIZE(TESCellUse, 0x8);