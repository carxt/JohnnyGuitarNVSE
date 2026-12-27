#pragma once

#include "BSMemoryHelpers.hpp"

// All functions are thread-local
namespace BSScrapMemory {

	// For manual initialization;
	// By default, automatically called once by the first allocation
	extern bool initialize();

	// Returns true if caller thread's ScrapHeap can fit given amount
	[[nodiscard]] extern __declspec(noalias) bool __fastcall has_space(size_t size);

	[[nodiscard]] extern __declspec(allocator) __declspec(restrict) void* __cdecl malloc(size_t size);
	[[nodiscard]] extern __declspec(allocator) __declspec(restrict) void* __cdecl calloc(size_t num, size_t size);
	[[nodiscard]] extern __declspec(allocator) __declspec(restrict) void* __cdecl aligned_alloc(size_t alignment, size_t size);
	[[nodiscard]] extern __declspec(allocator) __declspec(restrict) void* __cdecl try_alloc(size_t alignment, size_t size);

	extern __declspec(noalias) void __cdecl free(void* ptr);
	extern __declspec(noalias) void __cdecl free_sized(void* ptr, size_t size);
	extern __declspec(noalias) void __cdecl aligned_free(void* ptr);
	extern __declspec(noalias) void __cdecl free_aligned_sized(void* ptr, size_t alignment, size_t size);

	[[nodiscard]] extern __declspec(noalias) size_t __cdecl msize(void* ptr);

	template<class T>
	[[nodiscard]] inline __declspec(allocator) __declspec(restrict) void* __cdecl try_alloc(size_t count = 1) {
		return static_cast<T*>(BSScrapMemory::try_alloc(alignof(T), sizeof(T) * count));
	}

	template <class T>
	[[nodiscard]] inline __declspec(noalias) bool __fastcall has_space(size_t count = 1) {
		return BSScrapMemory::has_space(sizeof(T) * count);
	};

	template <class T>
	[[nodiscard]] inline __declspec(allocator) __declspec(restrict) T* __cdecl malloc(size_t count = 1) {
		return static_cast<T*>(BSScrapMemory::malloc(sizeof(T) * count));
	};

	template <class T>
	[[nodiscard]] inline __declspec(allocator) __declspec(restrict) T* __cdecl calloc(size_t count = 1) {
		return static_cast<T*>(BSScrapMemory::calloc(count, sizeof(T)));
	};

	template <class T>
	[[nodiscard]] inline __declspec(allocator) __declspec(restrict) T* __cdecl aligned_alloc() {
		return static_cast<T*>(BSScrapMemory::aligned_alloc(alignof(T), sizeof(T)));
	};

	template <class T, uintptr_t constructorAddr = UINTPTR_MAX>
	[[nodiscard]] inline T* create(auto&& ...args) {
		T* ptr = aligned_alloc<T>();
		if (ptr) [[likely]]
			return BSMemoryHelpers::construct<T, constructorAddr>(ptr, std::forward<decltype(args)>(args)...);
		return ptr;
	}

	template <class T, uintptr_t destructorAddr = UINTPTR_MAX>
	inline void destroy(T* ptr, auto&& ...args) {
		BSMemoryHelpers::destruct<T, destructorAddr>(ptr, std::forward<decltype(args)>(args)...);
		aligned_free(ptr);
	}

}

namespace BSScrapMemory {

	using heap_ptr = void*;

	[[nodiscard]] extern heap_ptr __fastcall heap_get();

	[[nodiscard]] extern __declspec(allocator) __declspec(restrict) void* __fastcall heap_allocate(heap_ptr heap, size_t size, size_t alignment = 4);
	
	[[nodiscard]] extern __declspec(allocator) __declspec(restrict) void* __fastcall heap_try_allocate(heap_ptr heap, size_t size, size_t alignment = 4);
	
	extern __declspec(noalias) void __fastcall heap_deallocate(heap_ptr heap, void* ptr);
	
	[[nodiscard]] extern __declspec(noalias) size_t __fastcall heap_size(const heap_ptr heap, void* ptr);
	
	[[nodiscard]] extern __declspec(noalias) bool __fastcall heap_has_space(const heap_ptr heap, size_t size);

	template<class T>
	[[nodiscard]] inline __declspec(allocator) __declspec(restrict) void* __fastcall heap_allocate(heap_ptr heap) {
		return static_cast<T*>(BSScrapMemory::heap_allocate(heap, sizeof(T), alignof(T)));
	}

	template<class T>
	[[nodiscard]] inline __declspec(allocator) __declspec(restrict) void* __fastcall heap_try_allocate(heap_ptr heap) {
		return static_cast<T*>(BSScrapMemory::heap_try_allocate(heap, sizeof(T), alignof(T)));
	}

	template <class T, const uintptr_t constructorAddr = UINTPTR_MAX>
	[[nodiscard]] inline T* heap_create(heap_ptr heap, auto&& ...args) {
		T* ptr = BSScrapMemory::heap_try_allocate<T>(heap);
		if (ptr)
			return BSMemoryHelpers::construct<T, constructorAddr>(std::forward<decltype(args)>(args)...);
		return ptr;
	}

	template <class T, const uintptr_t destructorAddr = UINTPTR_MAX>
	inline void heap_destroy(heap_ptr heap, T* ptr, auto&& ...args) {
		BSMemoryHelpers::destruct<T, destructorAddr>(ptr, std::forward<decltype(args)>(args)...);
		BSScrapMemory::heap_deallocate(heap, ptr);
	}

}