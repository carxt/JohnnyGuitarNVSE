#include "TESComboBox.hpp"

// GECK - 0x47F7A0
void TESComboBox::GatherForms(HWND ahWnd, uint8_t aucFormType, bool abReset, bool abShowDefault, pfnFormFilter_t apFilterFunc, void* apFilterData) {
	CdeclCall(0x47F7A0, ahWnd, aucFormType, abReset, abShowDefault, apFilterFunc, apFilterData);
}

// GECK - 0x47A920
void TESComboBox::GatherFormTypes(HWND ahWnd, bool abShowNone) {
	CdeclCall(0x47A920, ahWnd, abShowNone);
}

// GECK - 0x419DD0
void TESComboBox::SetSelectedItemByData(HWND ahWnd, void* apData) {
	CdeclCall(0x419DD0, ahWnd, apData);
}

// GECK - 0x419D10
void* TESComboBox::GetSelectedItemData(HWND ahWnd) {
	return CdeclCall<void*>(0x419D10, ahWnd);
}

// GECK - 0x419BC0
void TESComboBox::AddItem(HWND ahWnd, const char* apName, void* apItem, bool a4) {
	CdeclCall(0x419BC0, ahWnd, apName, apItem, a4);
}
