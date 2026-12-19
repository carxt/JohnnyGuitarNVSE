#pragma once

class TESWorldSpace;

namespace LODSwapping {

	bool __fastcall AddCell(TESWorldSpace* apWorld, int32_t aiX, int32_t aiY, uint32_t auiFlags);

	void Install();

	void InitJIPHooks();

	void Update();

	void Reset();
}