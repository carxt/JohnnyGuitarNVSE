#include "BSNonReentrantSpinLock.hpp"
#include "BSAtomic.hpp"

BSNonReentrantSpinLock::BSNonReentrantSpinLock() {
	uiLock = 0;
}

BSNonReentrantSpinLock::~BSNonReentrantSpinLock() {
};

void BSNonReentrantSpinLock::Lock() {
	while (BSAtomicCompareExchange(uiLock, 0, 1))
		Sleep(0);
}

bool BSNonReentrantSpinLock::TryLock() {
	return BSAtomicCompareExchange(uiLock, 0, 1) == 0;
}

void BSNonReentrantSpinLock::Unlock() {
	uiLock = 0;
}

bool BSNonReentrantSpinLock::IsLocked() const noexcept {
	return uiLock != 0;
}
