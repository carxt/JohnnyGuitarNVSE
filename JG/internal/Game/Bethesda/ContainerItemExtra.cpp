#include "ContainerItemExtra.hpp"

#ifdef GAME
// GAME - 0x40EA20
void ContainerItemExtra::AddToExtraDataList(ExtraDataList* apExtraList, TESHealthForm* apHealth) {
	ThisCall(0x40EA20, this, apExtraList, apHealth);
}
#endif

// GAME - 0x40E9C0
// GECK - 0x4A7990
bool ContainerItemExtra::IsDefault() const {
#ifdef GAME
	return ThisCall<bool>(0x40E9C0, this);
#else
	return ThisCall<bool>(0x4A7990, this);
#endif
}