#pragma once

// 4100 - unreferenced formal parameter
// 4201 - nonstandard extension used : nameless struct/union
// 4244 - 'argument' : conversion from 'type1' to 'type2', possible loss of data
// 4324 - 'type': structure was padded due to alignment specifier
// 4505 - 'function' : unreferenced local function has been removed
// 4530 - C++ exception handler used, but unwind semantics are not enabled. Specify /EHsc
#pragma warning(disable: 4100 4201 4244 4324 4505 4530 28159)

#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cassert>
#include <cmath>
#include <xutility>

#define USE_MODDED_CHANGES 1

#if USE_MODDED_CHANGES
#ifdef GAME
#define USE_JIP_CHANGES 1
#define USE_TWEAKS_CHANGES 1
#define USE_RTM_CHANGES 1
#endif
#define USE_JG_CHANGES 1
#define USE_MLF_CHANGES 1
#endif

constexpr inline auto our_snprintf	= snprintf;
constexpr inline auto our_sprintf	= sprintf;
constexpr inline auto our_vsprintf	= vsprintf;
constexpr inline auto our_vsnprintf	= vsnprintf;

#include "Utils/Bitfield.hpp"
#include "Utils/AddressPtr.hpp"

// Game unit conversion constants
constexpr inline double dM2NI	= 69.99125671386719;	// 1 Meter to Ni
constexpr inline double dDM2NI  = dM2NI / 10.0;			// 1 Decimeter to Ni
constexpr inline double dCM2NI  = dM2NI / 100.0;		// 1 Centimeter to Ni
constexpr inline double dMM2NI  = dM2NI / 1000.0;		// 1 Millimeter to Ni

constexpr inline double dNI2M	= 1.0 / dM2NI;			// 1 Ni to Meter
constexpr inline double dNI2DM  = 1.0 / dDM2NI;			// 1 Ni to Decimeter
constexpr inline double dNI2CM  = 1.0 / dCM2NI;			// 1 Ni to Centimeter
constexpr inline double dNI2MM  = 1.0 / dMM2NI;			// 1 Ni to Millimeter

// Havok uses decimeters (10cm) as base unit
constexpr inline float fHK2NI = static_cast<float>(dDM2NI); // 1 Havok to Ni
constexpr inline float fNI2HK = static_cast<float>(dNI2DM); // 1 Ni to Havok

class __single_inheritance _ThisCallClass;
template <typename T_Ret = void, typename ...Args>
__forceinline T_Ret ThisCall(uint32_t _addr, const void* _this, Args ...args) noexcept(false) {
	const auto func = *reinterpret_cast<T_Ret(__thiscall _ThisCallClass::**)(Args...)const>(&_addr);
	return (reinterpret_cast<const _ThisCallClass*>(_this)->*func)(std::forward<Args>(args)...);
}

template <typename T_Ret = void, typename ...Args>
__forceinline T_Ret StdCall(uint32_t _addr, Args ...args) noexcept(false) {
	return reinterpret_cast<T_Ret(__stdcall*)(Args...)>(_addr)(std::forward<Args>(args)...);
}

template <typename T_Ret = void, typename ...Args>
__forceinline T_Ret CdeclCall(uint32_t _addr, Args ...args) noexcept(false) {
	return reinterpret_cast<T_Ret(__cdecl*)(Args...)>(_addr)(std::forward<Args>(args)...);
}

template <typename T_Ret = void, typename ...Args>
__forceinline T_Ret FastCall(uint32_t _addr, Args ...args) noexcept(false) {
	return reinterpret_cast<T_Ret(__fastcall*)(Args...)>(_addr)(std::forward<Args>(args)...);
}

template <auto T_Func, typename ...Args>
__forceinline auto CallImport(uint32_t _addr, Args ...args) noexcept(false) {
	return (*reinterpret_cast<decltype(T_Func)*>(_addr))(std::forward<Args>(args)...);
}

template <class T_Func>
__forceinline auto CustomCall(uint32_t _addr, auto ...args) noexcept(false) {
	return reinterpret_cast<T_Func*>(_addr)(std::forward<decltype(args)>(args)...);
}

__forceinline uint8_t* __fastcall GetParentBasePtr(void* addressOfReturnAddress = _AddressOfReturnAddress(), bool lambda = false) noexcept(false) {
	auto* basePtr = static_cast<uint8_t*>(addressOfReturnAddress) - 4;
#if _DEBUG
	if (lambda) // in debug mode, lambdas are wrapped inside a closure wrapper function, so one more step needed
		basePtr = *reinterpret_cast<uint8_t**>(basePtr);
#endif
	return *reinterpret_cast<uint8_t**>(basePtr);
}

#pragma region Macros
#define EXTERN_DLL_EXPORT extern "C" __declspec(dllexport)

#define ALIGN1	alignas(1)
#define ALIGN2	alignas(2)
#define ALIGN4	alignas(4)
#define ALIGN8	alignas(8)
#define ALIGN16 alignas(16)

// KiB from bytes
#define B_KiB(x) (x##u << 10u)

// MiB from bytes
#define B_MiB(x) (x##u << 20u)

// GiB from bytes
#define B_GiB(x) (x##u << 30u)

#ifdef NDEBUG
#define ASSUME_ASSERT(x) __assume(x)
#else
#define ASSUME_ASSERT(x) assert(x)
#endif

#define ASSERT_SIZE(a, b) static_assert(sizeof(a) == b, "Wrong structure size!");
#define ASSERT_OFFSET(a, b, c) static_assert(offsetof(a, b) == c, "Wrong member offset!");

#define CREATE_OBJECT(CLASS, ADDRESS) static CLASS* CreateObject() { return CdeclCall<CLASS*>(ADDRESS); };

#ifdef GAME 
#define FUNCTION_UNKOWN static_assert(false, "Find \"" __FUNCSIG__ "\" in the game" );
#define FUNCTION_NOT_IMPLEMENTED static_assert(false, "Implement \"" __FUNCSIG__ "\" in the game" );
#else
#define FUNCTION_UNKOWN static_assert(false, "Find \"" __FUNCSIG__ "\" in GECK" );
#define FUNCTION_NOT_IMPLEMENTED static_assert(false, "Implement \"" __FUNCSIG__ "\" in GECK" );
#endif

#define SPEC_RESTRICT		__declspec(restrict)
#define SPEC_NOINLINE		__declspec(noinline)
#define SPEC_INLINE			__forceinline
#define SPEC_NORETURN		__declspec(noreturn)
#define SPEC_NOALIAS		__declspec(noalias)
#define SPEC_EMPTY_BASES	__declspec(empty_bases)
#define SPEC_NAKED			__declspec(naked)
#define SPEC_NOVTABLE		__declspec(novtable)

#define _HELPER_COMBINE1(X,Y) X##Y
#define _HELPER_COMBINE(X,Y) _HELPER_COMBINE1(X,Y)

#ifdef NDEBUG
#define STACK_FRAME_OPT_ENABLE  _Pragma("optimize(\"y\", on)")
#define STACK_FRAME_OPT_DISABLE _Pragma("optimize(\"y\", off)")
#define STACK_FRAME_OPT_RESET   _Pragma("optimize(\"\", on)")

#define RUNTIME_CHECKS_DISABLE _Pragma("runtime_checks(\"\", off)")
#define RUNTIME_CHECKS_RESET   _Pragma("runtime_checks(\"\", restore)")
#else
#define STACK_FRAME_OPT_ENABLE
#define STACK_FRAME_OPT_DISABLE
#define STACK_FRAME_OPT_RESET

#define RUNTIME_CHECKS_DISABLE
#define RUNTIME_CHECKS_RESET
#endif


#pragma endregion