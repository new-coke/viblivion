#include "OBSE/obse_prefix.h"
#include "OBSE/Loops.h"
#include "OBSE/ThreadLocal.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/StringVar.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameObjects.h"
#include "OBSE/Settings.h"

static const UInt32 kDataDeltaStackOffset = 482;


LoopManager* LoopManager::GetSingleton()
{
	ThreadLocalData& localData = ThreadLocalData::Get();
	if (!localData.loopManager) {
		localData.loopManager = new LoopManager();
	}

	return localData.loopManager;
}

// <Modified from original>
ArrayIterLoop::ArrayIterLoop(const ForEachContext* context, UInt32 modIndex) : m_modIndex(modIndex)
{
	m_srcID = context->sourceID;
	m_iterID = context->iteratorID;
	m_iterVar = context->var;
	
	// clear the iterator var before initializing it
	g_ArrayMap.RemoveReference(&m_iterVar->fValue, modIndex);
	g_ArrayMap.AddReference(&m_iterVar->fValue, context->iteratorID, modIndex);

	ArrayElement elem;
	ArrayKey key;

	if (g_ArrayMap.GetFirstElement(m_srcID, &elem, &key))
	{
		m_curKey = key;
		UpdateIterator(&elem);		// initialize iterator to first element in array
	}
}

void ArrayIterLoop::UpdateIterator(const ArrayElement* elem)
{
	std::string val("value");
	std::string key("key");

	// iter["value"] = element data
	switch (elem->DataType())
	{
	case kDataType_String:
		g_ArrayMap.SetElementString(m_iterID, val, elem->Data.str);
		break;
	case kDataType_Numeric:
		g_ArrayMap.SetElementNumber(m_iterID, val, elem->Data.num);
		break;
	case kDataType_Form:
		{
			g_ArrayMap.SetElementFormID(m_iterID, val, elem->Data.formID);
			break;
		}
	case kDataType_Array:
		{
			ArrayID arrID = elem->Data.num;
			g_ArrayMap.SetElementArray(m_iterID, val, arrID);
			break;
		}
	default:
		DEBUG_PRINT("ArrayIterLoop::UpdateIterator(): unknown datatype %d found for element value", elem->DataType());
	}

	// iter["key"] = element key
	switch (m_curKey.KeyType())
	{
	case kDataType_String:
		g_ArrayMap.SetElementString(m_iterID, key, m_curKey.Key().str);
		break;
	default:
		g_ArrayMap.SetElementNumber(m_iterID, key, m_curKey.Key().num);
	}
}

bool ArrayIterLoop::Update(COMMAND_ARGS)
{
	ArrayElement elem;
	ArrayKey key;

	if (g_ArrayMap.GetNextElement(m_srcID, &m_curKey, &elem, &key))
	{
		m_curKey = key;
		UpdateIterator(&elem);	
		return true;
	}

	return false;
}

ArrayIterLoop::~ArrayIterLoop()
{
	//g_ArrayMap.RemoveReference(&m_iterID, 0xFF);
	g_ArrayMap.RemoveReference(&m_iterVar->fValue, m_modIndex);
}

StringIterLoop::StringIterLoop(const ForEachContext* context)
{
	StringVar* srcVar = g_StringMap.Get(context->sourceID);
	StringVar* iterVar = g_StringMap.Get(context->iteratorID);
	if (srcVar && iterVar)
	{
		m_src = srcVar->String();
		m_curIndex = 0;
		m_iterID = context->iteratorID;
		if (m_src.length())
			iterVar->Set(m_src.substr(0, 1).c_str());
	}
}

bool StringIterLoop::Update(COMMAND_ARGS)
{
	StringVar* iterVar = g_StringMap.Get(m_iterID);
	if (iterVar)
	{
		m_curIndex++;
		if (m_curIndex < m_src.length())
		{
			iterVar->Set(m_src.substr(m_curIndex, 1).c_str());
			return true;
		}
	}

	return false;
}

ContainerIterLoop::ContainerIterLoop(const ForEachContext* context)
{
	using namespace InvUtil;
	TESObjectREFR* contRef = (TESObjectREFR*)LookupFormByID(context->sourceID);
	m_refVar = context->var;
	m_iterIndex = 0;
	m_invRef = InventoryReference::CreateInventoryRef(contRef, InventoryReference::Data(), false);
	TESContainer* cont = GetBaseContainer(contRef);
	if (cont) {
		// base container counts; entries in the changes adjust them
		std::map<TESForm*, SInt32> baseContainer;
		for (BSSimpleList<ContainerObject*>* n = BaseObjects(cont); n; n = n->GetNext()) {
			ContainerObject* obj = n->GetItem();
			if (obj && obj->pObj && obj->pObj->GetFormType() != LVLI_ID)
				baseContainer[(TESForm*)obj->pObj] += obj->i_count;
		}
		InventoryChanges* xChanges = GetChanges(contRef);
		if (xChanges) {
			for (EntryList* n = xChanges->pListofChanges; n; n = n->GetNext()) {
				ItemChange* entry = n->GetItem();
				if (!entry)
					continue;
				TESForm* form = EntryType(entry);
				SInt32 countExtraData = EntryCount(entry);
				if (countExtraData < 0) {
					baseContainer[form] += countExtraData;
					continue;
				}
				bool isFromBaseCont = false;
				if (baseContainer.contains(form)) {
					countExtraData += baseContainer[form];
					baseContainer[form] = 0;
					isFromBaseCont = true;
				}
				// each extra list is its own stack
				for (XList* x = EntryExtend(entry); x; x = x->GetNext()) {
					if (ExtraDataList* xData = x->GetItem()) {
						countExtraData -= GetCountForExtraDataList(xData);
						m_elements.push_back(IRefData(form, entry, xData, isFromBaseCont));
					}
				}
				if (countExtraData > 0)		// items not tied to an extra list
					m_elements.push_back(IRefData(form, entry, countExtraData, isFromBaseCont));
			}
		}
		for (auto& elem : baseContainer)
			if (elem.second > 0)
				m_elements.push_back(IRefData(elem.first, nullptr, elem.second));
	}
	SetIterator();
}

bool ContainerIterLoop::UnsetIterator()
{
//	return true;
	if (!IR_WriteAllRef) {
		return m_invRef->WriteRefDataToContainer();  
	}
	return true; // call directly in IREF::SetData
	/*
	// copy extra data back to container entry
	ExtraContainerChanges::EntryExtendData* data = m_elements[m_iterIndex].data;
	if (!data->data && m_tempRef->baseExtraList.m_data) {
		data->data = ExtraDataList::Create();
	}

	if (data->data) {
		data->data->m_data = m_tempRef->baseExtraList.m_data;
		memcpy(&data->data->m_presenceBitfield, &m_tempRef->baseExtraList.m_presenceBitfield, sizeof(data->data->m_presenceBitfield));
	}

	m_tempRef->baseExtraList.m_data = NULL;
	memset(&m_tempRef->baseExtraList.m_presenceBitfield, 0, 0xC);

	return true;
	*/
}

bool ContainerIterLoop::SetIterator()
{
	TESObjectREFR* refr = m_invRef->GetRef();
	if (m_iterIndex < m_elements.size() && refr) {
		m_invRef->SetData(m_elements[m_iterIndex]);
		*((UInt64*)&m_refVar->fValue) = refr->GetFormID();
		return true;
	}
	else {
		// loop ends, ref will shortly be invalid so zero out the var
		m_refVar->fValue = 0;
//		m_invRef->SetData(IRefData(nullptr, nullptr, nullptr)); /*Reference released in the destructor*/
		return false;
	}
}

bool ContainerIterLoop::Update(COMMAND_ARGS)
{
	DEBUG_PRINT("Script %08X Loop", scriptObj->GetFormID());
	UnsetIterator();
	m_iterIndex++;
	return SetIterator();
}

ContainerIterLoop::~ContainerIterLoop()
{
	m_elements.clear();
	m_invRef->Release();    //Execute Deferred actions after the loop ended. Real Time Pickpocketing rely on this.
	m_refVar->fValue = 0;
}

void LoopManager::Add(Loop* loop, ScriptExecutionState* state, UInt32 startOffset, UInt32 endOffset, COMMAND_ARGS)
{
	// save the instruction offsets
	LoopInfo loopInfo;
	loopInfo.loop = loop;
	loopInfo.endIP = endOffset;
	// save the if stack
	SavedIPInfo* savedInfo = &loopInfo.ipInfo;
	savedInfo->ip = startOffset;
	state->Save(savedInfo);

	m_loops.push(loopInfo);
}

void LoopManager::RestoreStack(ScriptExecutionState* state, SavedIPInfo* info)
{
	state->Restore(info);
}

bool LoopManager::Break(ScriptExecutionState* state, COMMAND_ARGS)
{
	if (!m_loops.size())
		return false;

	LoopInfo* loopInfo = &m_loops.top();

	RestoreStack(state, &loopInfo->ipInfo);
	// OBSE added this to the runner's data offset; the runner applies it after the line
	state->AddDataDelta(loopInfo->endIP - opcodeOffset);

	delete loopInfo->loop;

	m_loops.pop();

	return true;
}

bool LoopManager::Continue(ScriptExecutionState* state, COMMAND_ARGS)
{
	if (!m_loops.size())
		return false;

	LoopInfo* loopInfo = &m_loops.top();

	if (!loopInfo->loop->Update(PASS_COMMAND_ARGS))
	{
		Break(state, PASS_COMMAND_ARGS);
		return true;
	}

	RestoreStack(state, &loopInfo->ipInfo);
	state->AddDataDelta(loopInfo->ipInfo.ip - opcodeOffset);

	return true;
}

bool WhileLoop::Update(COMMAND_ARGS)
{
	// save *&opcodeOffset so we can calc IP to branch to after evaluating loop condition
	UInt32 originalOffset = opcodeOffset;

	// update offset to point to loop condition, evaluate
	opcodeOffset = m_exprOffset;
	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	bool bResult = eval.ExtractArgs();

	opcodeOffset = originalOffset;

	if (bResult && eval.Arg(0))
			bResult = eval.Arg(0)->GetBool();

	return bResult;
}
