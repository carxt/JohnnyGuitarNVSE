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
using mallocList = std::forward_list<T, mallocator<T>>;

static mallocList<std::pair<NiFixedString&, const char*>> kRegistrationQueue;

SPEC_NOINLINE bool __fastcall NVSE::FormExtraData::RegisterExtraData(NiFixedString& arName, const char* apName) {
	kRegistrationQueue.push_front({ arName, apName });
	return true;
}

void __fastcall NVSE::FormExtraData::Init(NVSEDataInterface* apNVSEData) {
    pfGet			= static_cast<decltype(pfGet)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataGet));
	pfAdd			= static_cast<decltype(pfAdd)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataAdd));
	pfRemoveByName	= static_cast<decltype(pfRemoveByName)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataRemoveByName));
	pfRemoveByPtr	= static_cast<decltype(pfRemoveByPtr)>(apNVSEData->GetFunc(NVSEDataInterface::kNVSEData_PluginFormExtraDataRemoveByPtr));

	for (auto& rItem : kRegistrationQueue) {
		rItem.first = rItem.second;
		_MESSAGE("Registering Form ExtraData \"%s\"", rItem.second);
	}
	kRegistrationQueue.clear();
}
