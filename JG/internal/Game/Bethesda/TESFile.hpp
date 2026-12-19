#pragma once

#include "BSEnums.hpp"
#include "BSSimpleList.hpp"
#include "BSStringT.hpp"
#include "FormID_View.hpp"
#include "Gamebryo/NiTPointerMap.hpp"

#define TESFILE_NEW_TYPES 1

class TESObjectCELL;
class TESForm;
class BSFile;

struct FORM {
	FORM() { ZeroMemory(this, sizeof(FORM)); }

	uint32_t	uiRecordType;
	uint32_t	uiDataSize;
	Bitfield32	uiFormFlags;
	FormID		uiFormID;
	uint32_t	uiVersionControl;
	uint16_t	usFormVersion;
	uint16_t	usVCVersion;
};

struct FORM_GROUP {
	FORM		kGroupInfo;
	uint32_t	uiGroupOffset;
};

class TESFile {
public:
	struct FileHeader {
		FileHeader() : fVersion(1.34f), uiRecordCount(0), uiNextFormID(0x800) {}

		float		fVersion;
		uint32_t	uiRecordCount;
		FormID		uiNextFormID;
	};

	struct ALIGN4 _FileFlags {
		enum Flags : uint32_t{
			MASTER			= 1u << 0,
			ALTERED			= 1u << 1,
			CHECKED			= 1u << 2,
			ACTIVE			= 1u << 3,
			OPTIMIZED		= 1u << 4,
			TEMP_ID_OWNER	= 1u << 5,
			ENDIAN_SWAPPED	= 1u << 6,
			LOCALIZED		= 1u << 7,
			SMALL			= 1u << 8,
			OVERLAY 		= 1u << 9,
			MEDIUM			= 1u << 10,
		};

		bool bMaster		: 1;
		bool bAltered		: 1;
		bool bChecked		: 1;
		bool bActive		: 1;
		bool bOptimized		: 1;
		bool bTempIDOwner	: 1;
		bool bEndianSwapped : 1;
		bool bLocalized		: 1;
		bool bSmall			: 1;
		bool bOverlay		: 1;
		bool bMedium		: 1;
	};
	using FileFlags = _FileFlags::Flags;

	uint32_t							eLastError;
	TESFile*							pThreadSafeParent;
	NiTPointerMap<uint32_t, TESFile*>*	pThreadSafeFileMap;
	BSFile*								pLockedFile;
	BSFile*								pFile;
	struct TESBitArrayFile*				pFormUserDataBitArray;
	struct TESBitArrayFile*				pFormVersionBitArray;
	struct TESBitArrayFile*				pFormIDBitArray;
	char								cFilename[260];
	char								cPath[260];
	char*								pBuffer;
	uint32_t							uiBufferAllocSize;
	uint32_t							uiFirstCellOffset;
	uint32_t							uiCurrCellOffset;
	TESObjectCELL*						pCurrCell;
	uint32_t							uiCurrRefOffset;
	FORM								kCurrentForm;
	uint32_t							eCurrentChunkID;
	uint32_t							uiActualChunkSize;
	uint32_t							uiFileSize;
	uint32_t							uiFileOffset;
	uint32_t							uiFormOffset;
	uint32_t							uiChunkOffset;
	FORM								kSaveForm;
	uint32_t							uiSaveFormOffset;
	uint32_t							uiSaveChunkOffset;
	BSSimpleList<FORM_GROUP*>			kGroupList;
	bool								bHasGroups;
	bool								bMustEndianConvert;
	bool								bCloseFileOverride;
	WIN32_FIND_DATAA					kFileData;
	FileHeader							kHeader;
	Bitfield<_FileFlags>				uiFlags;
	BSSimpleList<const char*>			kListMasters;
	BSSimpleList<const ULARGE_INTEGER*>	kMastersData;
	uint32_t							uiMasterCount;
	TESFile**							ppMasters;
	_FILETIME							kDeletedFormTime;
	uint8_t								ucCompileIndex;
	union {
		uint16_t						usSmallCompileIndex;
		uint8_t							ucMediumCompileIndex;
	};
	BSString							strAuthor;
	BSString							strDescription;
	void*								pDecompressedFormBuffer;
	uint32_t							uiDecompressedFormBufferSize;
#ifdef GAME
	bool								bDLC;
#else
	TESFile*							pLocalFile;
	bool								bDLC;
	FormID*								pOwnedForms;
	uint32_t							uiOwnedFormCount;
#endif

	const char* GetName() const { return cFilename; }

	TESFile* GetThreadSafeFile();

	TESFile* GetThreadSafeParent() const;

	TESFile* GetIndexFile(uint32_t auiIndex) const;

	bool IsMaster() const;
	void SetMaster(bool abMaster);

#if TESFILE_NEW_TYPES
	bool IsSpecialFile() const;

	bool IsSmallFile() const;
	void SetSmallFile(bool abSmallFile);

	bool IsOverlay() const;
	void SetOverlay(bool abOverlay);

	bool IsMediumFile() const;
	void SetMediumFile(bool abMedium);
#endif

	uint8_t GetCompileIndex() const;
	void SetCompileIndex(uint8_t aucIndex);

	uint16_t GetSecondCompileIndex() const;
	void SetSecondCompileIndex(uint16_t ausIndex);

#ifdef TESFILE_NEW_TYPES
	uint16_t GetSmallCompileIndex() const;
	void SetSmallCompileIndex(uint16_t ausIndex);

	uint8_t GetMediumCompileIndex() const;
	void SetMediumCompileIndex(uint8_t aucIndex);
#endif

	bool OpenTES(uint32_t aeAccessMode, bool abLock);

	void AdjustFormIDFileIndex(FormID& arFormID) const;

#ifdef GAME
	static TESFile* GetFileForTempID(FormID auiFormID);
#endif

	bool GetEndian() const;

	bool GetChunkData(void* apData, uint32_t auiMaxSize);

	// GAME - 0x472840, 0x4727F0
	template<std::integral T>
	bool GetChunkData(T& arData) {
		bool bResult = GetChunkData(&arData, sizeof(T));
		if (GetEndian())
			arData = std::byteswap(arData);
		return bResult;
	}
};

ASSERT_SIZE(WIN32_FIND_DATA, 0x140);
#ifdef GAME
ASSERT_SIZE(TESFile, 0x42C);
#else
ASSERT_SIZE(TESFile, 0x438);
#endif

using ModInfo = TESFile;