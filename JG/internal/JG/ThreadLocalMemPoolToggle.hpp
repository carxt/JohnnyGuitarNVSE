#pragma once

namespace ThreadLocalMemPoolToggle {

	void InitPreLoadHooks();

}

EXTERN_DLL_EXPORT bool __stdcall GetAllowMemPools();
EXTERN_DLL_EXPORT bool __stdcall GetSetAllowMemPools(bool abVal);
EXTERN_DLL_EXPORT void __stdcall SetAllowMemPools(bool abVal);

class AutoMemPoolToggle {
	bool bOrgVal;
public:
	AutoMemPoolToggle(bool abVal) noexcept : bOrgVal(GetSetAllowMemPools(abVal)) {};
	~AutoMemPoolToggle() noexcept { SetAllowMemPools(bOrgVal); }
};