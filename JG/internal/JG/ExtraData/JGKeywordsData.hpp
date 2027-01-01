#pragma once

#include <nvse/FormExtraData.hpp>
#include "JG/JGSharedArray.hpp"

class TESForm;
class JGKeyword;
class NiFixedString;
using JGKeywordArray = JGSmallSharedArray<JGKeyword*>;

class JGKeywordsData final : public NVSE::FormExtraData {
public:
	JGKeywordsData();
	~JGKeywordsData();

	NVSE_FED_DEFAULTS(JGKeywordsData);

	virtual bool OnRemoval(TESForm* apForm, uint32_t aeRemovalReason) override;
	bool __fastcall OnAdd(TESForm* apForm);

	virtual uint32_t __fastcall GetKeywordCount() const;
	virtual bool __fastcall HasKeyword(const JGKeyword* apKeyword) const;
	virtual bool __fastcall HasKeyword(const NiFixedString& arKeyword) const;
	virtual bool __fastcall HasKeyword(const char* apKeyword) const;
	bool __fastcall HasKeyword(uint32_t auiKeywordHash) const;

	NiPointer<JGKeywordArray>			spKeywords;
	uint32_t							uiUsers = 0;

	static inline uint32_t uiGlobalCount = 0;

	bool IsShared() const;

	[[nodiscard]] JGKeywordArray* GetKeywords() const;

protected:
	friend class JGKeywords;

	[[nodiscard]] JGKeywordArray* CreateArray();
	[[nodiscard]] JGKeywordArray* CreateUniqueArray();
	[[nodiscard]] JGKeywordsData* CreateCopy();

	bool __fastcall AddKeyword(JGKeyword* apKeyword);
	bool __fastcall RemoveKeyword(JGKeyword* apKeyword);

#ifdef EDITOR
	void __fastcall AddFile(JGKeyword* apKeyword);
#endif
};