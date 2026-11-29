#pragma once

#include "TESForm.hpp"
#include "BSStringT.hpp"

class ExtraDataList;
class ScriptLocals;
class ScriptVariable;
class TESQuest;
class ScriptReferencedObject;
class ScriptCompiler;
class ScriptCompileData;
struct ScriptLine;
struct ScriptParameter;
struct ScriptOperator;

class Script : public TESForm {
public:
	Script();
	~Script();

	struct Header {
		uint32_t	uiVariableCount;
		uint32_t	uiReferenceCount;
		uint32_t	uiDataSize;
		uint32_t	uiLastVariableID;
		bool		bIsQuestScript;
		bool		bIsMagicEffectScript;
		bool		bIsCompiled;
	};

	Header										kHeader;
	char*										pText;
	uint8_t*									pData;
#ifdef GAME
	float										fProfilerTimer;
	float										fQuestScriptDelay;
	float										fQuestScriptSeconds;
	TESQuest*									pQuest;
#endif
	BSSimpleList<ScriptReferencedObject*>		kReferences;
	BSSimpleList<ScriptVariable*>				kVariables;

	TESFORM_TYPE(Script);

	const Header* GetHeader() const;
	Header* GetHeader();

	bool GetIsCompiled() const;

	char* GetText() const;

#ifdef GAME
	float GetProfilerTimer() const;

	float GetQuestScriptSeconds() const;
#endif

	BSSimpleList<ScriptVariable*>* GetVariableList();

	BSSimpleList<ScriptReferencedObject*>* GetReferencedObjectList();

	bool IsUserDefinedFunction() const;

	ScriptLocals* CreateLocalsList();

	void Init(ScriptCompileData* apData);

#ifdef GAME
	void CompileAndRun(ScriptCompiler* apCompiler, SCRIPT_COMPILER_NAME aeCompilerName, TESObjectREFR* apOwnerRef);

	bool Run(TESObjectREFR* apOwner, ScriptLocals* apLocals, TESObjectREFR* apOwnerContainer, bool abIsPartialScript);

	static bool SetActionFlag(TESForm* apForm, ExtraDataList* apList, uint32_t aeEvent);

	static bool GetConsoleOuput();
#endif
};

#ifdef GAME
ASSERT_SIZE(Script, 0x54);
#else
ASSERT_SIZE(Script, 0x58);
#endif

union ScriptResult {
	double		dVal = 0.0;
	FormID		uiFormID;

	constexpr operator bool() const noexcept { return dVal != 0.0; }

	constexpr void SetForm(const TESForm* apForm) noexcept { uiFormID = apForm->GetFormID(); }

	constexpr void Reset() noexcept { dVal = 0.0; }
};
ASSERT_SIZE(ScriptResult, sizeof(double));

template<class T>
concept ConditionParamValue = std::is_pointer_v<T> || ((std::integral<T> || std::is_enum_v<T>) && requires { sizeof(T) <= sizeof(uintptr_t); });

union ConditionParameter {
	void*		p = nullptr;
	uint32_t	ui;
	int32_t		i;

	constexpr ConditionParameter(nullptr_t) noexcept : p(nullptr) {}
	template<ConditionParamValue T>
	constexpr ConditionParameter(const T aValue) noexcept : p(std::bit_cast<void*>(aValue)) {}

	template<ConditionParamValue T>
	constexpr T As() const noexcept { return *const_cast<T*>(reinterpret_cast<const T*>(&p)); }
};
ASSERT_SIZE(ConditionParameter, sizeof(uintptr_t));

#define SCRIPT_FN_ARGS_EXECUTE		const ScriptParameter* apParameters, const uint8_t* apScriptData, TESObjectREFR* apCallerRef, TESObjectREFR* apContainerRef, Script* apScript, ScriptLocals* apLocals, ScriptResult& arResult, uint32_t& arOffset
#define SCRIPT_FN_ARGS_COMPILE		uint16_t ausParamCount, const ScriptParameter* apParameters, ScriptLine* apLine, ScriptCompileData* apCompileData
#define SCRIPT_FN_ARGS_CONDITION	TESObjectREFR* apCallerRef, const ConditionParameter aParam1, const ConditionParameter aParam2, ScriptResult& arResult

#define SCRIPT_FN_DECL_NAME(x)	kScriptFunction_##x
#define SCRIPT_FN_DECL(x)		const ScriptFunction SCRIPT_FN_DECL_NAME(x)

#define SCRIPT_FN_EXECUTE_NAME(x)	Cmd_##x##_Execute
#define SCRIPT_FN_COMPILE_NAME(x)	Cmd_##x##_Compile
#define SCRIPT_FN_CONDITION_NAME(x)	Cmd_##x##_Condition

#define SCRIPT_FN_EXECUTE(x)	bool __cdecl SCRIPT_FN_EXECUTE_NAME(x)(SCRIPT_FN_ARGS_EXECUTE)
#define SCRIPT_FN_COMPILE(x)	bool __cdecl SCRIPT_FN_COMPILE_NAME(x)(SCRIPT_FN_ARGS_COMPILE)
#define SCRIPT_FN_CONDITION(x)	bool __cdecl SCRIPT_FN_CONDITION_NAME(x)(SCRIPT_FN_ARGS_CONDITION)

using pfnScriptExecute_t	= bool(__cdecl*)(SCRIPT_FN_ARGS_EXECUTE);
using pfnScriptCompile_t	= bool(__cdecl*)(SCRIPT_FN_ARGS_COMPILE);
using pfnScriptCondition_t	= bool(__cdecl*)(SCRIPT_FN_ARGS_CONDITION);

struct ScriptLine {
	uint32_t	uiLineNumber;
	char		cInput[512];
	uint32_t	uiInputSize;
	uint32_t	uiOffset;
	char		cOutput[512];
	uint32_t	uiOutputSize;
	uint32_t	uiOpcode;
	uint32_t	uiRefObjectIndex;
	uint32_t	eScriptError;
};

ASSERT_SIZE(ScriptLine, 0x41C);

struct ScriptParameter {
	const char*	pName;
	uint32_t	eType;
	bool		bOptional;
};
using ParamInfo = ScriptParameter;

ASSERT_SIZE(ScriptParameter, 0xC);

struct ScriptFunction {
	const char*				pFunctionName;
	const char*				pShortName;
	uint32_t				uiOpcode;
	const char*				pHelpText;
	bool					bReferenceRequired;
	uint16_t				usParamCount;
	const ScriptParameter*	pParams;
	pfnScriptExecute_t		pfnExecute;
	pfnScriptCompile_t		pfnCompile;
	pfnScriptCondition_t	pfnCondition;
	bool					bEditorFilter;			// Condition func exists in GECK. Usually. Even then, doesn't look like it's used
	bool					bInvalidatesCellList;	// If called by a ref script, stops script execution for *all* cells for the current frame. 
													// (Set in DeleteReference, ToggleMultiBoundCheck, Activate, MoveToMarker, ForceTakeCover, ForceFlee, ExitGame, MoveToMarkerWithFade)
};
using CommandInfo = ScriptFunction;

ASSERT_SIZE(ScriptFunction, 0x28);