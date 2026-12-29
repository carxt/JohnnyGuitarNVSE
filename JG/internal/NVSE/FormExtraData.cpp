#include "FormExtraData.hpp"

#include <memory>
#include <forward_list>

#include <shared/Utils/DebugLog.hpp>

template<typename T>
class mallocator : public std::allocator<T> {
public:
	using value_type = T;
	mallocator() = default;

	template<typename U>
	mallocator(const mallocator<U>&) {}

	[[nodiscard]] __declspec(allocator) inline T* allocate(std::size_t n) {
		return static_cast<T*>(malloc(n * sizeof(T)));
	}

	[[nodiscard]] constexpr std::allocation_result<T*> allocate_at_least(const std::size_t n) {
		return { allocate(n), n };
	}

	inline void deallocate(T* p, std::size_t) noexcept {
		free(p);
	}
};

template<class T>
class mallocList : public std::forward_list<T, mallocator<T>>{
public:
	static  __declspec(allocator) void* operator new(size_t astSize) { return malloc(astSize); }
	static void     operator delete(void* apMem, size_t astElementSize) { return free(apMem); }
};

static std::unique_ptr<mallocList<std::pair<NiFixedString&, const char*>>> spRegistrationQueue;

SPEC_NOINLINE bool __fastcall NVSE::FormExtraData::RegisterExtraData(NiFixedString& arName, const char* apName) {
	if (!spRegistrationQueue)
		spRegistrationQueue = std::make_unique<mallocList<std::pair<NiFixedString&, const char*>>>();
	spRegistrationQueue->push_front({ arName, apName });
	return true;
}

void __fastcall NVSE::FormExtraData::Init(NVSEDataInterface* apNVSEData) {
    pfGet			= static_cast<decltype(pfGet)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataGet));
	pfAdd			= static_cast<decltype(pfAdd)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataAdd));
	pfRemoveByName	= static_cast<decltype(pfRemoveByName)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataRemoveByName));
	pfRemoveByPtr	= static_cast<decltype(pfRemoveByPtr)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataRemoveByPtr));

	if (spRegistrationQueue) {
		for (auto& rItem : *spRegistrationQueue) {
			rItem.first = rItem.second;
			_MESSAGE("Registering Form ExtraData \"%s\"", rItem.second);
		}
		spRegistrationQueue.reset();
	}
}
