#pragma once

#include "BSAllocators.hpp"

#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>

namespace BSScrap {

	class buffer_base {
	public:
		constexpr size_t size() const noexcept { return itemCount; }

	protected:
		constexpr buffer_base(void* heap, size_t count, size_t dataSize, size_t alignment) : localHeap(heap) { initialize(count, dataSize, alignment); }
		constexpr ~buffer_base() { deinitialize(); }

		constexpr buffer_base(buffer_base&& source) noexcept : itemArray(source.itemArray), itemCount(source.itemCount), localHeap(source.localHeap) {
			source.itemArray = nullptr;
			source.itemCount = 0;
			source.localHeap = nullptr;
		}

		buffer_base() = delete;
		buffer_base(const buffer_base&) = delete;
		buffer_base& operator=(const buffer_base&) = delete;
		buffer_base& operator=(buffer_base&& source) noexcept = delete;

		void*	itemArray;
		size_t	itemCount;
		void*	localHeap;

		constexpr void __fastcall initialize(size_t count, size_t dataSize, size_t alignment) {
			const size_t allocSize = dataSize * count;

			if (!localHeap) [[unlikely]]
				localHeap = BSScrapMemory::heap_get();

			if (BSScrapMemory::heap_has_space(localHeap, allocSize)) [[likely]] {
				itemCount = count;
				itemArray = BSScrapMemory::heap_allocate(localHeap, allocSize, alignment);
			}
			else [[unlikely]] {
				itemCount = 0;
				itemArray = nullptr;
			}
		}

		constexpr void __fastcall deinitialize() {
			if (itemArray)
				BSScrapMemory::heap_deallocate(localHeap, itemArray);
		}
	};

	template<class T, size_t fixed_size = SIZE_MAX>
	class buffer : protected buffer_base {
	public:
		constexpr buffer(void* heap = nullptr, auto&& ...constructorArgs) noexcept requires(fixed_size != SIZE_MAX)
			: buffer_base(heap, fixed_size, sizeof(T), alignof(T)) {
			constructItems(std::forward<decltype(constructorArgs)>(constructorArgs)...);
		}

		explicit constexpr buffer(T* sourceData, void* heap = nullptr) noexcept requires(fixed_size != SIZE_MAX)
			: buffer_base(heap, fixed_size, sizeof(T), alignof(T)) {
			moveItems(sourceData);
		}

		constexpr buffer(size_t count, void* heap = nullptr, auto&& ...constructorArgs) noexcept requires(fixed_size == SIZE_MAX)
			: buffer_base(heap, count, sizeof(T), alignof(T)) {
			constructItems(std::forward<decltype(constructorArgs)>(constructorArgs)...);
		}

		explicit constexpr buffer(T* sourceData, size_t count, void* heap = nullptr) noexcept requires(fixed_size == SIZE_MAX)
			: buffer_base(heap, count, sizeof(T), alignof(T)) {
			moveItems(sourceData);
		}

		constexpr buffer(buffer&& source) noexcept : buffer_base(source) {};

		constexpr ~buffer() noexcept {
			destructItems();
		}
	
		constexpr T* data() const noexcept { return reinterpret_cast<T*>(itemArray); }
	
		constexpr T& __fastcall at(size_t index) noexcept { assert(index < size()); return reinterpret_cast<T*>(itemArray)[index]; }
		constexpr const T& __fastcall at(size_t index) const noexcept { assert(index < size()); return reinterpret_cast<T*>(itemArray)[index]; }
	
		constexpr T& __fastcall operator[](size_t index) noexcept { return at(index); }
		constexpr const T& __fastcall operator[](size_t index) const noexcept { return at(index); }
	
	protected:
		constexpr void __fastcall constructItems(auto&& ...constructorArgs) noexcept {
			assert(data());
			if constexpr (!std::is_trivially_constructible_v<T>) {
				for (size_t i = 0; i < size(); i++) {
					new (&at(i)) T(std::forward<decltype(constructorArgs)>(constructorArgs)...);
				}
			}
		}
	
		constexpr void __fastcall moveItems(T* sourceData) noexcept {
			assert(sourceData);
			assert(data());
			for (size_t i = 0; i < size(); i++) {
				new (&at(i)) T(std::move(sourceData[i]));
			}
		}
	
		constexpr void __fastcall destructItems() noexcept {
			if constexpr (!std::is_trivially_destructible_v<T>) {
				for (size_t i = 0; i < size(); i++) {
					at(i).~T();
				}
			}
		}
	};

	template<class T>
	using object = buffer<T, 1>;

	template<class T, size_t size>
	using array = buffer<T, size>;

	template<class T>
	using vector = std::vector<T, BSScrapMemory::allocator<T>>;

	template<class KEY, class DATA, class LESS = std::less<KEY>>
	using map = std::map<KEY, DATA, LESS, BSScrapMemory::allocator<std::pair<const KEY, DATA>>>;

	template<class KEY, class LESS = std::less<KEY>>
	using set = std::set<KEY, LESS, BSScrapMemory::allocator<KEY>>;

	template<class KEY, class DATA, class HASHER = std::hash<KEY>, class EQUAL = std::equal_to<KEY>>
	using unordered_map = std::unordered_map<KEY, DATA, HASHER, EQUAL, BSScrapMemory::allocator<std::pair<const KEY, DATA>>>;

	template<class KEY, class HASHER = std::hash<KEY>, class EQUAL = std::equal_to<KEY>>
	using unordered_set = std::unordered_set<KEY, HASHER, EQUAL, BSScrapMemory::allocator<KEY>>;

}