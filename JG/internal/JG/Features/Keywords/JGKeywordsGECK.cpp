#include "JGKeywordsEngine.hpp"
#include "JG/Features/JGKeywords.hpp"
#include "JG/JohnnyExtraData.hpp"
#include "JGKeywordForm.hpp"
#include "Resources/JGKeywordGUI.h"

#include <CommandOpcodes.h>

#include "Bethesda/BSSimpleList.hpp"
#include "Bethesda/FormComponentCollection.hpp"
#include "Bethesda/TESDataHandler.hpp"
#include "Bethesda/TESForm.hpp"
#include "Obsidian/TESRecipeComponent.hpp"
#include "Bethesda/DialogExtraParam.hpp"
#include "Bethesda/DialogExtraPopupMenu.hpp"
#include "Bethesda/TESComboBox.hpp"
#include "Bethesda/TESDialog.hpp"
#include "Bethesda/TESTextBox.hpp"

#include <commctrl.h>
#include <windowsx.h>
#pragma comment(lib, "comctl32.lib")

#include <ranges>
#include <algorithm>

#include <Shared/SafeWrite/SafeWrite.hpp>
#include <Shared/Utils/DebugLog.hpp>
#include <Shared/BSMemory/BSScrapContainers.hpp>

extern HMODULE hSelfInstance;

namespace JGKeywordsWriter {

	struct FileData {
		HANDLE			hFile = INVALID_HANDLE_VALUE;
		TESFile*		pFile = nullptr;
		NiFixedString	strFileName;
		NiFixedString	strININame;
	};

	static bool WriteToFile(const FileData& arFile, const char* apText, ...) {
		DWORD dwWritten = 0;
		va_list args;
		va_start(args, apText);
		if (args) {
			BSScrap::buffer<char> kBuffer(4096);
			int32_t iSize = our_vsnprintf(kBuffer.data(), 4096, apText, args);
			va_end(args);
			return WriteFile(arFile.hFile, kBuffer.data(), iSize, &dwWritten, nullptr);
		}
		else {
			return WriteFile(arFile.hFile, apText, strlen(apText), &dwWritten, nullptr);
		}
	}

	static void WriteINISection(const FileData& arFile, char acBracket, const char* apText) {
		char cEnd = acBracket == '[' ? ']' : '}';
		WriteToFile(arFile, "%c%s%c\r\n", acBracket, apText, cEnd);
	}

	static uint32_t WriteINIElement(const FileData& arFile, uint32_t auiIndex, const char* apText) {
		WriteToFile(arFile, "%i=%s\r\n", auiIndex++, apText);
		return auiIndex;
	}

	static void __fastcall WriteKeywordSection(const FileData& arFile, const JGKeyword* apKeyword) {
		const JGKeywordForm* pKeywordForm = apKeyword->GetKeywordForm();
		const char* pKeywordName = pKeywordForm ? pKeywordForm->GetFullName() : apKeyword->GetString();
		uint32_t i = 0;
		bool bHeaderWritten = false;
		if (apKeyword->spForms) {
			apKeyword->spForms->ForEach([&](const TESForm* apForm) {
				if (!bHeaderWritten) {
					bHeaderWritten = true;
					WriteINISection(arFile, '[', pKeywordName);
				}
				i = WriteINIElement(arFile, i, apForm->GetFormEditorID());
				return false;
			});
		}

		if (apKeyword->spUnloadedForms) {
			apKeyword->spUnloadedForms->ForEach([&](const NiFixedString& arEDID) {
				if (!bHeaderWritten) {
					bHeaderWritten = true;
					WriteINISection(arFile, '[', pKeywordName);
				}
				i = WriteINIElement(arFile, i, arEDID);
				return false;
			});
		}

		if (bHeaderWritten)
			WriteToFile(arFile, "\r\n");
	}

	static void __fastcall WriteFormSection(const FileData& arFile, const TESForm* apForm, JGKeywordsData* apData) {
		if (apData) {
			uint32_t i = 0;
			bool bHeaderWritten = false;
			const char* pEDID = apForm->GetFormEditorID();

			apData->spKeywords->ForEach([&](const JGKeyword* apKeyword) {
				const JGKeywordForm* pKeywordForm = apKeyword->GetKeywordForm();
				if (pKeywordForm && pKeywordForm->GetFile(-1) == arFile.pFile)
					return false;

				NiFixedString& rName = const_cast<JGKeyword*>(apKeyword)->kFormToFileMap.at(apForm);
				if (rName == JGKeyword::strActiveFile)
					rName = arFile.strININame;
				else if (rName != arFile.strININame && rName != arFile.strFileName)
					return false;

				if (!bHeaderWritten) {
					bHeaderWritten = true;
					WriteINISection(arFile, '{', pEDID);
				}

				NiFixedString strKeywordName = pKeywordForm ? pKeywordForm->GetFullName() : apKeyword->GetString();
				i = WriteINIElement(arFile, i, strKeywordName);
				return false;
			});
			if (bHeaderWritten)
				WriteToFile(arFile, "\r\n");
		}
	}

	static void __fastcall SaveFile(TESFile* apFile) {
		const char* pFileName = apFile->GetName();
		if (!pFileName || !pFileName[0])
			return;

		char cINIFileName[MAX_PATH];
		our_snprintf(cINIFileName, sizeof(cINIFileName), "%s.ini", pFileName);

		char cPath[MAX_PATH];
		our_snprintf(cPath, sizeof(cPath), "Data\\KEYWORDS\\%s", cINIFileName);

		HANDLE hFile = CreateFile(cPath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
		if (hFile == INVALID_HANDLE_VALUE)
			return;

		FileData kFileData(hFile, apFile, pFileName, cINIFileName);

		BSScrap::flat_set<const TESForm*> kFormsToSave;
		for (const JGKeyword* pKeyword : JGKeyword::kAllKeywords) {
			if (pKeyword->GetKeywordForm() && pKeyword->GetKeywordForm()->GetFile(-1) == apFile) {
				if (!pKeyword->GetKeywordForm()->GetDeleted())
					WriteKeywordSection(kFileData, pKeyword);
			}
			else if (!pKeyword->kFormToFileMap.empty()){
				for (auto it : pKeyword->kFormToFileMap) {
					const NiFixedString& rName = it.second;
					if (rName == kFileData.strININame || rName == kFileData.strFileName || rName == JGKeyword::strActiveFile) {
						kFormsToSave.insert(it.first);
					}
				}
			}
		}

		for (const TESForm* pForm : kFormsToSave) {
			NiPointer spData = JGKeywordsData::Get(pForm);
			if (spData)
				WriteFormSection(kFileData, pForm, spData);
		}

		CloseHandle(hFile);

		JGKeyword::strActiveFile = kFileData.strININame;
	}

	HookUtils::CallDetour kSaveFileDetour;
	struct Hooks {
		bool CreateTES(uint32_t auiOpenMode) {
			SaveFile(reinterpret_cast<TESFile*>(this));
			return ThisCall<bool>(kSaveFileDetour, this, auiOpenMode);
		}
	};

	static void InitHooks() {
		kSaveFileDetour.ReplaceCall(0x4D9A29, &Hooks::CreateTES);
	}

}

namespace JGKeywordsEngine {

	static constexpr AddressPtr<HINSTANCE, 0xECFB34> hMainInstance;
	static constexpr AddressPtr<HWND, 0xECFB38>		 hMainWindow;
	static constexpr uint32_t POPUP_NAD = 3119; // New/Add/Delete

	namespace FormPickerWindow {
		static FORM_TYPE eFormFilter = FORM_TYPE::NONE;
		static void* pSelectedObject = nullptr;

		static constexpr uint32_t eFormFilterKeyword = UINT32_MAX;
		static constexpr uint32_t eFormFilterKeywordForm = UINT32_MAX - 1;

		static INT_PTR CALLBACK FormPickerCallback(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
			SetWindowLongA(hwnd, 0, 0);
			switch (msg) {
				case WM_DESTROY:
					{
						SetFocus(nullptr);
						SetWindowLongA(hwnd, GWL_USERDATA, 0);
					}
					return 0;
				case WM_INITDIALOG:
					{
						HWND hFormTypeCombo = GetDlgItem(hwnd, JG_KWFP_FORM_TYPE);
						HWND hFormListCombo = GetDlgItem(hwnd, JG_KWFP_FORM_LIST);
						if (lParam >= eFormFilterKeywordForm) {
							TESComboBox::AddItem(hFormTypeCombo, "Keywords", nullptr);
							ComboBox_Enable(hFormTypeCombo, false);

							eFormFilter = static_cast<FORM_TYPE>(lParam);

							SRWSharedLock kLock(JGKeyword::kAllKWLock);
							if (lParam == eFormFilterKeywordForm) {
								for (const JGKeyword* pEntry : JGKeyword::kAllKeywords) {
									JGKeywordForm* pKWForm = pEntry->GetKeywordForm();
									if (pKWForm)
										TESComboBox::AddItem(hFormListCombo, pKWForm->GetFullName(), pKWForm);
								}
							}
							else {
								for (const JGKeyword* pEntry : JGKeyword::kAllKeywords) {
									TESComboBox::AddItem(hFormListCombo, pEntry->GetName(), const_cast<JGKeyword*>(pEntry));
								}
							}
						}
						else {
							ComboBox_Enable(hFormTypeCombo, true);
							TESComboBox::GatherFormTypes(hFormTypeCombo, false);
							if (lParam != FORM_TYPE::NONE)
								eFormFilter = static_cast<FORM_TYPE>(lParam);

							if (eFormFilter > FORM_TYPE::COUNT)
								eFormFilter = FORM_TYPE::NONE;

							if (eFormFilter != FORM_TYPE::NONE) {
								TESComboBox::SetSelectedItemByData(hFormTypeCombo, eFormFilter);
								TESComboBox::GatherForms(hFormListCombo, eFormFilter, true, false, nullptr, nullptr);
							}

							if (lParam != 0)
								ComboBox_Enable(hFormTypeCombo, false);
						}
						TESComboBox::SetSelectedItemByData(hFormListCombo, pSelectedObject);
						ShowWindow(hwnd, SW_SHOW);
					}
					return 0;
				case WM_COMMAND:
					if (LOWORD(wParam) == JG_KWFP_FORM_TYPE) {
						if (HIWORD(wParam) == CBN_SELCHANGE) {
							HWND hFormListCombo = GetDlgItem(hwnd, JG_KWFP_FORM_LIST);
							eFormFilter = TESComboBox::GetSelectedItemData<FORM_TYPE>(reinterpret_cast<HWND>(lParam));
							TESComboBox::GatherForms(hFormListCombo, eFormFilter, true, false, nullptr, nullptr);
						}
					}
					else if (wParam == IDCANCEL && HIWORD(wParam) == BN_CLICKED) {
						EndDialog(hwnd, 0);
					}
					else if (wParam == IDOK && HIWORD(wParam) == BN_CLICKED) {
						HWND hFormListCombo = GetDlgItem(hwnd, JG_KWFP_FORM_LIST);
						void* pSelectedItem = TESComboBox::GetSelectedItemData<void*>(hFormListCombo);
						if (pSelectedItem)
							pSelectedObject = pSelectedItem;
						EndDialog(hwnd, 1);
					}
					return 0;
				default:
					return 0;
			}
		}

		static SPEC_NOINLINE void* __fastcall Open(HWND ahParent, uint32_t auiFormFilter) {
			if (auiFormFilter != eFormFilter)
				pSelectedObject = nullptr;
			uint32_t uiResult = DialogBoxParam(hSelfInstance, MAKEINTRESOURCE(JG_KEYWORD_FORM_PICKER), ahParent, FormPickerCallback, static_cast<LPARAM>(auiFormFilter));
			if (uiResult == 1)
				return pSelectedObject;
			return nullptr;
		}

	}

	namespace ItemListWindow {
#define IDC_LISTVIEW 1001

		static const char cItemListClassName[] = "ListViewTableWindowClass";
		static bool bClassRegistered = false;
		static std::unordered_map<HWND, HWND> kWindowMap;

		class TableExtraParam : public DialogExtraParam {
		public:
			inline void		SetListView(HWND ahListView) { uData[0].p = ahListView; }
			inline HWND		GetListView() const { return static_cast<HWND>(uData[0].p); }

			inline void		SetOwnerFormID(FormID auiFormID) { uData[1].ui = auiFormID; }
			inline FormID	GetOwnerFormID() const { return uData[1].ui; }

			inline void		SetIsKeyword(bool abVal) { uData[2].b = abVal; }
			inline bool		GetIsKeyword() const { return uData[2].b; }

			inline TESForm* GetOwnerForm() const { return TESForm::GetFormByNumericID(GetOwnerFormID()); }
		};

		namespace {

			struct _Columns {
				enum Columns {
					NAME		= 0,
					FORMID		= 1,
					SOURCE_FILE	= 2,
					FORM_TYPE	= 2,
					COUNT
				};
			};
			using Columns = _Columns::Columns;

			static void __fastcall InitListViewColumns(TableExtraParam* apState) {
				TESForm* pForm = TESForm::GetFormByNumericID(apState->GetOwnerFormID());
				JGKeywordForm* pKeywordForm = JGKeywordForm::GetAsKeyword(pForm);
				HWND hListView = apState->GetListView();
				for (uint32_t i = 0; i < Columns::COUNT; ++i) {
					ListView_DeleteColumn(hListView, i);
				}

				LVCOLUMN lvc = {};
				lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

				lvc.pszText = const_cast<LPSTR>(pKeywordForm ? "Editor ID" : "Keyword");
				lvc.cx = 120;
				lvc.iSubItem = Columns::NAME;
				ListView_InsertColumn(hListView, 0, &lvc);

				lvc.pszText = const_cast<LPSTR>("Form ID");
				lvc.cx = 80;
				lvc.iSubItem = Columns::FORMID;
				ListView_InsertColumn(hListView, 1, &lvc);

				if (!pKeywordForm) {
					lvc.pszText = const_cast<LPSTR>("Source File");
					lvc.cx = 160;
					lvc.iSubItem = Columns::SOURCE_FILE;
					ListView_InsertColumn(hListView, 2, &lvc);
				}
				else {
					lvc.pszText = const_cast<LPSTR>("Form Type");
					lvc.cx = 120;
					lvc.iSubItem = Columns::FORM_TYPE;
					ListView_InsertColumn(hListView, 2, &lvc);
				}
			}

			static void __fastcall AddFormID(HWND ahListView, FormID auiFormID, int32_t aiIndex) {
				char cTextBuffer[16];
				our_snprintf(cTextBuffer, sizeof(cTextBuffer), "%08X", auiFormID);

				ListView_SetItemText(ahListView, aiIndex, Columns::FORMID, cTextBuffer);
			}

			static void __fastcall AddFormType(HWND ahListView, FORM_TYPE aeType, int32_t aiIndex) {
				ListView_SetItemText(ahListView, aiIndex, Columns::FORM_TYPE, const_cast<char*>(TESForm::GetFormTypeName(aeType)));
			}
		
		}

		namespace KeywordWindow {
			static void __fastcall AddItem(HWND ahListView, const JGKeyword* apKeyword, const NiFixedString& arFileName, int32_t aiIndex) {
				JGKeywordForm* pKeywordForm = apKeyword->GetKeywordForm();

				LVITEM kLVItem = {};
				kLVItem.mask = LVIF_TEXT | LVIF_PARAM;
				kLVItem.iItem = aiIndex;
				kLVItem.iSubItem = 0;
				kLVItem.pszText = const_cast<LPSTR>(pKeywordForm ? pKeywordForm->GetFullName() : apKeyword->GetString());
				kLVItem.lParam = reinterpret_cast<LPARAM>(const_cast<JGKeyword*>(apKeyword));
				const int32_t iIndex = ListView_InsertItem(ahListView, &kLVItem);

				AddFormID(ahListView, pKeywordForm ? pKeywordForm->GetFormID() : 0, iIndex);

				char cTextBuffer[MAX_PATH];
				if (arFileName) {
					strcpy_s(cTextBuffer, sizeof(cTextBuffer), arFileName.c_str());
				}
				else if (pKeywordForm) {
					TESFile* pFile = pKeywordForm->GetFile(0);
					if (pFile)
						strcpy_s(cTextBuffer, sizeof(cTextBuffer), pFile->GetName());
					else
						strcpy_s(cTextBuffer, sizeof(cTextBuffer), "N/A");
				}
				else {
					strcpy_s(cTextBuffer, sizeof(cTextBuffer), "Unknown");
				}

				ListView_SetItemText(ahListView, iIndex, Columns::SOURCE_FILE, cTextBuffer);
			}

			static uint32_t __fastcall FillKeywords(HWND ahListView, TESForm* apForm, uint32_t aiIndex) {
				NiPointer spData = JGKeywordsData::Get(apForm);
				if (spData) {
					NiPointer spKeywords = spData->GetKeywords();
					if (spKeywords) {
						spKeywords->ForEach([&](const JGKeyword* apKeyword) {
							KeywordWindow::AddItem(ahListView, apKeyword, apKeyword->kFormToFileMap.at(apForm), aiIndex++);
							return false;
						});
					}
				}
				return aiIndex;
			}

			static void __fastcall Fill(HWND ahListView, TESForm* apForm) {
				uint32_t i = 0;
				TESForm* pBaseForm = JGKeywords::GetBaseForm(apForm);
				if (pBaseForm != apForm)
					i = FillKeywords(ahListView, apForm, i);

				FillKeywords(ahListView, pBaseForm, i);
			}
		}

		namespace FormWindow {
			static void __fastcall AddItem(HWND ahListView, const TESForm* apForm, int32_t aiIndex) {
				LVITEM kLVItem = {};
				kLVItem.mask = LVIF_TEXT | LVIF_PARAM;
				kLVItem.iItem = aiIndex;
				kLVItem.iSubItem = 0;
				kLVItem.pszText = const_cast<LPSTR>(apForm->GetFormEditorID());
				kLVItem.lParam = reinterpret_cast<LPARAM>(const_cast<TESForm*>(apForm));
				const int32_t iIndex = ListView_InsertItem(ahListView, &kLVItem);

				AddFormID(ahListView, apForm->GetFormID(), iIndex);

				AddFormType(ahListView, apForm->GetFormType(), iIndex);
			}

			static void __fastcall AddItem(HWND ahListView, const NiFixedString& arEDID, int32_t aiIndex) {
				LVITEM kLVItem = {};
				kLVItem.mask = LVIF_TEXT;
				kLVItem.iItem = aiIndex;
				kLVItem.iSubItem = 0;
				kLVItem.pszText = const_cast<LPSTR>(arEDID.c_str());
				const int32_t iIndex = ListView_InsertItem(ahListView, &kLVItem);

				AddFormID(ahListView, 0, iIndex);
			}

			static void __fastcall Fill(HWND ahListView, JGKeywordForm* apKeywordForm) {
				JGKeyword* pKeyword = apKeywordForm->GetKeyword();
				if (!pKeyword) [[unlikely]] {
					assert(false);
					return;
				}

				uint32_t i = 0;
				if (pKeyword->spForms) {
					pKeyword->spForms->ForEach([&](const TESForm* apForm) {
						FormWindow::AddItem(ahListView, apForm, i++);
						return false;
					});
				}

				if (pKeyword->spUnloadedForms) {
					pKeyword->spUnloadedForms->ForEach([&](const NiFixedString& arEDID) {
						AddItem(ahListView, arEDID, i++);
						return false;
					});
				}
			}
		}

		static void __fastcall PopulateListView(TableExtraParam* apState) {
			if (!apState->GetOwnerFormID())
				return;

			ListView_DeleteAllItems(apState->GetListView());

			TESForm* pForm = TESForm::GetFormByNumericID(apState->GetOwnerFormID());
			JGKeywordForm* pKeywordForm = JGKeywordForm::GetAsKeyword(pForm);
			if (apState->GetIsKeyword() && pKeywordForm)
				FormWindow::Fill(apState->GetListView(), pKeywordForm);
			else if (pForm)
				KeywordWindow::Fill(apState->GetListView(), pForm);
		}

		namespace Callbacks {

			static INT_PTR CALLBACK KeywordCreatorCallback(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
				SetWindowLongA(hwnd, 0, 0);
				switch (msg) {
					case WM_DESTROY:
						{
							SetFocus(nullptr);
							TESDialog::DestroyExtraDataList(hwnd);
						}
						return 0;
					case WM_INITDIALOG:
						{
							BaseExtraList* pExtra = TESDialog::CreateExtraDataList(hwnd);
							DialogExtraParam* pExtraParam = DialogExtraParam::Create();
							pExtra->AddExtra(pExtraParam);
							pExtraParam->uData[0].p = reinterpret_cast<void*>(lParam);
							TESTextBox::GetText(hwnd, JG_KWC_EDID, static_cast<char*>(pExtraParam->uData[0].p), 512);
							ShowWindow(hwnd, SW_SHOW);
						}
						return 0;
					case WM_COMMAND:
						if (wParam == IDCANCEL && HIWORD(wParam) == BN_CLICKED) {
							EndDialog(hwnd, 0);
						}
						else if (wParam == IDOK && HIWORD(wParam) == BN_CLICKED) {
							DialogExtraParam* pExtraParam = TESDialog::GetExtraData<DialogExtraParam>(hwnd);
							TESTextBox::GetText(hwnd, JG_KWC_EDID, static_cast<char*>(pExtraParam->uData[0].p), 512);
							EndDialog(hwnd, 1);
						}
						return 0;
					default:
						return 0;
				}
			}
		
			static void __fastcall HandleContextMenu(HWND hwnd) {
				TableExtraParam* pParams = TESDialog::GetExtraData<TableExtraParam>(hwnd);
				if (!pParams || !pParams->GetListView())
					return;

				TESForm* pForm = TESForm::GetFormByNumericID(pParams->GetOwnerFormID());
				if (!pForm)
					return;

				JGKeywordForm* pKeywordForm = JGKeywordForm::GetAsKeyword(pForm);
				uint32_t uiMenuToUse = pKeywordForm ? JG_KEYWORD_MENU_AVR : JG_KEYWORD_MENU_ANR;

				HWND hListView = pParams->GetListView();

				int32_t iSelectionMark = ListView_GetSelectionMark(hListView);
				DialogExtraPopupMenu* pMenu = TESDialog::GetPopupMenu(hwnd, uiMenuToUse);
				if (!pMenu || !pMenu->hSubMenu)
					return;

				POINT kCursor;
				GetCursorPos(&kCursor);
				UINT uiItem = TrackPopupMenuEx(pMenu->hSubMenu, TPM_RETURNCMD | TPM_RIGHTBUTTON, kCursor.x, kCursor.y, hwnd, nullptr);

				if (!uiItem)
					return;

				pMenu->uiDialogItem = uiItem;

				switch (uiItem) {
					case JG_KEYWORD_MENU_ID_NEW:
						if (!pKeywordForm) {
							BSScrap::buffer<char> kName(512);
							if (DialogBoxParam(hSelfInstance, MAKEINTRESOURCE(JG_KEYWORD_CREATE), hwnd, KeywordCreatorCallback, reinterpret_cast<LPARAM>(kName.data()))) {
								JGKeyword* pKeyword = nullptr;
								BSScrap::buffer<char> kEDID(512);
								our_snprintf(kEDID.data(), 512, "KWD_%s", kName.data());
								TESForm::FixEditorID(kEDID.data());
								TESForm* pExistingForm = TESForm::GetFormByEditorID(kEDID.data());
								if (pExistingForm && JGKeywordForm::GetAsKeyword(pExistingForm)) {
									pKeyword = static_cast<JGKeywordForm*>(pExistingForm)->GetKeyword();
								}
								else {
									pKeywordForm = TESDataHandler::CreateFormOfType<JGKeywordForm>();
									if (pKeywordForm) {
										pKeywordForm->SetFormEditorID(kEDID.data());
										pKeywordForm->SetFullName(kName.data());
										pKeywordForm->SetAltered(true);
										pKeywordForm->Initialize();
										TESDataHandler::GetSingleton()->AddFormToDataHandler(pKeywordForm);

										pKeyword = pKeywordForm->GetKeyword();
									}
								}

								if (pKeyword && JGKeywords::AddKeyword(pForm, pKeyword)) {
									int32_t iNextIndex = ListView_GetItemCount(hListView) + 1;
									KeywordWindow::AddItem(hListView, pKeyword, JGKeyword::strActiveFile, iNextIndex);
								}
							}
						}
						break;
					case JG_KEYWORD_MENU_ID_VIEW:
						if (iSelectionMark != -1) {
							LVITEM kItem = {};
							kItem.iItem = iSelectionMark;
							kItem.mask = LVIF_PARAM;
							if (ListView_GetItem(hListView, &kItem)) {
								if (pKeywordForm) {
									TESForm* pUser = reinterpret_cast<TESForm*>(kItem.lParam);
									if (pUser)
										pUser->OpenDialog(hMainWindow, false, false);
								}
							}
							break;
						}
						break;
					case JG_KEYWORD_MENU_ID_ADD: // Add
						{
							uint32_t uiFilter = pKeywordForm ? FORM_TYPE::NONE : FormPickerWindow::eFormFilterKeyword;
							void* pSelectedObj = FormPickerWindow::Open(hwnd, uiFilter);
							if (pSelectedObj) {
								if (pKeywordForm) {
									TESForm* pSelectedForm = static_cast<TESForm*>(pSelectedObj);
									if (JGKeywords::AddKeyword(pSelectedForm, pKeywordForm->GetKeyword())) {
										int32_t iNextIndex = ListView_GetItemCount(hListView) + 1;
										FormWindow::AddItem(hListView, pSelectedForm, iNextIndex);
									}
								}
								else {
									JGKeyword* pKeyword = static_cast<JGKeyword*>(pSelectedObj);
									if (JGKeywords::AddKeyword(pForm, pKeyword)) {
										int32_t iNextIndex = ListView_GetItemCount(hListView) + 1;
										KeywordWindow::AddItem(hListView, pKeyword, JGKeyword::strActiveFile, iNextIndex);
									}
								}
							}
						}
						break;
					case JG_KEYWORD_MENU_ID_REMOVE:
						if (iSelectionMark != -1) {
							LVITEM kItem = {};
							kItem.iItem = iSelectionMark;
							kItem.mask = LVIF_PARAM;
							if (ListView_GetItem(hListView, &kItem)) {
								if (pKeywordForm) {
									TESForm* pUser = reinterpret_cast<TESForm*>(kItem.lParam);
									_MESSAGE("Removing keyword user %s", pUser->GetFormEditorID());
									pKeywordForm->GetKeyword()->RemoveForm(pUser);
									ListView_DeleteItem(hListView, iSelectionMark);
								}
								else {
									JGKeyword* pKeyword = reinterpret_cast<JGKeyword*>(kItem.lParam);
									_MESSAGE("Removing keyword %s", pKeyword->GetString());
									if (JGKeywords::RemoveKeyword(pForm, pKeyword)) {
										ListView_DeleteItem(hListView, iSelectionMark);
									}
								}
							}
							break;
						}
					default:
						break;
				}
			}

			static LRESULT CALLBACK ItemListCallback(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
				switch (msg) {
					case WM_CREATE:
						{
							BaseExtraList* pExtra = TESDialog::CreateExtraDataList(hwnd);

							CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
							TableExtraParam* pExtraParam = reinterpret_cast<TableExtraParam*>(cs->lpCreateParams);
							pExtra->AddExtra(pExtraParam);

							TESDialog::AddPopupMenu(hwnd, POPUP_NAD);
							DialogExtraPopupMenu* pMenu = TESDialog::GetPopupMenu(hwnd, POPUP_NAD);
							if (pMenu) {
								uint32_t uiMenuToUse = pExtraParam->GetIsKeyword() ? JG_KEYWORD_MENU_AVR : JG_KEYWORD_MENU_ANR;
								DestroyMenu(pMenu->hMenu);
								pMenu->hMenu = LoadMenu(hSelfInstance, MAKEINTRESOURCE(uiMenuToUse));
								pMenu->hSubMenu = GetSubMenu(pMenu->hMenu, 0);
								pMenu->uiIndex = uiMenuToUse;
							}

							RECT rc;
							GetClientRect(hwnd, &rc);

							HWND hListView = CreateWindowEx(
								0, WC_LISTVIEW, "",
								WS_CHILD | WS_VISIBLE | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
								0, 0, rc.right - rc.left, rc.bottom - rc.top,
								hwnd, (HMENU)IDC_LISTVIEW, GetModuleHandle(nullptr), nullptr);

							ListView_SetExtendedListViewStyle(hListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

							pExtraParam->SetListView(hListView);

							InitListViewColumns(pExtraParam);
							PopulateListView(pExtraParam);
							return 0;
						}
					case WM_SIZE:
						{
							TableExtraParam* pParams = TESDialog::GetExtraData<TableExtraParam>(hwnd);
							if (pParams && pParams->GetListView())
								MoveWindow(pParams->GetListView(), 0, 0, LOWORD(lParam), HIWORD(lParam), TRUE);
							return 0;
						}
					case WM_DESTROY:
						{
							std::erase_if(kWindowMap, [&](auto& item) { 
								if (item.second == hwnd) {
									_MESSAGE("Removing %08X from %08X", hwnd, item.first);
									return true;
								}
								return false;
							});
							TESDialog::DestroyExtraDataList(hwnd);
							return 0;
						}
					case WM_CONTEXTMENU:
						{
							HandleContextMenu(hwnd);
							break;
						}
					case WM_MOVE:
					case WM_MOVING:
						return 0;
					case WM_SYSCOMMAND:
						if ((wParam & 0xFFF0) == SC_MOVE) {
							return 0;
						}
					default:
						break;
				}

				return DefWindowProc(hwnd, msg, wParam, lParam);
			}
		}

		static bool __fastcall RegisterWindowClass() {
			if (bClassRegistered)
				return true;

			INITCOMMONCONTROLSEX icex = { sizeof(icex), ICC_LISTVIEW_CLASSES };
			InitCommonControlsEx(&icex);

			WNDCLASS wc = {};
			wc.lpfnWndProc = Callbacks::ItemListCallback;
			wc.hInstance = hMainInstance;
			wc.lpszClassName = cItemListClassName;
			wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
			wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

			if (!RegisterClass(&wc))
				return false;

			bClassRegistered = true;
			return true;
		}

		static void BuildWindowTitle(TESForm* apForm, char* apBuffer, uint32_t auiBufferSize) {
			strcpy_s(apBuffer, auiBufferSize, JGKeywordForm::GetAsKeyword(apForm) ? "Users" : "Keywords");
		}

		static bool __fastcall Update(HWND ahParent, TESForm* apForm, bool abKeyword, bool abFullReset) {
			auto it = ItemListWindow::kWindowMap.find(ahParent);
			if (it == ItemListWindow::kWindowMap.end())
				return false;

			TableExtraParam* pExtraParam = TESDialog::GetExtraData<TableExtraParam>(it->second);
			if (pExtraParam) {
				pExtraParam->SetOwnerFormID(apForm->GetFormID());
				pExtraParam->SetIsKeyword(abKeyword);
				if (abFullReset) {
					InitListViewColumns(pExtraParam);
				}
				PopulateListView(pExtraParam);
			}
			char cWindowTitle[MAX_PATH];
			BuildWindowTitle(apForm, cWindowTitle, sizeof(cWindowTitle));
			SetWindowText(it->second, cWindowTitle);
			return true;
		}

		static void __fastcall Move(HWND ahParent) {
			auto it = ItemListWindow::kWindowMap.find(ahParent);
			if (it == ItemListWindow::kWindowMap.end())
				return;

			RECT kRect;
			if (GetWindowRect(ahParent, &kRect)) {
				const uint32_t uiX = kRect.right;
				const uint32_t uiY = kRect.top;

				SetWindowPos(it->second, nullptr, uiX, uiY, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE);
			}
		}

		static void __fastcall Create(HWND ahParent, TESForm* apForm) {
			if (!RegisterWindowClass())
				return;

			RECT kRect;
			if (!GetWindowRect(ahParent, &kRect))
				return;

			const bool bKeyword = JGKeywordForm::GetAsKeyword(apForm);
			if (!Update(ahParent, apForm, bKeyword, true)) {
				TableExtraParam* pExtraParam = static_cast<TableExtraParam*>(TableExtraParam::Create());
				pExtraParam->SetOwnerFormID(apForm->GetFormID());
				pExtraParam->SetIsKeyword(bKeyword);

				const uint32_t uiHeight = kRect.bottom - kRect.top;
				const uint32_t uiX = kRect.right;
				const uint32_t uiY = kRect.top;

				const DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SIZEBOX;

				char cWindowTitle[MAX_PATH];
				BuildWindowTitle(apForm, cWindowTitle, sizeof(cWindowTitle));

				HWND hKeywords = CreateWindowExA(0, cItemListClassName, cWindowTitle, dwStyle, uiX, uiY, 400, uiHeight, ahParent, nullptr, hMainInstance, pExtraParam);
				if (hKeywords) {
					_MESSAGE("Adding %08X to %08X", hKeywords, ahParent);
					kWindowMap[ahParent] = hKeywords;

					ShowWindow(hKeywords, 1);
					UpdateWindow(hKeywords);

					SetForegroundWindow(hKeywords);
					BringWindowToTop(hKeywords);
					
				}
				else {
					delete pExtraParam;
				}
			}
		}
	}

	namespace CellRefList {

		constexpr uint32_t KEYWORDS_COLUMN_ID = 5;

		struct CellWindowData {
			DWORD		dword0;
			DWORD		uiAction;
			DWORD		dword8;
			Bitfield8	ucFlags;
			DWORD		dword10;
			uint32_t	uiColumn;
			DWORD		dword18;
			DWORD		dword1C;
			char*		pBuffer;
			uint32_t	uiBufferSize;
			DWORD		dword28;
			TESForm*	pForm;
		};

		static uint32_t __fastcall GetKeywordCount(TESForm* apForm) {
			uint32_t uiCount = 0;
			NiPointer spData = JGKeywordsData::Get(apForm);
			if (spData)
				uiCount = spData->GetKeywordCount();

			spData = JGKeywordsData::Get(JGKeywords::GetBaseForm(apForm));
			if (spData)
				uiCount += spData->GetKeywordCount();

			return uiCount;
		}

		static HookUtils::CallDetour kFillDetour;
		static void __cdecl ColumnsFillData(CellWindowData* apWinData) {
			if (apWinData->uiColumn == KEYWORDS_COLUMN_ID && apWinData->ucFlags.GetBit<0>() && apWinData->uiBufferSize) {
				if (apWinData->pForm && apWinData->pForm->IsReference()) {
					const uint32_t uiCount = GetKeywordCount(apWinData->pForm);
					our_snprintf(apWinData->pBuffer, apWinData->uiBufferSize, "%i", uiCount);
				}
				else {
					strcpy_s(apWinData->pBuffer, apWinData->uiBufferSize, " -");
				}
			}
			else {
				CdeclCall(kFillDetour, apWinData);
			}
		}

		static HookUtils::Detour kSortDetour;
		static int32_t __stdcall ColumnsSort(TESForm* apFormA, TESForm* apFormB, int32_t aiColumn) {
			bool bKeywordsColumn = aiColumn == 6 || aiColumn == -6;
			if (bKeywordsColumn && apFormA->GetFormType() == apFormB->GetFormType()) {
				if (apFormA->IsReference() && apFormB->IsReference()) {
					uint32_t uiCountA = GetKeywordCount(apFormA);
					uint32_t uiCountB = GetKeywordCount(apFormB);
					int32_t iResult = uiCountA < uiCountB ? -1 : 1;
					if (aiColumn >= 0)
						return iResult;
					else
						return 2 * (iResult == -1) - 1;
				}
			}
			
			return StdCall<int32_t>(kSortDetour, apFormA, apFormB, aiColumn);
		}

		// 0x42F06C
		static SPEC_NAKED void AddColumn_Asm() {
			enum { COLUMN_ID = KEYWORDS_COLUMN_ID };
			static constexpr const char* pKeywordsStr = "Keywords";
			__asm {
				mov     ecx, dword ptr ds : [0xECF554]
				add     ecx, 0xFFFFFFFA
				mov     eax, 0x2AAAAAAB
				imul    ecx
				mov     eax, dword ptr ds : [0xECF548]
				mov     ecx, edx
				shr     ecx, 0x1F
				add     ecx, edx
				lea     edx, [ebp - 0x60]
				push    edx
				push	COLUMN_ID
				push    LVM_INSERTCOLUMNA
				push	eax

				mov     dword ptr[ebp - 0x4C], COLUMN_ID
				mov		eax, pKeywordsStr
				mov     dword ptr[ebp - 0x54], eax
				mov     dword ptr[ebp - 0x58], ecx
				call    ebx

				mov     ecx, dword ptr ds : [0xECFB34]
				mov		eax, 0x42F072
				jmp		eax
			}
		}

		void InitHooks() {
			HookUtils::WriteRelJump(0x42F06C, AddColumn_Asm);
			kFillDetour.ReplaceCall(0x42F68C, ColumnsFillData);
			kSortDetour.SafeWrite32(0x42F12A + 1, ColumnsSort);
			kSortDetour.SafeWrite32(0x42F5E4 + 1, ColumnsSort);
			kSortDetour.SafeWrite32(0x4309C6 + 1, ColumnsSort);
		}

	}

	constexpr uint32_t KEYWORD_FAKE_TYPE_ID = 255;
	constexpr uint32_t KEYWORD_BUTTON_ID = 5334;
	static HWND hWndButton = nullptr;
	static bool bShowKeywordsInCategory = false;

	static HookUtils::Detour kCategoryCallbackDetour;
	static INT_PTR WINAPI CategoryComponentCallback(HWND ahWnd, UINT auiMessage, WPARAM a3, LPARAM a4) {
		if (auiMessage == WM_INITDIALOG)
			bShowKeywordsInCategory = true;
		return StdCall<INT_PTR>(kCategoryCallbackDetour, ahWnd, auiMessage, a3, a4);
	}

	static HookUtils::CallDetour kAddGECKCategoryDetour;
	static void __cdecl AddItemToComboBox(HWND ahWnd, const char* apName, FORM_TYPE aeFormType, bool a4) {
		CdeclCall(kAddGECKCategoryDetour, ahWnd, apName, aeFormType, a4);
		if (bShowKeywordsInCategory) {
			CdeclCall(kAddGECKCategoryDetour, ahWnd, "Keyword", KEYWORD_FAKE_TYPE_ID, a4);
			bShowKeywordsInCategory = false;
		}
	}

	static bool __cdecl GECKFilter(TESForm* apForm, void* apData) {
		BOOL bShowKeywords = *reinterpret_cast<BOOL*>(apData);
		if (bShowKeywords)
			return apForm->uiFormFlags.IsSet(TESForm::FormFlags::IS_KEYWORD);
		else
			return apForm->uiFormFlags.IsClear(TESForm::FormFlags::IS_KEYWORD);
	}

	static HookUtils::CallDetour kGatherFormsDetour;
	static void __cdecl GatherFormsToComboBox(HWND ahWnd, uint8_t aucFormType, bool a3, bool abShowDefault, bool(__cdecl* apFilterFunc)(TESForm*, void*), void* apArgument) {
		if (aucFormType == KEYWORD_FAKE_TYPE_ID) {
			BOOL bShowKeywords = TRUE;
			CdeclCall(kGatherFormsDetour, ahWnd, FORM_TYPE::TESRecipeCategory, a3, abShowDefault, GECKFilter, &bShowKeywords);
		}
		else if (aucFormType == FORM_TYPE::TESRecipeCategory) {
			BOOL bShowKeywords = FALSE;
			CdeclCall(kGatherFormsDetour, ahWnd, aucFormType, a3, abShowDefault, GECKFilter, &bShowKeywords);
		}
		else {
			CdeclCall(kGatherFormsDetour, ahWnd, aucFormType, a3, abShowDefault, apFilterFunc, apArgument);
		}
	}

	static HookUtils::JumpDetour kLoadDialogFormDetour;
	static void __fastcall LoadFormDialog(TESForm* apThis, void*, HWND ahWindow) {
		ThisCall(kLoadDialogFormDetour, apThis, ahWindow);
		if (apThis->GetFormType() != FORM_TYPE::TESRecipeCategory)
			ItemListWindow::Create(ahWindow, apThis);
	}

	static HookUtils::CallDetour kFormDialogCallbackDetour;
	static bool __fastcall RunComponentDialogCallbacks(TESForm* apThis, void*, HWND ahWindow, int32_t auiMsg, WPARAM awParam, LPARAM alParam, DWORD& arResult) {
		bool bResult = ThisCall<bool>(kFormDialogCallbackDetour, apThis, ahWindow, auiMsg, awParam, alParam, &arResult);
		if (apThis->GetFormType() == FORM_TYPE::TESRecipeCategory) {
			if (auiMsg == WM_COMMAND) {
				if (HIWORD(awParam) == BN_CLICKED) {
					if (LOWORD(awParam) == KEYWORD_BUTTON_ID) {
						BOOL bChecked = IsDlgButtonChecked(ahWindow, KEYWORD_BUTTON_ID);
						Button_Enable(GetDlgItem(ahWindow, 5333), !bChecked);
						ItemListWindow::Update(ahWindow, apThis, bChecked, true);
					}
					else if (LOWORD(awParam) == 5333) {
						BOOL bChecked = IsDlgButtonChecked(ahWindow, 5333);
						Button_Enable(GetDlgItem(ahWindow, KEYWORD_BUTTON_ID), !bChecked);
					}
				}
			}
		}
		if (auiMsg == WM_MOVE)
			ItemListWindow::Move(ahWindow);
		return bResult;
	}
	
	namespace RecipeCategoryHooks {

		static HookUtils::CallDetour kLoadDialogDetour;
		static HookUtils::CallDetour kCloseDialogDetour;

		template <uint32_t uiAddress>
		class AddFormToComboList {
			static inline HookUtils::CallDetour kDetour;

			static void __cdecl Hook(HWND ahWnd, const char* apName, TESForm* apForm, bool a4) {
				if (apForm->uiFormFlags.IsClear<TESForm::FormFlags::IS_KEYWORD>())
					CdeclCall(kDetour, ahWnd, apName, apForm, a4);
			}

		public:
			AddFormToComboList() {
				kDetour.ReplaceCall(uiAddress, AddFormToComboList::Hook);
			}
		};

		struct Hooks {
			void LoadDialog(HWND ahWindow) {
				TESRecipeCategory* pThis = reinterpret_cast<TESRecipeCategory*>(this);
				// Checking in case I add it to Extender or something
				if (!GetDlgItem(ahWindow, KEYWORD_BUTTON_ID)) {
					constexpr int32_t iPosX		= 209;
					constexpr int32_t iPosY		= 44;
					constexpr int32_t iSizeX	= 60;
					constexpr int32_t iSizeY	= 10;

					RECT kButtonRect;
					kButtonRect.left	= iPosX;
					kButtonRect.top		= iPosY;
					kButtonRect.right	= iPosX + iSizeX;
					kButtonRect.bottom	= iPosY + iSizeY;

					MapDialogRect(ahWindow, &kButtonRect);

					hWndButton = CreateWindowExA(
					0,
					"BUTTON",
					"Keyword",
					WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_AUTOCHECKBOX,
					kButtonRect.left,
					kButtonRect.top,
					kButtonRect.right - kButtonRect.left,
					kButtonRect.bottom - kButtonRect.top,
					ahWindow,
					reinterpret_cast<HMENU>(KEYWORD_BUTTON_ID),
					hMainInstance,
					nullptr);

					LRESULT hFont = SendMessageA(ahWindow, WM_GETFONT, 0, 0);
					SendMessageA(hWndButton, WM_SETFONT, hFont, 1);

					SetWindowPos(hWndButton, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

					if (JGKeywordForm::GetKeyword(pThis))
						ItemListWindow::Create(ahWindow, pThis);
				}
				const bool bIsKeyword = pThis->uiFormFlags.Get(TESForm::FormFlags::IS_KEYWORD);
				Button_Enable(GetDlgItem(ahWindow, 5333), !bIsKeyword);
				CheckDlgButton(ahWindow, KEYWORD_BUTTON_ID, bIsKeyword);
				ThisCall(kLoadDialogDetour, pThis, ahWindow);
			}

			void CloseDialog(HWND ahWnd) {
				TESRecipeCategory* pThis = reinterpret_cast<TESRecipeCategory*>(this);
				ThisCall(kCloseDialogDetour, pThis, ahWnd);
				BOOL bChecked = IsDlgButtonChecked(ahWnd, KEYWORD_BUTTON_ID);
				JGKeywordForm::SetIsKeyword(pThis, bChecked, true);
			}

		};

		static void InitHooks() {
			// Filter out from normal Recipe/Subrecipe selectors
			AddFormToComboList<0x5BFE44>();
			AddFormToComboList<0x5BFEB0>();

			kLoadDialogDetour.ReplaceCall(0x5BF2BF, &Hooks::LoadDialog);
			HookUtils::WriteRelJump(0x5BF27F, 0x5BF290); // GECK duplicates the call for a brach, unify it
			kCloseDialogDetour.ReplaceCall(0x5BF290, &Hooks::CloseDialog);
		}

	}

	namespace ParamPicker {
		static constexpr uint32_t ANY_FORM_BUTTON_ID = 4021;

		static bool __fastcall IsKeywordCommand(uint32_t auiFunction) {
			switch (auiFunction + 0x1000) {
				case CommandOpcodes::JIP::kHasKeywordCond:
				case CommandOpcodes::JG::kGetKeywordItemCount:
				case CommandOpcodes::JG::kIsWearingKeyword:
					return true;
				default:
					return false;
			}
		}

		static void __stdcall HandleAnyForm(HWND ahWindow, uint32_t auiCommand, uint32_t auiParameter) {
			HWND hCombo = GetDlgItem(ahWindow, auiParameter + 4011);
			HWND hButton = GetDlgItem(ahWindow, auiParameter + ANY_FORM_BUTTON_ID);
			if (hCombo) {
				if (!hButton) {
					RECT kRect;
					GetWindowRect(hCombo, &kRect);
					kRect.right -= kRect.left;
					kRect.bottom -= kRect.top;
					POINT kPoint;
					kPoint.x = kRect.left;
					kPoint.y = kRect.top;
					ScreenToClient(ahWindow, &kPoint);
					kRect.left = kPoint.x;
					kRect.top = kPoint.y;
					hButton = CreateWindowExA(
								0,
								"BUTTON",
								nullptr,
								0x50010F00,
								kPoint.x,
								kPoint.y,
								kRect.right,
								kRect.bottom,
								ahWindow,
								nullptr,
								hMainInstance,
								nullptr);
					LRESULT v7 = SendMessageA(ahWindow, WM_GETFONT, 0, 0);
					SendMessageA(hButton, WM_SETFONT, v7, 1);
					SetWindowLongA(hButton, GWL_ID, auiParameter + ANY_FORM_BUTTON_ID);
					SetWindowTextA(hButton, IsKeywordCommand(auiCommand) ? "[ KEYWORD ]" : "[ ANY FORM ]");
					SetWindowPos(hButton, hCombo, 0, 0, 0, 0, 3);
				}
				EnableWindow(hCombo, false);
				EnableWindow(hButton, true);
				ShowWindow(hButton, 5);
			}
		}

		static void __stdcall HandleAnyForm_Callback(HWND ahWindow, uint32_t auiID, FunctionData* apFuncData) {
			if (!apFuncData)
				return;

			const uint32_t uiParam = auiID - ANY_FORM_BUTTON_ID;

			const bool bOnlyKeywords = IsKeywordCommand(apFuncData->usFunction);
			const uint32_t uiFormFilter = bOnlyKeywords ? FormPickerWindow::eFormFilterKeywordForm : FORM_TYPE::NONE;

			TESForm* pSelectedForm = static_cast<TESForm*>(FormPickerWindow::Open(ahWindow, uiFormFilter));
			apFuncData->uParam[uiParam].pPointer = pSelectedForm;

			HWND hButton = GetDlgItem(ahWindow, uiParam + ANY_FORM_BUTTON_ID);
			if (hButton) {
				if (pSelectedForm) {
					char cBuffer[MAX_PATH];
					if (bOnlyKeywords)
						our_snprintf(cBuffer, sizeof(cBuffer), "Selected Keyword: '%s' (%08X)", TESFullName::GetFullName(pSelectedForm), pSelectedForm->GetFormID());
					else
						our_snprintf(cBuffer, sizeof(cBuffer), "Selected Form: '%s' (%08X)", pSelectedForm->GetFormEditorID(), pSelectedForm->GetFormID());
					SetWindowTextA(hButton, cBuffer);
				}
				else {
					SetWindowTextA(hButton, bOnlyKeywords ? "[ KEYWORD ]" : "[ ANY FORM ]");
				}
			}

			BSString strName;
			CdeclCall(0x4A6BB0, &strName, uiParam, apFuncData, true);
			SetWindowTextA(GetDlgItem(ahWindow, uiParam + 4015), strName.GetString());

			CdeclCall(0x4A7120, ahWindow, apFuncData, uiParam);
		}

		static SPEC_NAKED void HandleAnyForm_Asm() {
			static constexpr uint32_t uiExitAddr = 0x4A725F;
			static constexpr uint32_t uiContinueAddr = 0x4A71C2;
			__asm {
				mov     eax, [edx + ebp + 4]

				cmp		eax, 61 // SCRIPT_PARAM_TYPE::ANY_FORM
				jnz		CONTINUE

				push	esi
				movzx   eax, word ptr[ebx]
				push	eax
				push	edi
				call	HandleAnyForm

				jmp		uiExitAddr

				CONTINUE:
				dec     eax
				jmp		uiContinueAddr
			}
		}

		static SPEC_NAKED void HandleAnyForm_Callback_Asm() {
			static constexpr uint32_t uiExitAddr = 0x4A7710;
			static constexpr uint32_t uiContinueAddr = 0x4A7506;
			__asm {
				cmp		edx, 4021
				jz		DO_CALLBACK
				cmp		edx, 4022
				jnz		CONTINUE

				DO_CALLBACK:
				push	esi
				push	edx
				push	edi
				call	HandleAnyForm_Callback

				jmp		uiExitAddr

				CONTINUE:
				sub     edx, 4017
				jmp		uiContinueAddr
			}
		}
		
		static void InitHooks() {
			HookUtils::WriteRelJump(0x4A71BD, HandleAnyForm_Asm);
			HookUtils::WriteRelJump(0x4A7500, HandleAnyForm_Callback_Asm);
		}
	}

	void InitHooks() {
		kLoadDialogFormDetour.WriteRelJump(0x4FA760, LoadFormDialog);
		kFormDialogCallbackDetour.ReplaceCall(0x4FA730, RunComponentDialogCallbacks);

		kCategoryCallbackDetour.SafeWrite32(0x5C1229 + 1, CategoryComponentCallback);
		kCategoryCallbackDetour.SafeWrite32(0x5C134D + 1, CategoryComponentCallback);

		// Filter in ingredient selection
		kAddGECKCategoryDetour.ReplaceCall(0x5BF5F5, AddItemToComboBox);
		kGatherFormsDetour.ReplaceCall(0x5BF4B4, GatherFormsToComboBox);

		RecipeCategoryHooks::InitHooks();

		CellRefList::InitHooks();

		JGKeywordsWriter::InitHooks();

		ParamPicker::InitHooks();
	}

}