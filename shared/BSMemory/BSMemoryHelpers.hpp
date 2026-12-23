#pragma once

namespace BSMemoryHelpers {

	template <class T, uintptr_t constructorAddr = UINTPTR_MAX>
	constexpr T* __fastcall construct(T* ptr, auto&& ...args) noexcept {
		if constexpr (constructorAddr && constructorAddr != UINTPTR_MAX)
			ThisCall(constructorAddr, ptr, std::forward<decltype(args)>(args)...);
		else if (constructorAddr == 0)
			memset(ptr, 0, sizeof(T));
		else
			new (ptr) T(std::forward<decltype(args)>(args)...);
		return ptr;
	}

	template <class T, uintptr_t constructorAddr = UINTPTR_MAX>
	constexpr void __fastcall construct_array(T* start, T* end, auto&& ...args) noexcept {
		T* iter = start;
		while (iter != end) {
			BSMemoryHelpers::construct<T, constructorAddr>(iter++, std::forward<decltype(args)>(args)...);
		}
	}

	template <class T, uintptr_t destructorAddr = UINTPTR_MAX>
	constexpr void __fastcall destruct(T* ptr, auto&& ...args) noexcept {
		if constexpr (destructorAddr && destructorAddr != UINTPTR_MAX)
			ThisCall(destructorAddr, ptr, std::forward<decltype(args)>(args)...);
		else if (destructorAddr)
			ptr->~T();
	}

	template <class T, uintptr_t destructorAddr = UINTPTR_MAX>
	constexpr void __fastcall destruct_array(T* start, T* end, auto&& ...args) noexcept {
		T* iter = start;
		while (iter != end) {
			BSMemoryHelpers::destruct<T, destructorAddr>(iter++, std::forward<decltype(args)>(args)...);
		}
	}

}