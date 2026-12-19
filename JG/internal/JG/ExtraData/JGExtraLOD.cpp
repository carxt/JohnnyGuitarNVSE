#include "JGExtraLOD.hpp"

#include "Bethesda/BGSTerrainNode.hpp"

static bool __fastcall CheckCellInLOD(TESCellCoord auiCoords, int16_t asX, int16_t asY, uint32_t auiLevel) {
	const int16_t sX = auiCoords.sX;
	const int16_t sY = auiCoords.sY;

	const int16_t sMinX = asX;
	const int16_t sMinY = asY;

	const int16_t sMaxX = sMinX + auiLevel;
	const int16_t sMaxY = sMinY + auiLevel;

	return (sX >= sMinX && sX < sMaxX) && (sY >= sMinY && sY < sMaxY);
}

uint32_t __fastcall JGExtraLOD::ContainsCellCoords(int16_t asX, int16_t asY, uint32_t auiLevel) const {
	for (const CellLODData& rData : kCellCoords) {
		if (CheckCellInLOD(rData.iCoords, asX, asY, auiLevel))
			return rData.uiFlags;
	}
	return 0;
}

uint32_t __fastcall JGExtraLOD::ContainsCellCoords(const BGSTerrainNode* apNode) const {
	return ContainsCellCoords(apNode->GetCellX(), apNode->GetCellY(), apNode->GetLODLevel());
}

bool __fastcall JGExtraLOD::AddCellCoords(int16_t asX, int16_t asY, uint32_t auiFlags) {
	const TESCellCoord iCoord = TESWorldSpace::GetKeyForCellCoord(asX, asY);
	assert(iCoord.sX == asX && iCoord.sY == asY);
	auto it = std::ranges::find_if(kCellCoords, [=](const CellLODData& arData) { return arData.iCoords == iCoord; });
	if (it == kCellCoords.end()) [[likely]] {
		kCellCoords.push_back({ iCoord, auiFlags });
		return true;
	}
	else {
		it->uiFlags.Set(auiFlags);
		return true;
	}
	return false;
}

bool __fastcall JGExtraLOD::RemoveCellCoords(int16_t asX, int16_t asY, uint32_t auiFlags) {
	const TESCellCoord iCoord = TESWorldSpace::GetKeyForCellCoord(asX, asY);
	if (auiFlags == UINT32_MAX)
		return std::erase_if(kCellCoords, [=](const CellLODData& arData) { return arData.iCoords == iCoord; });
	else {
		auto it = std::ranges::find_if(kCellCoords, [=](const CellLODData& arData) { return arData.iCoords == iCoord; });
		if (it != kCellCoords.end()) [[likely]] {
			it->uiFlags.Clear(auiFlags);
			return true;
		}
		return false;
	}
}