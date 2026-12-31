#pragma once

#include "Gamebryo/NiFixedString.hpp"
#include "Gamebryo/NiSmartPointer.hpp"
#include "JG/JGSharedArray.hpp"

#include <flat_set>
#include <flat_map>

class TESForm;
class JGKeywordForm;

class JGKeyword {
public:
	JGKeyword(char* apKeyword);
	JGKeyword(const char* apKeyword);
	JGKeyword(const NiFixedString& arKeyword);
	~JGKeyword();

	NiFixedString									strKeyword;
	JGKeywordForm*									pKeywordForm = nullptr;
	NiPointer<JGSmallSharedArray<const TESForm*>>	spForms;
#ifdef EDITOR
	NiPointer<JGSmallSharedArray<NiFixedString>>	spUnloadedForms;
	std::flat_map<const TESForm*, NiFixedString>	kFormToFileMap;
#endif

	const char* GetString() const;

	const char* GetName() const;

	JGKeywordForm* GetKeywordForm() const;

	uint32_t GetHash() const;

	uint32_t GetFormCount() const;
#ifdef EDITOR
	uint32_t GetUnloadedFormCount() const;
#endif

	void __fastcall AddForm(TESForm* apForm);
	void __fastcall RemoveForm(TESForm* apForm);

#ifdef EDITOR
	void __fastcall AddUnloadedForm(const NiFixedString& arEDID);
#endif

	bool __fastcall HasForm(const TESForm* apForm) const;

	static JGKeyword* __fastcall Get(char* apKeyword);
	static JGKeyword* __fastcall Get(const char* apKeyword);
	static JGKeyword* __fastcall Get(const NiFixedString& arKeyword);

	static JGKeyword* __fastcall GetOrCreate(char* apKeyword);
	static JGKeyword* __fastcall GetOrCreate(const char* apKeyword);
	static JGKeyword* __fastcall GetOrCreate(const NiFixedString& arKeyword);

	static void __fastcall Destroy(JGKeyword* apKeyword);

	static NiFixedString __fastcall CreateString(char* apKeyword);
	static NiFixedString __fastcall CreateString(const char* apKeyword);

#ifdef EDITOR
	static inline NiFixedString strDefaultActiveFile;
	static inline NiFixedString strActiveFile;
#endif
	static inline SRWLOCK kAllKWLock = SRWLOCK_INIT;
	static inline std::flat_set<const JGKeyword*> kAllKeywords;
};