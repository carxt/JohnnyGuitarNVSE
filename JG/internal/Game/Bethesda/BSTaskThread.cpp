#include "BSTaskThread.hpp"

// GAME - 0x44DDC0
DWORD BSTaskThread::GetThreadID() const {
	return uiThreadID;
}

// GAME - 0x442600
void BSTaskThread::SignalTask() {
#ifdef GAME
	ThisCall(0x442600, this);
#else
	if (!kTaskSemaphore.GetCount())
		kTaskSemaphore.Signal();
#endif
}

// GAME - 0x4424C0
void BSTaskThread::WaitTask() {
#ifdef GAME
	ThisCall(0x4424C0, this);
#else
	kTaskSemaphore.Wait();
#endif
}

// GAME - 0x442530
void BSTaskThread::SignalPause() {
#ifdef GAME
	ThisCall(0x442530, this);
#else
	kPauseSemaphore.Signal();
#endif
}

// GAME - 0x442510
void BSTaskThread::WaitPause() {
#ifdef GAME
	ThisCall(0x442510, this);
#else
	kPauseSemaphore.Wait();
#endif
}

bool BSTaskThread::TestPauseSemaphore() {
	return kPauseSemaphore.Test();
}
