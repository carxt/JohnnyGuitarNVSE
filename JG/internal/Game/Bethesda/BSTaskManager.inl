#pragma once

#include "BSTaskManager.hpp"

#pragma region LockFreeMap

// GAME - 0xC40E70
// GECK - 0x9DCB80
template<>
inline bool LockFreeMap<int64_t, NiPointer<BSTask<int64_t>>>::GetNext(LockFreeMapIterator& arIter, int64_t& arKey, NiPointer<BSTask<int64_t>>& arData, bool abSwitchBuckets) {
#ifdef GAME
	return ThisCall<bool>(0xC40E70, this, &arIter, &arKey, &arData, abSwitchBuckets);
#else
	return ThisCall<bool>(0x9DCB80, this, &arIter, &arKey, &arData, abSwitchBuckets);
#endif
}

#pragma endregion

// GAME - 0x4491F0
template<>
inline uint32_t BSTaskManager<int64_t>::GetQueuedCount() const {
#ifdef GAME
	return ThisCall<uint32_t>(0x4491F0, this);
#else
	return uiCount;
#endif
}

// GAME - 0xC3E860
// GECK - 0x9DA4A0
template<>
inline uint32_t BSTaskManager<int64_t>::GetCumulativeBucketCount(uint32_t auiBucket) const {
#ifdef GAME
	return ThisCall<uint32_t>(0xC3E860, this, auiBucket);
#else
	return ThisCall<uint32_t>(0x9DA4A0, this, auiBucket);
#endif
}

// GAME - 0x866DA0
template<>
inline DWORD BSTaskManager<int64_t>::GetThreadID(uint32_t auiThreadNumber) const {
#ifdef GAME
	return ThisCall<DWORD>(0x866DA0, this, auiThreadNumber);
#else
	return ppThreads[auiThreadNumber]->GetThreadID();
#endif
}

// GAME - 0x866DC0
template<>
inline void BSTaskManager<int64_t>::PauseThread(uint32_t auiThreadNumber) {
#ifdef GAME
	ThisCall(0x866DC0, this, auiThreadNumber);
#else
	ppThreads[auiThreadNumber]->SignalPause();
#endif
}

// GAME - 0x866DE0
template<>
inline void BSTaskManager<int64_t>::WaitForThread(uint32_t auiThreadNumber) const {
#ifdef GAME
	ThisCall(0x866DE0, this, auiThreadNumber);
#else
	ppThreads[auiThreadNumber]->WaitTask();
#endif
}

// GAME - 0x44E050
// GECK - 0x4BBB90
template<>
inline bool BSTaskManager<int64_t>::RemoveTask(BSTask<int64_t>* apTask) {
#ifdef GAME
	return ThisCall<bool>(0x44E050, this, apTask);
#else
	return ThisCall<bool>(0x4BBB90, this, apTask);
#endif
}

// GAME - 0x44AC40
// GECK - 0x4BDA90
template<>
inline void BSTaskManager<int64_t>::CancelTask(BSTask<int64_t>* apTask, BSTask<int64_t>* apTaskOwner) {
#ifdef GAME
	ThisCall(0x44AC40, this, apTask, apTaskOwner);
#else
	ThisCall(0x4BDA90, this, apTask, apTaskOwner);
#endif
}

// GAME - 0x5289B0
template<>
inline void BSTaskManager<int64_t>::WaitForTask(BSTask<int64_t>* apTask) {
#ifdef GAME
	ThisCall(0x5289B0, this, apTask);
#else
	while (apTask->eState == BS_TASK_STATE::RUNNING || apTask->eState == BS_TASK_STATE::FINISHED)
		Sleep(0);
#endif
}