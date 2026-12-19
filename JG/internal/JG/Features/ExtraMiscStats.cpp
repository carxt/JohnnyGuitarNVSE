#include "ExtraMiscStats.hpp"
#include "GameUI.h"
#include "Bethesda/Setting.hpp"

#include <unordered_map>

#include "Shared/SafeWrite/SafeWrite.hpp"

template<>
struct std::hash<NiFixedString> {
	size_t operator()(const NiFixedString& arString) const noexcept {
		return reinterpret_cast<size_t>(arString.m_kHandle);
	}
};

static bool operator==(const NiFixedString& arString, const BSString& arBSString) noexcept {
	if (arBSString.GetLength() != arString.GetLength())
		return false;

	return arBSString.StrCmp(arString, false) == 0;
}

static bool operator==(const BSString& arBSString, const NiFixedString& arString) noexcept {
	return arString == arBSString;
}

namespace ExtraMiscStats {

	using MiscStatMap = std::unordered_map<NiFixedString, int32_t>;

	static MiscStatMap* pMiscStats;

	static bool bRecalculateStatFilters = false;

	static constexpr size_t uiMiscStatLimit = UINT16_MAX;

	static void __cdecl MiscStatRefreshHook(Tile* apTile, uint32_t auiIndex) {
		if (!apTile) [[unlikely]]
			return;

		int32_t iValue = 0;
		if (auiIndex < 43) [[likely]] {
			iValue = CdeclCall<int32_t>(0x5A3370, auiIndex);
		}
		else if (pMiscStats) {
			const NiFixedString strName(apTile->strName.GetString());
			auto it = pMiscStats->find(strName);
			if (it != pMiscStats->end()) {
				iValue = it->second;
			}
		}

		apTile->SetInt(TILE_TRAIT::USER1, iValue);
	}

	static bool __cdecl ShouldHideStat(uint32_t auiIndex) {
		if (auiIndex >= 43 && pMiscStats) {
			const Tile* pTile = StatsMenu::Get()->miscStatIDList.GetTileFor(auiIndex);
			if (pTile) {
				const NiFixedString strName(pTile->strName.GetString());
				return !pMiscStats->contains(strName);
			}
		}
		return false;
	}

	static void __fastcall UpdateMiscStatList(const NiFixedString& arName, int32_t aiValue) {
		StatsMenu* pMenu = StatsMenu::Get();
		if (!pMenu) [[unlikely]]
			return;

		auto& rStatsList = pMenu->miscStatIDList;
		Tile* pTile = nullptr;
		auto pIter = rStatsList.GetHead();
		while (pIter && !pIter->IsEmpty()) {
			auto pListBoxItem = pIter->GetItem();
			if (pListBoxItem && pListBoxItem->pTile && arName == pListBoxItem->pTile->strName) {
				pTile = pListBoxItem->pTile;
				break;
			}
			pIter = pIter->GetNext();
		}

		if (!pTile) {
			pTile = rStatsList.AddItem(rStatsList.usNextIndex, arName, nullptr, nullptr);
			pTile->SetName(arName);
			bRecalculateStatFilters = true;
		}
		else {
			const Tile::Value* pListIndex = pTile->GetValue(TILE_TRAIT::LIST_INDEX);
			if (pListIndex && pListIndex->GetFloat() < 0)
				bRecalculateStatFilters = true;
		}

		pTile->SetInt(TILE_TRAIT::USER1, aiValue);
	}

	void Reset() {
		if (!pMiscStats)
			return;

		for (auto& rStat : *pMiscStats) {
			rStat.second = 0;
			UpdateMiscStatList(rStat.first, rStat.second);
		}
	}

	void Update() {
		if (!pMiscStats)
			return;

		if (bRecalculateStatFilters && StatsMenu::Get() && InterfaceManager::GetSingleton() && Menu::IsMenuVisible(Interface::MenuID::Stats)) {
			bRecalculateStatFilters = false;
			StatsMenu::Get()->miscStatIDList.Filter(ShouldHideStat);
		}
	}

	static void ForceUpdate() {
		if (!pMiscStats)
			return;

		if (StatsMenu::Get())
			StatsMenu::Get()->miscStatIDList.Filter(ShouldHideStat);
	}

	void Install() {
		// Get/ModExtraMiscStat
		HookUtils::SafeWrite32(0x7DDAB1, uint32_t(MiscStatRefreshHook));
	}

	static SPEC_NOINLINE void CreateData() {
		if (!pMiscStats)
			pMiscStats = new MiscStatMap();
	}

	bool __fastcall InitStat(const char* apName) {
		CreateData();

		if (pMiscStats->size() + 1 > uiMiscStatLimit) {
			// lmao
			DebugBreak();
		}

		const NiFixedString strName(apName);
		if (pMiscStats->try_emplace(strName, 0).second) {
			UpdateMiscStatList(strName, 0);
			return true;
		}
		return false;
	}

	bool __fastcall ModStat(const char* apName, int32_t aiMod) {
		if (!pMiscStats)
			return false;

		const NiFixedString strName(apName);
		auto it = pMiscStats->find(strName);
		if (it != pMiscStats->end()) {
			it->second += aiMod;
			UpdateMiscStatList(strName, it->second);
			return true;
		}

		return false;
	}

	static bool __fastcall SetStat(const char* apName, int32_t aiValue) {
		if (!pMiscStats)
			return false;

		const NiFixedString strName(apName);
		auto it = pMiscStats->find(strName);
		if (it != pMiscStats->end()) {
			it->second = aiValue;
			UpdateMiscStatList(strName, aiValue);
			return true;
		}

		return false;
	}

	int32_t __fastcall GetStat(const char* apName) {
		if (!pMiscStats)
			return -1;

		const NiFixedString strName(apName);
		auto it = pMiscStats->find(strName);
		if (it != pMiscStats->end()) 
			return it->second;
		return -1;
	}

	bool HasDataToSave() {
		return pMiscStats && !pMiscStats->empty();
	}

	void SerializeData(WriteFunc writeFunc) {
		if (!pMiscStats)
			return;

		const uint16_t usCount = static_cast<uint16_t>(pMiscStats->size());
		writeFunc(&usCount, sizeof(usCount));

		for (auto& rStat : *pMiscStats) {
			const uint16_t usLength = static_cast<uint16_t>(rStat.first.GetLength());
			writeFunc(&usLength, sizeof(usLength));
			writeFunc(rStat.first.c_str(), usLength);
			writeFunc(&rStat.second, sizeof(rStat.second));
		}
	}

	void DeserializeData(ReadFunc readFunc) {
		uint16_t usCount = 0;
		readFunc(&usCount, sizeof(usCount));

		if (usCount > 0) {
			CreateData();

			char cBuffer[MAX_PATH] = {};
			for (uint32_t i = 0; i < usCount; i++) {
				uint16_t usLength = 0;
				readFunc(&usLength, sizeof(usLength));
				readFunc(cBuffer, usLength);
				cBuffer[usLength] = 0;
				int32_t iValue = 0;
				readFunc(&iValue, sizeof(iValue));
				SetStat(cBuffer, iValue);
			}
		}

		ForceUpdate();
	}
};