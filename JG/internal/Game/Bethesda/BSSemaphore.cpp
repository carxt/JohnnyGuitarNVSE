#include "BSSemaphore.hpp"
#include "BSAtomic.hpp"

// GAME - 0x78D3B0
// GECK - 0x857AD0
BSSemaphore::BSSemaphore() {
#ifdef GAME
	ThisCall(0x78D3B0, this);
#else
	ThisCall(0x857AD0, this);
#endif
}

// GAME - 0x54AD60
BSSemaphore::BSSemaphore(int32_t aiCount) {
#ifdef GAME
	ThisCall(0x54AD60, this, aiCount);
#else
	iCount		= aiCount;
	iMaxCount	= aiCount + 1;
	hSemaphore  = CallImport<CreateSemaphoreA>(0xD2321C, nullptr, iCount, iMaxCount, nullptr);
#endif
}

// GAME - 0x86C6A0
BSSemaphore::BSSemaphore(int32_t aiCount, int32_t aiMaxCount) {
#ifdef GAME
	ThisCall(0x86C6A0, this, aiCount, aiMaxCount);
#else
	iCount		= aiCount;
	iMaxCount	= aiMaxCount;
	hSemaphore  = CallImport<CreateSemaphoreA>(0xD2321C, nullptr, iCount, iMaxCount, nullptr);
#endif
}

// GAME - 0x55A2D0
// GECK - 0x857B10
BSSemaphore::~BSSemaphore() {
#ifdef GAME
	ThisCall(0x55A2D0, this);
#else
	ThisCall(0x857B10, this);
#endif
}

int32_t BSSemaphore::GetCount() const {
	return iCount;
}

// GAME - 0x442550
void BSSemaphore::Signal() {
#ifdef GAME
	ThisCall(0x442550, this);
#else
	CallImport<ReleaseSemaphore>(0xD231E4, hSemaphore, 1, nullptr);
	BSAtomicIncrement(iCount);
#endif
}

// GAME - 0x4424E0
void BSSemaphore::Wait() {
#ifdef GAME
	ThisCall(0x4424E0, this);
#else
	CallImport<WaitForSingleObject>(0xD231E8, hSemaphore, INFINITE);
	BSAtomicDecrement(iCount);
#endif
}

bool BSSemaphore::Test() {
#ifdef GAME
	return CallImport<WaitForSingleObject>(0xFDF1C8, hSemaphore, 0) == WAIT_TIMEOUT;
#else
	return CallImport<WaitForSingleObject>(0xD231E8, hSemaphore, 0) == WAIT_TIMEOUT;
#endif
}
