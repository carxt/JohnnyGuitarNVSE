#pragma once

#include "BSAllocators.hpp"

#include <memory>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <flat_set>
#include <flat_map>

namespace BSScrap {

	using namespace BSScrapMemory;

	class buffer_base {
	public:
		constexpr size_t size() const noexcept { return static_cast<size_t>(arrayEnd - arrayStart); }

		constexpr bool empty() const noexcept { return arrayStart != nullptr; }

	protected:
		constexpr buffer_base(size_t allocSize, size_t alignment, heap_ptr heap) noexcept : localHeap(heap) { initialize(allocSize, alignment); }
		constexpr buffer_base(heap_ptr heap) noexcept : arrayStart(nullptr), arrayEnd(nullptr), localHeap(heap) {}
		constexpr ~buffer_base() noexcept { deinitialize(); }

		constexpr buffer_base(buffer_base&& source) noexcept : arrayStart(source.arrayStart), arrayEnd(source.arrayEnd), localHeap(source.localHeap) {
			source.arrayStart = nullptr;
			source.arrayEnd = nullptr;
			source.localHeap = nullptr;
		}

		buffer_base() = delete;
		buffer_base(const buffer_base&) = delete;
		buffer_base& operator=(const buffer_base&) = delete;
		buffer_base& operator=(buffer_base&& source) noexcept = delete;

		char*		arrayStart;
		char*		arrayEnd;
		heap_ptr	localHeap;

		constexpr void __fastcall set_heap(heap_ptr heap) { if (!localHeap) localHeap = heap ? heap : BSScrapMemory::heap_get(); }

		constexpr __declspec(noinline) void __fastcall initialize(size_t allocSize, size_t alignment) noexcept {
			arrayStart = static_cast<char*>(BSScrapMemory::heap_try_allocate(localHeap, allocSize, alignment));
			if (arrayStart) [[likely]]
				arrayEnd = &arrayStart[allocSize];
			else [[unlikely]]
				arrayEnd = nullptr;
		}

		constexpr __declspec(noinline) void __fastcall deinitialize() noexcept {
			if (arrayStart)
				BSScrapMemory::heap_deallocate(localHeap, arrayStart);
		}

		template<class T>
		struct iterator {
			using T_PTR	= std::add_pointer_t<T>;
			using T_REF = std::add_lvalue_reference_t<T>;

			T_PTR item = nullptr;

			constexpr T_REF& operator*() noexcept { return *item; }
			constexpr T_PTR operator->() noexcept { return item; }

			explicit constexpr operator T_PTR() noexcept { return item; }

			constexpr iterator& operator++() noexcept {
				++item;
				return *this;
			}

			constexpr iterator operator++(int) noexcept {
				iterator old = *this;
				++*this;
				return old;
			}

			constexpr iterator& operator--() noexcept {
				--item;
				return *this;
			}

			constexpr iterator operator--(int) noexcept {
				iterator old = *this;
				--*this;
				return old;
			}

			constexpr bool operator==(const iterator& other) const noexcept {
				return item == other.item;
			}
		};

		template<class T>
		using const_iterator = iterator<std::add_const_t<T>>;

	};

	// Initializes data
	template<class T, uintptr_t constructorAddr = UINTPTR_MAX, uintptr_t destructorAddr = UINTPTR_MAX, bool hasFlags = false>
	class buffer : public buffer_base {
	public:
		using iterator			= buffer_base::iterator<T>;
		using const_iterator	= buffer_base::const_iterator<T>;

		constexpr buffer(size_t count, heap_ptr heap = BSScrapMemory::heap_get(), auto&& ...constructorArgs) noexcept : buffer_base(count * sizeof(T), alignof(T), heap) {
			constructItems(std::forward<decltype(constructorArgs)>(constructorArgs)...);
		}

		explicit constexpr buffer(T* sourceData, size_t count, heap_ptr heap = BSScrapMemory::heap_get()) noexcept : buffer_base(count * sizeof(T), alignof(T), heap) {
			moveItems(sourceData);
		}

		constexpr buffer(buffer&& source) noexcept : buffer_base(std::move(source)) {};

		constexpr ~buffer() noexcept { destructItems(); }
	
		constexpr T* data() noexcept { return reinterpret_cast<T*>(arrayStart); }
		constexpr const T* data() const noexcept { return reinterpret_cast<T*>(arrayStart); }
	
		constexpr T& __fastcall at(size_t index) noexcept { assert(index < size()); return reinterpret_cast<T*>(arrayStart)[index]; }
		constexpr const T& __fastcall at(size_t index) const noexcept { assert(index < size()); return reinterpret_cast<T*>(arrayStart)[index]; }
	
		constexpr T& __fastcall operator[](size_t index) noexcept { return at(index); }
		constexpr const T& __fastcall operator[](size_t index) const noexcept { return at(index); }

		constexpr T& front() noexcept { return *reinterpret_cast<T*>(arrayStart); }
		constexpr const T& front() const noexcept { return *reinterpret_cast<const T*>(arrayStart); }

		constexpr T& back() noexcept { return *(reinterpret_cast<T*>(arrayEnd) - 1); }
		constexpr const T& back() const noexcept { return *(reinterpret_cast<const T*>(arrayEnd) - 1); }

		constexpr iterator begin() noexcept { return iterator(reinterpret_cast<T*>(arrayStart)); }
		constexpr iterator end() noexcept { return iterator(reinterpret_cast<T*>(arrayEnd)); }

		constexpr const_iterator begin() const noexcept { return const_iterator(reinterpret_cast<T*>(arrayStart)); }
		constexpr const_iterator end() const noexcept { return const_iterator(reinterpret_cast<T*>(arrayEnd)); }
	
	protected:
		constexpr buffer(void* heap) noexcept : buffer_base(heap) {}

		constexpr void __fastcall initialize(size_t count) noexcept { buffer_base::initialize(count * sizeof(T), alignof(T)); }

		constexpr void __fastcall constructItems(auto&& ...args) noexcept {
			if constexpr (!std::is_trivially_constructible_v<T>) {
				BSMemoryHelpers::construct_array<T, constructorAddr>(static_cast<T*>(begin()), static_cast<T*>(end()), std::forward<decltype(args)>(args)...);
			}
		}
	
		constexpr void __fastcall moveItems(T* sourceData) noexcept {
			assert(sourceData);
			assert(arrayStart);
			for (auto& item : *this) {
				new (&item) T(std::move(*sourceData++));
			}
		}
	
		constexpr void __fastcall destructItems() noexcept {
			if constexpr (!std::is_trivially_destructible_v<T>) {
				T* first = static_cast<T*>(begin());
				T* last = static_cast<T*>(end());
				if constexpr (hasFlags)
					BSMemoryHelpers::destruct_array<T, destructorAddr>(first, last, 0);
				else
					BSMemoryHelpers::destruct_array<T, destructorAddr>(first, last);
			}
		}
	};

	// Starts with no memory allocated
	template<class T, uintptr_t constructorAddr = UINTPTR_MAX, uintptr_t destructorAddr = UINTPTR_MAX, bool hasFlags = false>
	class delayed_buffer : public buffer<T, constructorAddr, destructorAddr, hasFlags> {
	public:
		constexpr delayed_buffer(heap_ptr heap = nullptr) noexcept : buffer<T>(heap) {}

		// Allocates memory without constructing objects
		constexpr void __fastcall reserve(size_t count, heap_ptr heap = nullptr) noexcept {
			if (!this->arrayStart) {
				this->set_heap(heap);
				this->initialize(count);
			}
		}

		// Allocates memory and constructs objects
		constexpr void __fastcall reserve_construct(size_t count, heap_ptr heap = nullptr, auto&& ...constructorArgs) noexcept {
			if (!this->arrayStart) {
				this->set_heap(heap);
				this->initialize(count);
				this->constructItems(std::forward<decltype(constructorArgs)>(constructorArgs)...);
			}
		}

		// Allocates memory and moves objects
		constexpr void __fastcall reserve_move(T* sourceData, size_t count, heap_ptr heap = nullptr) noexcept {
			if (!this->arrayStart) {
				this->set_heap(heap);
				this->initialize(count);
				this->moveItems(sourceData);
			}
		}
	};

	template<class T>
	using deleter_t = void(__fastcall*)(T* data);

	template<class T, uintptr_t destructorAddr = UINTPTR_MAX>
	constexpr void __fastcall delete_ptr(T* data) noexcept { BSScrapMemory::destroy<T, destructorAddr>(data); }

	template<class T, uintptr_t destructorAddr = UINTPTR_MAX>
	constexpr void __fastcall delete_ptr_flags(T* data) noexcept { BSScrapMemory::destroy<T, destructorAddr>(data, 0); }

	template<class T>
	using unique_ptr = std::unique_ptr<T, deleter_t<T>>;

	template<class T, uintptr_t constructorAddr = UINTPTR_MAX, uintptr_t destructorAddr = UINTPTR_MAX, bool hasFlags = false>
		requires(!std::is_array_v<T>)
	constexpr unique_ptr<T> make_unique(auto&& ...constructorArgs) noexcept {
		T* obj = BSScrapMemory::create<T, constructorAddr>(std::forward<decltype(constructorArgs)>(constructorArgs)...);
		if constexpr (hasFlags)
			return unique_ptr<T>(obj, &delete_ptr_flags<T, destructorAddr>);
		else
			return unique_ptr<T>(obj, &delete_ptr<T, destructorAddr>);
	}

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

	template<class KEY, class LESS = std::less<KEY>>
	using flat_set = std::flat_set<KEY, LESS, vector<KEY>>;

	template<class KEY, class DATA, class LESS = std::less<KEY>>
	using flat_map = std::flat_map<KEY, DATA, LESS, vector<KEY>, vector<DATA>>;

}