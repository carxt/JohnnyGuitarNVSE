#pragma once

#include "Bethesda/BSExtraData.hpp"

class DialogExtraPopupMenu : public BSExtraData {
public:
	HMENU		hMenu;
	HMENU		hSubMenu;
	uint32_t	uiIndex;
	uint32_t	uiDialogItem;

	BSEXTRA_TYPE(DialogExtraPopupMenu);
};

ASSERT_SIZE(DialogExtraPopupMenu, 0x1C);