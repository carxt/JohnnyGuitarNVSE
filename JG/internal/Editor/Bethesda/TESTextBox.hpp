#pragma once

#include "Bethesda/BSStringT.hpp"

class TESTextBox {
public:
	static void GetText(HWND ahWnd, int32_t aiItem, BSString& arString);
	static const char* GetText(HWND ahWnd, int32_t aiItem, char* apBuffer, int32_t aiBufferSize);
	static const char* GetFilterText(HWND ahWnd, int32_t aiItem, char* apBuffer, int32_t aiBufferSize);
};