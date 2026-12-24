#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Script.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/GameData.h"

#include "OBSE/EventManager.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/ModTable.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/ExtraDataObjects.h"

enum EScriptMode {
	eScript_HasScript,
	eScript_Get,
	eScript_Remove,
};

static bool GetScript_Execute(COMMAND_ARGS, EScriptMode eMode)
{
	result = 0;
	TESForm* form = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
	}

	TESScriptableForm* scriptForm = dynamic_cast<TESScriptableForm*>((TESForm*)(form));
	Script* script = (scriptForm) ? scriptForm->GetFormScript() : NULL;

	if (eMode == eScript_HasScript) {
		result = (script != NULL) ? 1 : 0;
	} else {
		if (script) {
			UInt32* refResult = (UInt32*)&result;
			*refResult = script->GetFormID();
		}
		if (eMode == eScript_Remove && scriptForm) {
			scriptForm->SetFormScript(NULL);
		}
	}

	return true;
}

static bool Cmd_IsScripted_Execute(COMMAND_ARGS)
{
	return GetScript_Execute(PASS_COMMAND_ARGS, eScript_HasScript);
}

static bool Cmd_GetScript_Execute(COMMAND_ARGS)
{
	return GetScript_Execute(PASS_COMMAND_ARGS, eScript_Get);
}

static bool Cmd_RemoveScript_Execute(COMMAND_ARGS)
{
	return GetScript_Execute(PASS_COMMAND_ARGS, eScript_Remove);
}

static bool Cmd_SetScript_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32* refResult = (UInt32*)&result;

	TESForm* form = NULL;
	TESForm* scriptArg = NULL;
	bool bModifyingThisObj = false;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &scriptArg, &form);
	form = TryGetREFRParent(form);
	if (!form) {
		if (!thisObj) return true;
		form = ((TESForm*)thisObj->GetObjectReference());
		bModifyingThisObj = true;
	}

	TESScriptableForm* scriptForm = dynamic_cast<TESScriptableForm*>((TESForm*)(form));
	if (!scriptForm) return true;

	Script* script = dynamic_cast<Script*>((TESForm*)(scriptArg));
	if (!script) return true;

	// we can't get a magic script here
	if (script->IsMagicScript()) return true;

	if (script->IsQuestScript() && form->GetFormType() == kFormType_Quest) {
		if (scriptForm->GetFormScript())
			*refResult = scriptForm->GetFormScript()->GetFormID();

		// if the quest already has an eventlist, destroy it and create a new one
		TESQuest* quest = OBLIVION_CAST(form, TESForm, TESQuest);
		if (quest->GetScriptLocals()) {
			delete quest->GetScriptLocals();
			quest->SetScriptLocals(script->CreateEventList());
		}

		scriptForm->SetFormScript(script);
	} else if (script->IsObjectScript()) {
		if (scriptForm->GetFormScript()) {
			*refResult = scriptForm->GetFormScript()->GetFormID();
		}
		if (bModifyingThisObj) {
			// create or replace event list
			ExtraScript* xScript = (ExtraScript*)thisObj->GetExtra()->GetExtraData(EXTRA_SCRIPT);
			if (xScript) {
				if (xScript->pScriptVars) {
					delete xScript->pScriptVars;
					xScript->pScript = script;
					xScript->pScriptVars = script->CreateEventList();
				}
			}
			else {
				xScript = new ExtraScript(script);
				thisObj->GetExtra()->AddExtra(xScript);
			}
		}

		scriptForm->SetFormScript(script);
	}	return true;
}

static bool Cmd_IsFormValid_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	result = 0;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form) && form)
		result = 1;
	return true;
}

static bool Cmd_IsReference_Execute(COMMAND_ARGS)
{
	TESForm* refr = NULL;
	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &refr))
		if (refr && IsReferenceForm(refr)) result = 1;

	return true;
}

enum {
	eScriptVar_Get = 1,
	eScriptVar_GetRef,
	eScriptVar_Has,
};

static bool GetVariable_Execute(COMMAND_ARGS, UInt32 whichAction)
{
	char varName[256] = { 0 };
	TESQuest* quest = NULL;
	Script* targetScript = NULL;
	ScriptEventList* targetEventList = NULL;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &varName, &quest))
		return true;
	if (quest)
	{
		TESScriptableForm* scriptable = dynamic_cast<TESScriptableForm*>((TESQuest*)(quest));
		targetScript = scriptable->GetFormScript();
		targetEventList = quest->GetScriptLocals();
	}
	else if (thisObj)
	{
		TESScriptableForm* scriptable = dynamic_cast<TESScriptableForm*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (scriptable)
		{
			targetScript = scriptable->GetFormScript();
			targetEventList = thisObj->GetScriptVariables();
		}
	}

	if (targetScript && targetEventList)
	{
		Script::VariableInfo* varInfo = targetScript->GetVariableByName(varName);
		if (whichAction == eScriptVar_Has)
			return varInfo ? true : false;
		else if (varInfo)
		{
			SCRIPT_LOCAL* var = targetEventList->GetVariable(varInfo->data.uiID);
			if (var)
			{
				if (whichAction == eScriptVar_Get)
					result = var->fValue;
				else if (whichAction == eScriptVar_GetRef)
				{
					UInt32* refResult = (UInt32*)&result;
					*refResult = (*(UInt64*)&var->fValue);
				}
				return true;
			}
		}
	}

	return false;
}

static bool Cmd_HasVariable_Execute(COMMAND_ARGS)
{
	result = 0;
	if (GetVariable_Execute(PASS_COMMAND_ARGS, eScriptVar_Has))
		result = 1;

	return true;
}

static bool Cmd_GetVariable_Execute(COMMAND_ARGS)
{
	GetVariable_Execute(PASS_COMMAND_ARGS, eScriptVar_Get);
	return true;
}

static bool Cmd_GetRefVariable_Execute(COMMAND_ARGS)
{
	GetVariable_Execute(PASS_COMMAND_ARGS, eScriptVar_GetRef);
	return true;
}

static bool Cmd_GetArrayVariable_Execute(COMMAND_ARGS)
{
	if (!ExpressionEvaluator::Active()) {
		ShowRuntimeError(scriptObj, "GetArrayVariable must be called within the context of an OBSE expression");
		return false;
	}

	GetVariable_Execute(PASS_COMMAND_ARGS, eScriptVar_Get);
	return true;
}

static bool Cmd_CompareScripts_Execute(COMMAND_ARGS)
{
	Script* script1 = NULL;
	Script* script2 = NULL;
	result = 0;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &script1, &script2))
		return true;
	script1 = dynamic_cast<Script*>((TESForm*)(script1));
	script2 = dynamic_cast<Script*>((TESForm*)(script2));

	if (script1 && script2 && script1->GetDataLength() == script2->GetDataLength())
	{
		if (script1 == script2)
			result = 1;
		else if (!memcmp(script1->GetCompiledData(), script2->GetCompiledData(), script1->GetDataLength()))
			result = 1;
	}

	return true;
}

static bool Cmd_ResetAllVariables_Execute(COMMAND_ARGS)
{
	//sets all vars to 0
	result = 0;

	ScriptEventList* list = eventList;			//reset calling script by default
	if (thisObj)								//call on a reference to reset that ref's script vars
		list = thisObj->GetScriptVariables();

	if (list)
		result = list->ResetAllVariables();

	return true;
}

// <Modified from original>
static bool Cmd_GetFormFromMod_Execute(COMMAND_ARGS)
{
	char refIDString[0x20] = { 0 };
	char modName[0x100] = { 0 };
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &modName, &refIDString))
	{
		UInt32 modIndex = PluginFormID::Created;
		if (_stricmp(modName, "NONE"))	// pass "NONE" to look up dynamic form (in savegame)
		{
			modIndex = ModTable::Get().GetModIndex(modName);
			if (modIndex == PluginFormID::Invalid)	// mod not loaded
				return true;
		}

		UInt32 rawID;
		if(sscanf_s(refIDString, "%x", &rawID) == 1)
		{
			const bool runtimeHandle = (rawID >> 24) == PluginFormID::FirstExtended &&
				strspn(refIDString, "0123456789abcdefABCDEF") == 8 && !refIDString[8] &&
				PluginFormID::Decode(rawID).slot == modIndex;
			const UInt32 refID = runtimeHandle ? rawID : PluginFormID::Find(modIndex, rawID & PluginFormID::LocalMask);
			DEBUG_PRINT("Fixed refID = %08x", refID);

			TESForm* form = LookupFormByID(refID);
			if (form)
				*refResult = refID;
		}
	}

	return true;
}

// explicit refs: the script's referenced objects that are not ref variables
static Script::RefVariable* GetNthExplicitRefVar(Script* script, UInt32 n, UInt32* outCount)
{
	UInt32 count = 0;
	for (BSSimpleList<Script::RefVariable*>* entry = script->GetReferencedObjectList(); entry && !entry->IsEmpty(); entry = entry->m_pkNext)
	{
		Script::RefVariable* var = entry->m_item;
		if (var && var->uiVariableID == 0)
		{
			if (count == n)
				return var;
			count++;
		}
	}
	if (outCount)
		*outCount = count;
	return NULL;
}

static Script* GetScriptArg(TESObjectREFR* thisObj, TESForm* form)
{
	Script* targetScript = NULL;
	if (form)
		targetScript = dynamic_cast<Script*>((TESForm*)(form));
	else if (thisObj)
	{
		TESScriptableForm* scriptable = dynamic_cast<TESScriptableForm*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (scriptable)
			targetScript = scriptable->GetFormScript();
	}

	return targetScript;
}

static bool Cmd_GetNumExplicitRefs_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	Script* targetScript = NULL;
	result = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
	{
		targetScript = GetScriptArg(thisObj, form);
		if (targetScript)
		{
			UInt32 count = 0;
			GetNthExplicitRefVar(targetScript, (UInt32)-1, &count);
			result = count;
		}
	}

	if (IsConsoleMode())
		Console_Print("GetNumExplicitRefs >> %.0f", result);

	return true;
}

static bool Cmd_GetNthExplicitRef_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	UInt32 refIdx = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &refIdx, &form))
	{
		Script* targetScript = GetScriptArg(thisObj, form);
		if (targetScript)
		{
			Script::RefVariable* var = GetNthExplicitRefVar(targetScript, refIdx, NULL);
			if (var && var->pForm)
			{
				*refResult = var->pForm->GetFormID();
				if (IsConsoleMode())
					Console_Print("GetNthExplicitRef >> %s (%08x)", GetFullName(var->pForm), *refResult);
			}
		}
	}

	return true;
}

static bool Cmd_RunScripts_Execute(COMMAND_ARGS)
{
	if (thisObj)
		result = thisObj->RunScript() ? 1 : 0;

	return true;
}

static bool Cmd_RunScript_Execute(COMMAND_ARGS)
{
	TESForm* scriptForm = NULL;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &scriptForm))
	{
		Script* script = OBLIVION_CAST(scriptForm, TESForm, Script);
		if (script)
		{
			bool runResult = script->Execute(thisObj, 0, 0, false);
			Console_Print("ran script, returned %s",runResult ? "true" : "false");
		}
	}

	return true;
}

static bool ExtractEventCallback(ExpressionEvaluator& eval, EventManager::EventCallback* outCallback, char* outName)
{
	if (eval.ExtractArgs() && eval.NumArgs() >= 2) {
		const char* eventName = eval.Arg(0)->GetString();
		Script* script = OBLIVION_CAST(eval.Arg(1)->GetTESForm(), TESForm, Script);
		if (eventName && script) {
			strcpy_s(outName, 0x20, eventName);
			TESObjectREFR* sourceFilter = NULL;
			TESForm* targetFilter = NULL;
			TESObjectREFR* thisObjFilter = NULL;
			bool found_f = false, found_s = false;
			bool isInputEvent = (_stricmp(eventName, "OnKeyEvent") == 0 || _stricmp(eventName, "OnControlEvent") == 0);
			// any filters?
			//TODO respect the parameters
			//TODO rewrite the event system parameter handling. The type punning here is HORRIBLE
		//TODO make the checks on the compile command, and optimize runtime code.
			for (UInt32 i = 2; i < eval.NumArgs(); i++) {
				const TokenPair* pair = eval.Arg(i)->GetPair();
				if (pair && pair->left && pair->right) {
					const char* key = pair->left->GetString();
					if (key) {
						if (!_stricmp(key, "ref") || !_stricmp(key, "first")) {
							found_f = true;
							if (isInputEvent) 
								sourceFilter = (TESObjectREFR*)(intptr_t)(SInt32)pair->right->GetNumber();
							else sourceFilter = OBLIVION_CAST(pair->right->GetTESForm(), TESForm, TESObjectREFR);
						}
						else if (!_stricmp(key, "object") || !_stricmp(key, "second")) {
							found_s = true;
							if (isInputEvent)
								targetFilter = (TESObjectREFR*)(intptr_t)(SInt32)pair->right->GetNumber();

							// special-case MGEF
							else if (!_stricmp(eventName, "onmagiceffecthit")) {
								const char* effStr = pair->right->GetString();
								if (effStr && strlen(effStr) == 4) {
									targetFilter = (EffectSetting*)EffectSettingCollection::GetEffectSetting((MagicSystem::EffectID)*((UInt32*)effStr));
								}
							}
							else if (!_stricmp(eventName, "onhealthdamage")) {
								// special-case OnHealthDamage - don't filter by damage, do filter by damaged actor
								thisObjFilter = OBLIVION_CAST(pair->right->GetTESForm(), TESForm, TESObjectREFR);
							}
							else {
								targetFilter = pair->right->GetTESForm();
							}
						}
					}
				}
			}
			if(isInputEvent){
				if(!found_f) sourceFilter = (TESObjectREFR*) -1;
				if(!found_s) targetFilter = (TESObjectREFR*) -1;
			}
			*outCallback = EventManager::EventCallback(script, sourceFilter, targetFilter, thisObjFilter);
			return true;
		}
	}

	return false;
}

static bool Cmd_SetEventHandler_Execute(COMMAND_ARGS)
{
	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	EventManager::EventCallback callback;
	char eventName[0x20];
	if (ExtractEventCallback(eval, &callback, eventName)) {
		if (EventManager::SetHandler(eventName, callback))
			result = 1.0;
	}

	return true;
}

static bool Cmd_RemoveEventHandler_Execute(COMMAND_ARGS)
{
	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	EventManager::EventCallback callback;
	char eventName[0x20];
	if (ExtractEventCallback(eval, &callback, eventName)) {
		if (EventManager::RemoveHandler(eventName, callback))
			result = 1.0;
	}

	return true;
}

static bool Cmd_EventHandlerExist_Execute(COMMAND_ARGS)
{
	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	EventManager::EventCallback callback;
	char eventName[0x20];
	result = 0.0;
	if (ExtractEventCallback(eval, &callback, eventName)) {
		if (EventManager::EventHandlerExist(eventName, callback))
			result = 1.0;
	}
	return true;
}

static bool Cmd_GetCurrentEventName_Execute(COMMAND_ARGS)
{
	std::string&& eventName = EventManager::GetCurrentEventName();
	AssignToStringVar(PASS_COMMAND_ARGS, eventName.c_str());
	return true;
}

static bool Cmd_GetCurrentScript_Execute(COMMAND_ARGS)
{
	// apparently this is useful
	UInt32* refResult = (UInt32*)&result;
	*refResult = scriptObj->GetFormID();
	return true;
}

static bool Cmd_GetCallingScript_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;
	Script* caller = UserFunctionManager::GetInvokingScript(scriptObj);
	if (caller) {
		*refResult = caller->GetFormID();
	}

	return true;
}

static bool Cmd_DispatchEvent_Execute (COMMAND_ARGS)
{
	ExpressionEvaluator eval (PASS_COMMAND_ARGS);
	if (!eval.ExtractArgs () || eval.NumArgs() == 0)
		return true;

	const char* eventName = eval.Arg(0)->GetString ();
	if (!eventName)
		return true;

	ArrayID argsArrayId = 0;
	const char* senderName = NULL;
	if (eval.NumArgs() > 1)
	{
		if (!eval.Arg(1)->CanConvertTo (kTokenType_Array))
			return true;
		argsArrayId = eval.Arg(1)->GetArray ();

		if (eval.NumArgs() > 2)
			senderName = eval.Arg(2)->GetString ();
	}

	result = EventManager::DispatchUserDefinedEvent (eventName, scriptObj, argsArrayId, senderName) ? 1.0 : 0.0;
	return true;
}

#endif


static bool Cmd_SetEventHandler_Parse(UInt16 numParams, const ParamInfo* paramInfo, ScriptLineBuffer* lineBuf, ScriptBuffer* scriptBuf) {
	bool res = true;
	char* context;
	std::string sanitized = strtok_s(lineBuf->pLine, " \t", &context);
	sanitized += ' ';
	sanitized += strtok_s(NULL, " \t", &context); //Script already validated;
	sanitized += ' ';
	/*
	This take care of unquoted string warnings for thefirst element of filter pair as well the token mismatch when the token name is defined as a variable when unquoted
	TODO take a chance to create a more optimized code path for runtime
	*/
	while (char* tok = strtok_s(NULL, " \t", &context)) {
		std::string  inner = tok;

		std::string internal_inner = inner.substr(0, inner.find(':'));
		size_t pos = internal_inner.find("\"");
		size_t pos_end = internal_inner.rfind("\"");
		if (pos != std::string::npos && pos_end != std::string::npos) internal_inner = internal_inner.substr(pos + 1, pos_end - 1);

		bool valid = internal_inner == "first" || internal_inner == "ref" || internal_inner == "second" || internal_inner == "object";
		if (!valid) {
			CompilerMessages::Show(CompilerMessages::kError_InvalidEventFilter, scriptBuf, internal_inner.data());
			res = false;
		}
		sanitized += "\"" + internal_inner + "\"" + inner.substr(inner.find(':'), inner.length()) + " ";
	}
	strcpy_s(lineBuf->pLine, sanitized.c_str());
	return res &&  Cmd_Expression_Parse(numParams, paramInfo, lineBuf, scriptBuf);
}

CommandInfo kCommandInfo_IsScripted =
{
	"IsScripted",
	"",
	0,
	"returns 1 if the object or reference has a script attached to it",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_IsScripted_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetScript =
{
	"GetScript",
	"",
	0,
	"returns the script of the referenced or passed object",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetScript_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveScript =
{
	"RemoveScript",
	"",
	0,
	"removes the script of the referenced or passed object",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_RemoveScript_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

ParamInfo kParamInfo_SetScript[2] =
{
	{	"script", kParamType_MagicItem, 0 },
	{	"object", kParamType_InventoryObject, 1},
};

CommandInfo kCommandInfo_SetScript =
{
	"SetScript",
	"",
	0,
	"returns the script of the referenced or passed object",
	0,
	2,
	kParamInfo_SetScript,
	HANDLER(Cmd_SetScript_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsFormValid =
{
	"IsFormValid",
	"",
	0,
	"returns true if the ref variable contains a valid form",
	0,
	1,
	kParams_OneInventoryObject,
	HANDLER(Cmd_IsFormValid_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsReference =
{
	"IsReference",
	"",
	0,
	"returns true if the ref variable contains a REFR",
	0,
	1,
	kParams_OneObjectRef,
	HANDLER(Cmd_IsReference_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetVariable[2] =
{
	{	"variable name",	kParamType_String,	0	},
	{	"quest",			kParamType_Quest,	1	},
};

CommandInfo kCommandInfo_GetVariable =
{
	"GetVariable",
	"GetVar",
	0,
	"looks up the value of a variable by name",
	0,
	2,
	kParams_GetVariable,
	HANDLER(Cmd_GetVariable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_HasVariable =
{
	"HasVariable",
	"HasVar",
	0,
	"returns true if the script has a variable with the specified name",
	0,
	2,
	kParams_GetVariable,
	HANDLER(Cmd_HasVariable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetRefVariable =
{
	"GetRefVariable",
	"GetRefVar",
	0,
	"looks up the value of a ref variable by name",
	0,
	2,
	kParams_GetVariable,
	HANDLER(Cmd_GetRefVariable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_CMD_ALT(GetArrayVariable, GetArrayVar, looks up an array variable by name on the calling object or specified quest, 0, kParams_GetVariable);

static ParamInfo kParams_CompareScripts[2] =
{
	{	"script",	kParamType_InventoryObject,	0	},
	{	"script",	kParamType_InventoryObject,	0	},
};

CommandInfo kCommandInfo_CompareScripts =
{
	"CompareScripts",
	"",
	0,
	"returns true if the compiled scripts are identical",
	0,
	2,
	kParams_CompareScripts,
	HANDLER(Cmd_CompareScripts_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(ResetAllVariables,
			   sets all variables in a script to zero,
			   0,
			   0,
			   NULL);

static ParamInfo kParams_GetFormFromMod[2] =
{
	{	"modName",	kParamType_String,	0	},
	{	"formID",	kParamType_String,	0	},
};

DEFINE_COMMAND(GetFormFromMod,
			   looks up a form from another mod,
			   0,
			   2,
			   kParams_GetFormFromMod);

DEFINE_COMMAND(GetNumExplicitRefs,
			   returns the number of literal references in a script,
			   0,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(GetNthExplicitRef,
			   returns the nth literal reference in a script,
			   0,
			   2,
			   kParams_OneInt_OneOptionalInventoryObject);


DEFINE_COMMAND(RunScripts,
			   runs all scripts attached to the calling object,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(RunScript,
			   debug,
			   0,
			   1,
			   kParams_OneInventoryObject);

static ParamInfo kOBSEParams_SetEventHandler[4] =
{
	{ "event name",			kOBSEParamType_String,	0 },
	{ "function script",	kOBSEParamType_Form,	0 },
	{ "filter",				kOBSEParamType_Pair,	1 },
	{ "filter",				kOBSEParamType_Pair,	1 },
};

CommandInfo kCommandInfo_SetEventHandler =
{
	"SetEventHandler", "", 0,
	"defines a function script to serve as a callback for game events",
	0, 4, kOBSEParams_SetEventHandler,
	HANDLER(Cmd_SetEventHandler_Execute),
	Cmd_SetEventHandler_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveEventHandler =
{
	"RemoveEventHandler", "", 0,
	"removes event handlers matching the event, script, and optional filters specified",
	0, 4, kOBSEParams_SetEventHandler,
	HANDLER(Cmd_RemoveEventHandler_Execute),
	Cmd_SetEventHandler_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_EventHandlerExist =
{
	"EventHandlerExist", "", 0,
	"check if an event handler matching the event, script, and optional filters specified exists",
	0, 4, kOBSEParams_SetEventHandler,
	HANDLER(Cmd_EventHandlerExist_Execute),
	Cmd_SetEventHandler_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetCurrentEventName, returns the name of the event currently being processed by an event handler,
			   0, 0, NULL);
DEFINE_COMMAND(GetCurrentScript, returns the calling script, 0, 0, NULL);
DEFINE_COMMAND(GetCallingScript, returns the script that called the executing function script, 0, 0, NULL);

static ParamInfo kOBSEParams_DispatchEvent[3] =
{
	{	"eventName",			kOBSEParamType_String,	0	},
	{	"args",					kOBSEParamType_Array,	1	},
	{	"sender",				kOBSEParamType_String,	1	}
};

CommandInfo kCommandInfo_DispatchEvent =
{
	"DispatchEvent", "", 0,
	"dispatches a user-defined event to any registered listeners",
	0, 3, kOBSEParams_DispatchEvent,
	HANDLER(Cmd_DispatchEvent_Execute),
	Cmd_Expression_Parse,
	NULL, 0
};
