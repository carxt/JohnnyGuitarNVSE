#pragma once

#include "BaseFormComponent.hpp"
#include "BSStringT.hpp"
#include "BSSimpleList.hpp"
#include "TESFile.hpp"
#include "BSTCaseInsensitiveStringMap.hpp"
#include "Gamebryo/NiTLargePrimitiveArray.hpp"

#define IS_FORM_TYPE(form, type) (form->GetFormType() == FORM_TYPE::##type)

class NiColor;
class BGSSaveGameBuffer;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class TESObjectREFR;
class TESBoundObject;
class Script;
struct TESBitArrayFile;

struct FORM_ENUM_STRING {
	uint8_t			ucFormID;
	const char*		pFormString;
	uint32_t		uiFormString;
};

class TESForm : public BaseFormComponent {
public:
	TESForm();
	
	virtual					~TESForm();
	virtual void			InitializeData();
	virtual void			ClearData();
	virtual bool			ProcessBeforeSave(); // NavMesh returns false, rest 1, NavMeshInfoMap does shit
	virtual bool			Load(TESFile* apFile);
	virtual bool			LoadPartial(TESFile* apFile);
	virtual bool			Save(TESFile* apFile);
	virtual void			SaveAlt();					// Writes data
	virtual bool			LoadEdit(TESFile* apFile);
	virtual bool			SaveEdit(TESFile* apFile);
	virtual bool			SavesBefore(FORM* apForm) const;
	virtual bool			SavesBeforeAlt(TESForm* apForm) const;
	virtual TESForm*		CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap);
	virtual void			PostDuplicateProcess(NiTPointerMap<TESForm*, TESForm*>* apCopyMap);
#ifdef GAME
	virtual void			AddChange(uint32_t auiChangedFlags);
	virtual void			RemoveChange(uint32_t auiChangedFlags);
	virtual uint32_t		GetSaveSize(uint32_t auiChangedFlags) const;
	virtual void			SaveGameBGS(BGSSaveGameBuffer* apBuffer);
	virtual void			SaveGameTES(uint32_t auiChangedFlags);
	virtual void			LoadGameBGS(BGSSaveGameBuffer* apBuffer);
	virtual void			LoadGameTES(uint32_t auiChangedFlags, uint32_t auiCurrentFlags);
	virtual void			InitLoadGameBGS(BGSSaveGameBuffer* apBuffer);
	virtual void			InitLoadGameTES(uint32_t auiFlags, uint32_t auiOldFlags);
	virtual void			FinishInitLoadGameTES(uint32_t auiFlags, uint32_t auiOldFlags);
	virtual void			RevertBGS(BGSLoadFormBuffer* apBuffer);
	virtual void			RevertTES(uint32_t auiChangedFlags);
	virtual void			LoadQueuedFormData(uint16_t ausSize);
	virtual bool			FindInFileFast(TESFile* apFile);
	virtual void			CheckSaveGame(BGSLoadFormBuffer* apBuffer);
	virtual void			FinishLoadGameBGS(BGSLoadFormBuffer* apBuffer);
#endif
	virtual void			InitItem();
	virtual uint32_t		GetSavedFormType() const;
	virtual void			GetFormDetailedString(BSString& arDest) const;
	virtual bool			GetQuestObject() const;
	virtual bool			GetHasSpokenFlag() const;
	virtual bool			GetHavokDeath() const;
	virtual bool			GetRandomAnim() const;
	virtual bool			GetNeedtoChangeProcess() const;
	virtual bool			GetDangerous() const;
	virtual bool			GetHasSpecificTextures() const;
	virtual bool			GetObstacle() const;
	virtual bool			GetNavMeshGround() const;
	virtual bool			GetOnLocalMap() const;
	virtual void			SetCastsShadows(bool abShadowCaster);
	virtual NiColor*		GetEmittanceColor();
	virtual void			SetDelete(bool abDeleted);
	virtual void			SetAltered(bool abAltered);
	virtual void			SetQuestObject(bool abQuestObject);
	virtual void			SetHasSpokenFlag(bool abTalkedTo);
	virtual void			SetHavokDeath(bool abDied);
	virtual void			SetNeedToChangeProcess(bool abChange);
#ifdef EDITOR
	virtual uint32_t		GetNavMeshGenType() const;
#endif
	virtual void			SaveObjectBound() const;
	virtual void			LoadObjectBound(TESFile* apFile);
	virtual bool			IsBoundObject() const;
	virtual bool			IsObject() const;
	virtual bool			IsMagicItem() const;
	virtual bool			IsReference() const;
	virtual bool			IsArmorAddon() const;
	virtual bool			IsActorBase() const;
	virtual bool			IsMobileObject() const;
	virtual bool			IsActor() const;
	virtual uint32_t		GetRefCount() const;
	virtual void			Copy(TESForm* apCopy);
	virtual bool			Compare(TESForm* apForm);
	virtual bool			BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly) const;
	virtual void			CreateGroupData(FORM* apForm, FORM* apOutGroupFORM) const;
#ifdef EDITOR
	virtual const char*		GetFormEditorID() const;
#endif
	virtual bool			IsParentForm() const;
	virtual bool			IsParentFormTree() const;
	virtual bool			IsFormTypeChild(uint8_t aucFormType) const;
#ifdef GAME
	virtual bool			Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abSound, TESBoundObject* apObjectToGet, int32_t aiCount);
#else
	virtual bool			Unk_67() const;
	virtual bool			Unk_68();
	virtual void			GetAssetPath(BSString& arPath);
	virtual void			Unk_70();
	virtual void			Unk_71();
	virtual void			Unk_72();
	virtual bool			Unk_73(int,int,int);
	virtual void			Unk_74(TESForm*);
	virtual bool			Unk_75(int);
	virtual void			Unk_76(BSSimpleList<TESFile*>* apFiles, BSString& arString) const;
	virtual bool			Unk_77(TESBitArrayFile* apFile, uint32_t); // Checkout?
	virtual bool			Unk_78();
	virtual bool			Unk_79(TESBitArrayFile* apFile); // Undo checkout?
	virtual void			Unk_80(); // Deletes the file list
	virtual bool			Unk_81(); // Revert or Reload
#endif
	virtual void			SetFormID(uint32_t auiID, bool abUpdateFile);
#ifdef EDITOR
	virtual bool			Unk_83();
	virtual bool			DialogCallback(HWND ahWindow, UINT unnamedParam2, WPARAM unnamedParam3, LPARAM unnamedParam4, DWORD&);
	virtual bool			HasAllRequiredDlgItems(HWND ahWindow) const;
	virtual void			LoadDialog(HWND ahWindow) const;
	virtual void			Unk_87(HWND ahWindow);
	virtual void			Unk_88(HWND ahWindow);
	virtual INT_PTR			OpenDialog(HWND ahParent, bool abUnk1, bool abUnk2);
	virtual void 			CreateDisplayString(void*) const;
	virtual int32_t			CompareOrder(TESForm* apForm, int32_t aiMode); // -3/3 compares by TESFullName, -2/2 by FormID, -1/1 by EDID
	virtual void			Unk_92(HWND);
#endif
	virtual const char*		GetObjectTypeName() const;
#ifdef GAME
	virtual const char*		GetFormEditorID() const;
	virtual bool			SetFormEditorID(const char* apEDID);
#endif

	struct EditorData {
		BSString	strEditorID;
		uint32_t	uiVCMasterFormID;
		uint32_t	uiVCRevision;
	};

	struct ALIGN4 _FormFlags {
		enum Flags : uint32_t {
			MASTER					= 1u << 0, // TESForm
			ALTERED					= 1u << 1, // TESForm

			INITIALIZED				= 1u << 3, // TESForm
			NO_COLLISION			= 1u << 4, // TESForm
			DELETED					= 1u << 5, // TESForm
			TREE_LOD				= 1u << 6, // TESBoundObject
			HAS_SPOKEN				= 1u << 6, // Actor
			IN_PLACEABLE_WATER		= 1u << 6, // TESBoundObject (!TESObjectDOOR)
			HIDDEN_DOOR				= 1u << 6, // TESObjectDOOR
			BORDER_REGION			= 1u << 6, // TESRegion
			CONSTANT				= 1u << 6, // TESGlobal
			FIRE_OFF				= 1u << 7, // TESForm
			DROPPED					= 1u << 8, // TESObjectREFR (!TESObjectDOOR)
			INACCESSIBLE			= 1u << 8, // TESObjectREFR (TESObjectDOOR)
			ON_LOCAL_MAP			= 1u << 9, // TESBoundObject
			CASTS_SHADOWS			= 1u << 9,  // TESObjectREFR (TESObjectLIGH)
			MOTION_BLUR				= 1u << 9,  // TESObjectREFR (BGSMovableStatic)
			QUEST_ITEM				= 1u << 10, // TESBoundObject
			PERSISTENT				= 1u << 10, // TESObjectREFR
			PERSISTENT_CELL			= 1u << 10, // TESObjectCELL
			DISPLAY_ON_MAIN_MENU	= 1u << 10, // TESLoadScreen
			DISABLED				= 1u << 11, // TESObjectREFR, NavMesh
			IGNORED					= 1u << 12, // TESForm (TESFile)
			EMPTY					= 1u << 13, // TESFlora
			RESET_DESTRUCT			= 1u << 13, // BGSDestructibleObjectForm
			NO_VOICE_FILTER			= 1u << 13, // BGSTalkingActivator
			HAS_RESULTS				= 1u << 13, // TESTopicInfo, TESTopic
			TEMPORARY				= 1u << 14, // TESForm
			PARTIAL					= 1u << 14, // TESForm (TESFile)
			VISIBLE_DISTANT			= 1u << 15, // TESForm
			RANDOM_ANIM_START		= 1u << 16, // TESObjectACTI, TESObjectLIGH, TESObjectCONT, TESObjectDOOR, TESFurniture, BGSTalkingActivator, BGSTerminal, BGSMovableStatic
			HIGH_PRIORITY_LOD		= 1u << 16, // TESObjectREFR
			HAVOK_DEATH				= 1u << 16, // Actor
			NEED_TO_CHANGE_PROCESS	= 1u << 17, // MobileObject
			DANGEROUS				= 1u << 17, // TESObjectACTI
			RADIO_STATION			= 1u << 17, // BGSTalkingActivator
			OFF_LIMITS				= 1u << 17, // TESObjectCELL
			COMPRESSED				= 1u << 18, // TESForm (TESFile)
			TARGETED				= 1u << 18, // TESObjectREFR
			STARTS_DEAD				= 1u << 19, // TESActorBase
			HAS_TEMP_3D				= 1u << 19, // TESObjectREFR
			SPECIFIC_TEXTURES		= 1u << 19, // TESBoundObject (!TESActorBase)
			CANT_WAIT				= 1u << 19, // TESWorldSpace, TESObjectCELL
			CENTER_ON_CREATION		= 1u << 20, // TESObjectREFR (!Actor)
			IGNORE_FRIENDLY_HITS	= 1u << 20, // Actor
			STILL_LOADING			= 1u << 21, // TESForm
			BEING_DROPPED			= 1u << 22, // TESOBjectREFR
			DESTROYED				= 1u << 23, // TESObjectREFR
#if USE_JIP_CHANGES
			NO_HAVOK_SAVE			= 1u << 23, // TESObjectCELL
#endif
			DESTRUCTIBLE			= 1u << 24, // TESObjectREFR
			OBSTACLE				= 1u << 25, // TESBoundObject
			NO_AI_ACQUIRE			= 1u << 25, // TESObjectREFR
			VATS_TARGET_OVERRIDE	= 1u << 26, // TESObjectREFR
			NAVMESH_GEN_FILTER		= 1u << 26, // GECK - TESObjectREFR, TESObjectACTI, TESObjectCONT, BGSStaticCollection 
			DISABLE_FADE			= 1u << 27, // TESObjectREFR
			NAVMESH_GEN_BOUND_BOX	= 1u << 27, // GECK - TESObjectREFR, TESObjectACTI, TESObjectCONT, BGSStaticCollection 
			NON_PIPBOY_RADIO		= 1u << 28, // TESObjectACTI
			REFLECTED_BY_AUTO_WATER = 1u << 28, // TESObjectREFR
			CHILD_CAN_USE			= 1u << 29, // TESObjectACTI, TESFurniture, BGSIdleMarker
			REFRACTED_BY_AUTO_WATER = 1u << 29, // TESObjectREFR
			CONTINUOUS_BROADCAST	= 1u << 30, // BGSTalkingActivator
			NAVMESH_GEN_GROUND		= 1u << 30, // GECK - TESObjectREFR, TESObjectACTI, TESObjectCONT, BGSStaticCollection
#if USE_RTM_CHANGES
			PAUSED_IN_MENU_MODE		= 1u << 30, // EffectSetting
#endif

			IS_KEYWORD				= 1u << 30, // TESRecipeCategory (Added by JohnnyGuitar)

			TAKEN = DELETED | ALTERED,
		};
	};
	using FormFlags = _FormFlags::Flags;

	uint8_t					eFormType;
#if USE_JIP_CHANGES // JIP
	Bitfield8				ucJIPFormFlags5;
	Bitfield16				usJIPFormFlags6;
#endif
	Bitfield<_FormFlags>	uiFormFlags;
	FormID					uiFormID;
#ifdef GAME
	BSSimpleList<TESFile*>	kFiles;
#else
	EditorData				kEditorData;
	BSSimpleList<TESFile*>	kFiles;
	bool					bUnk28;
#endif

	FormID		GetFormID() const;
	FORM_TYPE	GetFormType() const;
	uint8_t		GetCompileIndex() const;

	uint32_t	GetFormEditorIDLength() const;

	static const char* GetFormTypeName(uint32_t auiFormType);
	const char* GetFormTypeName() const;

	static const char* GetFormTypeString(uint32_t auiFormType);
	const char* GetFormTypeString() const;

#ifdef GAME
	static constexpr AddressPtr<NiTPointerMap<FormID, TESForm*>*, 0x11C54C0>					pAllForms;
	static constexpr AddressPtr<BSTCaseInsensitiveStringMap<TESForm*>*, 0x11C54C8>				pAllFormsByEditorID;
	static constexpr AddressPtr<NiTLargePrimitiveArray<TESForm*>*, 0x11C54C4>					pAlteredForms;
#else
	static constexpr AddressPtr<NiTPointerMap<FormID, TESForm*>*, 0xED56CC>						pAllForms;
	static constexpr AddressPtr<BSTCaseInsensitiveStringMap<TESForm*>*, 0xED56D4>				pAllFormsByEditorID;
	static constexpr AddressPtr<NiTLargePrimitiveArray<TESForm*>*, 0xED56D0>					pAlteredForms;
	static constexpr AddressPtr<NiTPointerMap<TESForm*, BSSimpleList<TESForm*>*>*, 0xED56D8>	pUsageMap;
#endif

#ifdef EDITOR
	bool SetFormEditorID(const char* apEDID);
#endif

	bool IsWeapon() const { return eFormType == FORM_TYPE::TESObjectWEAP; }
	bool IsArmor() const { return eFormType == FORM_TYPE::TESObjectARMO; }

	bool GetMaster() const;
	void SetMaster(bool abVal);

	bool GetAltered() const;
	// Set is virtual

	bool GetInitialized() const;
	void SetInitialized(bool abVal);

	bool GetNoCollision() const;
	void SetNoCollision(bool abVal);

	bool GetDeleted() const;
	// Set is virtual

	bool GetTreeLOD() const;
	void SetTreeLOD(bool abVal);

	bool GetInPlaceableWater() const;
	void SetInPlaceableWater(bool abVal);

	bool GetBorderRegion() const;
	void SetBorderRegion(bool abVal);

	bool GetFireOff() const;
	void SetFireOff(bool abVal);

	bool GetDisabled() const;
	void SetDisabled(bool abVal);

	bool GetEmpty() const;
	void SetEmpty(bool abVal);

	bool GetResetDestruct() const;
	void SetResetDestruct(bool abVal);

	bool GetHasResults() const;
	void SetHasResults(bool abVal);

	bool GetTemporary() const;
	void SetTemporary();

	bool GetMustBeVisibleDistant() const;
	void SetMustBeVisibleDistant(bool abVal);

	bool IsStillLoading() const;
	void SetStillLoading(bool abVal);

	bool GetBeingDropped() const;
	void SetBeingDropped(bool abVal);

	bool GetDestroyed() const;
	void SetDestroyed(bool abVal);

	bool GetDestructible() const;
	void SetDestructible(bool abVal);

	bool GetNoAIAcquire() const;
	void SetNoAIAcquire(bool abVal);

	bool GetVATSTarget() const;
	void SetVATSTarget(bool abVal);

	bool GetDisableFade() const;
	void SetDisableFade(bool abVal);

	bool GetReflectedByAutoWater() const;
	void SetReflectedByAutoWater(bool abVal);

	bool GetRefractedByAutoWater() const;
	void SetRefractedByAutoWater(bool abVal);

	bool GetChildCanUse() const;
	void SetChildCanUse(bool abVal);

	// Get is virtual
	void SetContinuousBroadcast(bool abVal);

	bool GetDisabledOrDeleted() const;

	TESFile* GetFile(int32_t aiIndex) const;
	TESFile* GetOwnerMaster() const;
	FormID GetFormIDWithoutIndex() const;
	uint32_t GetFileCount() const;

#ifdef EDITOR
	void AddUser(const TESForm* apUser);
	void RemoveUser(const TESForm* apUser);
	uint32_t GetUserCount() const;
#endif

	static void AddChunk(uint32_t aeChunkID);

	// GAME - 0x485910
	template<class T>
		requires (std::integral<T> || std::floating_point<T>)
	static void AddChunk(uint32_t aeChunkID, const T& arData) {
		if constexpr (std::is_integral_v<T>) {
			__AddChunkData(aeChunkID, &arData, sizeof(T));
		}
		else {
			using FloatType = std::conditional_t<std::same_as<T, float>, uint32_t, uint64_t>;
			FloatType data = std::bit_cast<FloatType>(arData);
			__AddChunkData(aeChunkID, &data, sizeof(FloatType));
		}
	}
	
	static void __AddChunkData(uint32_t aeChunkID, const void* apData, uint32_t auiSize);

	static void AddCompileIndex(FormID& arFormID, const TESFile* apFile);

	static TESForm* GetFormByNumericID(FormID auiFormID);
	static TESForm* GetFormByEditorID(const char* apEDID);

#if USE_JG_CHANGES && GAME
	static PSRWLOCK GetEditorIDMapLock();
#endif

	static const FORM_ENUM_STRING* GetFormEnumString(uint8_t aucFormType);

	static uint32_t GetFormTypeFromFormString(uint32_t auiFormString);

#ifdef EDITOR
	static bool FixEditorID(char* apEDID);
#endif
};

#ifdef GAME
ASSERT_SIZE(TESForm, 0x18);
#else
ASSERT_SIZE(TESForm, 0x2C);
#endif

#ifdef GAME
// GECK uses TESFormIDListView
using TESFormBase = TESForm;
#else
class TESFormIDListView : public TESForm {
public:
	virtual void Unk_94(HWND, const char*);// Fills the form list
	virtual void Unk_95(HWND);
};

ASSERT_SIZE(TESFormIDListView, sizeof(TESForm));

// Game uses TESForm
using TESFormBase = TESFormIDListView;
#endif