#pragma once

#include "Gamebryo/NiSmartPointer.hpp"
#include "BSTaskManager.hpp"
#include "LockFreePriorityQueue.hpp"
#include "IOTask.hpp"

class IOManager : public BSTaskManager<int64_t> {
public:
	using pfnGetExternalCountCallback_t		= uint32_t(__cdecl*)();
	using pfnUpdateQueueCallback_t			= void(__cdecl*)();
	using pfnUpdateSecondaryQueueCallback_t	= bool(__cdecl*)();
	using pfnLoadQueuedPriorityCallback_t	= void(__cdecl*)(float afPercent);
	using pfnPauseCallback_t				= void(__cdecl*)();
	using pfnResumeCallback_t				= void(__cdecl*)();

	DWORD										dwManagerThreadID;
	LockFreePriorityQueue<NiPointer<IOTask>>*	pPostProcessQueue;
	IO_TASK_PRIORITY							eLoadingQueuedPriority;
	pfnGetExternalCountCallback_t				pfnGetExternalCountCallback;
	pfnUpdateQueueCallback_t					pfnUpdateQueueCallback;
	pfnUpdateSecondaryQueueCallback_t			pfnUpdateSecondaryQueueCallback;
	pfnLoadQueuedPriorityCallback_t				pfnLoadQueuedPriorityCallback;
	pfnPauseCallback_t							pfnPauseCallback;
	pfnResumeCallback_t							pfnResumeCallback;

#ifdef GAME
	static constexpr AddressPtr<uint32_t, 0x1202DD8> bUpdating;
#else
	static constexpr AddressPtr<uint32_t, 0xF2CE04> bUpdating;
#endif

	static IOManager* GetSingleton();

	uint32_t GetExternalCount() const;

	uint32_t GetPostProcessQueueCount() const;

	void AddPostProcessTask(IOTask* apTask);

	void RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority);

#ifdef GAME
	bool TryCancelTask(IOTask* apTask, IOTask* apTaskOwner);
#endif

	bool UpdateQueue();

	void Pause();

	void Resume();

	void ForceHighestPriority();

	void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);

	void LoadAllQueuedPriorities();

	bool IsLoadingQueuedPriority() const;
};

ASSERT_SIZE(IOManager, 0xA0);