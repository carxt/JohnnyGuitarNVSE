#include "TESComboBox.hpp"

void TESComboBox::GatherForms(HWND ahWnd, uint8_t aucFormType, bool abUnk, bool abShowDefault, pfnFormFilter_t apFilterFunc, void* apFilterData) {
	CdeclCall(0x47F7A0, ahWnd, aucFormType, abUnk, abShowDefault, apFilterFunc, apFilterData);
}

void TESComboBox::SetSelectedItemByData(HWND ahWnd, void* apData) {
	CdeclCall(0x419DD0, ahWnd, apData);
}

void* TESComboBox::GetSelectedItemData(HWND ahWnd) {
	return CdeclCall<void*>(0x419D10, ahWnd);
}
