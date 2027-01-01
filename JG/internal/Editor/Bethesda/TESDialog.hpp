#pragma once

#include "Bethesda/BSEnums.hpp"

class BaseExtraList;
class DialogExtraPopupMenu;
class BSExtraData;

class TESDialog {
public:
	static BaseExtraList* CreateExtraDataList(HWND ahWindow);
	static void DestroyExtraDataList(HWND ahWindow);

	static BSExtraData* GetExtraData(HWND ahWindow, EXTRA_DATA_TYPE aeType);
	template<class T>
	static inline T* GetExtraData(HWND ahWindow) { return static_cast<T*>(GetExtraData(ahWindow, T::_TYPE)); }

	static HMENU AddPopupMenu(HWND ahWindow, uint32_t auiMenuID);
	static DialogExtraPopupMenu* GetPopupMenu(HWND ahWindow, uint32_t auiMenuID);

	static int32_t GetMenuTemplateFromTypeID(uint8_t aucFormType);
};