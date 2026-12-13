#pragma once

#include "BSTask.hpp"
#include "BSEnums.hpp"

struct IOTaskKey {
	IOTaskKey(uint8_t aucFileIndex, uint32_t auiOffset, uint8_t aucPriority, uint16_t ausCounter)
		: uiCounter(ausCounter), ucPriority(aucPriority), uiOffset(auiOffset), ucFileIndex(aucFileIndex) {}

    uint64_t uiCounter	 : 16;
    uint64_t ucPriority	 : 8;
    uint64_t uiOffset	 : 32;
    uint64_t ucFileIndex : 8;

	operator int64_t() const { return *reinterpret_cast<const int64_t*>(this); }
};
ASSERT_SIZE(IOTaskKey, sizeof(int64_t));

class IOTask : public BSTask<int64_t> {
public:
	IOTask(IO_TASK_PRIORITY aePriority);
	virtual ~IOTask();

	virtual void PostProcess();
	virtual void GenerateKey();
	virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);

	IO_TASK_PRIORITY GetIOTaskPriority() const;
	void SetIOTaskPriority(IO_TASK_PRIORITY aePriority);

	uint8_t GetPriority() const;
	void SetPriority(uint8_t aucPriority);

	void SetKey(uint8_t aucFileIndex, uint32_t auiOffset, uint8_t aucPriority, uint16_t ausCounter);

	void AddToPostProcessQueue();

	static uint8_t GetFileIndexFromKey(const int64_t& arKey);

	static uint8_t GetPriorityFromKey(const int64_t& arKey);

	static uint32_t GetNextCounter();

	static uint32_t GetNextOffset();

private:
#ifdef GAME
	static constexpr AddressPtr<uint32_t, 0x1202D9C> iStaticCounter;
	static constexpr AddressPtr<uint32_t, 0x1202DA0> iStaticOffset;
#else
	static constexpr AddressPtr<uint32_t, 0xF2CDC8> iStaticCounter;
	static constexpr AddressPtr<uint32_t, 0xF2CDCC> iStaticOffset;
#endif
};

ASSERT_SIZE(IOTask, 0x18);