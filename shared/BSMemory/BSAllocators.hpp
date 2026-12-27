#pragma once

#include <xmemory>

#include "BSMemory.hpp"
#include "BSScrapMemory.hpp"

namespace BSMemory {
	template<typename T>
	class allocator : public std::allocator<T> {
	public:
		using value_type = T;
		allocator() = default;

		template<typename U>
		allocator(const BSMemory::allocator<U>&) {}

		[[nodiscard]] __declspec(allocator) inline T* allocate(std::size_t n) {
			return BSMemory::malloc<T>(n);
		}

		[[nodiscard]] constexpr std::allocation_result<T*> allocate_at_least(const std::size_t n) {
			return { allocate(n), n };
		}

		inline void deallocate(T* p, std::size_t) noexcept {
			BSMemory::free(p);
		}
	};
}

namespace BSScrapMemory {
	template<typename T>
	class allocator : public std::allocator<T> {
	public:
		using value_type = T;
		allocator() = default;

		template<typename U>
		allocator(const BSScrapMemory::allocator<U>&) {}

		[[nodiscard]] __declspec(allocator) inline T* allocate(std::size_t n) {
			return BSScrapMemory::malloc<T>(n);
		}

		[[nodiscard]] constexpr std::allocation_result<T*> allocate_at_least(const std::size_t n) {
			return { allocate(n), n };
		}

		inline void deallocate(T* p, std::size_t) noexcept {
			BSScrapMemory::free(p);
		}
	};
}

