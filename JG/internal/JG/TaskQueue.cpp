#include "TaskQueue.hpp"
#include "Bethesda/AutoMemContext.hpp"
#include <Utilities.h>

std::unique_ptr<TaskQueue> TaskQueue::spSingleton;

SPEC_NOINLINE void __fastcall TaskQueue::Initialize() {
	if (!spSingleton)
		spSingleton = std::make_unique<TaskQueue>();
}

void __fastcall TaskQueue::QueueTask(const QueuedTask& arTask) noexcept {
	assert(spSingleton);

	SRWUniqueLock kLock(spSingleton->kQueueLock);
	MEMORY_CONTEXT(MEM_CONTEXT::MC_DEFAULT);
	spSingleton->kTaskQueue.push(arTask);
}

void __fastcall TaskQueue::ExecuteTasks() noexcept {
	assert(spSingleton);

	SRWUniqueLock kLock(spSingleton->kQueueLock);
	for (; !spSingleton->kTaskQueue.empty(); spSingleton->kTaskQueue.pop()) {
		const QueuedTask& kTask = spSingleton->kTaskQueue.front();
		kTask.pFunction(kTask);
	}
}

QueuedTask::QueuedTask() noexcept {
	__m128i* pThis = reinterpret_cast<__m128i*>(this);
	pThis[0] = _mm_setzero_si128();
	pThis[1] = _mm_setzero_si128();
}

QueuedTask::QueuedTask(const QueuedTask& arOther) noexcept {
	__m128i* pThis = reinterpret_cast<__m128i*>(this);
	const __m128i* pOther = reinterpret_cast<const __m128i*>(&arOther);
	pThis[0] = pOther[0];
	pThis[1] = pOther[1];
}

QueuedTask::QueuedTask(QueuedTask&& arOther) noexcept {
	__m128i* pThis = reinterpret_cast<__m128i*>(this);
	__m128i* pOther = reinterpret_cast<__m128i*>(&arOther);
	pThis[0] = pOther[0];
	pThis[1] = pOther[1];
	pOther[0] = _mm_setzero_si128();
	pOther[1] = _mm_setzero_si128();
}
