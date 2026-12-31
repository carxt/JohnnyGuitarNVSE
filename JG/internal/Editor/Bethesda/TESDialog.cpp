#include "TESDialog.hpp"

// GECK - 0x47AAA0
BaseExtraList* TESDialog::CreateExtraDataList(HWND ahWindow) {
    return CdeclCall<BaseExtraList*>(0x47AAA0, ahWindow);
}

// GECK - 0x47AB30
void TESDialog::DestroyExtraDataList(HWND ahWindow) {
    CdeclCall(0x47AB30, ahWindow);
}

// GECK - 0x47AB70
BSExtraData* TESDialog::GetExtraData(HWND ahWindow, EXTRA_DATA_TYPE aeType) {
    return CdeclCall<BSExtraData*>(0x47AB70, ahWindow, aeType);
}

// GECK - 0x47E700
HMENU TESDialog::AddPopupMenu(HWND ahWindow, uint32_t auiMenuID) {
    return CdeclCall<HMENU>(0x47E700, ahWindow, auiMenuID);
}

// GECK - 0x47ACF0
DialogExtraPopupMenu* TESDialog::GetPopupMenu(HWND ahWindow, uint32_t auiMenuID) {
    return CdeclCall<DialogExtraPopupMenu*>(0x47ACF0, ahWindow, auiMenuID);
}

// GECK - 0x479D30
int32_t TESDialog::GetMenuTemplateFromTypeID(uint8_t aucFormType) {
    return CdeclCall<int32_t>(0x479D30, aucFormType);
}
