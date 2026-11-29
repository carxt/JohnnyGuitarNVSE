#pragma once

#include "Bethesda/Script.hpp"

class TESObjectREFR;
class Script;
class ScriptLocals;
struct PluginInfo;

enum CommandReturnType : uint8_t
{
	kRetnType_Default,
	kRetnType_Form,
	kRetnType_String,
	kRetnType_Array,
	kRetnType_ArrayIndex,
	kRetnType_Ambiguous,

	kRetnType_Max
};

#define COMMAND_ARGS_EX		const ScriptParameter *apParameters, const uint8_t* apScriptData, uint32_t& arOffset, Script* apScript, ScriptLocals* apLocals
#define PASS_COMMAND_ARGS	apParameters, apScriptData, apCallerRef, apContainerRef, apScript, apLocals, arResult, arOffset
#define PASS_CMD_ARGS_EVAL	apCallerRef, aParam1, aParam2, arResult
#define EXTRACT_ARGS_EX		apParameters, apScriptData, arOffset, apScript, apLocals
#define PASS_FMTSTR_ARGS	apParameters, apScriptData, arOffset, apScript, apLocals
#define EXTRACT_ARGS		apParameters, apScriptData, arOffset, apCallerRef, apContainerRef, apScript, apLocals

consteval uint16_t GetParamCount(nullptr_t) { return 0; }
template <uint16_t N>
consteval uint16_t GetParamCount(const ScriptParameter(&arParams)[N]) { return N; }

//Macro to make ScriptFunction definitions a bit less tedious

#define DEFINE_CMD_FULL(name, altName, description, refRequired, numParams, paramInfo, parser) \
	extern SCRIPT_FN_EXECUTE(name); \
	inline SCRIPT_FN_DECL(name) = { \
	#name, \
	#altName, \
	0, \
	#description, \
	refRequired, \
	numParams, \
	paramInfo, \
	HANDLER(SCRIPT_FN_EXECUTE_NAME(name)), \
	parser, \
	nullptr, \
	0, \
	0 \
	};

#define DEFINE_CMD_FULL_VER(name, altName, description, refRequired, numParams, paramInfo, parser, major, minor, beta) \
	extern SCRIPT_FN_EXECUTE(##name##_##major##_##minor##_##beta##); \
	inline SCRIPT_FN_DECL(##name##_##major##_##minor##_##beta##) = { \
	#name, \
	#altName, \
	0, \
	#description, \
	refRequired, \
	numParams, \
	paramInfo, \
	HANDLER(SCRIPT_FN_EXECUTE_NAME(##name##_##major##_##minor##_##beta##)), \
	parser, \
	nullptr, \
	0, \
	0 \
	};

#define DEFINE_CMD_ALIAS(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, SCRIPT_FN_COMPILE_NAME(Default))	

#define DEFINE_CMD_ALT_EXP(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, SCRIPT_FN_COMPILE_NAME(Expression))	

#define DEFINE_CMD(name, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, SCRIPT_FN_COMPILE_NAME(Default))

#define DEFINE_COMMAND_EXP(name, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_EXP(name, , description, refRequired, paramInfo)

#define DEFINE_CMD_VER_EXP(name, description, refRequired, paramInfo, major, minor, beta) \
	DEFINE_CMD_FULL_VER(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, SCRIPT_FN_COMPILE_NAME(Expression), major, minor, beta)

#define DEFINE_COMMAND_PLUGIN(name, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, nullptr)

#define DEFINE_COMMAND_ALT_PLUGIN(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, nullptr)

#define DEFINE_COMMAND_PLUGIN_EXP(name, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, , description, refRequired, GetParamCount(paramInfo), paramInfo, SCRIPT_FN_COMPILE_NAME(Expression_Plugin))

#define DEFINE_COMMAND_ALT_PLUGIN_EXP(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_FULL(name, altName, description, refRequired, GetParamCount(paramInfo), paramInfo, SCRIPT_FN_COMPILE_NAME(Expression_Plugin))

// for commands which can be used as conditionals
#define DEFINE_CMD_ALT_COND_ANY(name, altName, description, refRequired, paramInfo, parser) \
	extern SCRIPT_FN_EXECUTE(name); \
	extern SCRIPT_FN_CONDITION(name); \
	inline SCRIPT_FN_DECL(name) = { \
	#name,	\
	#altName,		\
	0,		\
	#description,	\
	refRequired,	\
	GetParamCount(paramInfo),	\
	paramInfo,	\
	HANDLER(SCRIPT_FN_EXECUTE_NAME(name)),	\
	parser,	\
	HANDLER_EVAL(SCRIPT_FN_CONDITION_NAME(name)),	\
	0,	\
	0	\
	};

#define DEFINE_CMD_ALT_COND(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND_ANY(name, altName, description, refRequired, paramInfo, SCRIPT_FN_COMPILE_NAME(Default))

#define DEFINE_CMD_ALT_COND_PLUGIN(name, altName, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND_ANY(name, altName, description, refRequired, paramInfo, nullptr)

#define DEFINE_CMD_COND(name, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND(name, , description, refRequired, paramInfo)

#define DEFINE_CMD_COND_PLUGIN(name, description, refRequired, paramInfo) \
	DEFINE_CMD_ALT_COND_ANY(name, , description, refRequired, paramInfo, nullptr)


inline SCRIPT_FN_EXECUTE(Default) { return true; }
inline SCRIPT_FN_COMPILE(Default) { return true; }
inline SCRIPT_FN_CONDITION(Default) { return true; }
inline const pfnScriptCompile_t SCRIPT_FN_COMPILE_NAME(Expression_Plugin) = reinterpret_cast<pfnScriptCompile_t>(0x08000000);


#ifdef GAME
#define HANDLER(x)	x
#define HANDLER_EVAL(x)	x
#else
#define HANDLER(x) reinterpret_cast<pfnScriptExecute_t>(0x5CA000)
#define HANDLER_EVAL(x)	reinterpret_cast<pfnScriptCondition_t>(0x5BB810)
#endif