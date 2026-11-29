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

#define COMMAND_ARGS			const ScriptParameter* paramInfo, const uint8_t* scriptData, TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* eventList, double* result, uint32_t* opcodeOffsetPtr
#define COMMAND_ARGS_COMPILE	uint16_t numParams, const ScriptParameter* paramInfo, ScriptLine* lineBuf, ScriptCompileData* scriptBuf
#define COMMAND_ARGS_EVAL		TESObjectREFR* thisObj, void* arg1, void* arg2, double* result

using pfnScriptExecute_t	= bool(__cdecl*)(COMMAND_ARGS);
using pfnScriptCompile_t	= bool(__cdecl*)(COMMAND_ARGS_COMPILE);
using pfnScriptCondition_t	= bool(__cdecl*)(COMMAND_ARGS_EVAL);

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