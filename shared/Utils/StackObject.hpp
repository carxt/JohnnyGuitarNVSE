#pragma once

template <class T, uintptr_t constructorAddr = 0, uintptr_t destructorAddr = 0, bool hasFlags = false>
	requires (std::is_class_v<T>)
class alignas(alignof(T)) StackObject {
private:
	uint8_t data[sizeof(T)];

public:
	StackObject(auto&& ...constructorArgs) {
		if constexpr (constructorAddr) {
			ThisCall<T*>(constructorAddr, &Get(), std::forward<decltype(constructorArgs)>(constructorArgs)...);
		}
		else {
			data = {};
		}
	}

	~StackObject() {
		if constexpr (destructorAddr) {
			if constexpr (hasFlags)
				ThisCall<T*>(destructorAddr, &Get(), 0);
			else
				ThisCall(destructorAddr, &Get());
		}
		else {
			Get().~T();
		}
	}

	constexpr T& Get() noexcept { return *reinterpret_cast<T*>(data); }
	constexpr const T& Get() const noexcept { return *reinterpret_cast<T*>(data); }

	constexpr T& operator*() noexcept { return *reinterpret_cast<T*>(data); }
	constexpr const T& operator*() const noexcept { return *reinterpret_cast<T*>(data); }

	constexpr T* operator->() noexcept { return reinterpret_cast<T*>(data); }
	constexpr const T* operator->() const noexcept { return reinterpret_cast<T*>(data); }

	T* Create(uint32_t address, auto ...constructorArgs) {
		return ThisCall<T*>(address, &Get(), std::forward<decltype(constructorArgs)>(constructorArgs)...);
	}
};