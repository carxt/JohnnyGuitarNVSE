#include "JohnnySerialization.hpp"
#include "Features/ExtraMiscStats.hpp"
#include "Features/LandRemapping.hpp"
#include "Features/LeveledReferences.hpp"

#include "Shared/Utils/DebugLog.hpp"

namespace JohnnySerialization {

	bool (*_WriteRecord)(uint32_t type, uint32_t version, const void* buffer, uint32_t length);
	bool (*_WriteRecordData)(const void* buffer, uint32_t length);
	bool (*_GetNextRecordInfo)(uint32_t* type, uint32_t* version, uint32_t* length);
	uint32_t(*_ReadRecordData)(void* buffer, uint32_t length);
	bool (*_ResolveFormID)(uint32_t refID, uint32_t* outRefID);
	bool (*_OpenRecord)(uint32_t type, uint32_t version);

#define SERIALIZATION_VERSION 1

	enum RecordIDs {
		kRecordID_MiscStats			= 'JGMS',
		kRecordID_LandRemap			= 'JGLR',
		kRecordID_BaseFormChange	= 'JGBC',
	};

	static void __cdecl SaveGameCallback(void*) {
		if (ExtraMiscStats::HasDataToSave()) {
			_OpenRecord(kRecordID_MiscStats, SERIALIZATION_VERSION);
			ExtraMiscStats::SerializeData(_WriteRecordData);
		}
		if (LandRemapping::HasDataToSave()) {
			_OpenRecord(kRecordID_LandRemap, SERIALIZATION_VERSION);
			LandRemapping::SerializeData(_WriteRecordData);
		}
		if (LeveledReferences::HasDataToSave()) {
			_OpenRecord(kRecordID_BaseFormChange, SERIALIZATION_VERSION);
			LeveledReferences::SerializeData(_WriteRecordData);
		}
	}

	static void __cdecl PreLoadGameCallback(void*) {
		uint32_t uiType, uiVersion, uiLength;
		while (_GetNextRecordInfo(&uiType, &uiVersion, &uiLength)) {
			if (uiVersion > SERIALIZATION_VERSION) {
				_MESSAGE("NVSE cosave was made with a newer JohnnyGuitar! %04X has version %i Skipping", uiType, uiVersion);
				continue;
			}

			switch (uiType) {
				case kRecordID_BaseFormChange: 
				{
					LeveledReferences::DeserializeData(_ReadRecordData);
					break;
				}
				default:
					break;
			}
		}
	}

	static void __cdecl LoadGameCallback(void*) {
		uint32_t uiType, uiVersion, uiLength;
		while (_GetNextRecordInfo(&uiType, &uiVersion, &uiLength)) {
			if (uiVersion > SERIALIZATION_VERSION) {
				_MESSAGE("NVSE cosave was made with a newer JohnnyGuitar! %04X has version %i Skipping", uiType, uiVersion);
				continue;
			}

			switch (uiType) {
				case kRecordID_MiscStats: 
				{
					ExtraMiscStats::DeserializeData(_ReadRecordData);
					break;
				}
				case kRecordID_LandRemap: 
				{
					LandRemapping::DeserializeData(_ReadRecordData);
					break;
				}
				default:
					break;
			}
		}
	}

	void Init(const NVSEInterface* apNVSE) {
		uint32_t uiHandle = apNVSE->GetPluginHandle();
		NVSESerializationInterface* pSerialization = static_cast<NVSESerializationInterface*>(apNVSE->QueryInterface(kInterface_Serialization));
		_WriteRecord = pSerialization->WriteRecord;
		_WriteRecordData = pSerialization->WriteRecordData;
		_GetNextRecordInfo = pSerialization->GetNextRecordInfo;
		_ReadRecordData = pSerialization->ReadRecordData;
		_ResolveFormID = pSerialization->ResolveRefID;
		_OpenRecord = pSerialization->OpenRecord;
		pSerialization->SetPreLoadCallback(uiHandle, PreLoadGameCallback);
		pSerialization->SetLoadCallback(uiHandle, LoadGameCallback);
		pSerialization->SetSaveCallback(uiHandle, SaveGameCallback);
	}

}