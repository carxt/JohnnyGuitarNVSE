#include "JGKeywordsLoader.hpp"
#include "JG/Features/JGKeywords.hpp"
#include "JG/JGSharedArray.hpp"
#include "JG/ExtraData/JGKeywordsData.hpp"

#include "Bethesda/TESObjectREFR.hpp"

#include <Shared/SafeWrite/SafeWrite.hpp>
#include <Shared/BSMemory/BSAllocators.hpp>
#include <Shared/BSMemory/BSScrapContainers.hpp>
#include <Shared/Utils/DebugLog.hpp>

#include <ranges>
#include <algorithm>

#define USE_CCTYPE 0

namespace {

	template<auto emptyVal>
	struct HandlePtr {
		HANDLE hHandle = nullptr;

		HandlePtr(HANDLE ahHandle = emptyVal) : hHandle(ahHandle) {}
		~HandlePtr() { if (hHandle != emptyVal) { CloseHandle(hHandle); hHandle = emptyVal; } }

		operator bool() const { return hHandle != emptyVal; }
		operator HANDLE() const { return hHandle; }
	};

	struct MappedMemory {
		void* pMem = nullptr;

		MappedMemory(void* apMem = nullptr) : pMem(apMem) {};
		~MappedMemory() { if (pMem) { UnmapViewOfFile(pMem); pMem = nullptr; } }

		operator void* () { return pMem; }
	};

}

namespace JGKeywordsParser {

	STACK_FRAME_OPT_ENABLE

	struct _ParseMode {
		enum Mode : int32_t {
			NONE				= -1,

			KEYWORDS_PER_EDID	= 0,	// Name is EDID, value is a list of Keywords
			EDIDS_PER_KEYWORD	= 1,	// Name is Keyword, value is a list of EDIDs
			EDID_ARRAY			= 2,	// Section is Keyword, name is index, value is EDID
			KEYWORD_ARRAY		= 3,	// Section is EDID, name is index, value is Keyword

			COUNT,
		};
	};
	using ParseMode = _ParseMode::Mode;

	char*			pDataEnd = nullptr;

	namespace Utils {
		static bool __fastcall IsFileEnd(const char* apBuffer) {
			return apBuffer == pDataEnd;
		}

		static bool __fastcall IsDigit(char acChar) {
#if USE_CCTYPE
			return std::isdigit(static_cast<uint8_t>(acChar));
#else
			return acChar >= '0' && acChar <= '9';
#endif
		}

		static bool __fastcall IsLetter(char acChar) {
#if USE_CCTYPE
			return std::isalpha(static_cast<uint8_t>(acChar));
#else
			if (acChar >= 'a' && acChar <= 'z')
				return true;

			if (acChar >= 'A' && acChar <= 'Z')
				return true;

			return false;
#endif
		}

		static bool __fastcall IsAlphaNumeric(char acChar) {
#if USE_CCTYPE
			return std::isalnum(static_cast<uint8_t>(acChar));
#else
			if (IsDigit(acChar))
				return true;

			return IsLetter(acChar);
#endif
		}

		static bool __fastcall IsBlank(char acChar) {
#if USE_CCTYPE
			return std::isblank(static_cast<uint8_t>(acChar));
#else
			if (acChar == ' ')
				return true;

			return acChar == '\t';
#endif
		}

		static bool __fastcall IsNewLine(const char* apBuffer) {
			return apBuffer[0] == '\n' || apBuffer[0] == '\r';
		}

		static bool __fastcall IsComment(const char* apBuffer) {
			return apBuffer[0] == ';';
		}

		static char* __fastcall SkipBlanks(char* apBuffer) {
			while (Utils::IsBlank(apBuffer[0])) {
				++apBuffer;
			}
			return apBuffer;
		}

		static char* __fastcall SkipNonValues(char* apBuffer) {
			while (Utils::IsBlank(apBuffer[0]) || apBuffer[0] == '=') {
				++apBuffer;
			}
			return apBuffer;
		}

		static char* __fastcall GetString(char* apBuffer, char*& apString, bool abAllowSpaces = false) {
			apString = SkipNonValues(apBuffer);
			char* pValueEnd = nullptr;

			char* pIter = apString;
			while (pIter) {
				if (IsFileEnd(pIter)) {
					pValueEnd = pIter;
					break;
				}

				if (Utils::IsBlank(pIter[0])) {
					if (abAllowSpaces && IsAlphaNumeric(pIter[1])) {
						++pIter;
						continue;
					}
					pValueEnd = pIter;
					break;
				}

				if (pIter[0] == '=' || pIter[0] == ',' || Utils::IsComment(pIter) || Utils::IsNewLine(pIter)) {
					pValueEnd = pIter;
					break;
				}
				++pIter;
			}
			return pValueEnd;
		}
	}

	static SPEC_NOINLINE uint32_t __fastcall AddKeyword(TESForm* apForm, JGKeyword* apKeyword) {
		TESForm* pBaseForm = JGKeywords::GetBaseForm(apForm);
		return pBaseForm && JGKeywords::AddKeyword(pBaseForm, apKeyword);
	}

	static SPEC_NOINLINE uint32_t __fastcall AddKeyword(const char* apEDID, JGKeyword* apKeyword, TESForm* apForm = nullptr) {
		TESForm* pForm = apForm ? apForm : TESForm::GetFormByEditorID(apEDID);
		if (pForm) {
			if (pForm->GetFormType() == FORM_TYPE::BGSListForm) {
				uint32_t uiResult = 0;
				BGSListForm* pListForm = static_cast<BGSListForm*>(pForm);
				pListForm->kList.ForEach([&](BSSimpleList<TESForm*>* apItem) {
					if (apItem->GetItem())
						uiResult |= AddKeyword(apItem->GetItem(), apKeyword);
					return false;
				});
				return uiResult;
			}

			return AddKeyword(pForm, apKeyword);
		}
		else {
#ifdef EDITOR
			apKeyword->AddUnloadedForm(apEDID);
			return 1;
#else
			return 0;
#endif
		}
	}

	static SPEC_NOINLINE uint32_t __fastcall IterateValues(char* apStart, const char* apNewLine, bool abAllowSpaces, auto&& arFunc) {
		uint32_t uiLoadedKeywords = 0;
		char* pValue = nullptr;
		char* pIter = apStart;
		while (pIter < apNewLine) {
			char* pComma = Utils::GetString(pIter, pValue, abAllowSpaces);
			if (pComma > apNewLine) [[unlikely]]
				break;

			*pComma++ = 0;

			uiLoadedKeywords += arFunc(pValue);

			pIter = pComma;
		}
		return uiLoadedKeywords;
	}

	static SPEC_NOINLINE uint32_t __fastcall LoadKeywordsPerEDID(char* apIter, const char* apNewLine) {
		uint32_t uiLoadedKeywords = 0;
		char* pEDID = nullptr;
		char* pEDIDEnd = Utils::GetString(apIter, pEDID, true);
		*pEDIDEnd++ = 0;

		TESForm* pForm = TESForm::GetFormByEditorID(pEDID);
#ifdef GAME
		if (!pForm)
			return uiLoadedKeywords;
#endif
		uiLoadedKeywords += IterateValues(pEDIDEnd, apNewLine, false, [=](char* apKeywordName) -> uint32_t {
			JGKeyword* pKeyword = JGKeyword::GetOrCreate(apKeywordName);
			return AddKeyword(pEDID, pKeyword, pForm);
		});

		return uiLoadedKeywords;
	}

	static SPEC_NOINLINE uint32_t __fastcall LoadEDIDsPerKeyword(char* apIter, const char* apNewLine) {
		uint32_t uiLoadedKeywords = 0;
		char* pKeywordName = nullptr;
		char* pKeywordEnd = Utils::GetString(apIter, pKeywordName);
		*pKeywordEnd++ = 0;

		JGKeyword* pKeyword = JGKeyword::GetOrCreate(pKeywordName);

		uiLoadedKeywords += IterateValues(pKeywordEnd, apNewLine, false, [=](char* apEDID) -> uint32_t {
			return AddKeyword(apEDID, pKeyword);
		});
		return uiLoadedKeywords;
	}

	static SPEC_NOINLINE uint32_t __fastcall LoadEDID(char* apIter, JGKeyword* apKeyword) {
		uint32_t uiLoadedKeywords = 0;
		char* pEquals = strchr(apIter, '=');
		if (pEquals) [[likely]] {
			char* pEDID = nullptr;
			char* pValue = pEquals + 1;
			char* pEDIDEnd = Utils::GetString(pValue, pEDID, true);
			*pEDIDEnd = 0;
			uiLoadedKeywords += AddKeyword(pEDID, apKeyword);
		}
		return uiLoadedKeywords;
	}

	static SPEC_NOINLINE uint32_t __fastcall LoadKeyword(char* apIter, const char* apEDID, TESForm* apForm) {
		uint32_t uiLoadedKeywords = 0;
		char* pEquals = strchr(apIter, '=');
		if (pEquals) [[likely]] {
			char* pKeyword = nullptr;
			char* pValue = pEquals + 1;
			char* pKeywordEnd = Utils::GetString(pValue, pKeyword, true);
			*pKeywordEnd = 0;
			uiLoadedKeywords += AddKeyword(apEDID, JGKeyword::GetOrCreate(pKeyword), apForm);
		}
		return uiLoadedKeywords;
	}

	static SPEC_NOINLINE char* __fastcall SelectMode(char* apIter, ParseMode& arMode, JGKeyword*& apSectionKeyword, const char*& apSectionEDID) {
		arMode = ParseMode::NONE;
		apSectionKeyword = nullptr;
		apSectionEDID = nullptr;
		if (apIter[0] == '{') {
			char* pClosingBracket = strchr(apIter++, '}');
			if (pClosingBracket) [[likely]] {
				*pClosingBracket++ = 0;
				apSectionEDID = apIter;
				arMode = ParseMode::KEYWORD_ARRAY;
			}
			apIter = pClosingBracket;
		}
		else if (apIter[0] == '[') {
			if (apIter[2] == ']') [[unlikely]] {
				char cMode = apIter[1];
				if (cMode == '0') [[unlikely]] {
					arMode = ParseMode::KEYWORDS_PER_EDID;
				}
				else if (cMode == '1') [[likely]] {
					arMode = ParseMode::EDIDS_PER_KEYWORD;
				}
				apIter += 3;
			}
			else [[likely]] {
				char* pClosingBracket = strchr(apIter++, ']');
				if (pClosingBracket) [[likely]] {
					*pClosingBracket++ = 0;
					arMode = ParseMode::EDID_ARRAY;
					apSectionKeyword = JGKeyword::GetOrCreate(apIter);
				}
				apIter = pClosingBracket;
			}
		}
		return apIter;
	}

	static SPEC_NOINLINE uint32_t __fastcall ParseData(void* apData, uint32_t auiSize) {
		char* pIter = static_cast<char*>(apData);
		char* const pEnd = &pIter[auiSize];

		pDataEnd = pEnd;

		// BOM
		if (pIter[0] == 0xEFi8 && pIter[1] == 0xBBi8 && pIter[2] == 0xBFi8) [[unlikely]] {
			pIter += 3;
		}

		ParseMode iCurrentMode = ParseMode::NONE;
		JGKeyword* pCurrentSectionKeyword = nullptr;
		const char* pCurrentSectionEDID = nullptr;
		TESForm* pCurrentSectionForm = nullptr;
		uint32_t uiLoadedKeywords = 0;
		uint32_t uiLoadedForms = 0;
		while (pIter && pIter < pEnd) [[likely]] {
			if (pIter[0] == '[' || pIter[0] == '{') [[unlikely]] {
				pIter = SelectMode(pIter, iCurrentMode, pCurrentSectionKeyword, pCurrentSectionEDID);
				if (pCurrentSectionEDID)
					pCurrentSectionForm = TESForm::GetFormByEditorID(pCurrentSectionEDID);

				if (iCurrentMode == ParseMode::EDID_ARRAY)
					++uiLoadedKeywords;
				else if (iCurrentMode == ParseMode::KEYWORD_ARRAY) {
					++uiLoadedForms;
#ifdef GAME
					if (!pCurrentSectionForm) {
						iCurrentMode = ParseMode::NONE;
						--uiLoadedForms;
					}
#endif
				}
			}
			else if (Utils::IsNewLine(pIter) || Utils::IsBlank(pIter[0])) [[likely]] {
				++pIter;
			}
			else if (Utils::IsComment(pIter)) [[unlikely]] {
				pIter = strchr(pIter, '\n');
			}
			else if (iCurrentMode != ParseMode::NONE && Utils::IsAlphaNumeric(pIter[0])) [[likely]] {
				char* pNewLine = strchr(pIter, '\n');
				if (!pNewLine) [[unlikely]]
					pNewLine = pEnd;
				switch (iCurrentMode) {
					case ParseMode::KEYWORDS_PER_EDID: [[unlikely]]
						++uiLoadedForms;
						uiLoadedKeywords += LoadKeywordsPerEDID(pIter, pNewLine);
						break;
					case ParseMode::EDIDS_PER_KEYWORD: [[unlikely]]
						++uiLoadedKeywords;
						uiLoadedForms += LoadEDIDsPerKeyword(pIter, pNewLine);
						break;
					case ParseMode::EDID_ARRAY: [[likely]]
						uiLoadedForms += LoadEDID(pIter, pCurrentSectionKeyword);
						break;
					case ParseMode::KEYWORD_ARRAY: [[likely]]
						uiLoadedKeywords += LoadKeyword(pIter, pCurrentSectionEDID, pCurrentSectionForm);
						break;
					default:
						std::unreachable();
				}
				pIter = pNewLine;
			}
			else {
				++pIter;
			}
		}
		return uiLoadedForms;
	}

	static SPEC_NOINLINE uint32_t __fastcall ParseFile(HANDLE ahFile) {
		LARGE_INTEGER llSize;
		if (!GetFileSizeEx(ahFile, &llSize)) [[unlikely]]
			return 0;

		// If you make empty INIs, reconsider things in life
		if (llSize.LowPart < 4) [[unlikely]]
			return 0;

		// If you make such big INIs, especially reconsider things in life, like wtf
		if (llSize.QuadPart > B_MiB(1)) [[unlikely]]
			return 0;

		const uint32_t uiMappedSize = llSize.LowPart;
		HandlePtr<nullptr> hMapping = CreateFileMappingA(ahFile, nullptr, PAGE_WRITECOPY, 0, uiMappedSize, nullptr);
		assert(hMapping);
		if (!hMapping) [[unlikely]]
			return 0;

		MappedMemory pMemory = MapViewOfFile(hMapping, FILE_MAP_COPY, 0, 0, uiMappedSize);
		assert(pMemory);
		if (!pMemory) [[unlikely]]
			return 0;

		return ParseData(pMemory.pMem, uiMappedSize);
	}

	static uint32_t __fastcall ParseFile(const char* apPath) {
		HandlePtr<INVALID_HANDLE_VALUE> hFile = CreateFileA(apPath, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
		if (!hFile) [[unlikely]]
			return 0;

		//_MESSAGE("Parsing \"%s\"", apPath);

		return ParseFile(hFile);
	}

	STACK_FRAME_OPT_RESET

}

namespace JGKeywordsLoader {

	static HANDLE hKeywordsFileThread = nullptr;

	constexpr const char cKeywordsPath[] = "Data\\KEYWORDS\\";
	constexpr uint32_t uiKeywordsPathLength = sizeof(cKeywordsPath);

	STACK_FRAME_OPT_ENABLE

	static SPEC_NOINLINE uint32_t RemoveUnusedKeywords() {
		BSScrap::vector<JGKeyword*> kToRemove;
		uint32_t uiRemoved = std::erase_if(JGKeyword::kAllKeywords, [&](const JGKeyword* apKeyword) {
			if (apKeyword->spForms == nullptr || apKeyword->spForms->IsEmpty()) {
				kToRemove.push_back(const_cast<JGKeyword*>(apKeyword));
				return true;
			}
			return false;
		});
		for (JGKeyword* pKeyword : kToRemove) {
			delete pKeyword;
		}
		return uiRemoved;
	}

	static SPEC_NOINLINE uint32_t MergeKeywordArrays() {
		uint32_t uiMergedCount = 0;
		std::ranges::for_each(JGKeyword::kAllKeywords, [&](const JGKeyword* apKeyword) {
			if (!apKeyword->spForms)
				return;

			if (apKeyword->spForms->GetCount() <= 1)
				return;

			apKeyword->spForms->ForEach<true>([&](const TESForm* apForm) -> bool {
				NiPointer spData = JGKeywordsData::Get(apForm);
				apKeyword->spForms->ForEach<true>([&](const TESForm* apOtherForm) -> bool {
					if (apForm == apOtherForm) [[unlikely]]
						return true;

					NiPointer spOtherData = JGKeywordsData::Get(apOtherForm);
					if (spData == spOtherData) [[unlikely]]
						return true;

					if (spData->GetKeywords() == spOtherData->GetKeywords()) [[unlikely]]
						return false;

					NiPointer spArray = spData->GetKeywords();
					NiPointer spOtherArray = spOtherData->GetKeywords();
					if (spArray->IsEqual(spOtherArray)) {
						const bool bA = spArray->IsShared();
						const bool bB = spOtherArray->IsShared();

						if (!(bA && bB)) {
							if (!bB) {
								spArray->MakeShared();
								spOtherData->spKeywords.Swap(spArray);
							}
							else if (!bA) {
								spOtherArray->MakeShared();
								spData->spKeywords.Swap(spOtherArray);
							}
							++uiMergedCount;
							return true;
						}
					}
					return false;
				});
				return false;
			});
		});
		return uiMergedCount;
	}

	static SPEC_NOINLINE uint32_t MergeKeywordData() {
		uint32_t uiMergedCount = 0;
		std::ranges::for_each(JGKeyword::kAllKeywords, [&](const JGKeyword* apKeyword) {
			if (!apKeyword->spForms)
				return;

			if (apKeyword->spForms->GetCount() <= 1)
				return;

			apKeyword->spForms->ForEach<true>([&](const TESForm* apForm) -> bool {
				NiPointer spData = JGKeywordsData::Get(apForm);
				apKeyword->spForms->ForEach<true>([&](const TESForm* apOtherForm) -> bool {
					if (apForm == apOtherForm) [[unlikely]]
						return true;

					NiPointer spOtherData = JGKeywordsData::Get(apOtherForm);
					if (spData == spOtherData) [[unlikely]]
						return true;

					if (spData->GetKeywords() == spOtherData->GetKeywords()) [[unlikely]] {
						const bool bA = spData->IsShared();
						const bool bB = spOtherData->IsShared();

						if (!(bA && bB)) {
							if (!bB) {
								TESForm* pOtherForm = const_cast<TESForm*>(apOtherForm);
								if (JGKeywordsData::Remove(pOtherForm, spOtherData))
									std::ignore = JGKeywordsData::Add(pOtherForm, spData);
							}
							else if (!bA) {
								TESForm* pForm = const_cast<TESForm*>(apForm);
								if (JGKeywordsData::Remove(pForm, spData)) {
									std::ignore = JGKeywordsData::Add(pForm, spOtherData);
									spData.Swap(spOtherData);
								}
							}
							++uiMergedCount;
						}
					}
					return false;
				});
				return false;
			});
		});
		return uiMergedCount;
	}

	static SPEC_NOINLINE void PostParse() {
		uint32_t uiRemovedKeywords = 0;
		uint32_t uiMergedArrays = 0;
		uint32_t uiMergedKeywordData = 0;
#ifdef GAME
		uiRemovedKeywords = RemoveUnusedKeywords();
#endif

		uiMergedArrays = MergeKeywordArrays();

		if (uiMergedArrays)
			uiMergedKeywordData = MergeKeywordData();
		_MESSAGE("Removed %i keywords", uiRemovedKeywords);
		_MESSAGE("Merged %i arrays", uiMergedArrays);
		_MESSAGE("Merged %i extra data", uiMergedKeywordData);
	}

	static void ListForms() {
		_MESSAGE("\nJGKeyword - %i", JGKeyword::kAllKeywords.size());
		uint32_t i = 0;
		for (const JGKeyword* pKeyword : JGKeyword::kAllKeywords) {
			_MESSAGE("	%i) 0x%08X | %i | \"%s\"", i++, pKeyword, pKeyword->GetFormCount(), pKeyword->GetString());
			uint32_t j = 0;
			if (pKeyword->spForms) {
				pKeyword->spForms->ForEach([&](const TESForm* apForm) {
					_MESSAGE("		%i) %08X (\"%s\")", j++, apForm->GetFormID(), apForm->GetFormEditorID());
					return false;
				});
			}
#ifdef EDITOR
			if (pKeyword->spUnloadedForms) {
				pKeyword->spUnloadedForms->ForEach([&](const NiFixedString& arEDID) {
					_MESSAGE("		%i) %08X (\"%s\")", j++, 0, arEDID.c_str());
					return false;
				});
			}
#endif
		}
	}

	static void ParseKeywordFiles() {
		uint32_t uiEntriesLoaded = 0;
		uint32_t uiFiles = 0;
		{
			HANDLE hFind;
			WIN32_FIND_DATA kFindData;

			char cSearchPath[MAX_PATH];
			strcpy_s(cSearchPath, cKeywordsPath);
			strcat_s(cSearchPath, "*.ini");

			char cINIPath[MAX_PATH];
			strcpy_s(cINIPath, cKeywordsPath);
			char* pINIPathEnd = &cINIPath[uiKeywordsPathLength - 1];
			const uint32_t uiINIPathBuffer = sizeof(cINIPath) - uiKeywordsPathLength;

			hFind = FindFirstFileExA(cSearchPath, FindExInfoBasic, &kFindData, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
			if (hFind != INVALID_HANDLE_VALUE) {
				do {
					if (!(kFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && kFindData.nFileSizeLow) {
						strcat_s(pINIPathEnd, uiINIPathBuffer, kFindData.cFileName);
#ifdef EDITOR
						JGKeyword::strActiveFile = kFindData.cFileName;
#endif
						uiEntriesLoaded += JGKeywordsParser::ParseFile(cINIPath);
#ifdef EDITOR
						JGKeyword::strActiveFile = nullptr;
#endif
						++uiFiles;
						*pINIPathEnd = '\0';
					}
				} while (FindNextFileA(hFind, &kFindData) != 0);
				FindClose(hFind);
			}
		}
		_MESSAGE("Loaded %i entries from %i files", uiEntriesLoaded, uiFiles);

		PostParse();
	}

	STACK_FRAME_OPT_RESET

	static DWORD WINAPI KeywordFileThreadProc(LPVOID lpParam) {
#ifdef GAME
		ParseKeywordFiles();
#else
		JGKeyword::strDefaultActiveFile = "*ACTIVE_FILE*";
		JGKeyword::strActiveFile = JGKeyword::strDefaultActiveFile;
		ParseKeywordFiles();
		TESFile* pActiveFile = *reinterpret_cast<TESFile**>(0xECF5B8);
		if (pActiveFile) {
			char cINIFileName[MAX_PATH];
			our_snprintf(cINIFileName, sizeof(cINIFileName), "%s.ini", pActiveFile->GetName());
			JGKeyword::strActiveFile = cINIFileName;
		}
		else {
			JGKeyword::strActiveFile = JGKeyword::strDefaultActiveFile;
		}
#endif

#if 0
		ListForms();
#endif
		return 0;
	}

	static void LoadKeywordFilesThreaded() {
		hKeywordsFileThread = CreateThread(nullptr, B_KiB(8), KeywordFileThreadProc, nullptr, CREATE_SUSPENDED, nullptr);
		if (hKeywordsFileThread) {
			SetThreadDescription(hKeywordsFileThread, L"[JG] Keywords Loading Thread");
			ResumeThread(hKeywordsFileThread);
		}
	}

	static void WaitForKeywordsFileThread() {
		if (hKeywordsFileThread) {
			WaitForSingleObject(hKeywordsFileThread, INFINITE);
			CloseHandle(hKeywordsFileThread);
			hKeywordsFileThread = nullptr;
		}
	}

	static HookUtils::CallDetour kLoadKeywordsDetour;
	static HookUtils::CallDetour kWaitForKeywordsDetour;
#ifdef GAME
	static void LoadKeywords() {
		LoadKeywordFilesThreaded();
		CdeclCall(kLoadKeywordsDetour);
	}

	static void __fastcall WaitForKeywords(void* apThis) {
		WaitForKeywordsFileThread();
		ThisCall(kWaitForKeywordsDetour, apThis);
	}
#else
	static void __fastcall LoadKeywords(void* apThis) {
		ThisCall(kLoadKeywordsDetour, apThis);
		LoadKeywordFilesThreaded();
	}

	static void WaitForKeywords() {
		CdeclCall(kWaitForKeywordsDetour);
		WaitForKeywordsFileThread();
	}
#endif

	void InitHooks() {
#ifdef GAME
		kLoadKeywordsDetour.ReplaceCall(0x86D2A9, LoadKeywords);
		kWaitForKeywordsDetour.ReplaceCall(0x86D40E, WaitForKeywords);
#else
		kLoadKeywordsDetour.ReplaceCall(0x4450B2, LoadKeywords);
		kWaitForKeywordsDetour.ReplaceCall(0x4451A7, WaitForKeywords);
#endif
	}

}
