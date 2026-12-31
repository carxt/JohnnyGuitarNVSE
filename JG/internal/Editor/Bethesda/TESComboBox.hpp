#pragma once

class TESForm;

class TESComboBox {
public:
	using pfnFormFilter_t = bool(__cdecl*)(TESForm* apForm, void* apFilterData);

	static void GatherForms(HWND ahWnd, uint8_t aucFormType, bool abReset = true, bool abShowDefault = true, pfnFormFilter_t apFilterFunc = nullptr, void* apFilterData = nullptr);

	static void GatherFormTypes(HWND ahWnd, bool abShowNone);

	static void SetSelectedItemByData(HWND ahWnd, void* apData);

	template<class T>
	static inline void SetSelectedItemByData(HWND ahWnd, T aData) { SetSelectedItemByData(ahWnd, std::bit_cast<void*>(aData)); }

	static void* GetSelectedItemData(HWND ahWnd);

	template<class T>
	static inline T GetSelectedItemData(HWND ahWnd) { return std::bit_cast<T>(GetSelectedItemData(ahWnd)); }

	static void AddItem(HWND ahWnd, const char* apName, void* apItem, bool a4 = true);
};