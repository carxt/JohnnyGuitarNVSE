#include "misc.h"
#include <internal\utility.h>
#include <GameAPI.h>
#include "Shared/BSMemory/BSScrapContainers.hpp"

float __fastcall tan_p(float angle) {
	angle *= static_cast<float>(kDbl4dPI);
	double ang2 = angle * angle;
	return angle * (211.849369664121 - 12.5288887278448 * ang2) / (269.7350131214121 + ang2 * (ang2 - 71.4145309347748));
}

float __fastcall dTan(float angle) {
	while (angle > static_cast<float>(kDblPIx2))
		angle -= static_cast<float>(kDblPIx2);

	int octant = int(angle * kDbl4dPI);
	switch (octant) {
		case 0:
			return tan_p(angle);
		case 1:
			return 1.0 / tan_p(kDblPId2 - angle);
		case 2:
			return -1.0 / tan_p(angle - kDblPId2);
		case 3:
			return -tan_p(kDblPI - angle);
		case 4:
			return tan_p(angle - kDblPI);
		case 5:
			return 1.0 / tan_p(kDblPIx3d2 - angle);
		case 6:
			return -1.0 / tan_p(angle - kDblPIx3d2);
		default:
			return -tan_p(kDblPIx2 - angle);
	}
}

float __fastcall fastDTan(float value) {
	bool sign = (value < 0);
	if (sign) value = -value;
	float tempRes = dTan(value * kDblPId180);
	return (sign ? -tempRes : tempRes);
}

#ifdef GAME
void __fastcall setVarByName(VARARGS, const char* var_name, float value) {
	auto pIter = apScript->GetVariableList();
	const std::string_view strName(var_name);
	while (pIter) {
		ScriptVariable* pVariable = pIter->GetItem();
		if (pVariable) {
			const std::string_view strVariableName(pVariable->name.pString, pVariable->name.GetLength());
			if (strVariableName == strName) {
				ScriptVar* scv = apLocals->GetVariable(pVariable->idx);
				if (scv) {
					scv->data = value;
					break;
				}
			}
		}
		pIter = pIter->GetNext();
	}
}

//Only ready for a 24-bit BMP, will check for non-24 bit later.
//Also currently doesn't handle negative height/width BMPs, will fix later
bool __fastcall ReadBMP24(char* filename, unsigned long& R, unsigned long& G, unsigned long& B, unsigned long PixelW, unsigned long PixelH) {

	FILE* f = NULL;
	if (fopen_s(&f, filename, "rb") != 0)
		return false;

	char info[54];
	fread(info, sizeof(char), 54, f);
	uint32_t width = *(uint32_t*)&info[18];
	uint32_t height = *(uint32_t*)&info[22];
	if (width < PixelW || height < PixelH) return false;
	int XPadding = (width * 3 + 3) & (~3);
	BSScrap::buffer<BYTE> data(XPadding);
	PixelH = height - (PixelH + 1);
	fseek(f, XPadding * PixelH, SEEK_CUR);
	fread(data.data(), sizeof(BYTE), XPadding, f);
	uint32_t PosX = PixelW * 3;
	B = data[PosX];
	G = data[PosX + 1];
	R = data[PosX + 2];
	fclose(f);
	return true;
}
#endif