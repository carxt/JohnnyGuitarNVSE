#include "JohnnySerialization.hpp"
#include "Features/ExtraMiscStats.hpp"
#include "Features/LandRemapping.hpp"
#include "Features/LeveledReferences.hpp"

#include "Shared/Utils/DebugLog.hpp"

namespace JohnnySerialization {

	bool		(__cdecl* _WriteRecord)(uint32_t type, uint32_t version, const void* buffer, uint32_t length);
	bool		(__cdecl* _WriteRecordData)(const void* buffer, uint32_t length);
	bool		(__cdecl* _GetNextRecordInfo)(uint32_t* type, uint32_t* version, uint32_t* length);
	uint32_t	(__cdecl* _ReadRecordData)(void* buffer, uint32_t length);
	bool		(__cdecl* _ResolveFormID)(uint32_t refID, uint32_t* outRefID);
	bool		(__cdecl* _OpenRecord)(uint32_t type, uint32_t version);

	void		(__cdecl* _WriteRecord8)(uint8_t inData);
	void		(__cdecl* _WriteRecord16)(uint16_t inData);
	void		(__cdecl* _WriteRecord32)(uint32_t inData);
	void		(__cdecl* _WriteRecord64)(const void* inData);

	uint8_t		(__cdecl* _ReadRecord8)();
	uint16_t	(__cdecl* _ReadRecord16)();
	uint32_t	(__cdecl* _ReadRecord32)();
	void		(__cdecl* _ReadRecord64)(void* outData);

	const TESFile*							(__cdecl *_ResolveMod)(uint32_t index, NVSESerializationInterface::ModListType modType);
	NVSESerializationInterface::ModListType	(__cdecl *_GetModType)(const TESFile* mod);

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
		_WriteRecord8 = pSerialization->WriteRecord8;
		_WriteRecord16 = pSerialization->WriteRecord16;
		_WriteRecord32 = pSerialization->WriteRecord32;
		_WriteRecord64 = pSerialization->WriteRecord64;
		_ReadRecord8 = pSerialization->ReadRecord8;
		_ReadRecord16 = pSerialization->ReadRecord16;
		_ReadRecord32 = pSerialization->ReadRecord32;
		_ReadRecord64 = pSerialization->ReadRecord64;
		_ResolveMod = pSerialization->ResolveMod;
		_GetModType = pSerialization->GetModType;

		pSerialization->SetPreLoadCallback(uiHandle, PreLoadGameCallback);
		pSerialization->SetLoadCallback(uiHandle, LoadGameCallback);
		pSerialization->SetSaveCallback(uiHandle, SaveGameCallback);
	}

}