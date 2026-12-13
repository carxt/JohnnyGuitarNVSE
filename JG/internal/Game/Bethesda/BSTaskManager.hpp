#pragma once

#include "BSTask.hpp"
#include "BSTaskManagerThread.hpp"
#include "LockFreeMap.hpp"
#include "Gamebryo/NiSmartPointer.hpp"

template <typename T>
class BSTaskManager : public LockFreeMap<T, NiPointer<BSTask<T>>> {
public:
	virtual bool	    AddTask(BSTask<T>* apTask);
	virtual void	    RunTask(BSTask<T>* apTask);
	virtual bool	    FinishTask(BSTask<T>* apTask);
	virtual void	    CancelAllTasks();
	virtual uint32_t	GetThreadForTask(BSTask<T>* apTask);

	volatile bool				bExit;
	volatile int32_t			iPausedThreads;
	volatile int32_t			iPauseCount;
	uint32_t					uiThreadCount;
	BSTaskManagerThread<T>**	ppThreads;
	volatile uint32_t*			pBucketCounts;
	volatile int32_t			iBucketCountTotal;

	uint32_t GetQueuedCount() const;

	uint32_t GetCumulativeBucketCount(uint32_t auiBucket) const;

	DWORD GetThreadID(uint32_t auiThreadNumber) const;

	void PauseThread(uint32_t auiThreadNumber);

	void WaitForThread(uint32_t auiThreadNumber) const;

	bool RemoveTask(BSTask<T>* apTask);

	void CancelTask(BSTask<T>* apTask, BSTask<T>* apTaskOwner = nullptr);

	void WaitForTask(BSTask<T>* apTask);
};

#include "BSTaskManager.inl"

ASSERT_SIZE(BSTaskManager<int64_t>, 0x60);