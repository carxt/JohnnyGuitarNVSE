#pragma once

#include <nvse/FormExtraData.hpp>
#include "Bethesda/TESCellCoord.hpp"
#include <vector>

class BGSTerrainNode;

class JGExtraLOD final : public NVSE::FormExtraData {
public:
	NVSE_FED_DEFAULTS(JGExtraLOD);

	struct ALIGN8 CellLODData {
		TESCellCoord	iCoords;
		Bitfield32		uiFlags;
	};
	using LODDataArray = std::vector<CellLODData>;

	LODDataArray kCellCoords;

	virtual uint32_t __fastcall ContainsCellCoords(int16_t asX, int16_t asY, uint32_t auiLevel) const;
	uint32_t __fastcall ContainsCellCoords(const BGSTerrainNode* apNode) const;

	virtual bool __fastcall AddCellCoords(int16_t asX, int16_t asY, uint32_t auiFlags);
	virtual bool __fastcall RemoveCellCoords(int16_t asX, int16_t asY, uint32_t auiFlags);
};