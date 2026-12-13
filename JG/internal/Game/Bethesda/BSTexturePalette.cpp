#include "BSTexturePalette.hpp"

#ifdef EDITOR
#include "BSSpinLock.hpp"
static constexpr AddressPtr<BSSpinLock, 0xF1FC20> kAddLock;
#endif

// GAME - 0x452510
void BSTexturePalette::Lock() {
#ifdef GAME
	CdeclCall(0x452510);
#else
	kAddLock->Lock();
#endif
}

// GAME - 0x78D1F0
bool BSTexturePalette::TryLock() {
#ifdef GAME
	return CdeclCall<bool>(0x78D1F0);
#else
	return kAddLock->TryLock();
#endif
}

// GAME - 0x452530
void BSTexturePalette::Unlock() {
#ifdef GAME
	CdeclCall(0x452530);
#else
	kAddLock->Unlock();
#endif
}