#pragma once

class TESForm;

class TESComboBox {
public:
	using pfnFormFilter_t = bool(__cdecl*)(TESForm* apForm, void* apFilterData);

	static void GatherForms(HWND ahWnd, uint8_t aucFormType, bool abUnk = true, bool abShowDefault = true, pfnFormFilter_t apFilterFunc = nullptr, void* apFilterData = nullptr);

	static void SetSelectedItemByData(HWND ahWnd, void* apData);

	static void* GetSelectedItemData(HWND ahWnd);
};