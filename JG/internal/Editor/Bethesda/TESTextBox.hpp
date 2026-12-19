#pragma once

class TESTextBox {
public:
	static const char* GetText(HWND hDlg, uint32_t nIDDlgItem, char* apBuffer, int32_t aiBufferSize);
};