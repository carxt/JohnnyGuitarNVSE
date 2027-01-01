#pragma once

namespace ThreadLocalMemPoolToggle {

	void InitPreLoadHooks();

}

EXTERN_DLL_EXPORT bool __stdcall JGGetAllowMemPools();
EXTERN_DLL_EXPORT bool __stdcall JGSetAllowMemPools(bool abVal);

class AutoMemPoolToggle {
	bool bOrgVal;
public:
	AutoMemPoolToggle(bool abVal) noexcept : bOrgVal(JGSetAllowMemPools(abVal)) {};
	~AutoMemPoolToggle() noexcept { JGSetAllowMemPools(bOrgVal); }
};