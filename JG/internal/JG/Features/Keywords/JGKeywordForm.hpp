#pragma once

#include "Obsidian/TESRecipeCategory.hpp"
#include "JGKeyword.hpp"

class JGKeywordForm : public TESRecipeCategory {
public:
	JGKeyword* GetKeyword() const;
	void SetKeyword(JGKeyword* apKeyword);

	void Initialize();
	
#ifdef EDITOR
	void AddUsers();
	void RemoveUsers();
#endif

	static bool GetIsKeyword(const TESForm* apForm);
	static bool SetIsKeyword(TESRecipeCategory* apForm, bool abVal, bool abRemoveUsers);

	static JGKeywordForm* __fastcall GetAsKeyword(const TESForm* apForm);
	static JGKeyword* __fastcall GetKeyword(const TESForm* apForm);

	static void InitHooks();

private:
	// Hooks
	void _InitItem();
	void _CopyForm(TESForm* apOther);
	bool _CompareForm(TESForm* apOther);
	void _SaveData(void* apData, uint32_t auiSize);

#ifdef EDITOR
	void _CloseDialog_FullName(HWND ahWindow);
#endif
};