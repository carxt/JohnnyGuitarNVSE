#include "TESTextBox.hpp"

// GECK - 0x41C270
void TESTextBox::GetText(HWND ahWnd, int32_t aiItem, BSString& arString) {
	CdeclCall(0x41C270, ahWnd, aiItem, &arString);
}

const char* TESTextBox::GetText(HWND ahWnd, int32_t aiItem, char* apBuffer, int32_t aiBufferSize) {
	if (apBuffer == nullptr)
		return nullptr;

	HWND hItem = GetDlgItem(ahWnd, aiItem);
	int32_t iLength = GetWindowTextA(hItem, apBuffer, aiBufferSize);
	if (iLength > 0 && iLength < aiBufferSize)
		return apBuffer;
	apBuffer[0] = 0;
	return nullptr;
}

const char* TESTextBox::GetFilterText(HWND ahWnd, int32_t aiItem, char* apBuffer, int32_t aiBufferSize) {
	if (apBuffer == nullptr)
		return nullptr;

	if (aiBufferSize > 3) {
		HWND hItem = GetDlgItem(ahWnd, aiItem);
		int32_t iLength = GetWindowTextA(hItem, &apBuffer[1], aiBufferSize - 2);
		if (iLength > 0 && iLength < aiBufferSize - 2) {
			strcpy(&apBuffer[iLength + 1], "*");
			apBuffer[0] = '*';
			return apBuffer;
		}
		apBuffer[0] = 0;
	}
	return nullptr;
}
