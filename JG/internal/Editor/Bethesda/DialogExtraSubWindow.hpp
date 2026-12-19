#pragma once

#include "Bethesda/BSExtraData.hpp"
#include "Bethesda/BSSimpleList.hpp"

class SubWindow {
public:
	BSSimpleList<HWND>	kWindows;
	HWND				hDialog;
	HINSTANCE			hInstance;
	POINT				kPosition;
	HWND				hCurrentWindow;
	HWND				hTempParent;
};

class DialogExtraSubWindow : public BSExtraData {
public:
	SubWindow*	pSubWindow;
	DWORD		dword10;

	BSEXTRA_TYPE(DialogExtraSubWindow);
};

ASSERT_SIZE(DialogExtraSubWindow, 0x14);