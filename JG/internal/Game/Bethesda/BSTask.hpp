#pragma once

#include "BSEnums.hpp"

template <typename T>
class BSTask {
public:
	BSTask();
	virtual ~BSTask();
	virtual void Run();
	virtual void Finish();
	virtual void Cancel(BS_TASK_STATE aeState, BSTask<T>* apParent);
	virtual bool GetDescription(const char* apDescription, uint32_t auiBufferSize);

	alignas(alignof(T)) volatile uint32_t	uiRefCount;
	BS_TASK_STATE							eState;
	T										tKey;

#ifdef GAME
	static constexpr AddressPtr<uint32_t, 0x11C3B38> uiTotalTaskCount;
#else
	static constexpr AddressPtr<uint32_t, 0xEDCDE8> uiTotalTaskCount;
#endif

	uint32_t GetRefCount() const;
	void IncRefCount();
	void DecRefCount();

	bool SwitchState(BS_TASK_STATE aeCurrentState, BS_TASK_STATE aeNewState);

	bool IsPending() const;

	bool IsCompleted() const;

	bool IsCancelled() const;

	T GetKey() const;
};

ASSERT_SIZE(BSTask<int64_t>, 0x18);

#include "BSTask.inl"