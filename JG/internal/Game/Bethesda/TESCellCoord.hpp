#pragma once

union TESCellCoord {
	int32_t		iCoords;
	struct {
		int16_t sY;
		int16_t sX;
	};

	constexpr TESCellCoord() noexcept : iCoords(0) {};
	constexpr TESCellCoord(int32_t aiCoords) noexcept : iCoords(aiCoords) {};
	constexpr TESCellCoord(int16_t asX, int16_t asY) noexcept : sX(asX), sY(asY) {};

	constexpr operator int32_t() const { return iCoords; }

	constexpr bool IsValid() const { return iCoords != 0x7FFF7FFF; }
};