#pragma once

#include <nvse/FormExtraData.hpp>

class TESLevItem;

class JGLeveledItemBase final : public NVSE::FormExtraData {
public:
	NVSE_FED_DEFAULTS(JGLeveledItemBase);

	TESLevItem* pItem;

	virtual TESLevItem* __fastcall GetItem() const { return pItem; }
	virtual void __fastcall SetItem(TESLevItem* apItem) { pItem = apItem; }
};