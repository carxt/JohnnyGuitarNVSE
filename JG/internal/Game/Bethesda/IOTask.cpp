#include "IOTask.hpp"
#ifdef EDITOR
#include "IOManager.hpp"
#endif

// GAME - 0x43CC60
IO_TASK_PRIORITY IOTask::GetIOTaskPriority() const {
    return static_cast<IO_TASK_PRIORITY>(GetPriority());
}

// GAME - 0x4405B0
void IOTask::SetIOTaskPriority(IO_TASK_PRIORITY aePriority) {
#ifdef GAME
    ThisCall(0x4405B0, this, aePriority);
#else
    SetPriority(aePriority);
#endif
}

// GAME - 0x43CC80
uint8_t IOTask::GetPriority() const {
#ifdef GAME
    return ThisCall<uint8_t>(0x43CC80, this);
#else
    return GetPriorityFromKey(tKey);
#endif
}

// GAME - 0x4405D0
void IOTask::SetPriority(uint8_t aucPriority) {
#ifdef GAME
    ThisCall(0x4405D0, this, aucPriority);
#else
    reinterpret_cast<IOTaskKey&>(tKey).ucPriority = aucPriority;
#endif
}

// GAME - 0x43DBB0
void IOTask::SetKey(uint8_t aucFileIndex, uint32_t auiOffset, uint8_t aucPriority, uint16_t ausCounter) {
#ifdef GAME
    ThisCall(0x43DBB0, this, aucFileIndex, auiOffset, aucPriority, ausCounter);
#else
    tKey = IOTaskKey(aucFileIndex, auiOffset, aucPriority, ausCounter);
#endif
}

// GAME - 0x43D690
void IOTask::AddToPostProcessQueue() {
#ifdef GAME
	ThisCall(0x43D690, this);
#else
    IOManager::GetSingleton()->AddPostProcessTask(this);
#endif
}

uint8_t IOTask::GetFileIndexFromKey(const int64_t& arKey) {
    return reinterpret_cast<const IOTaskKey&>(arKey).ucFileIndex;
}

// GAME - 0x43CCA0
uint8_t IOTask::GetPriorityFromKey(const int64_t& arKey) {
    return reinterpret_cast<const IOTaskKey&>(arKey).ucPriority;
}

// GAME - 0x43DC10
uint32_t IOTask::GetNextCounter() {
#ifdef GAME
    return CdeclCall<uint32_t>(0x43DC10);
#else
    return BSAtomicIncrement(iStaticCounter.Get());
#endif
}

// GAME - 0x43DC30
uint32_t IOTask::GetNextOffset() {
#ifdef GAME
    return CdeclCall<uint32_t>(0x43DC30);
#else
    return BSAtomicIncrement(iStaticOffset.Get());
#endif
}
