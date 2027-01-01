#include "JIPFixes.hpp"
#include "JIPSettings.hpp"
#include "JIPUtils.hpp"

#ifdef GAME
#include "decoding.h"
#include "GameTasks.h"
#include "GameUI.h"
#include "GameRTTI.h"
#include "utility.h"

#include "Bethesda/AILinearTaskThreadManager.hpp"
#include "Bethesda/Animation.hpp"
#include "Bethesda/AutoMemContext.hpp"
#include "Bethesda/BGSChangeFlags.hpp"
#include "Bethesda/BSShaderManager.hpp"
#include "Bethesda/BSShaderUtil.hpp"
#include "Bethesda/BSStringT.hpp"
#include "Bethesda/BSUtilities.hpp"
#include "Bethesda/FixedStrings.hpp"
#include "Bethesda/HighProcess.hpp"
#include "Bethesda/InventoryChanges.hpp"
#include "Bethesda/MenuConsole.hpp"
#include "Bethesda/PlayerCharacter.hpp"
#include "Bethesda/RendererSettingCollection.hpp"
#include "Bethesda/Setting.hpp"
#include "Bethesda/Sky.hpp"
#include "Bethesda/TaskQueueInterface.hpp"
#include "Bethesda/TES.hpp"
#include "Bethesda/TESDataHandler.hpp"
#include "Bethesda/TESHavokUtilities.hpp"
#include "Bethesda/TESMain.hpp"
#include "Bethesda/TileImage.hpp"
#include "Bethesda/TimeGlobal.hpp"
#include "Bethesda/BSFadeNode.hpp"
#include "Bethesda/WaterShaderProperty.hpp"
#include "Bethesda/BGSEntryPoint.hpp"
#include "Gamebryo/NiControllerManager.hpp"
#include "Gamebryo/NiAVObjectPalette.hpp"
#include "Gamebryo/NiPointLight.hpp"

#include "events/EventFramework.h"

#include "JG/JohnnyExtraData.hpp"
#include "JG/Features/JGKeywords.hpp"
#include "JG/ScriptUtils.hpp"

#include "NVSE/InventoryRef.hpp"

#include "Shared/BSMemory/BSScrapContainers.hpp"
#include "Shared/Utils/StackObject.hpp"
#include "Shared/Utils/CustomClass.hpp"

#include <unordered_map>
#endif

#include "ParamInfos.h"
#include "PluginAPI.h"

#include "internal/CommandOpcodes.h"

#include "Shared/Utils/DebugLog.hpp"
#include "Shared/SafeWrite/SafeWrite.hpp"

class BSRenderedTexture;

extern NVSECommandTableInterface* g_cmdTableInterface;
#ifdef GAME
extern NVSEScriptInterface* g_scriptInterface;
extern bool (*ExtractArgsEx)(COMMAND_ARGS_EX, ...);
extern _InventoryReferenceGetForRefID InventoryRefGetForID;
extern _InventoryReferenceCreateEntry InventoryRefCreateEntry;
#endif

namespace {
#ifdef GAME
	static SPEC_NOINLINE void __fastcall DetachObject(NiAVObject* apRoot, NiAVObject* apObject) {
		NiPointer spObject(apObject); // Hold the ref so it doesn't insta delete on DetachChild

		ScriptUtils::RecurseRemoveObjectsFromPalette(apRoot, apObject);

		// Same story as with ReloadEquippedModels
		// Detach "unsafely" first, then actually bother with queued cleanup. Based
		NiNode* pParent = apObject->GetParent();
		if (pParent) [[likely]]
			pParent->DetachChild(apObject);

		// Biped3DDetach is light + Havok removal
		if (AILinearTaskThreadManager::ShouldQueue3DTask()) [[unlikely]]
			TaskQueueInterface::GetSingleton()->QueueBiped3DDetach(apObject);
		else [[likely]]
			BipedAnim::RunBiped3DDetach(apObject);
	}
#endif
}

namespace JIPFixes {

#ifdef GAME
	namespace ConsoleCmdFix {

		class ScriptCompileData {
		public:
			char*		pInput;
			uint32_t	uiInputOffset;
			uint32_t	eCompilerIndex;
			BSString	strCompilerName;
			// ... rest is not needed
		};

		STACK_FRAME_OPT_ENABLE
		static bool __fastcall ScriptCompiler_Compile(void* apThis, void*, void* apScript, ScriptCompileData* apCompileData) {
			if (apCompileData->strCompilerName.pString && apCompileData->strCompilerName.pString[0] == 'C') {
				apCompileData->eCompilerIndex = strcmp(apCompileData->strCompilerName.pString, "Console") == 0;
			}

			return ThisCall<bool>(0x5AEB90, apThis, apScript, apCompileData);
		}
		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x10059A86 + 1), uint32_t(ScriptCompiler_Compile));
		}

	}

	namespace ModelFixes {

		static NiFixedString strLightFormEDID;

		constexpr uint32_t MAX_SUFFIX_LENGTH = 16;
		constexpr uint32_t MAX_NAME_LENGTH = 32;

		static void __fastcall AppendSuffix(NiAVObject* apObject, const std::string_view& arSuffix) {
			const NiFixedString& rName = apObject->GetName();
			uint32_t uiNameLength = rName.GetLength();
			if (uiNameLength) [[likely]] {
				if (uiNameLength > MAX_NAME_LENGTH)
					uiNameLength = MAX_NAME_LENGTH;

				const uint32_t uiSuffixLength = arSuffix.length();
				uint32_t uiBufferSize = uiNameLength + uiSuffixLength + sizeof(char);

				BSScrap::buffer<char> kTempString(uiBufferSize);
				char* pBuffer = kTempString.data();

				memcpy_s(pBuffer, uiBufferSize, rName.c_str(), uiNameLength);
				pBuffer += uiNameLength;

				uiBufferSize -= uiNameLength;

				memcpy_s(pBuffer, uiBufferSize, arSuffix.data(), uiSuffixLength);
				pBuffer += uiSuffixLength;

				*pBuffer = 0;

				apObject->SetName(kTempString.data());
			}
		}

		static void __fastcall AppendSuffixRecurse(NiAVObject* apObject, const std::string_view& arSuffix) {
			AppendSuffix(apObject, arSuffix);
			if (apObject->IsNode()) [[likely]] {
				NiNode* pNode = static_cast<NiNode*>(apObject);
				for (uint32_t i = 0; i < pNode->GetArrayCount(); ++i) {
					NiAVObject* pChild = pNode->GetAt(i);
					if (pChild) [[likely]]
						AppendSuffixRecurse(pChild, arSuffix);
				}
			}
		}

		static void __fastcall InitLightsRecurse(NiAVObject* apObject, NiAVObject* apRoot) {
			if (apObject->IsNode()) [[likely]] {
				NiNode* pNode = static_cast<NiNode*>(apObject);
				for (uint32_t i = 0; i < pNode->GetArrayCount(); ++i) {
					NiAVObject* pChild = pNode->GetAt(i);
					if (pChild) [[likely]]
						InitLightsRecurse(pChild, apRoot);
				}
			}
			else if (apObject->IsKindOf<NiPointLight>()) {
				NiExtraData* pData = apObject->GetExtraData(strLightFormEDID);
				if (!pData)
					return;

				NiStringExtraData* pStringData = pData->NiDynamicCast<NiStringExtraData>();
				if (pStringData && pStringData->m_kString) [[likely]] {
					TESForm* pForm = TESForm::GetFormByEditorID(pStringData->m_kString);
					if (pForm && pForm->GetFormType() == FORM_TYPE::TESObjectLIGH) [[likely]] {
						NiPointLight* pLight = static_cast<NiPointLight*>(apObject);
						pLight->pLightForm = static_cast<TESObjectLIGH*>(pForm);

						NiAVObject* pIter = pLight;
						while (true) {
							if (pIter->m_uiFlags.GetAndSetBit(29))
								break;

							if (pIter == apRoot)
								break;

							pIter = pIter->GetParent();
						};
					}
				}
				apObject->RemoveExtraData(strLightFormEDID);
			}
		}

		static void __fastcall InitLights(NiAVObject* apObject) {
			InitLightsRecurse(apObject, apObject);
		}

		static NiAVObject* __fastcall DoAttachModel(NiAVObject* apTarget, const char* apCommandString, NiFixedString* apName, NiNode* apRoot) {
			if (!apTarget || !apTarget->IsNode()) [[unlikely]]
				return nullptr;

			NiNode* pTarget = static_cast<NiNode*>(apTarget);

			std::string_view svSuffix(nullptr, 0);
			
			const char* pCommand = apCommandString;

			// Paired with SkinnedAttach code below, you must see it
			bool bSkinnedAttach = false;
			if (pCommand[0] == '&') {
				bSkinnedAttach = true;
				pCommand += 1;
			}

			const char* pPath = pCommand;
			if (pCommand[0] == '*') [[likely]] {
				const char* pSuffix = pCommand + 1;
				const char* pAsterisk = strchr(pSuffix, '*');
				if (pAsterisk) {
					uint32_t uiSuffixLength = (pAsterisk - pCommand) - 1;
					if (uiSuffixLength > MAX_SUFFIX_LENGTH)
						uiSuffixLength = MAX_SUFFIX_LENGTH;
					pPath = pAsterisk + 1;
					svSuffix = { pSuffix, uiSuffixLength };
				}
			}

			NiAVObject* pLoadedObject = ModelLoader::GetSingleton()->LoadFile(pPath);
			if (!pLoadedObject) [[unlikely]]
				return nullptr;

			if (!pLoadedObject->m_uiFlags.GetAndSetBit(30))
				InitLights(pLoadedObject);

			NiAVObject* pCopy = Interface::CopyOrDeepCopyNode(pLoadedObject);
			if (pCopy) [[likely]] {
				pCopy->SetAppCulled(false);
				pCopy->SetLocalRotate(NiMatrix3::IDENTITY);

				if (pCopy->IsFadeNode())
					static_cast<BSFadeNode*>(pCopy)->TurnFadeNodeOn();

				if (bSkinnedAttach)
					BipedAnim::AttachToSkeleton(apRoot, pCopy, nullptr);

				if (svSuffix.length())
					AppendSuffixRecurse(pCopy, svSuffix);

				if (apName && !apName->m_kHandle)
					*apName = pCopy->GetName();

				TESHavokUtilities::RemoveHavokFromSceneGraph(pCopy); 

				pTarget->AttachChild(pCopy, true);

				ScriptUtils::RecurseAddObjectsToPalette(apRoot, pCopy);
				
				if (pCopy->IsNode()) {
					bool bAnim = false;
					bAnim |= TESObjectREFR::AddAddonNodes(static_cast<NiNode*>(pCopy));
					bAnim |= TESObjectREFR::AddMasterParticleAddonNodes(static_cast<NiNode*>(pCopy));
					if (bAnim) {
						NiUpdateData kData(0.f, bAnim);
						pCopy->UpdateProperties();
						pCopy->Update(kData);
					}
				}

				NiUpdateData kData;
				pTarget->UpdateTransformAndBounds(kData);

				pCopy->m_uiFlags.bIsInserted = true;

				if (pCopy->m_uiFlags.GetBit(29)) {
					NiAVObject* pIter = pCopy;
					do {
						pIter = pIter->GetParent();
						if (pIter->m_uiFlags.GetAndSetBit(29))
							break;
					} while (pIter != apRoot);
				}
			}

			return pCopy;
		}

		static void __fastcall DoInsertNode(NiAVObject* apTarget, const char* apCommandString, const char* apTargetName, NiNode* apRoot) {
			if (!apTarget || !apRoot)
				return;

			const NiFixedString strTargetName(apTargetName);

			if (apCommandString[0] == '^') {
				if (apTarget != apRoot) {
					NiAVObject* pRealTarget = apRoot->GetObjectByName(strTargetName);
					if (pRealTarget) {
						if (apTarget->GetParent() != pRealTarget && pRealTarget->IsNode()) {
							static_cast<NiNode*>(pRealTarget)->AttachChild(apTarget, true);
							ScriptUtils::AddObjectToPalette(apRoot, apTarget);
						}
					}
					else {
						NiNode* pNode = NiNode::Create();
						pNode->SetName(strTargetName);
						pNode->m_uiFlags.bIsInserted = true;

						NiNode* pParent = apTarget->GetParent();

						uint32_t uiIndex = 0;
						while (uiIndex < pParent->GetArrayCount()) {
							if (pParent->GetAt(uiIndex) == apTarget)
								break;

							++uiIndex;
						}

						pNode->AttachChild(apTarget, true);

						pParent->SetAt(uiIndex, pNode);

						ScriptUtils::AddObjectToPalette(apRoot, pNode);
					}
				}
			}
			else if (apTarget->IsNode() && !apRoot->GetObjectByName(strTargetName)) {
				NiNode* pNode = NiNode::Create();
				pNode->SetName(strTargetName);
				pNode->m_uiFlags.bIsInserted = true;
				static_cast<NiNode*>(apTarget)->AttachChild(pNode, true);
				ScriptUtils::AddObjectToPalette(apRoot, pNode);
			}
		}

		static void __fastcall SetOjectName(NiObjectNET* apThis, const char* apName) {
			apThis->SetName(apName);
		}

		static void __fastcall DetachChild(NiNode* apThis, void*, NiAVObject* apChild) {
			uint8_t* pEBP = GetParentBasePtr(_AddressOfReturnAddress());
			BOOL bFirstPerson = *reinterpret_cast<BOOL*>(pEBP + 0x4);
			TESObjectREFR* pRef = *reinterpret_cast<TESObjectREFR**>(pEBP + 0x10);

			NiAVObject* pSceneRoot = ScriptUtils::GetReferenceScene(pRef, bFirstPerson);
			DetachObject(pSceneRoot, apChild);
		}

		static void __fastcall DetachObjects(TESObjectREFR* apRef, const char* apName) {
			const NiFixedString strName(apName);
			NiPointer<NiAVObject> spScene = apRef->Get3DVerySimple();
			if (spScene) [[likely]] {
				NiPointer<NiAVObject> spObj = spScene->GetObjectByName(strName);
				if (spObj)
					DetachObject(spScene, spObj);
			}
			if (apRef == PlayerCharacter::GetSingleton()) {
				spScene = static_cast<PlayerCharacter*>(apRef)->Get3D(true);
				NiPointer<NiAVObject> spObj = spScene->GetObjectByName(strName);
				if (spObj)
					DetachObject(spScene, spObj);
			}
		}

		static uint32_t uiReturnAddr;
		static SPEC_NAKED void DetachObjects_Asm() {
			__asm {
				mov     ecx, [esp + 0x34]
				call	DetachObjects
				jmp		uiReturnAddr
			}
		}

		static NiAVObject* __fastcall FindObjectRef(TESObjectREFR* apRef, const char* apObjectName) {
			const NiAVObject* pRoot = apRef->Get3D();
			if (!pRoot || !apObjectName || !apObjectName[0]) [[unlikely]]
				return nullptr;

			return pRoot->GetObjectByName(apObjectName);
		}

		static NiNode* __fastcall FindNodeRef(TESObjectREFR* apRef, const char* apObjectName) {
			NiAVObject* pObject = FindObjectRef(apRef, apObjectName);
			return pObject ? pObject->IsNode() : nullptr;
		}

		static NiAVObject* __fastcall FindObject(NiAVObject* apObject, const char* apObjectName) {
			if (!apObjectName || apObjectName[0] == 0) [[unlikely]]
				return nullptr;

			const NiFixedString strName(apObjectName);
			if (strName.GetRefCount() <= 1) [[unlikely]]
				return nullptr;

			if (apObject->m_kName == strName)
				return apObject;

			return apObject->GetObjectByName(strName);
		}

		static NiAVObject* __fastcall FindObjectSimple(NiAVObject* apObject, const char* apObjectName) {
			return apObject->GetObjectByName(apObjectName);
		}

		namespace SkinnedAttach {

			// Using & as a skinned attach indicator
			// See the DoAttachModel code above (oh no, recursive comment jumps)

			static uint32_t uiSuffixHandlingAddr = 0x1002BDBE;
			static uint32_t uiCopyPathAddr = 0x1002BDD1;
			static SPEC_NAKED void SkinnedSupport_Asm() {
				__asm {
					cmp     cl, '&'
					jnz		CONTINUE_CHECK

					inc		eax				// Shift the string to the next character
					mov		ecx, [eax]		// Load the current character (crazy)

					CONTINUE_CHECK:
					cmp		cl, '*'
					jz		HANDLE_SUFFIX

					jmp		uiCopyPathAddr

					HANDLE_SUFFIX:
					jmp		uiSuffixHandlingAddr
				}
			}

			static void InitHooks() {
				HookUtils::SafeWrite8(JIPUtils::GetAddress(0x1002BDBE) + 1, 0x48);
				HookUtils::WriteRelJump(JIPUtils::GetAddress(0x1002BDB9), SkinnedSupport_Asm);
				uiSuffixHandlingAddr = JIPUtils::GetAddress(0x1002BDBE);
				uiCopyPathAddr = JIPUtils::GetAddress(0x1002BDD1);
			}
		}

		static void InitHooks() {
			SkinnedAttach::InitHooks();

			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10003E50), SetOjectName);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x1000A020), DoAttachModel);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10009DA0), DoInsertNode);

			uiReturnAddr = JIPUtils::GetAddress(0x1002C26B);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x1002C228), DetachObjects_Asm);
			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x1002D39B), DetachChild, 6);

			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10009A40), InitLights);

			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10058CB0), FindObjectRef);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10058CF0), FindNodeRef);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x100040E0), FindObject);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10004080), FindObjectSimple);
		}

		static void InitStrings() {
			strLightFormEDID = "LIGH_EDID";
		}

	}

	namespace NotifyDurationFix {
		// This was painful
		static constexpr uint32_t uiDefaultTimes[] = {
			0x4825C5,
			0x482619,
			0x4C5623,
			0x4CB8FC,
			0x4CEBDE,
			0x4CEC34,
			0x4CF14E,
			0x4CF1A7,
			0x4CF57B,
			0x4CF5D4,
			0x4CF7FB,
			0x4CF854,
			0x4CFB15,
			0x4CFB6E,
			0x4FEEE8,
			0x5013FD,
			0x501492,
			0x5016E8,
			0x508C7F,
			0x508D1F,
			0x509693,
			0x5096EB,
			0x50973C,
			0x509789,
			0x5097C7,
			0x509809,
			0x5150C6,
			0x5151CD,
			0x516F92,
			0x517063,
			0x51814E,
			0x518367,
			0x51853B,
			0x5185FF,
			0x5732E2,
			0x573449,
			0x5B5236,
			0x5B5285,
			0x5C1E86,
			0x5C86FD,
			0x5CDD75,
			0x5D0266,
			0x5D0473,
			0x5F5D34,
			0x5F5EE2,
			0x5F62DE,
			0x5F648C,
			0x5FA5D1,
			0x5FA687,
			0x5FA911,
			0x607BAD,
			0x607C63,
			0x60822D,
			0x608D3A,
			0x615845,
			0x61593C,
			0x615B09,
			0x615BF4,
			0x615DF6,
			0x615EFB,
			0x6160FA,
			0x6161F3,
			0x678442,
			0x702009,
			0x70E558,
			0x70E59C,
			0x7289B8,
			0x73380F,
			0x7338CB,
			0x73398D,
			0x733A48,
			0x7351AD,
			0x7352C7,
			0x737D32,
			0x7410FD,
			0x75739C,
			0x758295,
			0x75DE47,
			0x75E1A6,
			0x780506,
			0x780567,
			0x780849,
			0x7809B3,
			0x780A01,
			0x780A3D,
			0x780A8D,
			0x780AD5,
			0x780E83,
			0x780ED4,
			0x781C7F,
			0x781CEC,
			0x78DBEB,
			0x78EEB3,
			0x790160,
			0x790487,
			0x7981F4,
			0x7BBFEF,
			0x7BC0AB,
			0x7BC16A,
			0x7BC225,
			0x7BD714,
			0x7BD82E,
			0x7BEC27,
			0x7C0AFC,
			0x7C0C7B,
			0x7C0D37,
			0x7C0DF9,
			0x7C0EB4,
			0x7C18C2,
			0x7C2EDE,
			0x7C2FF8,
			0x7C3FC5,
			0x8159F6,
			0x823F58,
			0x825165,
			0x82BFC7,
			0x833E7B,
			0x834151,
			0x85045C,
			0x85057D,
			0x8505E2,
			0x8509AA,
			0x8509FA,
			0x856D21,
			0x878E46,
			0x88C914,
			0x88C969,
			0x88CB00,
			0x88CBE6,
			0x88CDB8,
			0x88CF98,
			0x88D1EC,
			0x88D840,
			0x891680, // The only ones with 4s duration instead of 2s
			0x8916C7, // The only ones with 4s duration instead of 2s
			0x891A9A, // The only ones with 4s duration instead of 2s
			0x8929F2,
			0x89AD83,
			0x89E0A9,
			0x8BA3AF,
			0x8C1E19,
			0x8C35CE,
			0x8C54E3,
			0x8C5523,
			0x8C557F,
			0x8C55BF,
			0x8C5771,
			0x8C57B1,
			0x8C580D,
			0x8C584D,
			0x8C59F1,
			0x8C5A31,
			0x8C5A8D,
			0x8C5ACD,
			0x8C5C71,
			0x8C5CB1,
			0x8C5D0D,
			0x8C5D4D,
			0x93D6C3,
			0x93D742,
			0x93D862,
			0x93D8CC,
			0x93D966,
			0x93D9F4,
			0x93DA50,
			0x93DB04,
			0x9423C6,
			0x942402,
			0x942462,
			0x9424AF,
			0x94250A,
			0x942562,
			0x9425A0,
			0x94260A,
			0x94264C,
			0x94DC08,
			0x94DD34,
			0x94FDEB,
			0x94FE1B,
			0x94FEEC,
			0x94FF1C,
			0x9627C2,
			0x966B38,
			0x969FC3,
			0x969FFF,
			0x96A05F,
			0x96A0AC,
			0x96A107,
			0x96A15F,
			0x96A19D,
			0x96A1FE,
			0x96A240,
		};

		static void InitHooks() {
			const uint32_t uiJIPMessageDurationAddr = JIPUtils::GetAddress(0x1006A1B4);
			for (uint32_t uiAddress : uiDefaultTimes)
				HookUtils::SafeWrite32(uiAddress + 2, uiJIPMessageDurationAddr);

			HookUtils::SafeWriteBuf(0x70535C, "\x51\xD9\x45\x18\xD9\x1C\x24");
		}
	}

	namespace CloseActiveMenuFix {
		static void InitHooks() {
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x1003B87B + 1), 0x7A);
		}
	}

	namespace FireWeaponFix {

		static thread_local bool bScriptedCall = false;
		static uint32_t uiDoFireWeaponAddr = 0;

		STACK_FRAME_OPT_ENABLE

		static void __fastcall DoFireWeaponExWrapper(Actor* apActor, void*, TESObjectWEAP* apWeapon) {
			bScriptedCall = true;
			FastCall(uiDoFireWeaponAddr, apActor, nullptr, apWeapon);
			bScriptedCall = false;
		}

		static HookUtils::VirtCallDetour kDetour;
		class ActorEx : public Actor {
		public:
			CombatController* GetCombatControllerEx() {
				CombatController* pController;
				if (kDetour)
					pController = ThisCall<CombatController*>(kDetour, this);
				else
					pController = GetCombatController();

				if (bScriptedCall && pController && !pController->combatProcedure1)
					return nullptr;

				return pController;
			}
		};

		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			uiDoFireWeaponAddr = JIPUtils::GetAddress(0x1001B6F0);
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x1001B827) + 4, uint32_t(DoFireWeaponExWrapper));

			kDetour.ReplaceVirtualCall(0x523B3F, &ActorEx::GetCombatControllerEx, 8);
		}

	}

	namespace ItemDescriptionFixFix {

		STACK_FRAME_OPT_ENABLE
		static const char* __fastcall ConstructItemEntryNameHookFix(TESBoundObject* apObject, uint32_t* arLength) {
			*arLength = 0;
			const TESFullName* pFullName = DYNAMIC_CAST(apObject, TESBoundObject, TESFullName);
			if (!pFullName)
				return nullptr;

			const char* pString = pFullName->c_str();
			if (!pString || pString[0] == '\0')
				return nullptr;

			*arLength = pFullName->GetFullNameLength();
			return pString;
		}
		STACK_FRAME_OPT_RESET

		static uint32_t uiFailAddr = 0;
		static uint32_t uiSuccessAddr = 0;

		static SPEC_NAKED void ConstructItemEntryNameHookFix_Asm() {
			__asm {
				sub		esp, 4
				mov		edx, esp
				mov		ecx, eax
				call	ConstructItemEntryNameHookFix
				mov		edx, dword ptr[esp]
				add		esp, 4
				test	eax, eax
				jz		EXIT // If null, exit
				mov		ecx, edx
				jmp		uiSuccessAddr
			EXIT:
				jmp		uiFailAddr
			}
		}

		static void InitHooks() {
			uiFailAddr		= JIPUtils::GetAddress(0x1000DF10);
			uiSuccessAddr	= JIPUtils::GetAddress(0x1000DECA);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x1000DEC2), ConstructItemEntryNameHookFix_Asm);
			HookUtils::SafeWriteBuf(JIPUtils::GetAddress(0x1000DECC), "\x8D\x30\x90"); // Patch to use string from EAX instead of EAX+0x34
		}
	}

	namespace UpdateDataFix {
		// This one is personal - my mistake for making it a global... sorry Jazz

		STACK_FRAME_OPT_ENABLE
		class Hook {
		public:
			void UpdateDownwardPass(NiUpdateData& arData, uint32_t auiFlags) {
				NiUpdateData kData;
				reinterpret_cast<NiAVObject*>(this)->UpdateDownwardPass(kData, auiFlags);
			}

			void UpdateTransformAndBounds(NiUpdateData& arData) {
				NiUpdateData kData;
				reinterpret_cast<NiAVObject*>(this)->UpdateTransformAndBounds(kData);
			}

			void Update(NiUpdateData& arUpdateData) {
				NiUpdateData kData;
				reinterpret_cast<NiTimeController*>(this)->Update(kData);
			}
		};
		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x1000A09A), &Hook::UpdateTransformAndBounds, 6);
			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x10019C7A), &Hook::UpdateDownwardPass, 6);

			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x1002AE08), &Hook::UpdateDownwardPass, 6);
			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x1002B07A), &Hook::UpdateDownwardPass, 6);
			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x1002B18A), &Hook::UpdateDownwardPass, 6);

			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x1002CE4D), &Hook::Update, 6);

			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x1005887C), &Hook::UpdateDownwardPass, 7);
			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x10058927), &Hook::UpdateDownwardPass, 7);
			HookUtils::ReplaceVirtualCall(JIPUtils::GetAddress(0x10058A7E), &Hook::UpdateDownwardPass, 7);

			HookUtils::ReplaceVirtualFunc(JIPUtils::GetAddress(0x100280FE + 1), &Hook::UpdateDownwardPass);
		}
	}

	namespace EarlyFixedStrings {

		static uint32_t uiFoundStringAddr = 0x1000CE06;
		static uint32_t uiNewStringAddr = 0x1000CDDB;

		static int32_t __fastcall StrCmp(const char* a, const char* b) {
			return strcmp(a, b);
		}

		static SPEC_NAKED void CompareFix_Asm() {
			__asm {
				START:
				cmp		[eax + 4], esi
				jnz		CONTINUE
				push	eax
				mov		edx, [ebp + 8]
				mov		ecx, [eax + 8]
				cmp		ecx, edx
				jnz		FULL_COMPARE
				pop		eax
				jmp		MATCH
				FULL_COMPARE:
				call	StrCmp
				test	eax, eax
				pop		eax
				jnz		CONTINUE
				MATCH:
				jmp		uiFoundStringAddr
				CONTINUE:
				mov		eax, [eax]
				test	eax, eax
				jnz		START
				jmp		uiNewStringAddr
			}
		}

		static void* __fastcall StaticAlloc(size_t aSize) {
			MEMORY_CONTEXT(MC_STATIC_VARS);
			return BSMemory::malloc(aSize);
		}

		static void InitHooks() {
			// Replaced by us now - see FixedStringsRework.cpp
#if 0
			uiFoundStringAddr = JIPUtils::GetAddress(0x1000CE06);
			uiNewStringAddr = JIPUtils::GetAddress(0x1000CDDB);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x1000CDD0), CompareFix_Asm);
			HookUtils::SafeWrite8(0xA5B630, 0xC3);
			HookUtils::WriteRelJump(0xA5B690, JIPUtils::GetAddress(0x1000CE20));
			HookUtils::WriteRelJump(0xA5B460, JIPUtils::GetAddress(0x1000CEA0));
			HookUtils::PatchMemoryNopRange(JIPUtils::GetAddress(0x10012260), JIPUtils::GetAddress(0x1001228D));

			HookUtils::WriteRelJump(uint32_t(CompareFix_Asm) + 0x1D, uiFoundStringAddr);
			HookUtils::WriteRelJump(uint32_t(CompareFix_Asm) + 0x29, uiNewStringAddr);

			constexpr uint32_t BUCKET_SIZE = 4;
			constexpr uint32_t NEW_BUCKET_COUNT = 8192;

			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x1000CD8E) + 1, NEW_BUCKET_COUNT * BUCKET_SIZE);
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x1000CD9A) + 1, NEW_BUCKET_COUNT);
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x1000CDBD) + 2, NEW_BUCKET_COUNT - 1);

			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x1000CEB4) + 2, NEW_BUCKET_COUNT * BUCKET_SIZE);

			HookUtils::ReplaceCall(JIPUtils::GetAddress(0x1000CD93), StaticAlloc);
#endif
		}
	}

	namespace PerkEntryFix {
		static void InitHooks() {
			HookUtils::PatchMemoryNop(JIPUtils::GetAddress(0x1000F3F3), 6);
		}
	}

	namespace CopyFaceGenFromFix {

		static pfnScriptExecute_t CopyFaceGenFrom = nullptr;

		STACK_FRAME_OPT_ENABLE
		static SCRIPT_FN_EXECUTE(CopyFaceGenFrom) {
			const bool bLoadFaceGenHeadEGTFilesOrg = *reinterpret_cast<bool*>(0x11D5AE0);
			const bool bResult = CopyFaceGenFrom(PASS_COMMAND_ARGS);
			*reinterpret_cast<bool*>(0x11D5AE0) = bLoadFaceGenHeadEGTFilesOrg;
			return bResult;
		}
		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kCopyFaceGenFrom));
			if (pInfo) {
				CopyFaceGenFrom = pInfo->pfnExecute;
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(CopyFaceGenFrom);
			}
		}
	}

	namespace SoundSourceFileFix {
		static pfnScriptExecute_t SetSoundSourceFile = nullptr;

		static SCRIPT_FN_EXECUTE(SetSoundSourceFile) {
			TESSound* pSound = nullptr;
			char cPath[1024];
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &pSound, &cPath) && pSound)
				pSound->SetSoundFile(cPath);
			return true;
		}

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSetSoundSourceFile));
			if (pInfo) {
				SetSoundSourceFile = pInfo->pfnExecute;
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(SetSoundSourceFile);
			}
		}

	}

	namespace ModelReloadFix {

		static uint32_t uiWeaponHasScope = 0;

		static SPEC_NOINLINE void __fastcall DetachBiped(BipedAnim* apBiped, BIPED_OBJECT aeObject) {
			NiPointer<NiAVObject> spNode = apBiped->kObjects[aeObject].pPartClone;
			// Should not be doing this, since the command can run while rendering/3D updates happen on other threads
			// If so, RemovePart/RemoveWeapon will queue the detach and cleanup, but we need the model to be detached *right now*
			// By detaching here, we allow the game to only queue the cleanup, partial success I guess
			// Handling it properly would break backwards compatibility with exisitng ReloadEquippedModels users, as we can't queue actions
			if (spNode && spNode->GetParent())
				spNode->GetParent()->DetachChild(spNode);

			if (aeObject == BIPED_OBJECT::WEAPON)
				apBiped->RemoveBipedWeapon();
			else
				apBiped->RemovePart(aeObject, true);
		}

		static SCRIPT_FN_EXECUTE(ReloadEquippedModels) {
			const TESMain* pMain = TESMain::GetSingleton();
			if (pMain->bIsFlyCam && pMain->bFreezeTime)
				return true;

			constexpr uint32_t uiDisallowedFlags = TESForm::FormFlags::STILL_LOADING | TESForm::FormFlags::DELETED | TESForm::FormFlags::DISABLED;
			if (apCallerRef->uiFormFlags.Get(uiDisallowedFlags) || !apCallerRef->IsCharacter())
				return true;

			Actor* pActor = static_cast<Actor*>(apCallerRef);
			BaseProcess* pProcess = pActor->GetCurrentAIProcess();
			if (!pProcess || pProcess->GetProcessLevel() != PROCESS_TYPE::HIGH)
				return true;

			const NiAVObject* pRoot = apCallerRef->Get3DVerySimple();
			BipedAnim* pBiped = apCallerRef->GetBiped();
			if (!pRoot || !pBiped)
				return true;

			int32_t iTargetObject = BIPED_OBJECT::NONE;
			if (apScriptData[arOffset - 2] && apScriptData[arOffset]) {
				int32_t iArgSlot;
				if (!ExtractArgsEx(EXTRACT_ARGS_EX, &iArgSlot))
					return true;

				iTargetObject = iArgSlot;
			}

			if (iTargetObject != BIPED_OBJECT::PIPBOY && iTargetObject < BIPED_OBJECT::COUNT) {
				Bitfield32 uiValidParts = 0xFFFFFFBF;
				if (iTargetObject >= 0)
					uiValidParts = (1u << iTargetObject) & 0xFFFFFFBF;

				const bool bPlayer = pActor == PlayerCharacter::GetSingleton();
				const bool bIronSights = pActor->GetIronSights();
				const bool bWeaponDrawn = pProcess->GetWeaponDrawn();
				NiFixedString strIronSightNodeName;

				if (bPlayer) {
					PlayerCharacter* pPlayer = static_cast<PlayerCharacter*>(pActor);

					if (bIronSights && pPlayer->pIronSightNode)
						strIronSightNodeName = pPlayer->pIronSightNode->GetName();

					BipedAnim* pBiped1st = pPlayer->GetBiped(true);
					BipedAnim* pBiped3rd = pPlayer->GetBiped(false);
					for (uint32_t i = 0; i < BIPED_OBJECT::COUNT; i++) {
						if (uiValidParts.GetBit(i)) {
							DetachBiped(pBiped1st, BIPED_OBJECT(i));
							DetachBiped(pBiped3rd, BIPED_OBJECT(i));
						}
					}
				}
				else {
					for (uint32_t i = 0; i < BIPED_OBJECT::COUNT; i++) {
						if (uiValidParts.GetBit(i)) {
							DetachBiped(pBiped, BIPED_OBJECT(i));
						}
					}
				}

				apCallerRef->ReplaceModel();

				if (bPlayer) {
					if (uiValidParts.GetBit(BIPED_OBJECT::WEAPON)) {
						TESObjectWEAP* pWeapon = pBiped->kObjects[BIPED_OBJECT::WEAPON].pWeapon;
						Interface::ClearGunScope();
						if (pWeapon && ThisCall<bool>(uiWeaponHasScope, pActor)) {
							const bool bScopeVisible = HUDMainMenu::GetSingleton()->bScopeVisible;
							Interface::InitGunScope(pWeapon->GetScopeModel());
							Interface::SetGunScopeVisible(bScopeVisible);
						}
					}

					PlayerCharacter* pPlayer = static_cast<PlayerCharacter*>(pActor);

					if (strIronSightNodeName)
						pPlayer->pIronSightNode = static_cast<NiNode*>(pPlayer->Get3D(true)->GetObjectByName(strIronSightNodeName));

					Animation* pAnim1st = pPlayer->GetAnimation(true);
					Animation* pAnim3rd = pPlayer->GetAnimation(false);

					if (bWeaponDrawn && pAnim1st->GetCurrentSequence(ANIM_GROUP_SECTION::WEAPON))
						pAnim1st->BlendOut(ANIM_GROUP_SECTION::WEAPON, bIronSights);
					if (bWeaponDrawn && pAnim3rd->GetCurrentSequence(ANIM_GROUP_SECTION::WEAPON))
						pAnim3rd->BlendOut(ANIM_GROUP_SECTION::WEAPON, bIronSights);

					pAnim1st->ReloadTargets(true);
					pAnim3rd->ReloadTargets(false);
				}
				else {
					Animation* pAnim = pActor->GetAnimation();

					if (bWeaponDrawn && pAnim->GetCurrentSequence(ANIM_GROUP_SECTION::WEAPON))
						pAnim->BlendOut(ANIM_GROUP_SECTION::WEAPON, bIronSights);
					pActor->ReloadTargets(false);
				}
			
				BSShaderManager::GetShadowSceneNode(0)->AddObject(pActor->Get3D());
			}
			return true;
		}

		static void InitHooks() {
			uiWeaponHasScope = JIPUtils::GetAddress(0x10058F10);
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kReloadEquippedModels));
			if (pInfo) {
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(ReloadEquippedModels);
			}
		}
	}

	namespace WeaponModEffectsFix {
		static void InitHooks() {
			HookUtils::PatchMemoryNop(JIPUtils::GetAddress(0x1003DA30), 5);
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x1003DA2B + 2), 0xF);
		}
	}

	namespace OnMenuClickFix {

		static inline Tile* const INVALID_TILE = reinterpret_cast<Tile*>(-1);
		static Tile* pClickedTile = INVALID_TILE;
		static uint32_t uiMenuHandleClickHook = 0;
		static char cEmptyBuffer[4] = { 0 };

		STACK_FRAME_OPT_ENABLE
		static void __fastcall MenuHandleClickHookDetour(void* apMenu, void* edx, uint32_t auiTileID, Tile* apTile) {
			pClickedTile = apTile;
			FastCall(uiMenuHandleClickHook, apMenu, edx, auiTileID, apTile);
		}
		STACK_FRAME_OPT_RESET

		STACK_FRAME_OPT_DISABLE
		static bool __cdecl CallFunctionAlt(Script* apScript, TESObjectREFR* apRef, uint8_t aucArgCount, uint32_t auiMenuID, uint32_t auiTileID, const char* apTileString) {
			uint8_t* pEBP = GetParentBasePtr(_AddressOfReturnAddress());
			if (pClickedTile == INVALID_TILE) {
				const char* pTilePath = reinterpret_cast<const char*>(pEBP - 0x94);
				char cErrorBuffer[512];
				our_snprintf(cErrorBuffer, sizeof(cErrorBuffer), "Error! \"%s\" has been unloaded while being processed by OnClickMenuHandler. Do NOT do this!", pTilePath);
				_MESSAGE(cErrorBuffer);
				MenuConsole::GetSingleton()->Print(cErrorBuffer);
				*reinterpret_cast<DWORD*>(pEBP + 0xC) = 0;
				return false;
			}
			else if (pClickedTile) {
				return g_scriptInterface->CallFunctionAlt(apScript, apRef, aucArgCount, auiMenuID, auiTileID, pClickedTile->GetName());
			}
			else {
				return g_scriptInterface->CallFunctionAlt(apScript, apRef, aucArgCount, auiMenuID, auiTileID, cEmptyBuffer);
			}
		}
		STACK_FRAME_OPT_RESET

		static HookUtils::CallDetour kRemoveTileFromUpdateList;
		STACK_FRAME_OPT_ENABLE
		class Hook {
		public:
			void CleanupTile(Tile* apTile) {
				if (pClickedTile == apTile)
					pClickedTile = INVALID_TILE;

				ThisCall(kRemoveTileFromUpdateList, this, apTile);
			}
		};
		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			uiMenuHandleClickHook = JIPUtils::GetAddress(0x10008570);
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x10039C8A) + 1, uint32_t(MenuHandleClickHookDetour));
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x1003A008) + 1, uint32_t(MenuHandleClickHookDetour));

			HookUtils::SafeWriteBuf(JIPUtils::GetAddress(0x10008683), "\x6A\x00\x90");
			HookUtils::PatchMemoryNop(JIPUtils::GetAddress(0x10008693), 6);
			HookUtils::WriteRelCall(JIPUtils::GetAddress(0x10008693), CallFunctionAlt);

			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x1000872F), JIPUtils::GetAddress(0x1000873B));
			HookUtils::PatchMemoryNop(JIPUtils::GetAddress(0x10008791), 6);
			HookUtils::WriteRelCall(JIPUtils::GetAddress(0x10008791), CallFunctionAlt);

			kRemoveTileFromUpdateList.ReplaceCall(0x706C98, &Hook::CleanupTile);
		}
	}

	namespace GetMenuItemListRefsFix {

		STACK_FRAME_OPT_ENABLE
		static uint32_t __fastcall GetTileIndex(Tile* apTile) {
			const Tile* pParent = apTile->GetParent();
			if (pParent) [[likely]] {
				auto kIter = pParent->kChildren.GetHeadPos();
				uint32_t uiIndex = 0;
				while (kIter) {
					const Tile* pChild = pParent->kChildren.GetNext(kIter);
					if (pChild == apTile)
						return uiIndex;
					++uiIndex;
				}
			}
			return 0;
		}
		STACK_FRAME_OPT_RESET

		static uint32_t uiReturnAddr;
		static SPEC_NAKED void GetTileIndex_Asm() {
			__asm {
				// Store SetElement ptr
				mov		[esp + 0x1C], edi

				// Our code - ECX now contains the tile
				mov     ecx, [ecx]
				push	eax
				push	edx
				call	GetTileIndex
				mov		edi, eax
				pop		edx
				pop		eax

				// Get Item
				mov     ecx, [eax]

				jmp		uiReturnAddr
			}
		}

		void InitHooks() {
			uiReturnAddr = JIPUtils::GetAddress(0x1003BD6C);
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x1003BD5A) + 1, 0x3D); // Change reg to EDI
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x1003BDB1), 0x90);
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x1003BD58) + 1, 0x58);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x1003BD66), GetTileIndex_Asm);
		}
	}

	namespace WaterRenderFix {

		constexpr float WATER_OPACITY = 0.8f;
		constexpr float WATER_REFLECTIVITY = 0.3f;

		constexpr inline AddressPtr<NiPointer<BSRenderedTexture>, 0x11C7C2C> spSkyReflectionMap;

		STACK_FRAME_OPT_ENABLE

		// Greetings from Real Time Reflections
		class JIPCullingProcess : public CustomClass<BSCullingProcess> {
		private:
			struct WaterShaderEntry {
				bool							bLOD;
				bool							bDepth;
				bool							bReflect;
				bool							bRefract;
				float							fWaterReflectivityAmt;
				float							fWaterOpacity;
				NiPointer<BSRenderedTexture>	spReflectionTexture;
			};

			BSScrap::unordered_map<WaterShaderProperty*, WaterShaderEntry> kWaterShaderProps;

			bool __fastcall DowngradeWaterShader(WaterShaderProperty* apWaterShaderProp) {
				if (apWaterShaderProp->bDisplacement)
					return false;

				WaterShaderEntry kExistingEntry;
				auto kIter = kWaterShaderProps.find(apWaterShaderProp);
				if (kIter != kWaterShaderProps.end()) {
					return true;
				}

				WaterShaderEntry kEntry;
				kEntry.bDepth = apWaterShaderProp->bDepth;
				kEntry.bReflect = apWaterShaderProp->bReflections;
				kEntry.bRefract = apWaterShaderProp->bRefractions;
				kEntry.fWaterReflectivityAmt = apWaterShaderProp->kVarAmounts.fWaterReflectivityAmt;
				kEntry.fWaterOpacity = apWaterShaderProp->kVarAmounts.fWaterOpacity;
				kEntry.spReflectionTexture = apWaterShaderProp->spReflectionMap;

				apWaterShaderProp->bDepth = false;
				apWaterShaderProp->bRefractions = false;
				apWaterShaderProp->kVarAmounts.fWaterReflectivityAmt = WATER_REFLECTIVITY;
				apWaterShaderProp->kVarAmounts.fWaterOpacity = WATER_OPACITY;
				if (!TES::GetSingleton()->GetInterior() && spSkyReflectionMap.Get()) {
					if (apWaterShaderProp->bReflections) {
						apWaterShaderProp->spReflectionMap = spSkyReflectionMap.Get();
					}
				}
				else {
					apWaterShaderProp->bReflections = false;
				}

				apWaterShaderProp->ClearRenderPasses();

				kWaterShaderProps.insert({ apWaterShaderProp, kEntry });
				return true;
			}

			void __fastcall RestoreWaterShaders() {
				for (auto& rItem : kWaterShaderProps) {
					WaterShaderProperty* pKey = rItem.first;
					WaterShaderEntry& rEntry = rItem.second;
					if (pKey) {
						pKey->bDepth = rEntry.bDepth;
						pKey->bReflections = rEntry.bReflect;
						pKey->bRefractions = rEntry.bRefract;
						pKey->kVarAmounts.fWaterReflectivityAmt = rEntry.fWaterReflectivityAmt;
						pKey->kVarAmounts.fWaterOpacity = rEntry.fWaterOpacity;
						pKey->spReflectionMap = rEntry.spReflectionTexture;

						pKey->ClearRenderPasses();
					}
				}
			}

			void _Append(NiGeometry* apGeom) {
				BSShaderProperty* pShaderProp = apGeom->GetShadeProperty<BSShaderProperty>();
				if (pShaderProp->iShader == 17) {
					if (!DowngradeWaterShader(static_cast<WaterShaderProperty*>(pShaderProp)))
						return;
				}

				spAccumulator->RegisterObject(apGeom);
			}

		public:
			void __fastcall Initialize() {
				BuildVTable<BSCullingProcess, 20>(
					{
						{ 19, &JIPCullingProcess::_Append }
					},
					0x101E2EC
				);

				new (&kWaterShaderProps) BSScrap::unordered_map<WaterShaderProperty*, WaterShaderEntry>();
			}

			void __fastcall Destroy() {
				RestoreWaterShaders();
				kWaterShaderProps.~unordered_map();
			}
		};

		static void __fastcall RenderWater(void* apWaterManager, NiCamera* apCamera) {
			if (TES::GetSingleton()->GetInterior())
				return;

			BSShaderAccumulator* pAccum = TESMain::GetSingleton()->spDrawWorldAccum;
			if (pAccum->bCellHasWater && !pAccum->bIsUnderwater) {
				ThisCall(0x4EAF80, apWaterManager, apCamera);
				ThisCall(0x4EBBE0, apWaterManager);
			}
		}

		static void __cdecl AccumulateScene(NiCamera* apCamera, NiNode* apNode, BSCullingProcess* apCullingProcess) {
			BSShaderAccumulator* pAccum = TESMain::GetSingleton()->spDrawWorldAccum;
			BSShaderAccumulator* pCullingAccum = static_cast<BSShaderAccumulator*>(apCullingProcess->GetAccumulator());
			pCullingAccum->bCellHasWater = pAccum->bCellHasWater;
			pCullingAccum->bIsUnderwater = pAccum->bIsUnderwater;
			pCullingAccum->iCurrentWaterHeight = pAccum->iCurrentWaterHeight;

			if (pAccum->bCellHasWater) {
				StackObject<JIPCullingProcess, 0x4A0EB0, 0x4A0F60> kCullingProcess(nullptr);
				kCullingProcess->m_pkCamera = apCullingProcess->m_pkCamera;
				kCullingProcess->eCullMode = apCullingProcess->eCullMode;
				kCullingProcess->spAccumulator = apCullingProcess->spAccumulator;
				kCullingProcess->Initialize();
				BSShaderUtil::AccumulateScene(apCamera, apNode, &kCullingProcess.Get());
				BSShaderUtil::RenderScene(apCamera, pCullingAccum);
				kCullingProcess->Destroy();
			}
			else {
				BSShaderUtil::AccumulateScene(apCamera, apNode, apCullingProcess);
				BSShaderUtil::RenderScene(apCamera, pCullingAccum);
			}
		}

		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x10004963) + 1, uint32_t(AccumulateScene));
			HookUtils::ReplaceCall(JIPUtils::GetAddress(0x1002D27D), RenderWater);
			HookUtils::PatchMemoryNop(JIPUtils::GetAddress(0x10004976), 2);
		}
	}

	namespace GetSelectedItemRefFix {

		static uint32_t uiReturnAddr;
		static SPEC_NAKED void GetBarterRef_Asm() {
			__asm {
				test	eax, eax
				jz		NO_MERCHANT_CONTAINER

				mov     edx, [eax + 0xC]
				jmp		EXIT

				NO_MERCHANT_CONTAINER:
				mov     edx, dword ptr ds : [0x11D8FA4]
				mov     edx, [edx + 0x80]

			EXIT:
				jmp		uiReturnAddr
			}
		}

		static void InitHooks() {
			uiReturnAddr = JIPUtils::GetAddress(0x10038FA2);
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10038F4A), GetBarterRef_Asm);
		}
	}

	namespace Update3DTweak {

		static void InitHooks() {
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x1005825F) + 1, 0); // Change priority to critical
		}
	}

	namespace AddItemAltNoCond {

		static uint32_t uiSetItemHealthAddr;
		STACK_FRAME_OPT_ENABLE
		static void __fastcall SetItemHealth(TESContainer* apContainer, float afHealth) {
			if (afHealth >= 0.f)
				FastCall(uiSetItemHealthAddr, apContainer, afHealth);
		}
		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			uiSetItemHealthAddr = JIPUtils::GetAddress(0x1000D520);
			HookUtils::ReplaceCall(JIPUtils::GetAddress(0x10058476), SetItemHealth);
		}
	}

	namespace SetHotkeyItemRefFix {

		static uint32_t uiJIPCreateExtraDataAddr;
		class JIPInventoryRef : public InventoryRef {
		public:
			ExtraDataList* CreateExtraData() {
				return ThisCall<ExtraDataList*>(uiJIPCreateExtraDataAddr, this);
			}
		};

		static SCRIPT_FN_EXECUTE(GetHotkeyItemRef) {
			int32_t iHotkey = 0;
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &iHotkey) && iHotkey > 0) {
				const int32_t iCorrectedHotKey = iHotkey - 1;
				const InventoryChanges* pInvChanges = InventoryChanges::GetInventoryChanges(PlayerCharacter::GetSingleton());
				if (pInvChanges) {
					ClonedItemChange* pHotkeyItem = pInvChanges->GetHotkeyItem(iCorrectedHotKey);
					if (pHotkeyItem) {
						ExtraDataList* pExtraList = pHotkeyItem->pExtraLists ? pHotkeyItem->pExtraLists->GetItem() : nullptr;
						TESObjectREFR* pInvRef = InventoryRefCreateEntry(PlayerCharacter::GetSingleton(), pHotkeyItem->pObject, pHotkeyItem->iNumber, pExtraList);
						if (pInvRef)
							arResult.SetForm(pInvRef);
					}
					delete pHotkeyItem;
				}
			}
			return true;
		}

		static SCRIPT_FN_EXECUTE(SetHotkeyItemRef) {
            int32_t iHotkey = 0;
            if (ExtractArgsEx(EXTRACT_ARGS_EX, &iHotkey) && iHotkey > 0) {
                InventoryRef* pInvRef = InventoryRefGetForID(apCallerRef->GetFormID());
                if (!pInvRef || pInvRef->pContainerRef != PlayerCharacter::GetSingleton())
                    return true;

                if (!pInvRef->pForm)
                    return true;

                const FORM_TYPE eFormType = pInvRef->pForm->GetFormType();
                if (eFormType != FORM_TYPE::TESObjectARMO && eFormType != FORM_TYPE::TESObjectWEAP && eFormType != FORM_TYPE::AlchemyItem && eFormType != FORM_TYPE::TESObjectBOOK)
                    return true;

                const int32_t iCorrectedHotKey = iHotkey - 1;

                InventoryChanges* pInvChanges = InventoryChanges::GetOrAddInventoryChanges(PlayerCharacter::GetSingleton());
                if (pInvChanges) {
                    ItemChange* pHotkeyItem = pInvChanges->GetHotkeyItem(iCorrectedHotKey);
                    if (pHotkeyItem)
                        pInvChanges->RemoveHotkeyItem(pHotkeyItem, iCorrectedHotKey);

                    ExtraDataList* pExtraList = pInvRef->pItemChange->pExtraLists ? pInvRef->pItemChange->pExtraLists->GetItem() : static_cast<JIPInventoryRef*>(pInvRef)->CreateExtraData();
					pInvChanges->SetHotkeyItem(pInvRef->pItemChange, pExtraList, iCorrectedHotKey);

                    if (InventoryMenu::GetSingleton())
                        InventoryMenu::GetSingleton()->kHotKeyWheel.UpdateHotkeyList();

                    delete pHotkeyItem;

                    arResult.dVal = 1;
                }
            }
            return true;
        }

		static void InitHooks() {
			uiJIPCreateExtraDataAddr = JIPUtils::GetAddress(0x10002A00);
			{
				ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kGetHotkeyItemRef));
				if (pInfo) {
					pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(GetHotkeyItemRef);
				}
			}
			{
				ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSetHotkeyItemRef));
				if (pInfo) {
					pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(SetHotkeyItemRef);
				}
			}
		}
	}

	namespace TriggerLightningFXFix {

		static SCRIPT_FN_EXECUTE(TriggerLightningFX) {
			arResult.Reset();
			Sky* pSky = Sky::GetSingleton();
			if (pSky && pSky->IsRaining()) {
				pSky->fFlash = 1;
				pSky->uiFlashTime = TimeGlobal::GetSingleton()->uiLastTime;
				arResult.dVal = 1;
			}
			return true;
		}

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kTriggerLightningFX));
			if (pInfo) {
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(TriggerLightningFX);
			}
		}
	}

	namespace LeveledListFixes {

		static SCRIPT_FN_EXECUTE(LeveledListRemoveForm) {
			arResult.Reset();
			TESForm* pListForm = nullptr;
			TESForm* pForm = nullptr;
			if (!ExtractArgsEx(EXTRACT_ARGS_EX, &pListForm, &pForm))
				return true;

			TESLeveledList* pList = TESLeveledList::GetFormAsLeveledList(pListForm);
			if (!pList || !pForm)
				return true;

			const bool bHadScriptObjects = !pList->kScriptAddedObjects.IsEmpty();

			uint32_t uiDeletedCount = 0;
			auto pIter = pList->GetLeveledList();
			while (pIter && !pIter->IsEmpty()) {
				LeveledObject* pItem = pIter->GetItem();
				if (pItem && pItem->pForm == pForm) {
					auto pScriptIter = pList->kScriptAddedObjects.GetHead();
					while (pScriptIter && !pScriptIter->IsEmpty()) {
						if (pScriptIter->GetItem() == pItem)
							pScriptIter->RemoveHead();
						else
							pScriptIter = pScriptIter->GetNext();
					}

					delete pItem;
					pIter->RemoveHead();
					++uiDeletedCount;
				}
				else {
					pIter = pIter->GetNext();
				}
			}

			if (bHadScriptObjects && pList->kScriptAddedObjects.IsEmpty())
				pListForm->RemoveChange(BGSChangeFlag::LEVELED_LIST_ADDED_OBJECT);

			arResult.dVal = uiDeletedCount;
			return true;
		}

		static SCRIPT_FN_EXECUTE(LeveledListClear) {
			arResult.Reset();
			TESForm* pListForm = nullptr;
			if (!ExtractArgsEx(EXTRACT_ARGS_EX, &pListForm))
				return true;

			TESLeveledList* pList = TESLeveledList::GetFormAsLeveledList(pListForm);
			if (!pList)
				return true;

			const bool bHadScriptObjects = !pList->kScriptAddedObjects.IsEmpty();

			uint32_t uiDeletedCount = 0;
			auto pIter = pList->GetLeveledList();
			while (pIter && !pIter->IsEmpty()) {
				LeveledObject* pItem =  pIter->GetItem();
				if (pItem) {
					auto pScriptIter = pList->kScriptAddedObjects.GetHead();
					while (pScriptIter && !pScriptIter->IsEmpty()) {
						if (pScriptIter->GetItem() == pItem)
							pScriptIter->RemoveHead();
						else
							pScriptIter = pScriptIter->GetNext();
					}

					delete pItem;
					pIter->RemoveHead();
					++uiDeletedCount;
				}
				else {
					pIter = pIter->GetNext();
				}
			}

			if (bHadScriptObjects && pList->kScriptAddedObjects.IsEmpty())
				pListForm->RemoveChange(BGSChangeFlag::LEVELED_LIST_ADDED_OBJECT);

			arResult.dVal = uiDeletedCount;
			return true;
		}

		static SCRIPT_FN_EXECUTE(RemoveNthLevItem) {
			arResult.Reset();
			TESForm* pListForm = nullptr;
			uint32_t uiIndex = 0;
			if (!ExtractArgsEx(EXTRACT_ARGS_EX, &pListForm, &uiIndex))
				return true;

			TESLeveledList* pList = TESLeveledList::GetFormAsLeveledList(pListForm);
			if (!pList)
				return true;

			const bool bHadScriptObjects = !pList->kScriptAddedObjects.IsEmpty();

			auto pIter = pList->GetLeveledList();
			while (pIter && !pIter->IsEmpty()) {
				if (uiIndex == 0) {
					LeveledObject* pItem = pIter->GetItem();
					if (pItem) {
						auto pScriptIter = pList->kScriptAddedObjects.GetHead();
						while (pScriptIter && !pScriptIter->IsEmpty()) {
							if (pScriptIter->GetItem() == pItem)
								pScriptIter->RemoveHead();
							else
								pScriptIter = pScriptIter->GetNext();
						}

						delete pItem;
						pIter->RemoveHead();
						arResult.dVal = 1;
					}
					break;
				}
				else {
					pIter = pIter->GetNext();
					--uiIndex;
				}
			}

			if (bHadScriptObjects && pList->kScriptAddedObjects.IsEmpty())
				pListForm->RemoveChange(BGSChangeFlag::LEVELED_LIST_ADDED_OBJECT);

			return true;
		}

		static void InitHooks() {
			{
				ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kLeveledListRemoveForm));
				if (pInfo) {
					pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(LeveledListRemoveForm);
				}
			}
			{
				ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kRemoveNthLevItem));
				if (pInfo) {
					pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(RemoveNthLevItem);
				}
			}
			{
				ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kLeveledListClear));
				if (pInfo) {
					pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(LeveledListClear);
				}
			}
		}
	}

	namespace SerializationFixes {

		// Credits to alex19ep for finding the bug and analysis

		constexpr uint32_t uiJIPExtraDataVersion = 2;

		static uint32_t uiReturnAddr;
		static uint32_t uiGiveUpAddr;
		static SPEC_NAKED void SanityCheck_Asm() {
			__asm {
				// If version is from the unpatched JIP, don't even bother
				// It's not possible to assess how much corrupted the save data is
				// As much as I'd like to attempt to recover it, after seeing affected cosaves, it's hopeless
				cmp		dword ptr[ebp - 0x28], 1
				je		GIVE_UP

				mov     edx, [ebp - 0x10]
				lea     ecx, [ebp - 0x14]
				jmp		uiReturnAddr;

				// Give up. Giving up is always easiest
			GIVE_UP:
				jmp		uiGiveUpAddr;
			}
		}

		static void InitHooks() {
			uiReturnAddr = JIPUtils::GetAddress(0x10015B43);
			uiGiveUpAddr = JIPUtils::GetAddress(0x10015560);

			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10015B3D), SanityCheck_Asm);

			// Fix offset size
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x100167EA + 2), 0xC0);

			// Raise current version to 2
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x10015B33 + 3), uiJIPExtraDataVersion);
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x10016761 + 1), uiJIPExtraDataVersion);

			// Fix offset when skipping script vars (is +9 instead of +10)
			HookUtils::SafeWrite8(JIPUtils::GetAddress(0x100156BA) + 2, 0xA);
		}
	}

	namespace GameSettingFix {

		struct SettingsMap {
			struct ALIGN8 Entry {
				Entry*		pNext;
				uint32_t    uiKey;
				Setting*	pData;
			};

			struct Bucket {
				Entry* pEntries;
			};

			Bucket*		pBuckets;
			uint32_t    uiSize;
			uint32_t    uiCount;
		};

		static constexpr uint32_t uiMapSize = 4096;
		static SettingsMap* pGSMap = nullptr;

		STACK_FRAME_OPT_ENABLE

		static uint32_t uiHashAddr;
		static inline uint32_t __fastcall StrHashCI(const char* apKey) {
			return FastCall<uint32_t>(uiHashAddr, apKey);
		}

		static uint32_t uiAllocAddr;
		template<typename T>
		inline T* PoolAlloc(uint32_t auiCount = 1) {
			return FastCall<T*>(uiAllocAddr, sizeof(T) * auiCount);
		}

		static void InitializeMap() {
			MEMORY_CONTEXT(MC_STATIC_VARS);
			pGSMap->uiCount = 0;
			pGSMap->uiSize = uiMapSize;
			pGSMap->pBuckets = BSMemory::malloc<SettingsMap::Bucket>(uiMapSize);
			ZeroMemory(pGSMap->pBuckets, sizeof(SettingsMap::Bucket) * uiMapSize);
		}

		static void __fastcall AddGameSetting(Setting* apSetting) {
			ASSUME_ASSERT(pGSMap != nullptr);
			ASSUME_ASSERT(pGSMap->pBuckets != nullptr);

			const uint32_t uiHash = StrHashCI(apSetting->pKey);
			const uint32_t uiBucket = uiHash % uiMapSize;

			SettingsMap::Bucket* pBucket = &pGSMap->pBuckets[uiBucket];
			SettingsMap::Entry* pEntry = PoolAlloc<SettingsMap::Entry>();
			pEntry->pData = apSetting;
			pEntry->uiKey = uiHash;
			pEntry->pNext = pBucket->pEntries;
			pBucket->pEntries = pEntry;
			++pGSMap->uiCount;
		}

		static HookUtils::CallDetour kRegisterGameSetting;
		class Hook {
		public:
			void RegisterGameSetting(const char* apKey, Setting* apSetting) {
				AddGameSetting(apSetting);
				ThisCall(kRegisterGameSetting, this, apKey, apSetting);
			}
		};

		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			uiHashAddr = JIPUtils::GetAddress(0x100010F0);
			uiAllocAddr = JIPUtils::GetAddress(0x10003C80);

			HookUtils::PatchMemoryNop(JIPUtils::GetAddress(0x10011B13), 2);

			pGSMap = reinterpret_cast<SettingsMap*>(JIPUtils::GetAddress(0x1006FF84));
			InitializeMap();

			kRegisterGameSetting.ReplaceCall(0x404E87, &Hook::RegisterGameSetting);
			
			// Fix for SetStringSetting not setting values properly
			// Game stores the value in the same buffer as name + uses uppercase "S" prefix to signify heap usage
			// Lack of that prefix means it will not free the existing buffer when a new val is set (with say, SetGameSetting)
			// Epic mem leak time
			// 
			// 
			// mov     ecx, esi			// Setting ptr
			// push    edi				// String ptr
			// mov     eax, 0xC33170	// Setting::operator=(const char*)
			// call    eax
			// jmp     +6
			HookUtils::SafeWriteBuf(JIPUtils::GetAddress(0x100444CD), "\x89\xF1\x57\xB8\x70\x31\xC3\x00\xFF\xD0\xEB\x06");
		}
	}

	namespace EDIDLookupFix {

		STACK_FRAME_OPT_ENABLE
		static TESForm* __fastcall GetEDID(void* apThis, const char* apEDID) {
			return TESForm::GetFormByEditorID(apEDID);
		}
		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			HookUtils::ReplaceCall(JIPUtils::GetAddress(0x1000178C), GetEDID);
			HookUtils::ReplaceCall(JIPUtils::GetAddress(0x10002E25), GetEDID);
			HookUtils::ReplaceCall(JIPUtils::GetAddress(0x10009ACB), GetEDID);
		}
	}

	namespace SanerWeaponWobbleHook {

		static HookUtils::CallDetour kGetGunSpreadDetour;
		STACK_FRAME_OPT_ENABLE
		class Hook : public Actor {
		public:
			float GetGunSpreadHook(uint32_t aeMode) {
				if (ucJIPActorFlags2.GetBit(3))
					return 0.f;

				return ThisCall<float>(kGetGunSpreadDetour, this, aeMode);
			}
		};
		STACK_FRAME_OPT_RESET

		static void InitHooks() {
			HookUtils::PatchMemoryNopRange(JIPUtils::GetAddress(0x1000BA54), JIPUtils::GetAddress(0x1000BA63));
			kGetGunSpreadDetour.ReplaceCall(0x524019, &Hook::GetGunSpreadHook);
		}
	}

	namespace ProjectileLightFix {

		static uint32_t uiCreateJIPLightAddr;
		static HookUtils::CallDetour kFreeLightDetour;
		class Hook {
		public:
			NiAVObject* GenDynamic(TESObjectREFR* apRequester, BSFadeNode* apNode, bool abForceDynamic) {
				NiNode* pLightNode = apNode;
				NiAVObject* pAttach = BSUtilities::GetObjectByName(apNode, FixedStrings::GetAttachLight());
				if (pAttach && pAttach->IsNode())
					pLightNode = static_cast<NiNode*>(pAttach);
				return FastCall<NiAVObject*>(uiCreateJIPLightAddr, this, pLightNode);
			}

			void FreeLight(void* apNewVal) {
				NiLight* pLight = reinterpret_cast<NiPointer<NiLight>*>(this)->m_pObject;
				NiNode* pParent = pLight->GetParent();
				if (pParent)
					pParent->DetachChild(pLight);
				ThisCall(kFreeLightDetour, this, apNewVal);
			}
		};

		static void InitHooks() {
			uiCreateJIPLightAddr = JIPUtils::GetAddress(0x10009B80);
			HookUtils::PatchMemoryNopRange(JIPUtils::GetAddress(0x100127E0), JIPUtils::GetAddress(0x100127FE));

			HookUtils::ReplaceCall(0x9C3DF5, &Hook::GenDynamic);
			kFreeLightDetour.ReplaceCall(0x9C3E54, &Hook::FreeLight);
		}
	}

	namespace FormFlagsFix {

		// Genuinely one of the most stupid things I've seen here so far

		static HookUtils::CallDetour kDetour;
		static void __fastcall ClearJIPFlagsAndInit(Actor* apActor, void*, bool abAddProcess) {
			apActor->ucJIPActorFlags1 = 0;
			apActor->ucJIPActorFlags2 = 0;
			apActor->ucJIPActorFlags3 = 0;
			ThisCall(kDetour, apActor, abAddProcess);
		}

		static void InitHooks() {
			HookUtils::PatchMemoryNopRange(JIPUtils::GetAddress(0x100123BE), JIPUtils::GetAddress(0x100123CF));

			HookUtils::SafeWriteBuf(0x483522, "\xC7\x41\x04\x00\x00\x00\x00\xC7\x41");
			kDetour.ReplaceCall(0x87D5BA, ClearJIPFlagsAndInit);
		}
	}

	namespace OnRagdollEventFix {

		static void InitHooks() {
			// Use TESObjectREFR::FindReferenceFor3D instead of assuming the parent node is a scene root
			// Not all skeletons have collision set up that way, and Mad got sad 
			
			// push    eax
			// mov     eax, 0x56F930 (TESObjectREFR::FindReferenceFor3D)
			// call    eax
			// add     esp, 4
			// test    eax, eax
			// jz      EXIT
			// jmp     +8
			HookUtils::SafeWriteBuf(JIPUtils::GetAddress(0x1000990A), "\x50\xB8\x30\xF9\x56\x00\xFF\xD0\x83\xC4\x04\x85\xC0\x74\x15\xEB\x08");
		}
	}

	namespace SetAnimFreqBufferFix {

		// Original char buffer has size of... 64
		// ...Yea

		static SCRIPT_FN_EXECUTE(SetAnimSequenceFrequency) {
			arResult.Reset();
			if (apCallerRef->IsActor() && static_cast<Actor*>(apCallerRef)->GetLifeState() == ACTOR_LIFE_STATE::DYING) [[unlikely]]
				return true;

			NiPointer<NiAVObject> spRoot = apCallerRef->Get3D();
			if (!spRoot) [[unlikely]]
				return true;

			char cSequenceName[512] = {};
			float fFrequency = 1.f;
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &cSequenceName, &fFrequency)) [[likely]] {
				NiPointer<NiControllerManager> spMgr = spRoot->GetController<NiControllerManager>();
				if (!spMgr) [[unlikely]]
					return true;

				const uint32_t uiCount = spMgr->GetSequenceCount();
				if (!uiCount) [[unlikely]]
					return true;

				if (cSequenceName[0] == '*') {
					for (uint32_t i = 0; i < uiCount; ++i) {
						NiControllerSequence* pSeq = spMgr->GetSequenceAt(i);
						if (pSeq) [[likely]]
							pSeq->m_fFrequency = fFrequency;
					}
					arResult.dVal = 1;
				}
				else {
					for (uint32_t i = 0; i < uiCount; ++i) {
						NiControllerSequence* pSeq = spMgr->GetSequenceAt(i);
						if (pSeq && StrEqualCI(pSeq->GetName().c_str(), cSequenceName)) {
							pSeq->m_fFrequency = fFrequency;
							arResult.dVal = 1;
							break;
						}
					}
				}
			}

			return true;
		}

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSetAnimSequenceFrequency));
			if (pInfo) {
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(SetAnimSequenceFrequency);
			}
		}
	}

	namespace BetterSetPosEx {

		static pfnScriptExecute_t SetPosEx;

		static uint32_t uiGetTranslatedPosAddr;
		static __m128 __fastcall GetTranslatedPos(TESObjectREFR* apReference, __m128& arPosition) {
			using func_t = __m128(__vectorcall)(TESObjectREFR*, __m128*);
			return CustomCall<func_t>(uiGetTranslatedPosAddr, apReference, &arPosition);
		}

		SCRIPT_FN_EXECUTE(SetPosEx) {
			if (apCallerRef != PlayerCharacter::GetSingleton())
				return SetPosEx(PASS_COMMAND_ARGS);

			NiPoint3 kPosition;
			uint32_t eMode = 0;
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &kPosition.x, &kPosition.y, &kPosition.z, &eMode)) {
				NiPoint3 kFinalPos = kPosition;
				switch (eMode) {
					case 1:
						{
							__m128 kPosVec = reinterpret_cast<__m128&>(kPosition);
							__m128 kTranslatedPosVec = GetTranslatedPos(apCallerRef, kPosVec);
							kFinalPos = { kTranslatedPosVec.m128_f32[0], kTranslatedPosVec.m128_f32[1], kTranslatedPosVec.m128_f32[2] };
						}
						break;
					case 2:
						kFinalPos += apCallerRef->GetPosition();
						break;
					default:
						break;
				}

				TESObjectCELL* pTargetCell = TES::GetSingleton()->GetCellForPoint(kFinalPos);
				if (pTargetCell) {
					apCallerRef->SetLocationOnReference(kFinalPos);
					apCallerRef->Update3DPosition();
				}
				else {
					PlayerCharacter::PositionRequest* pPosRequest = new PlayerCharacter::PositionRequest();
					TESObjectCELL* pCell = apCallerRef->GetParentCell();
					TESWorldSpace* pWorld = apCallerRef->GetWorldSpace();
					if (pWorld)
						pPosRequest->pWorld = pWorld;
					else if (pCell && pCell->GetInterior())
						pPosRequest->pInterior = pCell;
					pPosRequest->bResetWeather = true;
					pPosRequest->kPos = kFinalPos;
					pPosRequest->kRot = apCallerRef->GetRotation();
					PlayerCharacter::GetSingleton()->RequestPositionPlayer(pPosRequest);
					Interface::CloseConsole();
				}
			}
			return true;
		}

		void __fastcall SetPos(TESObjectREFR* apRef, void*, const NiPoint3& arPosition) {
			apRef->SetLocationOnReference(arPosition);
			apRef->Update3DPosition();
		}

		void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSetPosEx));
			if (pInfo) {
				SetPosEx = pInfo->pfnExecute;
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(SetPosEx);
				uiGetTranslatedPosAddr = JIPUtils::GetAddress(0x100589C0);
			}

			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10058780), SetPos);
		}

	}

	namespace SetAnimActionProcessCheck {

		static uint32_t uiReturnAddr = 0;
		static uint32_t uiExitAddr = 0;
		static SPEC_NAKED void CheckProcessLevel_Asm() {
			__asm {
				mov     ecx, [ebp - 0x10]			// Actor*
				mov     eax, [ecx + 0x68]			// BaseProces*
				cmp		dword ptr [eax + 0x28], 0	// Check if it's HighProcess
				jz		VALID_PROC

				pop		eax
				jmp		uiExitAddr

				VALID_PROC:
				jmp		uiReturnAddr
			}
		}

		static void InitHooks() {
			HookUtils::WriteRelJump(JIPUtils::GetAddress(0x10008E51), CheckProcessLevel_Asm);
			uiReturnAddr = JIPUtils::GetAddress(0x10008E57);
			uiExitAddr = JIPUtils::GetAddress(0x10008ECE);
		}

	}

	namespace ChemDurationKeywords {

		static NiFixedString strChemKeyword;

		static thread_local bool bShowExtendedDuration = false;

		static SPEC_NOINLINE bool __fastcall ShouldExtendDuration(AlchemyItem* apConsumable) {
			bool bExtend = false;
			if (apConsumable && apConsumable->GetEquipType() == BGSEquipType::Type::CHEMS) { // Chem
				const bool bIsFood = apConsumable->IsFood();
				if (!bIsFood) {
					bExtend = true;

					JGKeyword* pKeyword = JGKeyword::Get(strChemKeyword);
					if (pKeyword)
						bExtend = !JGKeywords::HasKeyword(apConsumable, pKeyword);
				}
			}
			return bExtend;
		}

		static HookUtils::CallDetour kGetEffectItemListDetour;
		static void* __fastcall GetEffectItemList(void* apThis) {
			uint8_t* pEBP = GetParentBasePtr(_AddressOfReturnAddress());
			EffectItemList* pList = *reinterpret_cast<EffectItemList**>(pEBP - 0xD4);

			AlchemyItem* pConsumable = DYNAMIC_CAST(pList, EffectItemList, AlchemyItem);
			bShowExtendedDuration = ShouldExtendDuration(pConsumable);
			return ThisCall<void*>(kGetEffectItemListDetour, apThis);
		}

		static HookUtils::CallDetour kGetDurationDetour;
		static uint32_t __fastcall GetEffectDuration(EffectItem* apThis) {
			uint32_t uiDuration = ThisCall<uint32_t>(kGetDurationDetour, apThis);
			if (!uiDuration || !bShowExtendedDuration)
				return uiDuration;

			EffectSetting* pSetting = apThis->GetEffectSetting();
			if (!pSetting || pSetting->GetFlags().bHostile)
				return uiDuration;

			float fDuration = uiDuration;
			BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MODIFY_POSITIVE_CHEM_DURATION, PlayerCharacter::GetSingleton(), &fDuration);
			return fDuration;
		}

		static HookUtils::CallDetour kIsHostileDetour;
		static bool __fastcall ShouldSkipDurationExtension(EffectItem* apThis) {
			const bool bHostile = ThisCall<bool>(kIsHostileDetour, apThis);
			if (bHostile)
				return true;

			uint8_t* pEBP = GetParentBasePtr(_AddressOfReturnAddress());
			AlchemyItem* pConsumable = *reinterpret_cast<AlchemyItem**>(pEBP - 0x3C);

			const bool bCanExtendDuration = ShouldExtendDuration(pConsumable);
			return !bCanExtendDuration;
		}

		static void InitHooks() {
			HookUtils::PatchMemoryNopRange(JIPUtils::GetAddress(0x100128C3), JIPUtils::GetAddress(0x100128E1));

			kGetEffectItemListDetour.ReplaceCall(0x40665E, GetEffectItemList);
			kGetDurationDetour.ReplaceCall(0x7E0C1F, GetEffectDuration);
			kIsHostileDetour.ReplaceCall(0x823707, ShouldSkipDurationExtension);
		}

		static void InitStrings() {
			strChemKeyword = "jipdontextendchemduration";
		}

	}
#endif

#pragma region GAME + GECK

	namespace SetOnDialogTopicEventHandlerEx {

#ifdef GAME
		static EventInformation* OnDialogTopicHandler = nullptr;

		static SCRIPT_FN_EXECUTE(SetOnDialogTopicEventHandler_JG) {
			BOOL setOrRemove = FALSE;
			Script* script = nullptr;
			TESForm* filter[1] = { nullptr };
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &script, &setOrRemove, &filter[0]) && script && IS_FORM_TYPE(script, Script)) {
				TESForm* pFilterForm = filter[0];

				if (!pFilterForm || IS_FORM_TYPE(pFilterForm, TESTopic) || IS_FORM_TYPE(pFilterForm, TESTopicInfo)) {
					if (OnDialogTopicHandler) {
						if (setOrRemove)
							OnDialogTopicHandler->RegisterEvent(script, (void**)&filter);
						else
							OnDialogTopicHandler->RemoveEvent(script, (void**)&filter);
					}
				}
			}
			return true;
		}

		static HookUtils::CallDetour kGetResultScript;
		STACK_FRAME_OPT_DISABLE
		class TESTopicInfoEx : public TESTopicInfo {
		public:
			enum ResultScriptType : uint32_t {
				BEGIN	= 0,
				END		= 1,
				COUNT	= 2,
			};


			Script* GetResultScript(ResultScriptType aeScript) {
				if (aeScript == ResultScriptType::BEGIN) {
					uint8_t* pEBP = GetParentBasePtr(_AddressOfReturnAddress());
					TESObjectREFR* pOwner = *reinterpret_cast<TESObjectREFR**>(pEBP + 0xC);
					if (pOwner) {
						for (auto const& rCallback : OnDialogTopicHandler->kCallbacks) {
							auto pFilter = reinterpret_cast<FilterForm*>(rCallback.pFilter);
							if (pFilter->IsFilterEmpty(0) || pFilter->IsFormInFilter(this, 0)) {
								rCallback.CallScript(OnDialogTopicHandler, pOwner, this);
							}
							else if (pParentTopic && pFilter->IsFormInFilter(pParentTopic, 0)) {
								rCallback.CallScript(OnDialogTopicHandler, pOwner, pParentTopic);
							}
						}
					}
				}

				return ThisCall<Script*>(kGetResultScript, this, aeScript);
			}
		};
		STACK_FRAME_OPT_RESET
#endif

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSetOnDialogTopicEventHandler));
			if (pInfo) {
				HookUtils::SafeWrite32(reinterpret_cast<SIZE_T>(&pInfo->pParams[2].bOptional), 1);
#ifdef GAME
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(SetOnDialogTopicEventHandler_JG);
				
				OnDialogTopicHandler = JGCreateEvent("OnDialogTopicHandler", 1, 1);
				kGetResultScript.ReplaceCall(0x61F18B, &TESTopicInfoEx::GetResultScript);
				HookUtils::SafeWriteBuf(0x61F184, "\x8B\x45\x08\x50\x8B\x4D\xF4\xE8");
#endif
			}
		}

	}

	namespace RespawnDisableFix {

#ifdef GAME
		static pfnScriptExecute_t ClearDeadActors = nullptr;

		static thread_local bool bSkipRespawning = false;

		STACK_FRAME_OPT_ENABLE

		class HighProcessEx : public HighProcess {
		public:
			void FadeAndDisable(Actor* apActor) {
				if (bSkipRespawning && apActor->GetRespawn())
					return;

				ThisCall(0x8FEB60, this, apActor);
			}
		};

		static SCRIPT_FN_EXECUTE(ClearDeadActors) {
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &bSkipRespawning)) {
				ClearDeadActors(PASS_COMMAND_ARGS);
				bSkipRespawning = false;
			}
			return true;
		}

		STACK_FRAME_OPT_RESET
#endif

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kClearDeadActors));
			if (pInfo) {
				pInfo->pParams = kParams_OneOptionalInt;
				pInfo->usParamCount = GetParamCount(kParams_OneOptionalInt);
#ifdef GAME
				ClearDeadActors = pInfo->pfnExecute;
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(ClearDeadActors);

				HookUtils::WriteRelCall(JIPUtils::GetAddress(0x10030C38), &HighProcessEx::FadeAndDisable);
				HookUtils::PatchMemoryNop(JIPUtils::GetAddress(0x10030C3D), 2);
#endif
			}
		}

	}

	namespace BetterSearch {

		static ScriptParameter kSearchParams[] =
		{
			{ "Query", SCRIPT_PARAM_TYPE::STRING, false },
			{ "Form Type", SCRIPT_PARAM_TYPE::STRING, true },
			{ "Plugin Name", SCRIPT_PARAM_TYPE::STRING, true },
			{ "Runtime Form Handling (0 - none, 1 - skip, 2 - only)", SCRIPT_PARAM_TYPE::INTEGER, true }
		};

#ifdef GAME
		constexpr uint32_t MAX_LINE_WIDTH = 1700;
		constexpr uint32_t MAX_LINE_LENGTH = 120;

		class AutoLineWidth {
			static constexpr uint32_t LINE_WIDTH_ADDR = 0x71D122 + 6;

			uint32_t uiOriginalWidth;
		public:
			AutoLineWidth(uint32_t auiNewWidth) {
				uiOriginalWidth = *reinterpret_cast<uint32_t*>(LINE_WIDTH_ADDR);
				HookUtils::SafeWrite32(LINE_WIDTH_ADDR, auiNewWidth);
			}
			~AutoLineWidth() {
				HookUtils::SafeWrite32(LINE_WIDTH_ADDR, uiOriginalWidth);
			}
		};

		enum RuntimeFormHandling {
			NONE = 0,
			SKIP = 1,
			ONLY = 2
		};

		static void __fastcall StringToLower(std::string_view& arString) {
			std::transform(arString.begin(), arString.end(), const_cast<char*>(arString.data()), [](unsigned char c) { return std::tolower(c); });
		}

		static bool __fastcall CaseInsensitiveSubStr(const std::string_view& arString, const std::string_view& arSubString, size_t aStartPos = 0) {
			auto it = std::search(
				arString.begin() + aStartPos, arString.end(),
				arSubString.begin(), arSubString.end(),
				[](char ch1, char ch2) { return std::tolower(ch1) == ch2; }
			);
			return (it != arString.end());
		}

		static bool __fastcall CaseInsensitiveStrCmp(const std::string_view& arString, const std::string_view& arSubString) {
			if (arString.length() != arSubString.length())
				return false;

			// Substring is assumed to be already lowercased
			for (size_t i = 0; i < arString.length(); ++i) {
				if (std::tolower(arString[i]) != arSubString[i])
					return false;
			}
			return true;
		}

		static bool __fastcall FindSubstring(const std::string_view& arString, const std::string_view& arSubString, bool abExact = true) {
			if (arSubString.empty())
				return false;

			if (arSubString.front() == '*' && arSubString.length() == 1)
				return true;

			if (arSubString.front() == '*' && arSubString.back() == '*') {
				uint32_t uiCount = arSubString.length() >= 2 ? arSubString.length() - 2 : 0;
				uiCount = std::clamp(uiCount, 0u, arString.length());
				const std::string_view svSubStr = arSubString.substr(1, uiCount);
				return CaseInsensitiveSubStr(arString, svSubStr);
			}
			else if (arSubString.front() == '*') {
				const std::string_view svSubStr = arSubString.substr(1);
				uint32_t uiStartPos = arString.length() >= svSubStr.length() ? arString.length() - svSubStr.length() : 0;
				uiStartPos = std::clamp(uiStartPos, 0u, arString.length());
				return CaseInsensitiveStrCmp(arString.substr(uiStartPos), svSubStr);
			}
			else if (arSubString.back() == '*') {
				uint32_t uiCount = arString.length() >= arSubString.length() - 1 ? arSubString.length() - 1 : arString.length();
				uiCount = std::clamp(uiCount, 0u, arString.length());
				const std::string_view svSubStr = arSubString.substr(0, uiCount);
				return CaseInsensitiveStrCmp(arString.substr(0, svSubStr.length()), svSubStr);
			}
			else if (abExact)
				return CaseInsensitiveStrCmp(arString, arSubString);
			else
				return CaseInsensitiveSubStr(arString, arSubString);
		}

		static 	void __fastcall TruncateString(const char* apString, char* apBuffer, size_t aBufferSize) {
			constexpr const char SUFFIX[] = "...";
			const uint32_t uiCopySize = aBufferSize - sizeof(SUFFIX) - 1;
			memcpy(apBuffer, apString, uiCopySize);
			memcpy(apBuffer + uiCopySize, SUFFIX, sizeof(SUFFIX));
			apBuffer[aBufferSize - 1] = '\0';
		}

		static void __fastcall DisplayForm(const TESForm* apForm, const char* apEDID) {
			const TESFile* pFile = apForm->GetFile(0);
			const char* pFullName = apForm->IsReference() ? static_cast<const TESObjectREFR*>(apForm)->GetFullName() : TESFullName::GetFullName(apForm);
			const char* pFileName = pFile ? pFile->GetName() : "Runtime";
			const char* pType = apForm->GetFormTypeName();
			const char* pEDID = (apEDID && apEDID[0]) ? apEDID : "NO-EDID";
			if (pFullName && pFullName[0]) {
				constexpr uint32_t FRONT_PADDING = 24; // Tweaks' time + FormID
				constexpr uint32_t SEPARATOR_PADDING = 3 * 3; // " | "
				constexpr uint32_t BRACKETS_PADDING = 2; // "()"
				const uint32_t uiTypeLength = strlen(pType);
				const uint32_t uiEDIDLength = strlen(pEDID);
				const uint32_t uiFileNameLength = strlen(pFileName);
				const uint32_t uiFullNameLength = strlen(pFullName);

				const uint32_t uiTotalLength = FRONT_PADDING + uiTypeLength + uiEDIDLength + uiFullNameLength + uiFileNameLength + SEPARATOR_PADDING + BRACKETS_PADDING;

				char cTruncatedFullName[32];
				// TLDR: Console's line breaks suck ass, so let's try to avoid them as much as possible
				if (uiTotalLength > MAX_LINE_LENGTH) {
					const uint32_t uiExcessLength = uiTotalLength - MAX_LINE_LENGTH;
					const uint32_t uiTruncatedLength = uiFullNameLength >= uiExcessLength ? (uiFullNameLength - uiExcessLength) : uiExcessLength;
					// If we need to trim, truncate the full name and add "..." at the end
					TruncateString(pFullName, cTruncatedFullName, std::clamp<uint32_t>(uiTruncatedLength, 8, sizeof(cTruncatedFullName)));
					pFullName = cTruncatedFullName;
				}
				Interface::PrintLine("%08X | %s | %s (%s) | %s", apForm->GetFormID(), pType, pEDID, pFullName, pFileName);
			}
			else {
				Interface::PrintLine("%08X | %s | %s | %s", apForm->GetFormID(), pType, pEDID, pFileName);
			}
		}

		static bool __fastcall SearchEDID(const TESForm* apForm, const std::string_view& arSearch) {
			JGExtraData* pJGE = JGExtraData::Get(apForm);
			if (!pJGE)
				return false;

			auto pEDIDIter = pJGE->GetEditorIDHead();
			while (pEDIDIter && !pEDIDIter->IsEmpty()) {
				const NiFixedString& rEDID = pEDIDIter->GetItem();
				pEDIDIter = pEDIDIter->GetNext();

				std::string_view svEDID(rEDID.c_str(), rEDID.GetLength());
				if (FindSubstring(svEDID, arSearch, false)) {
					DisplayForm(apForm, rEDID.c_str());
					return true;
				}
			}

			return false;
		}

		static bool __fastcall SearchFullName(const TESForm* apForm, const std::string_view& arSearch) {
			const char* pFullName = apForm->IsReference() ? static_cast<const TESObjectREFR*>(apForm)->GetFullName() : TESFullName::GetFullName(apForm);
			if (pFullName && pFullName[0]) {
				if (FindSubstring(pFullName, arSearch, false)) {
					DisplayForm(apForm, apForm->GetFormEditorID());
					return true;
				}
			}
			return false;
		}

		static bool __fastcall GetFiles(BSScrap::vector<TESFile*>& arFiles, const std::string_view& arSearch) {
			auto pIter = TESDataHandler::GetSingleton()->kFiles.GetHead();
			while (pIter && !pIter->IsEmpty()) {
				TESFile* pFile = pIter->GetItem();
				pIter = pIter->GetNext();
				if (pFile && FindSubstring(pFile->GetName(), arSearch))
					arFiles.push_back(pFile);
			}
			return !arFiles.empty();
		}

		static bool __fastcall SearchFiles(const TESForm* apForm, const BSScrap::vector<TESFile*>& arFiles) {
			const TESFile* pFile = apForm->GetFile(0);
			if (!pFile)
				return false;

			return std::find(arFiles.begin(), arFiles.end(), pFile) != arFiles.end();
		}

		static bool __fastcall SearchType(const TESForm* apForm, const BSScrap::vector<FORM_TYPE>& arTypes) {
			const FORM_TYPE eFormType = apForm->GetFormType();
			return std::find(arTypes.begin(), arTypes.end(), eFormType) != arTypes.end();
		}

		static SCRIPT_FN_EXECUTE(Search_JG) {
			char cSearchBuffer[256] = { 0 };
			char cTypeBufer[128] = { 0 };
			char cPluginBuffer[MAX_PATH] = { 0 };
			RuntimeFormHandling eRuntimeHandling = RuntimeFormHandling::SKIP;
			if (!ExtractArgsEx(EXTRACT_ARGS_EX, &cSearchBuffer, &cTypeBufer, &cPluginBuffer, &eRuntimeHandling))
				return true;

			if (!cSearchBuffer[0])
				return true;

			bool bSearchFiles = false;
			bool bSearchType = false;

			std::string_view svSearch(cSearchBuffer);
			StringToLower(svSearch);

			BSScrap::vector<TESFile*> kFiles;
			if (cPluginBuffer[0] && cPluginBuffer[0] != ' ') {
				std::string_view svPlugin(cPluginBuffer);
				if (svPlugin.front() != '*' || svPlugin.length() > 1) {
					StringToLower(svPlugin);
					GetFiles(kFiles, svPlugin);
					bSearchFiles = true;
				}
			}

			BSScrap::vector<FORM_TYPE> kFormTypes;
			if (cTypeBufer[0] && cTypeBufer[0] != ' ') {
				if (cTypeBufer[0] >= '0' && cTypeBufer[0] <= '9') {
					FORM_TYPE eFormType = static_cast<FORM_TYPE>(atoi(cTypeBufer));
					if (eFormType > FORM_TYPE::NONE && eFormType < FORM_TYPE::COUNT)
						kFormTypes.push_back(eFormType);
					bSearchType = true;
				}
				else {
					std::string_view svType(cTypeBufer);
					if (svType.front() != '*' || svType.length() > 1) {
						StringToLower(svType);
						for (uint32_t i = FORM_TYPE::NONE; i < FORM_TYPE::COUNT; i++) {
							if (FindSubstring(TESForm::GetFormTypeString(i), svType) || FindSubstring(TESForm::GetFormTypeName(i), svType))
								kFormTypes.push_back(static_cast<FORM_TYPE>(i));
						}
						bSearchType = true;
					}
				}
			}

			AutoLineWidth kLineWidthFix(MAX_LINE_WIDTH);
			auto kIter = TESForm::pAllForms->GetFirstPos();
			while (kIter) {
				FormID uiID = 0;
				TESForm* pForm = nullptr;
				TESForm::pAllForms->GetNext(kIter, uiID, pForm);

				constexpr uint32_t uiDisallowedFlags = TESForm::FormFlags::DELETED | TESForm::FormFlags::STILL_LOADING;
				if (pForm && pForm->uiFormFlags.IsClear(uiDisallowedFlags)) {
					if (eRuntimeHandling != RuntimeFormHandling::NONE) {
						bool bRuntime = pForm->kFiles.IsEmpty();
						if (eRuntimeHandling == RuntimeFormHandling::SKIP && bRuntime)
							continue;
						else if (eRuntimeHandling == RuntimeFormHandling::ONLY && !bRuntime)
							continue;
					}

					if (bSearchType && (kFormTypes.empty() || !SearchType(pForm, kFormTypes)))
						continue;

					if (bSearchFiles && (kFiles.empty() || !SearchFiles(pForm, kFiles)))
						continue;

					if (!SearchEDID(pForm, svSearch))
						SearchFullName(pForm, svSearch);
				}
			}

			return true;
		}

		static pfnScriptCompile_t Search_Compile = nullptr;
		static SCRIPT_FN_COMPILE(Search_JG) {
			// Replace "" with " " because obsnig is stupid and doesn't allow empty strings as params
			const char* pText = apLine->cInput;
			char cNewText[512] = { 0 };
			uint32_t uiNewTextLen = 0;
			for (uint32_t i = 0; i < apLine->uiInputSize; i++) {
				cNewText[uiNewTextLen++] = pText[i];
				if (pText[i] == '"' && pText[i + 1] == '"') {
					cNewText[uiNewTextLen] = ' ';
					uiNewTextLen++;
				}
			}
			strcpy_s(apLine->cInput, cNewText);
			apLine->uiInputSize = uiNewTextLen;
			return Search_Compile(ausParamCount, apParameters, apLine, apCompileData);
		}
#endif

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSearch));
			if (pInfo) {
				pInfo->pParams		= kSearchParams;
				pInfo->usParamCount	= GetParamCount(kSearchParams);

#ifdef GAME
				Search_Compile  = pInfo->pfnCompile;
				pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(Search_JG);
				pInfo->pfnCompile = SCRIPT_FN_COMPILE_NAME(Search_JG);
#endif
			}
		}

	}

	namespace CursorPosUICords {

#ifdef GAME
		static bool* pbHUDCursorMode = nullptr;

		static SCRIPT_FN_EXECUTE(GetCursorPos) {
			arResult.Reset();
			char cAxis;
			BOOL bUICoordinates = FALSE;
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &cAxis, &bUICoordinates)) {
				float fCursorPos = (cAxis == 'X' || cAxis == 'x') ? InterfaceManager::GetSingleton()->cursorX : InterfaceManager::GetSingleton()->cursorY;
				if (bUICoordinates) {
					const float fUIPixelSize = *reinterpret_cast<float*>(0x11D8A48);
					fCursorPos *= fUIPixelSize;
				}
				arResult.dVal = fCursorPos;
			}

			return true;
		}

		static SCRIPT_FN_EXECUTE(SetCursorPos) {
			arResult.Reset();
			float fPosX, fPosY;
			BOOL bUICoordinates = FALSE;
			InterfaceManager* pUIMgr = InterfaceManager::GetSingleton();
			if (ExtractArgsEx(EXTRACT_ARGS_EX, &fPosX, &fPosY, &bUICoordinates) && (pUIMgr->IsInMenuMode() || *pbHUDCursorMode)) {
				const float fUIPixelSize = *reinterpret_cast<float*>(0x11D8A48);
				const float fScreenWidth = RendererSettingCollection::Display::iSizeW->Int() * fUIPixelSize * 0.5f;
				const float fScreenHeight = RendererSettingCollection::Display::iSizeH->Int() * fUIPixelSize * 0.5f;
				if (bUICoordinates) {
					fPosX /= fUIPixelSize;
					fPosY /= fUIPixelSize;
				}
				pUIMgr->cursorX = fPosX;
				pUIMgr->cursorY = fPosY;
				pUIMgr->cursor->GetModel()->m_kLocal.m_kTranslate.x = (fPosX * fUIPixelSize) - fScreenWidth;
				pUIMgr->cursor->GetModel()->m_kLocal.m_kTranslate.z = fScreenHeight - (fPosY * fUIPixelSize);
				arResult.dVal = 1;
			}

			return true;
		}
#endif

		static void InitHooks() {
#ifdef GAME
			pbHUDCursorMode = reinterpret_cast<bool*>(JIPUtils::GetAddress(0x10076378));
#endif
			{
				ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kGetCursorPos));
				if (pInfo) {
					pInfo->pParams = kParams_OneAxis_OneOptionalInt;
					pInfo->usParamCount = GetParamCount(kParams_OneAxis_OneOptionalInt);
#ifdef GAME
					pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(GetCursorPos);
#endif
				}
			}
			{
				ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kSetCursorPos));
				if (pInfo) {
					pInfo->pParams = kParams_TwoFloats_OneOptionalInt;
					pInfo->usParamCount = GetParamCount(kParams_TwoFloats_OneOptionalInt);
#ifdef GAME
					pInfo->pfnExecute = SCRIPT_FN_EXECUTE_NAME(SetCursorPos);
#endif
				}
			}
		}
	}

	namespace PowerArmorCondition {

#ifdef GAME
		STACK_FRAME_OPT_ENABLE
		static SCRIPT_FN_CONDITION(GetPCCanUsePowerArmor) {
			arResult.dVal = PlayerCharacter::GetSingleton()->bCanUsePowerArmor;
			return true;
		}
		STACK_FRAME_OPT_RESET
#endif

		static void InitHooks() {
			ScriptFunction* pInfo = const_cast<ScriptFunction*>(g_cmdTableInterface->GetByOpcode(CommandOpcodes::kGetPCCanUsePowerArmor));
			if (pInfo) {
#ifdef GAME
				pInfo->pfnCondition = SCRIPT_FN_CONDITION_NAME(GetPCCanUsePowerArmor);
#else
				pInfo->pfnCondition = reinterpret_cast<pfnScriptCondition_t>(0x5BB810);
#endif
			}
		}
	}

	namespace LogMover {

		static void InitHooks() {
			// We're using JIP's fs functions to avoid issues with our Debug build's imports
			using pfn_fclose = int(__cdecl*)(FILE*);
			using pfn_fsopen = FILE*(__cdecl*)(const char*, const char*, int);
			using pfn_PrintLog = void(__cdecl*)(const char*, ...);

			pfn_fclose fclose = *reinterpret_cast<pfn_fclose*>(JIPUtils::GetAddress(0x1005C1A8));
			pfn_fsopen fsopen = *reinterpret_cast<pfn_fsopen*>(JIPUtils::GetAddress(0x1005C180));
			FILE** pLog = reinterpret_cast<FILE**>(JIPUtils::GetAddress(0x1006A388));
			if (!pLog[0] || fclose(pLog[0]))
				return;

			if (MoveFileEx("jip_ln_nvse.log", "logs\\jip_ln_nvse.log", MOVEFILE_REPLACE_EXISTING)) {
				pLog[0] = fsopen("logs\\jip_ln_nvse.log", "a+b", _SH_DENYWR);
				pfn_PrintLog PrintLog = reinterpret_cast<pfn_PrintLog>(JIPUtils::GetAddress(0x10006740));
				PrintLog("JohnnyGuitar Fixes and Tweaks initialized");
			}
		}

	}

	namespace VersionPrint {

		constexpr const char cVersionString[] = "JIP LN version: %.2f + JohnnyGuitar Fixes and Tweaks";

		static void InitHooks() {
			HookUtils::SafeWrite32(JIPUtils::GetAddress(0x1001359D) + 1, size_t(&cVersionString));
		}

	}

#pragma endregion

	void InitData() {
		JIPUtils::Init();
	}

	void InitLoadHooks() {
		if (!JIPUtils::IsValid())
			return;

		LogMover::InitHooks();
#ifdef GAME
		JIPSettings::InitConditionalHooks();
		EarlyFixedStrings::InitHooks();
		GameSettingFix::InitHooks();
		VersionPrint::InitHooks();
		SanerWeaponWobbleHook::InitHooks();
		ProjectileLightFix::InitHooks();
		ModelFixes::InitHooks();
		FormFlagsFix::InitHooks();
		ChemDurationKeywords::InitHooks();
#endif
	}

	void InitHooks() {
		if (!JIPUtils::IsValid())
			return;

#ifdef GAME
		UpdateDataFix::InitHooks();
		ConsoleCmdFix::InitHooks();
		NotifyDurationFix::InitHooks();
		CloseActiveMenuFix::InitHooks();
		FireWeaponFix::InitHooks();
		ItemDescriptionFixFix::InitHooks();
		ModelReloadFix::InitHooks();
		PerkEntryFix::InitHooks();
		WeaponModEffectsFix::InitHooks();
		OnMenuClickFix::InitHooks();
		GetMenuItemListRefsFix::InitHooks();
		WaterRenderFix::InitHooks();
		GetSelectedItemRefFix::InitHooks();
		Update3DTweak::InitHooks();
		AddItemAltNoCond::InitHooks();
		SerializationFixes::InitHooks();
		EDIDLookupFix::InitHooks();
		OnRagdollEventFix::InitHooks();
		SetAnimActionProcessCheck::InitHooks();

		ModelFixes::InitStrings();
		ChemDurationKeywords::InitStrings();
#endif
	}

	void InitCommandHooks() {
		if (!JIPUtils::IsValid())
			return;

		SetOnDialogTopicEventHandlerEx::InitHooks();
		RespawnDisableFix::InitHooks();
		BetterSearch::InitHooks();
		PowerArmorCondition::InitHooks();
		CursorPosUICords::InitHooks();
#ifdef GAME
		CopyFaceGenFromFix::InitHooks();
		SoundSourceFileFix::InitHooks();
		LeveledListFixes::InitHooks();
		TriggerLightningFXFix::InitHooks();
		SetHotkeyItemRefFix::InitHooks();
		SetAnimFreqBufferFix::InitHooks();
		BetterSetPosEx::InitHooks();
#endif
	}

	void InitDeferredHooks() {
		if (!JIPUtils::IsValid())
			return;
	}
}
