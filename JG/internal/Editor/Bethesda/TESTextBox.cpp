#include "TESTextBox.hpp"

const char* TESTextBox::GetText(HWND hDlg, uint32_t nIDDlgItem, char* apBuffer, int32_t aiBufferSize) {
	if (apBuffer == nullptr)
		return nullptr;

	if (aiBufferSize > 3) {
		HWND hItem = GetDlgItem(hDlg, nIDDlgItem);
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
