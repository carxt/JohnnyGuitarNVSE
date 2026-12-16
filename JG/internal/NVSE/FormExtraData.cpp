#include "FormExtraData.hpp"

#include <memory>
#include <forward_list>

#include <shared/Utils/DebugLog.hpp>

static std::unique_ptr<std::forward_list<std::pair<NiFixedString&, const char*>>> spRegistrationQueue = nullptr;

SPEC_NOINLINE bool __fastcall NVSE::FormExtraData::RegisterExtraData(NiFixedString& arName, const char* apName) {
	if (!spRegistrationQueue)
		spRegistrationQueue = std::make_unique<std::forward_list<std::pair<NiFixedString&, const char*>>>();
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
